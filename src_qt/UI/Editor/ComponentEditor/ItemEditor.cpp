#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ItemEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 02.02.2011
//
// Description:
// ItemEditor is a base class for editors in Component Editor module..
//-----------------------------------------------------------------------------

#include "ItemEditor.h"




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: itemeditor::ItemEditor()
    //-----------------------------------------------------------------------------
    ItemEditor::ItemEditor( QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler, QWidget *parent): 
    QWidget(parent), 
    component_(component),
    handler_(handler)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: itemeditor::~ItemEditor()
    //-----------------------------------------------------------------------------
    ItemEditor::~ItemEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: itemeditor::component()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> ItemEditor::component() const
    {
        return component_;
    }

    //-----------------------------------------------------------------------------
    // Function: confirmEditorChange()
    //-----------------------------------------------------------------------------
    bool ItemEditor::confirmEditorChange()
    {
        // By default, we always allow the editor to be changed.
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ItemEditor::setProtection()
    //-----------------------------------------------------------------------------
    void ItemEditor::setProtection(bool locked)
    {
        setDisabled(locked);
    }

    //-----------------------------------------------------------------------------
    // Function: itemeditor::handler()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* ItemEditor::handler() const
    {
        return handler_;
    }

}; // end of 'namespace AL_UI'