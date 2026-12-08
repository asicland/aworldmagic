#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbsDefGroup.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Antti Kamppi
// Date: 15.8.2011
//
// Description:
// Editor for the logical ports of an abstraction definition.
//-----------------------------------------------------------------------------

#include "AbsDefGroup.h"



#include <UI/Widgets/vlnvDisplayer/VLNVDisplayer.h>
#include <UI/Widgets/vlnvEditor/VLNVEditor.h>

#include "AbstractionDefinitionPortsSortFilter.h"
#include "AbstractionPortsModel.h"
#include "LogicalPortColumns.h"

#include <IPXACTModels/AbstractionDefinition/PortAbstraction.h>

namespace AL_UI_ABSDEF_EDITOR
{

    // Changed: 30.10.2026 — Create local, inherit, and illegal wire editors on one port model.
    // Changed: 19.10.2026 — Show joined VLNV rows so both displayers can be copied.
    //-----
    // Function: AbsDefGroup::AbsDefGroup()
    // Date: 04.09.2026
    // AWM AbsDefGroup port; VLNVDisplayer pattern; Ex2 namespace.
    //-----
    AbsDefGroup::AbsDefGroup(AL_KactusAPI::LibraryInterface* libraryHandler, AL_KactusAPI::PortAbstractionInterface* portInterface,
        AL_KactusAPI::PortAbstractionInterface* extendInterface,
        QWidget *parent):
    QWidget(parent),
    vlnvDisplay_(new AL_UI::VLNVDisplayer(this, VLNV())),
    extendEditor_(new AL_UI::VLNVEditor(VLNV::ABSTRACTIONDEFINITION, libraryHandler, this, this)),
    busDisplay_(new AL_UI::VLNVDisplayer(this, VLNV())),
    descriptionEditor_(new QPlainTextEdit(this)),
    portTabs_(this),
    portInterface_(portInterface),
    extendInterface_(extendInterface),
    portModel_(new AbstractionPortsModel(libraryHandler, portInterface, extendInterface, this)),
    _WirePortsLocalEditor(new AbstractionPortsEditor(libraryHandler, portInterface, portModel_, LogicalPortColumns::AbstractionType::WIRE, &portTabs_, AbstractionWirePortsSortFilter::WirePortScope::Local)),
    _WirePortsInheritEditor(new AbstractionPortsEditor(libraryHandler, portInterface, portModel_, LogicalPortColumns::AbstractionType::WIRE, &portTabs_, AbstractionWirePortsSortFilter::WirePortScope::Inherit)),
    _WirePortsIllegalEditor(new AbstractionPortsEditor(libraryHandler, portInterface, portModel_, LogicalPortColumns::AbstractionType::WIRE, &portTabs_, AbstractionWirePortsSortFilter::WirePortScope::Illegal)),
    transactionalPortsEditor_(new AbstractionPortsEditor(libraryHandler, portInterface, portModel_, LogicalPortColumns::AbstractionType::TRANSACTIONAL, &portTabs_)),
    libraryHandler_(libraryHandler)
    {
        vlnvDisplay_->setTitle(QStringLiteral("Abstraction definition"));
        // Changed: 19.10.2026 — Show vendor|library|name|version under Version so the
        // abstraction VLNV can be copied with Ctrl+C, matching Bus Definition.
        vlnvDisplay_->setJoinedVlnvVisible(true);
        extendEditor_->setTitle(tr("Extended abstraction definition"));
        extendEditor_->setMandatory(false);

        busDisplay_->setTitle(QStringLiteral("Bus Type"));
        // Changed: 19.10.2026 — Same joined VLNV row for the referenced bus type.
        busDisplay_->setJoinedVlnvVisible(true);

        portTabs_.addTab(_WirePortsLocalEditor, QStringLiteral("Wire ports (local)"));
        portTabs_.addTab(_WirePortsInheritEditor, QStringLiteral("Wire ports (inherit)"));
        portTabs_.addTab(_WirePortsIllegalEditor, QStringLiteral("Wire ports (illegal)"));
        portTabs_.addTab(transactionalPortsEditor_, QStringLiteral("Transactional ports"));

        connect(_WirePortsLocalEditor, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(_WirePortsLocalEditor, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        connect(_WirePortsLocalEditor, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(_WirePortsLocalEditor, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)),
            this, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)), Qt::UniqueConnection);

