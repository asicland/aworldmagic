//-----------------------------------------------------------------------------
// File: VersionHelper.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 31.8.2016
//
// Description:
// A module that returns variations version number.
//-----------------------------------------------------------------------------

#pragma once



#include "QString"

namespace AL_KactusAPI
{

    namespace VersionHelper
    {
        /*!
         *  Returns a formatted full version info including the bit information of the build.
         */
        AL_KactusAPI_EXPORT  QString createVersionString();

        /*!
         *  Returns full version info, separated by dots.
         */
        AL_KactusAPI_EXPORT  QString versionFull();

        /*!
        *  Returns full version info, separated by commas.
         */
        AL_KactusAPI_EXPORT  QString versionFileStr();
    }

} // end of 'namespace AL_KactusAPI'

