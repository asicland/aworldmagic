#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AccessComboBox.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 23.08.2012
//
// Description:
// The combo box to select one of the defined access types.
//-----------------------------------------------------------------------------

#include "AccessComboBox.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AccessComboBox::AccessComboBox()
    //-----------------------------------------------------------------------------
    AccessComboBox::AccessComboBox(QWidget *parent):
    QComboBox(parent) 
    {  
        // only the available options can be selected
        setEditable(false);

        // add items for all available access-values
        for (int i = 0; i <= AL_IPXACTModels::AccessTypes::ACCESS_COUNT; ++i)
        {
            QString text = AL_IPXACTModels::AccessTypes::access2Str(static_cast<AL_IPXACTModels::AccessTypes::Access>(i));
            addItem(text);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AccessComboBox::~AccessComboBox()
    //-----------------------------------------------------------------------------
    AccessComboBox::~AccessComboBox() 
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AccessComboBox::getCurrentValue()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::AccessTypes::Access AccessComboBox::getCurrentValue() const
    {
        return static_cast<AL_IPXACTModels::AccessTypes::Access>(currentIndex());
    }

    //-----------------------------------------------------------------------------
    // Function: AccessComboBox::setCurrentValue()
    //-----------------------------------------------------------------------------
    void AccessComboBox::setCurrentValue(AL_IPXACTModels::AccessTypes::Access access)
    {
        setCurrentIndex(access);
    }

}; // end of 'namespace AL_UI'	
