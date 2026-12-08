//-----------------------------------------------------------------------------
// File: EnvIdentifiersColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.10.2015
//
// Description:
// Common declarations for editing environment identifiers columns.
//-----------------------------------------------------------------------------
#pragma once

namespace AL_UI
{

    namespace EnvIdentifiersColumns
    {
        //! Defines the columns for the environment identifiers table.
        enum Column
        {
            LANGUAGE = 0,
            TOOL,
            VENDOR_SPECIFIC,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

