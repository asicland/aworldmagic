//-----------------------------------------------------------------------------
// File: ComponentWizardPages.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 10.09.2014
//
// Description:
// Component wizard page enumerations.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{
    namespace ComponentWizardPages
    {
        //! Enumeration for component wizard pages.
        enum Page
        {
            INTRO = 0,
            GENERAL,        
            FILE_DEPENDENCY,
            IMPORT,
            VIEWS,
            CONCLUSION
	     };

    };

}; // end of 'namespace AL_UI'

