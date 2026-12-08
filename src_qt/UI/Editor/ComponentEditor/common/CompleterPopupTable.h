//-----------------------------------------------------------------------------
// File: CompleterPopupTable.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 20.01.2015
//
// Description:
// Popup table.
//-----------------------------------------------------------------------------

#pragma once



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Table for displaying parameter information.
    //-----------------------------------------------------------------------------
    class CompleterPopupTable : public QTableView
    {
        Q_OBJECT
    public:

	    //! The constructor.
	    CompleterPopupTable(QWidget *parent = 0);
	
        //! The destructor.
        ~CompleterPopupTable();

    protected:

        /*!
         *  Re-implemented event handler for the popup tables show event.
         *
         *      @param [in] event   The show event.
         */
        virtual void showEvent(QShowEvent *event);

    signals:

        /*!
         *  Reset the model.
         */
        void resetParameterModel();

    private:
	    // Disable copying.
        CompleterPopupTable(CompleterPopupTable const& rhs);
        CompleterPopupTable& operator=(CompleterPopupTable const& rhs);
    };

}; // end of 'namespace AL_UI'