        connect(_WirePortsLocalEditor, &AbstractionPortsEditor::signalVisibleRowsChanged,
            this, &AbsDefGroup::slotUpdateWirePortTabTitles, Qt::UniqueConnection);
        connect(_WirePortsInheritEditor, &AbstractionPortsEditor::signalVisibleRowsChanged,
            this, &AbsDefGroup::slotUpdateWirePortTabTitles, Qt::UniqueConnection);
        connect(_WirePortsIllegalEditor, &AbstractionPortsEditor::signalVisibleRowsChanged,
            this, &AbsDefGroup::slotUpdateWirePortTabTitles, Qt::UniqueConnection);

        connect(transactionalPortsEditor_, SIGNAL(contentChanged()),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(transactionalPortsEditor_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        connect(transactionalPortsEditor_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(transactionalPortsEditor_, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)),
            this, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)), Qt::UniqueConnection);

        connect(descriptionEditor_, SIGNAL(textChanged()), this, SLOT(onDescriptionChanged()), Qt::UniqueConnection);

        connect(extendEditor_, SIGNAL(vlnvEdited()), this, SLOT(onExtendChanged()), Qt::UniqueConnection);

	    setupLayout();
        slotUpdateWirePortTabTitles();
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroup::save()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::save()
    {
        portInterface_->save();
    }

    // Changed: 30.10.2026 — Reset the shared port model once and give the bus definition to each wire delegate.
    // Changed: 19.10.2026 — Also show XML paths under the joined VLNV rows.
    //-----------------------------------------------------------------------------
    // Function: AbsDefGroup::setAbsDef()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef)
    {
        abstraction_ = absDef;

        portInterface_->setAbsDef(abstraction_);

        // Changed: 30.10.2026 — One shared port model; reset it once from the local wire editor.
        _WirePortsLocalEditor->resetPortModel();

        auto busDefinition = libraryHandler_->getModel<AL_IPXACTModels::BusDefinition>(absDef->getBusType());

        _WirePortsLocalEditor->setBusDef(busDefinition);
        _WirePortsInheritEditor->setBusDef(busDefinition);
        _WirePortsIllegalEditor->setBusDef(busDefinition);
        transactionalPortsEditor_->setBusDef(busDefinition);

        vlnvDisplay_->setVLNV(absDef->getVlnv());
        // Changed: 19.10.2026 — Path uses LibraryInterface::getPath, same as Bus Definition.
        vlnvDisplay_->setPath(libraryHandler_->getPath(absDef->getVlnv()));

        extendEditor_->setVLNV(absDef->getExtends());

        busDisplay_->setVLNV(absDef->getBusType());
        // Changed: 19.10.2026 — Bus Type path is the referenced bus definition XML.
        busDisplay_->setPath(libraryHandler_->getPath(absDef->getBusType()));

        // Changed: 04.11.2026 — Open Transactional ports only when the document has one.
        // Wire-only documents stay on Wire ports (local), including refresh.
        if (abstractionContainsTransactionalPorts())
        {
            portTabs_.setCurrentWidget(transactionalPortsEditor_);
        }
        else
        {
            portTabs_.setCurrentWidget(_WirePortsLocalEditor);
        }

        if (absDef->getExtends().isValid())
        {
            setupExtendedAbstraction();
        }

        // Changed: 04.11.2026 — Always show the document description, including empty.
        // Block textChanged so load and refresh do not emit contentChanged.
        descriptionEditor_->blockSignals(true);
        descriptionEditor_->setPlainText(absDef->getDescription());
        descriptionEditor_->blockSignals(false);
    }

    //-----
    // Function: AbsDefGroup::setBusDef()
    // Changed: 30.10.2026 — Each wire tab has its own delegate, so set the bus on all three.
    // Date: 04.09.2026
    // Forward bus definition to wire and transactional port editors.
    //-----
    void AbsDefGroup::setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition)
    {
        _WirePortsLocalEditor->setBusDef(busDefinition);
        _WirePortsInheritEditor->setBusDef(busDefinition);
        _WirePortsIllegalEditor->setBusDef(busDefinition);
        transactionalPortsEditor_->setBusDef(busDefinition);
    }

    //-----
    // Function: AbsDefGroup::FocusLogicalPort()
    // Changed: 30.10.2026 — Search local, inherit, then illegal. Clear only the
    // matching tab's name filter when the visible rows hide the port.
    // Date: 04.09.2026
    // Select matching logical port row in the wire ports table.
    //-----
    void AbsDefGroup::FocusLogicalPort(QString const& logicalPortName)
    {
        if (logicalPortName.isEmpty())
        {
            return;
        }

        AbstractionPortsEditor* const wireEditors[] = {
            _WirePortsLocalEditor,
            _WirePortsInheritEditor,
            _WirePortsIllegalEditor
        };

        for (AbstractionPortsEditor* editor : wireEditors)
        {
            if (editor->SelectVisibleLogicalPort(logicalPortName))
            {
                portTabs_.setCurrentWidget(editor);
                return;
            }
        }

        for (AbstractionPortsEditor* editor : wireEditors)
        {
            if (!editor->ContainsLogicalPort(logicalPortName))
            {
                continue;
            }

            editor->ClearNameFilter();
            if (editor->SelectVisibleLogicalPort(logicalPortName))
            {
                portTabs_.setCurrentWidget(editor);
                return;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: absdefgroup::abstractionContainsTransactionalPorts()
    // Changed: 04.11.2026 — Inspect logical ports. Do not use TO_DO_ERROR_20240104,
    // which forced every document onto the Transactional ports tab.
    //-----------------------------------------------------------------------------
    bool AbsDefGroup::abstractionContainsTransactionalPorts() const
    {
        if (!abstraction_)
        {
            return false;
        }

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>>> logicalPorts =
            abstraction_->getLogicalPorts();
        if (!logicalPorts)
        {
            return false;
        }

        return std::any_of(logicalPorts->cbegin(), logicalPorts->cend(),
            [](QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort)
            {
                return logicalPort && logicalPort->hasTransactional();
            });
    }

    //-----------------------------------------------------------------------------
    // Function: absdefgroup::onDescriptionChanged()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::onDescriptionChanged()
    {
        abstraction_->setDescription(descriptionEditor_->toPlainText());
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: absdefgroup::onExtendChanged()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::onExtendChanged()
    {
        removeSignalsFromExtendedDefinition();

        abstraction_->setExtends(extendEditor_->getVLNV());
        setupExtendedAbstraction();

        emit contentChanged();
    }

    //-----
    // Function: CollectAncestorLogicalPorts()
    // Date: 29.10.2026
    // Copy logical-port pointers from extends through every ancestor, nearest first.
    // A repeated VLNV or a missing library document stops the walk.
    //-----
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> CollectAncestorLogicalPorts(
        QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstraction,
        AL_KactusAPI::LibraryInterface* libraryHandler)
    {
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> merged(
            new AL_IPXACTModels::AbstractionDefinition());

        if (!abstraction || !libraryHandler)
        {
            return merged;
        }

        VLNV current = abstraction->getExtends();
        // VLNVs already followed, so an extends cycle cannot loop. Added: 29.10.2026
        QSet<QString> seen;

        while (current.isValid() && current.getType() == VLNV::ABSTRACTIONDEFINITION)
        {
            const QString key = current.toString();
            if (seen.contains(key))
            {
                break;
            }
            seen.insert(key);

            QSharedPointer<const AL_IPXACTModels::Document> document = libraryHandler->getModelReadOnly(current);
            if (!document)
            {
                break;
            }

            QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> ancestor =
                document.dynamicCast<const AL_IPXACTModels::AbstractionDefinition>();
            if (!ancestor)
            {
                break;
            }

            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>>> ports =
                ancestor->getLogicalPorts();
            if (ports)
            {
                merged->getLogicalPorts()->append(*ports);
            }

            current = ancestor->getExtends();
        }

        return merged;
    }

    //-----
    // Function: AbsDefGroup::setupExtendedAbstraction()
    // Changed: 29.10.2026 — Load every ancestor's logical ports, not only the direct extends.
    // The Extended VLNV field and description placeholder stay on the direct parent.
    //-----
    void AbsDefGroup::setupExtendedAbstraction()
    {
        QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendedAbstraction = getExtendedAbstraction();
        QString extendDescription = "";
        if (!extendedAbstraction)
        {
            extendInterface_->setAbsDef(QSharedPointer<const AL_IPXACTModels::AbstractionDefinition>());
            descriptionEditor_->setPlaceholderText(extendDescription);
            return;
        }

        extendDescription = extendedAbstraction->getDescription();

        // Nearest ancestor ports come first so getItemIndex keeps that definition. Added: 29.10.2026
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> chainPorts =
            CollectAncestorLogicalPorts(abstraction_, libraryHandler_);
        extendInterface_->setAbsDef(chainPorts);

        if (chainPorts->getLogicalPorts() && !chainPorts->getLogicalPorts()->isEmpty())
        {
            extendSignals(extendedAbstraction);
        }

        descriptionEditor_->setPlaceholderText(extendDescription);
    }

    //-----------------------------------------------------------------------------
    // Function: absdefgroup::getExtendedAbstraction()
    //-----------------------------------------------------------------------------
    QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> AbsDefGroup::getExtendedAbstraction() const
    {
        VLNV extendedVLNV = abstraction_->getExtends();
        if (extendedVLNV.isValid() && extendedVLNV.getType() == VLNV::ABSTRACTIONDEFINITION)
        {
            QSharedPointer<const AL_IPXACTModels::Document> extendedDocument = libraryHandler_->getModelReadOnly(extendedVLNV);
            if (extendedDocument)
            {
                QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendAbstraction =
                    extendedDocument.dynamicCast<const AL_IPXACTModels::AbstractionDefinition>();
                if (extendAbstraction)
                {
                    return extendAbstraction;
                }
            }
        }

        return QSharedPointer<const AL_IPXACTModels::AbstractionDefinition>();
    }

    //-----------------------------------------------------------------------------
    // Function: absdefgroup::extendSignals()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::extendSignals(QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> /*extendAbstraction*/)
    {
        portModel_->setExtendedPorts();
    }

    //-----------------------------------------------------------------------------
    // Function: absdefgroup::removeSignalsFromExtendedDefinition()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::removeSignalsFromExtendedDefinition()
    {
        if (abstraction_->getExtends() != extendEditor_->getVLNV() || extendEditor_->getVLNV().isEmpty())
        {
            QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendedAbstraction = getExtendedAbstraction();
            if (extendedAbstraction || extendEditor_->getVLNV().isEmpty())
            {
                portModel_->removeExtendedPorts();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbsDefGroup::setupLayout()
    //-----------------------------------------------------------------------------
    void AbsDefGroup::setupLayout()
    {
        QGroupBox* descriptionGroup = new QGroupBox(tr("Description"), this);

        QVBoxLayout* descriptionLayout = new QVBoxLayout(descriptionGroup);
        descriptionLayout->addWidget(descriptionEditor_);

        QGridLayout* topLayout = new QGridLayout(this);
        topLayout->addWidget(vlnvDisplay_, 0, 0, 1, 1);
        topLayout->addWidget(extendEditor_, 0, 1, 1, 1);
        topLayout->addWidget(descriptionGroup, 1, 0, 1, 1);
        topLayout->addWidget(busDisplay_, 1, 1, 1, 1);
        topLayout->addWidget(&portTabs_, 2, 0, 1, 2);

        topLayout->setColumnStretch(0, 1);
        topLayout->setColumnStretch(1, 1);

        topLayout->setRowStretch(0, 1);
        topLayout->setRowStretch(1, 1);
        topLayout->setRowStretch(2, 4);
    }

    //-----
    // Function: AbsDefGroup::slotUpdateWirePortTabTitles()
    // Date: 30.10.2026
    // Show each wire tab's visible row count after scope and name filters.
    //-----
    void AbsDefGroup::slotUpdateWirePortTabTitles()
    {
        auto setTitle = [this](AbstractionPortsEditor* editor, QString const& label)
        {
            const int tabIndex = portTabs_.indexOf(editor);
            if (tabIndex < 0)
            {
                return;
            }

            portTabs_.setTabText(tabIndex, QStringLiteral("%1 (%2)").arg(label).arg(editor->VisibleRowCount()));
        };

        setTitle(_WirePortsLocalEditor, QStringLiteral("Wire ports (local)"));
        setTitle(_WirePortsInheritEditor, QStringLiteral("Wire ports (inherit)"));
        setTitle(_WirePortsIllegalEditor, QStringLiteral("Wire ports (illegal)"));
    }

} // namespace AL_UI_ABSDEF_EDITOR