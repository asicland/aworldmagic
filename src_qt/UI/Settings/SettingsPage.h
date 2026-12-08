//-----------------------------------------------------------------------------
// File: SettingsPage.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 01.07.2014
//
// Description:
// Base class for all settings pages.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/Dialogs/propertyPageDialog/PropertyPageView.h>



namespace AL_UI2
{

//-----------------------------------------------------------------------------
//! SettingsPage class.
//-----------------------------------------------------------------------------
    class SettingsPage : public PropertyPageView
    {
        Q_OBJECT
    public:
        /*!
         *  Constructor.
         *
         *      @param [in/out] settings The settings store.
         */
        SettingsPage(QSettings& settings);

        /*!
         *  Destructor.
         */
        virtual ~SettingsPage() = default;

        // Disable copying.
        SettingsPage(SettingsPage const& rhs) = delete;
        SettingsPage& operator=(SettingsPage const& rhs) = delete;

        /*!
         *  Called when the page is to be changed and this page would be hidden.
         *
         *      @return False, if the page change should be rejected. Otherwise true.
         */
        virtual bool onPageChange();

    protected:

        /*!
         *  Returns the settings to the subclasses.
         *
         */
        QSettings& settings() const;

    private:

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The settings store.
        QSettings& settings_;

    };

}; // end of 'namespace AL_UI'

//-----------------------------------------------------------------------------

