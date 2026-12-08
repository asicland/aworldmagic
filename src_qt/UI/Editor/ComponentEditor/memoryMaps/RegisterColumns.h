//-----------------------------------------------------------------------------
// File: RegisterColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 09.02.2015
//
// Description:
// Common declarations for editing register table columns.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace RegisterColumns
    {
        //! Defines the columns for the register table.
        enum Column
        {
            NAME_COLUMN = 0,
            OFFSET_COLUMN,
            WIDTH_COLUMN,
            RESETS_COLUMN,
            VOLATILE_COLUMN,
            ACCESS_COLUMN,
            MOD_WRITE_COLUMN,
            READ_ACTION_COLUMN,
            TESTABLE_COLUMN,
            TEST_CONSTR_COLUMN,
            IS_PRESENT_COLUMN,
            DESCRIPTION_COLUMN,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

