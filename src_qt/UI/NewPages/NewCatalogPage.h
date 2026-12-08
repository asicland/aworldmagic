//-----------------------------------------------------------------------------
// File: NewCatalogPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 01.02.2017
//
// Description:
// New Catalog page.
//-----------------------------------------------------------------------------

#pragma once

#include "NewPage.h"



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    //! NewCatalogPage class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT NewCatalogPage : public NewPage
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] libInterface The library interface.
         *      @param [in] parentDlg    The parent dialog.
         */
        NewCatalogPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg);

        /*!
         *  Destructor.
         */
        ~NewCatalogPage();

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
        //! Signaled when a API definition should be created.
        void createCatalog(VLNV const& vlnv, QString const& directory);

    private:

        // Disable copying.
        NewCatalogPage(NewCatalogPage const& rhs);
        NewCatalogPage& operator=(NewCatalogPage const& rhs);
       
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

