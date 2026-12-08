#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: BusDefinitionEditor.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (BusDefinitionEditorEx2)
// Description:
// Editor for a Bus Definition document (Ex2 / AL_UI_BUSDEF_EDITOR).
//-----------------------------------------------------------------------------

#include "BusDefinitionEditor.h"

#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>

#include <KactusAPI/SystemVerilogExpressionParser.h>
#include <KactusAPI/Validators/BusDefinition/BusDefinitionValidator.h>

namespace AL_UI_BUSDEF_EDITOR
{

//-----
// Function: BusDefinitionEditor::BusDefinitionEditor()
// Date: 04.09.2026
// AWM TabDocument(parent, flags) + libHandler_ member; body uses Ex2 BusDefGroup.
//-----
BusDefinitionEditor::BusDefinitionEditor(QWidget* parent, AL_KactusAPI::LibraryInterface* libHandler,
    QSharedPointer<AL_IPXACTModels::BusDefinition> busDef):
AL_UI::TabDocument(parent, AL_UI::TabDocument::DOC_PROTECTION_SUPPORT),
libHandler_(libHandler),
busDef_(busDef),
busDefGroup_(libHandler, this),
expressionParser_(new AL_KactusAPI::SystemVerilogExpressionParser()),
busDefinitionValidator_(new AL_KactusAPI::Validator::BusDefinitionValidator(libHandler, expressionParser_))
{
    // Changed: 05.10.2026 — Bus uses GLOBAL_LIBRARY_BUS or PROJECT_LIBRARY_BUS.
    // Changed: 05.10.2026 — IO kind follows the library that opened this bus.
    if (libHandler_ != nullptr && libHandler_->getType() == QStringLiteral("Library"))
    {
        whatWindowIsThis_ = AL_UI::TabDocument::GLOBAL_LIBRARY_BUS;
    }
    else
    {
        whatWindowIsThis_ = AL_UI::TabDocument::PROJECT_LIBRARY_BUS;
    }

    setDocumentType(tr("Bus Definition"));

    if (busDef_)
    {
        busDefGroup_.setBusDef(busDef_);

        VLNV vlnv = busDef_->getVlnv();
        setDocumentName("[" + libHandler_->getType() + "] " + vlnv.getName() + " (" + vlnv.getVersion() + ")");

        setProtection(vlnv.getVersion() != "draft");
    }
    else
    {
        setProtection(true);
    }

    setupLayout();

    // Changed: 14.10.2026 — BusDefGroup keeps contentChanged. The receiver is TabDocument::signalContentChanged.
    connect(&busDefGroup_, &BusDefGroup::contentChanged,
        this, &BusDefinitionEditor::signalContentChanged, Qt::UniqueConnection);
}

//-----
// Function: BusDefinitionEditor::getIdentifyingVLNV()
// Date: 04.09.2026
//-----
VLNV BusDefinitionEditor::getIdentifyingVLNV() const
{
    return getDocumentVLNV();
}

//-----
// Function: BusDefinitionEditor::refresh()
// Date: 04.09.2026
//-----
void BusDefinitionEditor::refresh()
{
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

    if (busDef_)
    {
        busDef_ = libHandler_->getModel(busDef_->getVlnv()).dynamicCast<AL_IPXACTModels::BusDefinition>();
        busDefGroup_.setBusDef(busDef_);
    }

    // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
    slotSetModified(false);
    AL_UI::TabDocument::refresh();

    QApplication::restoreOverrideCursor();
}

//-----
// Function: BusDefinitionEditor::setProtection()
// Date: 04.09.2026
//-----
void BusDefinitionEditor::setProtection(bool locked)
{
    AL_UI::TabDocument::setProtection(locked);
    setEnabled(!locked);
}

//-----
// Function: BusDefinitionEditor::getDocumentVLNV()
// Date: 04.09.2026
//-----
VLNV BusDefinitionEditor::getDocumentVLNV() const
{
    if (busDef_)
    {
        return busDef_->getVlnv();
    }

    return VLNV();
}

//-----
// Function: BusDefinitionEditor::DocumentXmlPath()
// Date: 19.10.2026
// Bus definition XML for the tab clipboard menu.
//-----
QString BusDefinitionEditor::DocumentXmlPath() const
{
    if (libHandler_ == nullptr)
    {
        return QString();
    }

    // Identifying VLNV is the bus definition. Added: 19.10.2026
    VLNV const vlnv = getIdentifyingVLNV();
    if (!vlnv.isValid())
    {
        return QString();
    }

    return libHandler_->getPath(vlnv);
}

//-----
// Function: BusDefinitionEditor::setBusDef()
// Date: 04.09.2026
//-----
void BusDefinitionEditor::setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDef)
{
    Q_ASSERT_X(busDef, "BusDefinitionEditor setBusDef", "Null Bus Definition pointer given as parameter");

    busDef_ = busDef;

    busDefGroup_.setBusDef(busDef_);
    busDefGroup_.setDisabled(false);

    VLNV vlnv = busDef_->getVlnv();
    setDocumentName(vlnv.getName() + " (" + vlnv.getVersion() + ")");
}

//-----
// Function: BusDefinitionEditor::validate()
// Date: 04.09.2026
//-----
bool BusDefinitionEditor::validate(QVector<QString>& errorList)
{
    QVector<QString> busDefinitionErrors;
    busDefinitionValidator_->findErrorsIn(busDefinitionErrors, busDef_);

    if (busDefinitionErrors.isEmpty() == false)
    {
        errorList.append(busDefinitionErrors);
    }

    return busDefinitionErrors.isEmpty();
}

//-----
// Function: BusDefinitionEditor::save()
// Date: 04.09.2026
//-----
bool BusDefinitionEditor::save()
{
    libHandler_->writeModelToFile(busDef_);

    return AL_UI::TabDocument::save();
}

//-----
// Function: BusDefinitionEditor::saveAs()
// Date: 04.09.2026
//-----
bool BusDefinitionEditor::saveAs()
{
    VLNV vlnv;
    QString busDirectory;

    if (!AL_UI::NewObjectDialog::saveAsDialog(this, libHandler_, busDef_->getVlnv(), vlnv, busDirectory))
    {
        return false;
    }

    VLNV busDefVLNV = vlnv;
    busDefVLNV.setType(VLNV::BUSDEFINITION);
    busDef_->setVlnv(busDefVLNV);

    libHandler_->writeModelToFile(busDirectory, busDef_);
    setDocumentName(vlnv.getName() + " (" + vlnv.getVersion() + ")");
    return AL_UI::TabDocument::saveAs();
}

//-----
// Function: BusDefinitionEditor::showEvent()
// Date: 04.09.2026
//-----
void BusDefinitionEditor::showEvent(QShowEvent* event)
{
    AL_UI::TabDocument::showEvent(event);
    emit AwmSignal::GetInst()->signalHelpUrlRequested("definitions/busdefinition.html");
}

//-----
// Function: BusDefinitionEditor::setupLayout()
// Date: 04.09.2026
//-----
void BusDefinitionEditor::setupLayout()
{
    QHBoxLayout* topLayout = new QHBoxLayout(this);
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->addWidget(&busDefGroup_);
}

} // namespace AL_UI_BUSDEF_EDITOR
