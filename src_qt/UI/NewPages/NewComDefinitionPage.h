//-----------------------------------------------------------------------------
// File: NewComDefinitionPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 17.4.2012
//
// Description:
// New COM definition page.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Widgets/vlnvEditor/VLNVEditor.h>

#include "NewPage.h"



namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    //! NewComDefinitionPage class.
    //-----------------------------------------------------------------------------
    class AL_UI2_EXPORT NewComDefinitionPage : public NewPage
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] libInterface The library interface.
         *      @param [in] parentDlg    The parent dialog.
         */
        NewComDefinitionPage(AL_KactusAPI::LibraryInterface* libInterface, QWidget* parentDlg);

        /*!
         *  Destructor.
         */
        ~NewComDefinitionPage();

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
        //! Signaled when a COM definition should be created.
        void createComDefinition(VLNV const& vlnv, QString const& directory);

    private:
        // Disable copying.
        NewComDefinitionPage(NewComDefinitionPage const& rhs);
        NewComDefinitionPage& operator=(NewComDefinitionPage const& rhs);
    
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

