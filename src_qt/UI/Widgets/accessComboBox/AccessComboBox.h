//-----------------------------------------------------------------------------
// File: AccessComboBox.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 23.08.2012
//
// Description:
// The combo box to select one of the defined access types.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! The combo box to select one of the defined access types.
    //-----------------------------------------------------------------------------
    class AccessComboBox : public QComboBox
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      param [in] parent   Pointer to the owner of the combo box.
         */
        AccessComboBox(QWidget *parent);
        
        //! The destructor.
        virtual ~AccessComboBox();

        /*!
         *  Get the currently selected access value.
         *
         *      @return The selected value.
         */
        AL_IPXACTModels::AccessTypes::Access getCurrentValue() const;

        /*!
         *  Set the value to be currently selected.
         *
         *      @param [in] access  The value to select.
         */
        void setCurrentValue(AL_IPXACTModels::AccessTypes::Access access);

    private:
        
        //! No copying.
        AccessComboBox(const AccessComboBox& other);

        //! No assignment.
        AccessComboBox& operator=(const AccessComboBox& other);
    };

}; // end of 'namespace AL_UI'

