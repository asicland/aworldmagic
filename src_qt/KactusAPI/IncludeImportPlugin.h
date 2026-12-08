//-----------------------------------------------------------------------------
// File: IncludeImportPlugin.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 09.04.2015
//
// Description:
// Marker interface for include import plugins.
//-----------------------------------------------------------------------------

#pragma once

#include "ImportPlugin.h"

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! Marker interface for include import plugins.
    //-----------------------------------------------------------------------------
    class IncludeImportPlugin : public ImportPlugin
    {
    public:
    
        //! The destructor.
        virtual ~IncludeImportPlugin() {};

    };

}; // end of 'namespace AL_KactusAPI'

Q_DECLARE_INTERFACE(AL_KactusAPI::IncludeImportPlugin, "com.tut.Kactus2.IncludeImportPlugin/1.0")

