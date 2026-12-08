#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: MasterPortsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2019
//
// Description:
// Master editor for component ports.
//-----------------------------------------------------------------------------

#include "MasterPortsEditor.h"










#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/ports/PortsDelegate.h>
#include <UI/Editor/ComponentEditor/ports/PortsModel.h>
#include <UI/Editor/ComponentEditor/ports/PortsView.h>
#include <UI/Editor/ComponentEditor/ports/PortsFilter.h>
#include <UI/Editor/ComponentEditor/ports/PortsEditorConstructor.h>

#include <UI/Widgets/summaryLabel/SummaryLabel.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::MasterPortsEditor()
    //-----------------------------------------------------------------------------
    MasterPortsEditor::MasterPortsEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface, QSharedPointer<AL_KactusAPI::PortAbstractionInterface> signalInterface,
        PortsEditorConstructor* editorConstructor, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator, ParameterCompleter* parameterCompleter,
        QString const& defaultPath, AL_KactusAPI::BusInterfaceInterface* busInterface, QWidget *parent):
    ItemEditor(component, handler, parent),
    view_(editorConstructor->constructView(defaultPath, busInterface, this)),
    model_(0),
    proxy_(editorConstructor->constructFilter(portsInterface, this)),
    delegate_(editorConstructor->constructDelegate(
        component, parameterCompleter, parameterFinder, portValidator, this)),
    portInterface_(portsInterface),
    busInterface_(busInterface)
    {
        model_ = editorConstructor->constructModel(parameterFinder, portsInterface, signalInterface, proxy_, this);

        view_->setItemDelegate(delegate_);

        proxy_->setSourceModel(model_);
        view_->setModel(proxy_);

        view_->resizeColumnsToContents();

        proxy_->setSortCaseSensitivity(Qt::CaseInsensitive);

        connectSignals();

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(view_, 1);
        layout->setContentsMargins(0, 0, 0, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::connectSignals()
    // Changed: 14.09.2026 — dataChanged goes to slotOnPortModelDataChanged (skip during Import batch).
    //-----------------------------------------------------------------------------
    void MasterPortsEditor::connectSignals()
    {
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(model_, &PortsModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.09.2026 — Skip dataChanged-to-contentChanged during Import batch (BusIf flow).
        connect(model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
            this, SLOT(slotOnPortModelDataChanged()), Qt::UniqueConnection);
        connect(model_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(model_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &PortsModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &PortsModel::onRemoveItem, Qt::UniqueConnection);
        // Changed: 10.09.2026 — Bulk Remove all rows / Import clear via removeAllItems.
        // Changed: 10.09.2026 — Functor connect so moc inheritance cannot miss the slot.
        connect(view_, &AL_UI_BASE::EditableTableView::removeAllItems,
            model_, &PortsModel::onRemoveAllItems, Qt::UniqueConnection);

#ifdef __AL_AWM_MODIFY__
        connect(view_, SIGNAL(signalCopyAndPasteTheseItemsAction(QModelIndexList const&)),
            model_, SLOT(slotCopyAndPasteTheseItemsAction(QModelIndexList const&)), Qt::UniqueConnection);
        // Changed: 09.09.2026 — Forward Import from RTL to PortsEditor via signalImportFromRtl.
        connect(view_, SIGNAL(signalImportFromRtlAction(QModelIndexList const&)),
            this, SLOT(slotForwardImportFromRtl()), Qt::UniqueConnection);
#endif

        connect(view_, SIGNAL(createBus(QStringList const&)),
            this, SIGNAL(createNewInteface(QStringList const&)), Qt::UniqueConnection);
        connect(view_, SIGNAL(createExistingBus(QStringList const&)),
            this, SIGNAL(createInterface(QStringList const&)), Qt::UniqueConnection);

        connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(model_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(delegate_, &PortsDelegate::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);

        connect(view_, SIGNAL(changeExtensionsEditorItem(QModelIndex const&)),
            proxy_, SLOT(onHandleExtensionsEditorItemChange(QModelIndex const&)), Qt::UniqueConnection);
        connect(proxy_, SIGNAL(changeExtensionsEditorItem(QModelIndex const&)),
            this, SIGNAL(changeExtensionsEditorItem(QModelIndex const&)), Qt::UniqueConnection);

        connect(model_, SIGNAL(portExtensionDataChanged(QModelIndex const&)),
            this, SIGNAL(changeExtensionsEditorItem(QModelIndex const&)), Qt::UniqueConnection);

        connect(model_, SIGNAL(invalidateOtherFilter()), this, SIGNAL(invalidateOtherFilter()), Qt::UniqueConnection);
        connect(this, SIGNAL(ivalidateThisFilter()), proxy_, SLOT(invalidate()), Qt::UniqueConnection);

        connect(model_, SIGNAL(portCountChanged()), this, SIGNAL(portCountChanged()), Qt::UniqueConnection);

        connect(view_, SIGNAL(createPortsFromAbstraction(std::string const&, QString const&)),
            this, SLOT(onCreatePortsFromAbstraction(std::string const&, QString const&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::getAmountOfPorts()
    //-----------------------------------------------------------------------------
    int MasterPortsEditor::getAmountOfPorts() const
    {
        return proxy_->rowCount();
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::isValid()
    //-----------------------------------------------------------------------------
    bool MasterPortsEditor::isValid() const
    {
	    return model_->isValid();
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::refresh()
    //-----------------------------------------------------------------------------
    void MasterPortsEditor::refresh()
    {
	    view_->update();
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::setAllowImportExport()
    //-----------------------------------------------------------------------------
    void MasterPortsEditor::setAllowImportExport(bool allow)
    {
	    view_->setAllowImportExport(allow);
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::SetComponentVlnv()
    // Date: 09.09.2026
    // Forwards VLNV to PortsView for the shared Excel export success message.
    //-----------------------------------------------------------------------------
    void MasterPortsEditor::SetComponentVlnv(QString const& componentVlnv)
    {
        view_->SetComponentVlnv(componentVlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::setComponent()
    //-----------------------------------------------------------------------------
    void MasterPortsEditor::setComponent(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        model_->resetModelAndLockCurrentPorts();
        delegate_->setComponent(component);
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::getIndexedPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> MasterPortsEditor::getIndexedPort(QModelIndex const& portIndex) const
    {
        std::string portName = portInterface_->getIndexedItemName(portIndex.row());
        return portInterface_->getPort(portName);
    }

    //-----
    // Function: MasterPortsEditor::slotForwardImportFromRtl()
    // Date: 09.09.2026
    // Relays PortsView Import from RTL so PortsEditor can open MetroImportFromRtlDialog.
    //-----
    void MasterPortsEditor::slotForwardImportFromRtl()
    {
        emit signalImportFromRtl();
    }

    //-----
    // Function: MasterPortsEditor::slotOnPortModelDataChanged()
    // Date: 14.09.2026
    // Cell edits still mark dirty; Import batch skips per-cell CompEditor tree refresh.
    //-----
    void MasterPortsEditor::slotOnPortModelDataChanged()
    {
        if (model_ && model_->IsImportBatchMode())
        {
            return;
        }

        // Changed: 14.10.2026 — Emit signalContentChanged after the ItemEditor signal rename.
        emit signalContentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: MasterPortsEditor::onCreatePortsFromAbstraction()
    //-----------------------------------------------------------------------------
    void MasterPortsEditor::onCreatePortsFromAbstraction(std::string const& busName, QString const& abstractionString)
    {
        VLNV abstractionVLNV(VLNV::ABSTRACTIONDEFINITION, abstractionString);
        QSharedPointer<const AL_IPXACTModels::Document> vlnvDocument = handler()->getModelReadOnly(abstractionVLNV);
        if (vlnvDocument)
        {
            QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstraction =
                vlnvDocument.dynamicCast<const AL_IPXACTModels::AbstractionDefinition>();
            if (abstraction)
            {
                General::InterfaceMode busMode = busInterface_->getMode(busName);
                General::InterfaceMode busMonitorMode = busInterface_->getMonitorMode(busName);
                QString systemGroup = QString::fromStdString(busInterface_->getSystemGroup(busName));

                model_->onCreatePortsFromAbstraction(abstraction, busMode, busMonitorMode, systemGroup);
            }
        }
    }

}; // end of 'namespace AL_UI'