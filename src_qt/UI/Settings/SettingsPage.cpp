#include <UI/BuildOptions.h>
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

#include "SettingsPage.h"

namespace AL_UI2
{

    //-----------------------------------------------------------------------------
    // Function: SettingsPage()
    //-----------------------------------------------------------------------------
    SettingsPage::SettingsPage(QSettings& settings) : 
        PropertyPageView(),
        settings_(settings)    
    {

    }

    //-----------------------------------------------------------------------------
    // Function: onPageChange()
    //-----------------------------------------------------------------------------
    bool SettingsPage::onPageChange()
    {
        // Do not change the page if the settings are invalid.
        return validate();
    }

    //-----------------------------------------------------------------------------
    // Function: SettingsPage::settings()
    //-----------------------------------------------------------------------------
    QSettings& SettingsPage::settings() const
    {
        return settings_;
    }

}; // end of 'namespace AL_UI'
