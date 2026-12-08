//-----------------------------------------------------------------------------
// File: NewSWComponentPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 24.8.2011
//
// Description:
// New SW component page.
//-----------------------------------------------------------------------------

#pragma once

#include "NewPage.h"


class VLNV;

namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    //! NewSWComponentPage class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT NewSWComponentPage : public NewPage
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] libInterface The library interface.
         *      @param [in] parentDlg    The parent dialog.
         */
        NewSWComponentPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg);

        /*!
         *  Destructor.
         */
        ~NewSWComponentPage();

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
        //! Signaled when a SW component should be created.
        void createSWComponent(VLNV const& vlnv, QString const& directory);

    private:
        // Disable copying.
        NewSWComponentPage(NewSWComponentPage const& rhs);
        NewSWComponentPage& operator=(NewSWComponentPage const& rhs);
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

