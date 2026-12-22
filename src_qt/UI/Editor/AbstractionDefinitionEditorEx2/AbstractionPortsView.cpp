#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionPortsView.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Antti Kamppi
// Date: 21.6.2011
//
// Description:
// The view that displays the contents of the BusPortsModel.
//-----------------------------------------------------------------------------
#include "AbstractionPortsView.h"
#include "AbstractionPortsModel.h"

namespace AL_UI_ABSDEF_EDITOR
{

    // Changed: 17.12.2026 — Inherit wire tab action marks every inherited presence illegal.
    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsView::AbstractionPortsView()
    //-----------------------------------------------------------------------------
    AbstractionPortsView::AbstractionPortsView(QWidget *parent):
    AL_UI_BASE::EditableTableView(parent),
    addMasterAction_(tr("Add master signal"), this),
    addSlaveAction_(tr("Add slave signal"), this),
    addSystemAction_(tr("Add system signal"), this),
    addAllSystemsAction_(tr("Add all unconnected system signals"), this),
    resetExtendPortsAction_(tr("Reset extend ports"), this),
    _StructuralEditsEnabled(true),
    _ShowChangeAllPresenceToIllegal(false),
    _ChangeAllPresenceToIllegalAction(tr("Change All Presence To illegal"), this)
    {
        connect(&addMasterAction_, SIGNAL(triggered()), this, SIGNAL(addMaster()), Qt::UniqueConnection);
        connect(&addSlaveAction_, SIGNAL(triggered()), this, SIGNAL(addSlave()), Qt::UniqueConnection);
        connect(&addSystemAction_, SIGNAL(triggered()), this, SIGNAL(addSystem()), Qt::UniqueConnection);
        connect(&addAllSystemsAction_, SIGNAL(triggered()), this, SIGNAL(addAllSystems()), Qt::UniqueConnection);
        connect(&resetExtendPortsAction_, SIGNAL(triggered()), this, SIGNAL(resetExtendPorts()), Qt::UniqueConnection);
        // Changed: 17.12.2026 — Menu action asks the editor to confirm and mark inherited wire presence illegal.
        connect(&_ChangeAllPresenceToIllegalAction, &QAction::triggered,
            this, &AbstractionPortsView::signalChangeAllPresenceToIllegal, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsView::~AbstractionPortsView()
    //-----------------------------------------------------------------------------
    AbstractionPortsView::~AbstractionPortsView()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsView::selected()
    //-----------------------------------------------------------------------------
    QModelIndexList AbstractionPortsView::selected() const
    {
        return selectedIndexes();
    }

    //-----
    // Function: AbstractionPortsView::SetStructuralEditsEnabled()
    // Date: 30.10.2026
    // Turn off add, remove, and paste shortcuts on inherited wire tabs.
    //-----
    void AbstractionPortsView::SetStructuralEditsEnabled(bool structuralEditsEnabled)
    {
        _StructuralEditsEnabled = structuralEditsEnabled;
        addAction_.setEnabled(structuralEditsEnabled);
        removeAction_.setEnabled(structuralEditsEnabled);
        _RemoveAllRowsAction.setEnabled(structuralEditsEnabled);
        pasteAction_.setEnabled(structuralEditsEnabled);
        pasteElementAction_.setEnabled(structuralEditsEnabled);
#ifdef __AL_AWM_MODIFY__
        _CopyAndPasteTheseItemsAction.setEnabled(structuralEditsEnabled);
#endif
    }

    //-----
    // Function: AbstractionPortsView::SetShowChangeAllPresenceToIllegal()
    // Date: 17.12.2026
    // Show the bulk illegal action only on the inherit wire tab.
    //-----
    void AbstractionPortsView::SetShowChangeAllPresenceToIllegal(bool showChangeAllPresenceToIllegal)
    {
        _ShowChangeAllPresenceToIllegal = showChangeAllPresenceToIllegal;
    }

    // Changed: 17.12.2026 — Inherit wire tab appends Change All Presence To illegal after Copy.
    //-----------------------------------------------------------------------------
    // Function: AbstractionPortsView::contextMenuEvent()
    // Changed: 30.10.2026 — Inherited wire tabs keep copy and editable-cell clear only.
    //-----------------------------------------------------------------------------
    void AbstractionPortsView::contextMenuEvent(QContextMenuEvent* event)
    {
        pressedPoint_ = event->pos();

        QModelIndex index = indexAt(pressedPoint_);

        if (index.data(AbstractionPortsModel::isExtendLockedRole).toBool())
        {
            removeAction_.setDisabled(true);
        }
        else
        {
            removeAction_.setEnabled(_StructuralEditsEnabled);
        }

        if (!(index.flags() & Qt::ItemIsEditable))
        {
            clearAction_.setDisabled(true);
        }
        else
        {
            clearAction_.setEnabled(true);
        }

        QMenu menu(this);
        if (_StructuralEditsEnabled && index.isValid())
        {
            menu.addAction(&addMasterAction_);
            menu.addAction(&addSlaveAction_);
            menu.addAction(&addSystemAction_);
            menu.addAction(&addAllSystemsAction_);
            menu.addSeparator();
        }

        if (_StructuralEditsEnabled)
        {
            menu.addAction(&resetExtendPortsAction_);
            menu.addSeparator();
            menu.addAction(&addAction_);
        }
    
        // if at least one valid item is selected
        if (index.isValid())
        {
            if (_StructuralEditsEnabled)
            {
                menu.addAction(&removeAction_);
                // Changed: 03.09.2026 — Show the base Remove all rows action after Remove row.
                menu.addAction(&_RemoveAllRowsAction);
            }
            menu.addAction(&clearAction_);
            menu.addAction(&copyAction_);    
        }
        // Changed: 17.12.2026 — Inherit wire tab appends the bulk illegal action after Copy,
        // and still shows it when the click misses a cell.
        if (_ShowChangeAllPresenceToIllegal)
        {
            if (!menu.isEmpty())
            {
                menu.addSeparator();
            }
            menu.addAction(&_ChangeAllPresenceToIllegalAction);
        }
        if (_StructuralEditsEnabled)
        {
            menu.addAction(&pasteAction_);
            this->AddImportExportCsvActionsForContextMenu(menu);
            this->AddImportExportExcelActionsForContextMenu(menu);
        }
        
        menu.exec(event->globalPos());

        event->accept();
    }


} // namespace AL_UI_ABSDEF_EDITOR