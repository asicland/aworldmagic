#include <KactusAPI/BuildOptions.h>
/* 
 *
 *  Created on: 7.2.2011
 *      Author: Antti Kamppi
 *         filename: utils.cpp
 *         
 *         Description: This file contains definitions for general purpose 
 *         functions that can be used in the whole software.
 */

#include "utils.h"

namespace AL_KactusAPI
{

    Utils::ImplementationOptions::ImplementationOptions():
    hw_(true),
    sw_(true),
    system_(true) {
    }

    // Changed: 26.11.2026 — Default-enable system_ and platform_ hierarchy filters.
    Utils::HierarchyOptions::HierarchyOptions():
    flat_(true),
    product_(true),
    board_(true),
    chip_(true),
    soc_(true),
    ip_(true),
    system_(true),
    platform_(true) {
    }

    Utils::FirmnessOptions::FirmnessOptions():
    templates_(true),
    mutable_(true),
    fixed_(true)
    {
    }

    Utils::TypeOptions::TypeOptions():
    components_(true),
    buses_(true),
    catalogs_(true),
    apis_(false),
    advanced_(false)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: Utils::getCurrentUser()
    //-----------------------------------------------------------------------------
#ifndef __AL_AWM_MODIFY__ 
    QString Utils::getCurrentUser()
    {
    #ifdef Q_OS_WIN
    #pragma warning (disable: 4996)
        return getenv("USERNAME");
    #pragma warning (default: 4996)
    #else
        return getenv("USER");
    #endif
    }
#endif

} // end of 'namespace AL_KactusAPI'
