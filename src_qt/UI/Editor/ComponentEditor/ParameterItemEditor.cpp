#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ParameterItemEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 06.10.2017
//
// Description:
// ItemEditor for component items containing parameters.
//-----------------------------------------------------------------------------

#include "ParameterItemEditor.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParameterItemEditor::ParameterItemEditor()
    //-----------------------------------------------------------------------------
    ParameterItemEditor::ParameterItemEditor( QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QWidget *parent):
    ItemEditor(component, handler, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParameterItemEditor::~ParameterItemEditor()
    //-----------------------------------------------------------------------------
    ParameterItemEditor::~ParameterItemEditor()
    {

    }

}; // end of 'namespace AL_UI'