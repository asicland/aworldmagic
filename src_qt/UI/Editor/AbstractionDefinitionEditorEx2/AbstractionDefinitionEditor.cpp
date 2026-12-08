#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: AbstractionDefinitionEditor.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Editor for an Abstraction Definition document (Ex2 / AL_UI_ABSDEF_EDITOR).
//-----------------------------------------------------------------------------

#include "AbstractionDefinitionEditor.h"

#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>

#include <KactusAPI/SystemVerilogExpressionParser.h>
#include <KactusAPI/Validators/AbstractionDefinition/AbstractionDefinitionValidator.h>

namespace AL_UI_ABSDEF_EDITOR
{

//-----
// Function: AbstractionDefinitionEditor::AbstractionDefinitionEditor()
// Date: 04.09.2026
// AWM TabDocument(parent, flags) + libHandler_ member; body uses Ex2 AbsDefGroup.
//-----
AbstractionDefinitionEditor::AbstractionDefinitionEditor(QWidget* parent,
    AL_KactusAPI::LibraryInterface* libHandler,
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef):
AL_UI::TabDocument(parent, AL_UI::TabDocument::DOC_PROTECTION_SUPPORT),
libHandler_(libHandler),
absDef_(absDef),
absDefGroup_(libHandler, createPortAbstractionInterface(), createPortAbstractionInterface(), this),
expressionParser_(new AL_KactusAPI::SystemVerilogExpressionParser()),
absDefinitionValidator_(new AL_KactusAPI::Validator::AbstractionDefinitionValidator(libHandler, expressionParser_))
{
    // Changed: 05.10.2026 — AbsDef uses GLOBAL_LIBRARY_ABSDEF or PROJECT_LIBRARY_ABSDEF.
    // Changed: 05.10.2026 — AbsDef uses the same IO kind as the library that opened it.
    if (libHandler_ != nullptr && libHandler_->getType() == QStringLiteral("Library"))
    {
        whatWindowIsThis_ = AL_UI::TabDocument::GLOBAL_LIBRARY_ABSDEF;
    }
    else
    {
        whatWindowIsThis_ = AL_UI::TabDocument::PROJECT_LIBRARY_ABSDEF;
    }

    setDocumentType(tr("Abstraction Definition"));

    if (absDef_)
    {
        absDefGroup_.setAbsDef(absDef_);

        // Changed: 04.09.2026 — Load referenced BusDefinition into AbsDefGroup when available.
        const VLNV busType = absDef_->getBusType();
        if (busType.isValid() && libHandler_->contains(busType)
            && libHandler_->getDocumentType(busType) == VLNV::BUSDEFINITION)
        {
            absDefGroup_.setBusDef(
                libHandler_->getModel(busType).dynamicCast<AL_IPXACTModels::BusDefinition>());
        }

        VLNV vlnv = absDef_->getVlnv();
        setDocumentName("[" + libHandler_->getType() + "] " + vlnv.getName() + " (" + vlnv.getVersion() + ")");

        setProtection(vlnv.getVersion() != "draft");
    }
    else
    {
        setProtection(true);
    }

    setupLayout();

    // Changed: 14.10.2026 — AbsDefGroup keeps contentChanged. The receiver is TabDocument::signalContentChanged.
    connect(&absDefGroup_, &AbsDefGroup::contentChanged,
        this, &AbstractionDefinitionEditor::signalContentChanged, Qt::UniqueConnection);

    connect(&absDefGroup_, SIGNAL(errorMessage(const QString&)),
        this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
    connect(&absDefGroup_, SIGNAL(noticeMessage(const QString&)),
        this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
    connect(&absDefGroup_, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)),
        this, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)), Qt::UniqueConnection);
}

//-----
// Function: AbstractionDefinitionEditor::getIdentifyingVLNV()
// Date: 04.09.2026
//-----
VLNV AbstractionDefinitionEditor::getIdentifyingVLNV() const
{
    return getDocumentVLNV();
}

//-----
// Function: AbstractionDefinitionEditor::refresh()
// Date: 04.09.2026
//-----
void AbstractionDefinitionEditor::refresh()
{
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

    if (absDef_)
    {
        absDef_ = libHandler_->getModel(absDef_->getVlnv()).dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
        absDefGroup_.setAbsDef(absDef_);

        const VLNV busType = absDef_->getBusType();
        if (busType.isValid() && libHandler_->contains(busType)
            && libHandler_->getDocumentType(busType) == VLNV::BUSDEFINITION)
        {
            absDefGroup_.setBusDef(
                libHandler_->getModel(busType).dynamicCast<AL_IPXACTModels::BusDefinition>());
        }
    }

    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
    slotSetModified(false);
    AL_UI::TabDocument::refresh();

    QApplication::restoreOverrideCursor();
}

