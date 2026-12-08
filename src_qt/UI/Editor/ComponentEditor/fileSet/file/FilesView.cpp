#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FilesView.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 4.6.2012
//
// Description:
// The view to display the files contained in a file set.
//-----------------------------------------------------------------------------

#include "FilesView.h"





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: filesview::FilesView()
    //-----------------------------------------------------------------------------
    FilesView::FilesView(AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_IPXACTModels::Component> component, QWidget *parent):
        AL_UI_BASE::EditableTableView(parent),
    handler_(handler),
    component_(component),
    addByBrowsingAction_(new QAction(tr("Add file(s)..."), this))
    {
        connect(addByBrowsingAction_, SIGNAL(triggered()), this, SIGNAL(addItemByBrowsing()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: filesview::~FilesView()
    //-----------------------------------------------------------------------------
    FilesView::~FilesView()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: FilesView::contextMenuEvent()
    //-----------------------------------------------------------------------------
    void FilesView::contextMenuEvent(QContextMenuEvent* event)
    {
        pressedPoint_ = event->pos();

        QModelIndex index = indexAt(pressedPoint_);

        QMenu menu(this);

        menu.addAction(addByBrowsingAction_);
        menu.addSeparator();
        menu.addAction(&addAction_);

        // if at least one valid item is selected
        if (index.isValid())
        {
            menu.addAction(&removeAction_);
            // Changed: 03.09.2026 — Show the base Remove all rows action after Remove row.
            menu.addAction(&_RemoveAllRowsAction);
            menu.addAction(&clearAction_);
            menu.addAction(&copyAction_);
            menu.addAction(&pasteAction_);
        }

        this->AddImportExportCsvActionsForContextMenu(menu);
        this->AddImportExportExcelActionsForContextMenu(menu);
        
        menu.exec(event->globalPos());

        event->accept();
    }

}; // end of 'namespace AL_UI'