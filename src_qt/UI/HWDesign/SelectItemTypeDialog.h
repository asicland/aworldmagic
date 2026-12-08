//-----------------------------------------------------------------------------
// File: SelectItemTypeDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 20.5.2011
//
// Description:
// Item type selection dialog.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Common/ColumnTypes.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! SelectItemTypeDialog class.
    //-----------------------------------------------------------------------------
    class SelectItemTypeDialog : public QDialog
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *     
         *      @param [in] allowedItems  The item types from which the user can select from.
         *      @param [in] parent        The parent widget.
         */
        SelectItemTypeDialog(unsigned int allowedItems, QWidget* parent);

        //! The destructor.
        ~SelectItemTypeDialog();

        //!  Returns the selected item type.
        AL_IPXACTModels::ColumnTypes::ColumnItemType getSelectedItemType() const;

    private:
        // Disable copying.
        SelectItemTypeDialog(SelectItemTypeDialog const& rhs);
    
        //! Disable assignment.
        SelectItemTypeDialog& operator=(SelectItemTypeDialog const& rhs);
    
        //! Sets the dialog layout.
        void setupLayout();

        //! Sets the label for selecting component/channel/bridge according to allowed item types.
        void setComponentButtonLabel();    

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The allowed items.
        unsigned int allowedItems_;

        //! The layout for the UI widgets.
        QVBoxLayout* layout_;

        //! The group box for the allowed column items selection.
        QGroupBox* allowedItemsGroup_;

        //! The radio button for selecting interface.
        QRadioButton* interfaceButton_;

        //! The radio button for selecting component/channel/bridge.
        QRadioButton* componentButton_;
    
        //! Dialog OK and Cancel buttons.
        QDialogButtonBox* dialogButtons_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

