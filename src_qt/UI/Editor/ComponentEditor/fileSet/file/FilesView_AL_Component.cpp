#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FilesView_AL_Component.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 4.6.2012
//
// Description:
// The view to display the files contained in a file set.
//-----------------------------------------------------------------------------

#include "FilesView_AL_Component.h"


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: FilesView_AL_Component::FilesView_AL_Component()
    //-----------------------------------------------------------------------------
    FilesView_AL_Component::FilesView_AL_Component(AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_IPXACTModels::Component> component, QWidget* parent) :
        FilesView(handler, component, parent)
        , _CopyAndAddBrowsingAction(new QAction(tr("Copy and Add file(s)..."), this))
    {
        connect(_CopyAndAddBrowsingAction, SIGNAL(triggered()), this, SIGNAL(singalCopyAndAddItemByBrowsing()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: FilesView_AL_Component::~FilesView_AL_Component()
    //-----------------------------------------------------------------------------
    FilesView_AL_Component::~FilesView_AL_Component()
    {

    }

    void FilesView_AL_Component::contextMenuEvent(QContextMenuEvent* event)
    {
        pressedPoint_ = event->pos();

        QModelIndex index = indexAt(pressedPoint_);

        QMenu menu(this);

        menu.addAction(_CopyAndAddBrowsingAction);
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