//-----
// Function: AbstractionDefinitionEditor::setProtection()
// Date: 04.09.2026
//-----
void AbstractionDefinitionEditor::setProtection(bool locked)
{
    AL_UI::TabDocument::setProtection(locked);
    setEnabled(!locked);
}

//-----
// Function: AbstractionDefinitionEditor::getDocumentVLNV()
// Date: 04.09.2026
//-----
VLNV AbstractionDefinitionEditor::getDocumentVLNV() const
{
    if (absDef_)
    {
        return absDef_->getVlnv();
    }

    return VLNV();
}

//-----
// Function: AbstractionDefinitionEditor::DocumentXmlPath()
// Date: 19.10.2026
// Abstraction definition XML for the tab clipboard menu.
//-----
QString AbstractionDefinitionEditor::DocumentXmlPath() const
{
    if (libHandler_ == nullptr)
    {
        return QString();
    }

    // Identifying VLNV is the abstraction definition. Added: 19.10.2026
    VLNV const vlnv = getIdentifyingVLNV();
    if (!vlnv.isValid())
    {
        return QString();
    }

    return libHandler_->getPath(vlnv);
}

//-----
// Function: AbstractionDefinitionEditor::setAbsDef()
// Date: 04.09.2026
//-----
void AbstractionDefinitionEditor::setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef)
{
    absDef_ = absDef;

    if (absDef_)
    {
        absDefGroup_.setAbsDef(absDef_);

        const VLNV busType = absDef_->getBusType();
        if (busType.isValid() && libHandler_->contains(busType)
            && libHandler_->getDocumentType(busType) == VLNV::BUSDEFINITION)
        {
            absDefGroup_.setBusDef(
                libHandler_->getModel(busType).dynamicCast<AL_IPXACTModels::BusDefinition>());
        }
    }

    absDefGroup_.setDisabled(!absDef_);
}

//-----
// Function: AbstractionDefinitionEditor::FocusLogicalPort()
// Date: 04.09.2026
// Forwards focus to AbsDefGroup wire ports table (log navigation).
//-----
void AbstractionDefinitionEditor::FocusLogicalPort(QString const& logicalPortName)
{
    absDefGroup_.FocusLogicalPort(logicalPortName);
}

//-----
// Function: AbstractionDefinitionEditor::validate()
// Date: 04.09.2026
//-----
bool AbstractionDefinitionEditor::validate(QVector<QString>& errorList)
{
    absDefinitionValidator_->findErrorsIn(errorList, absDef_);

    return errorList.isEmpty();
}

//-----
// Function: AbstractionDefinitionEditor::save()
// Date: 04.09.2026
//-----
bool AbstractionDefinitionEditor::save()
{
    absDefGroup_.save();
    libHandler_->writeModelToFile(absDef_);

    return AL_UI::TabDocument::save();
}

//-----
// Function: AbstractionDefinitionEditor::saveAs()
// Date: 04.09.2026
//-----
bool AbstractionDefinitionEditor::saveAs()
{
    VLNV vlnv;
    VLNV absDefVLNV;
    QString absDirectory;

    if (!AL_UI::NewObjectDialog::saveAsDialog(this, libHandler_, absDef_->getVlnv(), vlnv, absDirectory))
    {
        return false;
    }

    absDefVLNV = vlnv;
    absDefVLNV.setType(VLNV::ABSTRACTIONDEFINITION);
    absDef_->setVlnv(absDefVLNV);

    absDefGroup_.save();

    libHandler_->writeModelToFile(absDirectory, absDef_);

    setDocumentName(vlnv.getName() + " (" + vlnv.getVersion() + ")");
    return AL_UI::TabDocument::saveAs();
}

//-----
// Function: AbstractionDefinitionEditor::showEvent()
// Date: 04.09.2026
//-----
void AbstractionDefinitionEditor::showEvent(QShowEvent* event)
{
    AL_UI::TabDocument::showEvent(event);
    emit AwmSignal::GetInst()->signalHelpUrlRequested("definitions/abstractiondefinition.html");
}

//-----
// Function: AbstractionDefinitionEditor::setupLayout()
// Date: 04.09.2026
//-----
void AbstractionDefinitionEditor::setupLayout()
{
    QHBoxLayout* topLayout = new QHBoxLayout(this);
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->addWidget(&absDefGroup_);
}

//-----
// Function: AbstractionDefinitionEditor::createPortAbstractionInterface()
// Date: 04.09.2026
//-----
AL_KactusAPI::PortAbstractionInterface* AbstractionDefinitionEditor::createPortAbstractionInterface()
{
    return new AL_KactusAPI::PortAbstractionInterface();
}

} // namespace AL_UI_ABSDEF_EDITOR
