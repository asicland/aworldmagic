//-----------------------------------------------------------------------------
// File: NewSWDesignPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 14.11.2011
//
// Description:
// New software design page.
//-----------------------------------------------------------------------------

#pragma once

#include "NewPage.h"


namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    //! NewSWDesignPage class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT NewSWDesignPage : public NewPage
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] libInterface The library interface.
         *      @param [in] parentDlg    The parent dialog.
         */
        NewSWDesignPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg);

        /*!
         *  Destructor.
         */
        ~NewSWDesignPage();

        /*!
         *  Validates the contents of the page thoroughly.
         *
         *      @return True, if the contents are valid. False, if they are invalid.
         *
         *      @remarks Showing message boxes for errors is allowed.
         */
        bool validate();

        /*!
         *  Applies the changes that were done in the page.
         */
        void apply();

    signals:
        //! Signaled when a design should be created.
        void createSWDesign(VLNV const& vlnv, QString const& directory);

    private:
        // Disable copying.
        NewSWDesignPage(NewSWDesignPage const& rhs);
        NewSWDesignPage& operator=(NewSWDesignPage const& rhs);
    
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

