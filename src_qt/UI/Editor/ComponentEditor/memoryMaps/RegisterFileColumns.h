//-----------------------------------------------------------------------------
// File: RegisterFileColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 12.10.2018
//
// Description:
// Common declarations for editing register files table columns.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace RegisterFileColumns
    {
        //! Defines the columns for the register files table.
        enum Column
        {
            NAME = 0,
            ADDRESS_OFFSET,
            RANGE,
            DIMENSION,
            IS_PRESENT,
            DESCRIPTION,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

