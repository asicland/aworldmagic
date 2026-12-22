#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionPortsEditor.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 04.06.2018
//
// Description:
// Editor for the ports of an abstraction definition.
//-----------------------------------------------------------------------------

#include "AbstractionPortsEditor.h"


#include "AbstractionPortsModel.h"
#include "AbstractionWirePortsSortFilter.h"
#include "AbstractionTransactionalPortsSortFilter.h"
#include "AbstractionWirePortsDelegate.h"
#include "AbstractionTransactionalPortsDelegate.h"
#include "LogicalPortColumns.h"

#include <UI_View/Editor/AbstractionDefinition/AbsDefWirePortsTableSupport.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>


namespace AL_UI_ABSDEF_EDITOR
{

    // Changed: 18.12.2026 — Wire port Name column default width is three times the width from setModel.
    // Changed: 17.12.2026 — Inherit wire tab connects Change All Presence To illegal.
    // Changed: 30.10.2026 — wirePortScope filters wire rows; inherited tabs cannot add or remove rows.
    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::AbstractionPortsEditor()
    //-----------------------------------------------------------------------------
    AbstractionPortsEditor::AbstractionPortsEditor(AL_KactusAPI::LibraryInterface* libraryAccess,
        AL_KactusAPI::PortAbstractionInterface* portInterface, AbstractionPortsModel* portModel,
        LogicalPortColumns::AbstractionType type, QWidget* parent,
        AbstractionWirePortsSortFilter::WirePortScope wirePortScope):
    QWidget(parent),
    portView_(this),
    portProxy_(nullptr),
    portModel_(portModel),
    portDelegate_(nullptr),
    _WirePortsTableSupport(nullptr),
    _WirePortProxy(nullptr)
    {
        // Inherited wire tabs edit cells only. Added: 30.10.2026
        const bool structuralEdits = type != LogicalPortColumns::AbstractionType::WIRE ||
            wirePortScope == AbstractionWirePortsSortFilter::WirePortScope::Local;

        if (type == LogicalPortColumns::AbstractionType::WIRE)
        {
            // Changed: 29.10.2026 — Keep the wire proxy so the name filter can invalidate rows.
            _WirePortProxy = new AbstractionWirePortsSortFilter(portInterface, this);
            _WirePortProxy->SetWirePortScope(wirePortScope);
            portProxy_ = _WirePortProxy;
            portDelegate_ = new AbstractionWirePortsDelegate(libraryAccess, this);
        }
        else
        {
            portProxy_ = new AbstractionTransactionalPortsSortFilter(portInterface, this);
            portDelegate_ = new AbstractionTransactionalPortsDelegate(libraryAccess, this);
        }

        if (_WirePortProxy)
        {
            connect(_WirePortProxy, &QAbstractItemModel::modelReset,
                this, &AbstractionPortsEditor::signalVisibleRowsChanged, Qt::UniqueConnection);
            connect(_WirePortProxy, &QAbstractItemModel::layoutChanged,
                this, &AbstractionPortsEditor::signalVisibleRowsChanged, Qt::UniqueConnection);
            connect(_WirePortProxy, &QAbstractItemModel::rowsInserted,
                this, &AbstractionPortsEditor::signalVisibleRowsChanged, Qt::UniqueConnection);
            connect(_WirePortProxy, &QAbstractItemModel::rowsRemoved,
                this, &AbstractionPortsEditor::signalVisibleRowsChanged, Qt::UniqueConnection);
        }

        portProxy_->setSourceModel(portModel_);
    
        portView_.setModel(portProxy_);
        // Changed: 18.12.2026 — Wire port Name column default width is three times the
        // header-based width set by EditableTableView::setModel. Transactional ports stay unchanged.
        if (type == LogicalPortColumns::AbstractionType::WIRE)
        {
            // Width already applied by setModel for the empty Name header. Added: 18.12.2026
            const int nameColumnWidth = portView_.columnWidth(LogicalPortColumns::NAME) * 3;
            portView_.setColumnWidth(LogicalPortColumns::NAME, nameColumnWidth);
        }
        portView_.setSortingEnabled(true);
        portView_.setItemDelegate(portDelegate_);
        portView_.setAllowImportExport(structuralEdits);
        portView_.setItemsDraggable(false);
        portView_.setAlternatingRowColors(false);
        portView_.sortByColumn(0, Qt::AscendingOrder);

        if (!structuralEdits)
        {
            portView_.SetStructuralEditsEnabled(false);
        }

        // Changed: 17.12.2026 — Only Wire ports (inherit) offers the bulk illegal action.
        if (type == LogicalPortColumns::AbstractionType::WIRE &&
            wirePortScope == AbstractionWirePortsSortFilter::WirePortScope::Inherit)
        {
            portView_.SetShowChangeAllPresenceToIllegal(true);
            connect(&portView_, &AbstractionPortsView::signalChangeAllPresenceToIllegal,
                this, &AbstractionPortsEditor::slotChangeAllPresenceToIllegal, Qt::UniqueConnection);
        }

        if (type == LogicalPortColumns::AbstractionType::WIRE)
        {
            hideTransactionalColumns();

            // Changed: 29.10.2026 — Name filter bar for this wire table only.
            _WirePortsTableSupport = new UI_View::AbsDefWirePortsTableSupport(this);
            connect(_WirePortsTableSupport,
                &UI_View::AbsDefWirePortsTableSupport::signalAbsDefWirePortsFilterStringSent,
                this,
                [this](QString const& filterString)
                {
                    _WirePortProxy->SetNameFilter(filterString);
                });
        }
        else
        {
            hideWireColumns();
        }


        connect(&portView_, SIGNAL(addMaster()), this, SLOT(onAddMaster()), Qt::UniqueConnection);
        connect(&portView_, SIGNAL(addSlave()), this, SLOT(onAddSlave()), Qt::UniqueConnection);
        connect(&portView_, SIGNAL(addSystem()), this, SLOT(onAddSystem()), Qt::UniqueConnection);
        connect(&portView_, SIGNAL(addAllSystems()), this, SLOT(onAddAllSystems()), Qt::UniqueConnection);
        connect(&portView_, SIGNAL(resetExtendPorts()), portModel_, SLOT(onResetExtendPorts()), Qt::UniqueConnection);

        connect(portModel_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(portModel_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(portModel_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);
        connect(portModel_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(portModel_, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)),
            this, SIGNAL(portRemoved(const QString&, const General::InterfaceMode)), Qt::UniqueConnection);

        if (structuralEdits && type == LogicalPortColumns::AbstractionType::WIRE)
        {
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(&portView_, &AL_UI_BASE::EditableTableView::signalAddItem, portModel_, &AbstractionPortsModel::addWireSignal, Qt::UniqueConnection);
        }
        else if (structuralEdits)
        {
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(&portView_, &AL_UI_BASE::EditableTableView::signalAddItem, portModel_, &AbstractionPortsModel::addTransactionalSignal, Qt::UniqueConnection);
        }

        if (structuralEdits)
        {
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(&portView_, &AL_UI_BASE::EditableTableView::signalRemoveItem, portModel_, &AbstractionPortsModel::onRemoveItem, Qt::UniqueConnection);
        }

        setupLayout();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::onAddMaster()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::onAddMaster()
    {
        QModelIndexList selection = getSelectedIndexes();
        portModel_->addMaster(selection);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::onAddSlave()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::onAddSlave()
    {
        QModelIndexList selection = getSelectedIndexes();
        portModel_->addSlave(selection);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::onAddSystem()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::onAddSystem()
    {
        QModelIndexList selection = getSelectedIndexes();
        portModel_->addSystem(selection);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::onAddAllSystems()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::onAddAllSystems()
    {
        QModelIndexList selection = getSelectedIndexes();
        portModel_->addAllSystems(selection);
    }

    // Changed: 17.12.2026 — Warning body is English: inherited logical ports disappear.
    //-----
    // Function: AbstractionPortsEditor::slotChangeAllPresenceToIllegal()
    // Date: 17.12.2026
    // Confirm, then mark every inherited non-illegal wire presence illegal.
    //-----
    void AbstractionPortsEditor::slotChangeAllPresenceToIllegal()
    {
        if (portModel_ == nullptr || !portModel_->HasInheritedWirePresenceToMakeIllegal())
        {
            return;
        }

        QWidget* const owner = window() != nullptr ? window() : this;
        // Changed: 17.12.2026 — Ask in English whether to continue after inherited logical ports disappear.
        if (MetroMessageDialog::ShowYesNo(
            owner,
            QStringLiteral("Change All Presence To illegal"),
            QStringLiteral("All inherited logical ports will disappear. Do you want to continue?"))
            != EMessageDialogResult::Affirmative)
        {
            return;
        }

        portModel_->SetAllInheritedWirePresenceIllegal();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::getSelectedIndexes()
    //-----------------------------------------------------------------------------
    QModelIndexList AbstractionPortsEditor::getSelectedIndexes()
    {
        QModelIndexList selection;
        foreach(QModelIndex index, portView_.selected())
        {
            selection.append(portProxy_->mapToSource(index));
        }

        return selection;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::resetPortModel()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::resetPortModel()
    {
        portModel_->resetPortModel();
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::setBusDef()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition)
    {
        portDelegate_->setBusDef(busDefinition);
        portModel_->setBusDef(busDefinition);
    }

    //-----
    // Function: AbstractionPortsEditor::FocusLogicalPort()
    // Changed: 30.10.2026 — Clear only this tab's name filter when it hides the port.
    // Changed: 29.10.2026 — Clear the wire name filter when it hides the requested port.
    // Date: 04.09.2026
    // Select and scroll to the logical port row with the given name.
    //-----
    void AbstractionPortsEditor::FocusLogicalPort(QString const& logicalPortName)
    {
        if (logicalPortName.isEmpty())
        {
            return;
        }

        if (SelectLogicalPort(logicalPortName))
        {
            return;
        }

        ClearNameFilter();
        SelectLogicalPort(logicalPortName);
    }

    //-----
    // Function: AbstractionPortsEditor::VisibleRowCount()
    // Date: 30.10.2026
    // Return the wire rows this tab shows after scope and name filters.
    //-----
    int AbstractionPortsEditor::VisibleRowCount() const
    {
        if (!_WirePortProxy)
        {
            return 0;
        }

        return _WirePortProxy->rowCount();
    }

    //-----
    // Function: AbstractionPortsEditor::SelectVisibleLogicalPort()
    // Date: 30.10.2026
    // Select a visible logical-port row without clearing the name filter.
    //-----
    bool AbstractionPortsEditor::SelectVisibleLogicalPort(QString const& logicalPortName)
    {
        return SelectLogicalPort(logicalPortName);
    }

    //-----
    // Function: AbstractionPortsEditor::ContainsLogicalPort()
    // Date: 30.10.2026
    // Report whether this wire scope has the port when the name filter is ignored.
    //-----
    bool AbstractionPortsEditor::ContainsLogicalPort(QString const& logicalPortName) const
    {
        if (!_WirePortProxy)
        {
            return false;
        }

        return _WirePortProxy->ContainsLogicalPort(logicalPortName);
    }

    //-----
    // Function: AbstractionPortsEditor::ClearNameFilter()
    // Date: 30.10.2026
    // Clear this tab's name filter and reset the filter-bar label to "*".
    //-----
    void AbstractionPortsEditor::ClearNameFilter()
    {
        if (!_WirePortProxy)
        {
            return;
        }

        _WirePortProxy->SetNameFilter(QString());
        if (_WirePortsTableSupport)
        {
            _WirePortsTableSupport->ClearAppliedFilter();
        }
    }

    //-----
    // Function: AbstractionPortsEditor::SelectLogicalPort()
    // Date: 29.10.2026
    // Select the first visible Name cell that matches logicalPortName.
    //-----
    bool AbstractionPortsEditor::SelectLogicalPort(QString const& logicalPortName)
    {
        QAbstractItemModel* model = portView_.model();
        if (!model)
        {
            return false;
        }

        for (int row = 0; row < model->rowCount(); ++row)
        {
            const QModelIndex index = model->index(row, LogicalPortColumns::NAME);
            if (index.data(Qt::DisplayRole).toString() == logicalPortName)
            {
                portView_.setCurrentIndex(index);
                portView_.scrollTo(index, QAbstractItemView::PositionAtCenter);
                return true;
            }
        }

        return false;
    }

    //-----
    // Function: AbstractionPortsEditor::setupLayout()
    // Changed: 29.10.2026 — Wire tab places the name filter bar under the table.
    //-----
    void AbstractionPortsEditor::setupLayout()
    {
        QVBoxLayout* topLayout = new QVBoxLayout(this);
        if (_WirePortsTableSupport)
        {
            // Changed: 29.10.2026 — Same tight bar layout as Physical Ports wire tab.
            topLayout->setContentsMargins(0, 0, 0, 0);
            topLayout->setSpacing(0);
            topLayout->addWidget(&portView_, 1);
            topLayout->addWidget(_WirePortsTableSupport, 0);
        }
        else
        {
            topLayout->addWidget(&portView_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::hideTransactionalColumns()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::hideTransactionalColumns()
    {
        auto header = portView_.horizontalHeader();
  
        header->hideSection(LogicalPortColumns::INITIATIVE);
        header->hideSection(LogicalPortColumns::KIND);
        header->hideSection(LogicalPortColumns::BUSWIDTH);
        header->hideSection(LogicalPortColumns::PROTOCOLTYPE);
        header->hideSection(LogicalPortColumns::PAYLOADNAME);
        header->hideSection(LogicalPortColumns::PAYLOADTYPE);
        header->hideSection(LogicalPortColumns::PAYLOADEXTENSION);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsEditor::hideWireColumns()
    //-----------------------------------------------------------------------------
    void AbstractionPortsEditor::hideWireColumns()
    {
        auto header = portView_.horizontalHeader();
    
        header->hideSection(LogicalPortColumns::DIRECTION);
        header->hideSection(LogicalPortColumns::WIDTH);
        header->hideSection(LogicalPortColumns::DEFAULT_VALUE);
        header->hideSection(LogicalPortColumns::DRIVER);
    }

} // namespace AL_UI_ABSDEF_EDITOR