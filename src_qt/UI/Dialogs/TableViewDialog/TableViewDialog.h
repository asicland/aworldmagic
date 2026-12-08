//-----------------------------------------------------------------------------
// File: TableViewDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 04.09.2012
//
// Description:
// Generic table view dialog with close button.
//-----------------------------------------------------------------------------

#pragma once







namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Generic table view dialog with close button.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT TableViewDialog : public QDialog
    {
    public:
        /*!
         *  Constructor.
         */
        TableViewDialog(QWidget* parent);

        /*!
         *  Destructor.
         */
        ~TableViewDialog();

        /*!
         *  Sets the description text for the table view.
         *
         *      @param [in] desc The description text.
         */
        void setDescription(QString const& desc);

        /*!
         *  Sets the model used for the table view.
         *
         *      @param [in] model The model to set.
         */
        void setModel(QAbstractTableModel* model);

    private:
        // Disable copying.
        TableViewDialog(TableViewDialog const& rhs);
        TableViewDialog& operator=(TableViewDialog const& rhs);

        //! Setup widget layout.
        void setupLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Description label.
        QLabel* label_;

        //! The table view.
        QTableView* view_;

        //! Sort filter.
        QSortFilterProxyModel* sortProxy_;
    };

}; // end of 'namespace AL_UI'

