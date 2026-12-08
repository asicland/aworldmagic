//-----------------------------------------------------------------------------
// File: SubspaceMapColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 09.02.2022
//
// Description:
// Common declarations for subspace map columns.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace SubspaceMapColumns
    {
        //! Defines the columns for the subspace maps table.
        enum Column
        {
            NAME = 0,
            BASE,
            MASTERREFERENCE,
            SEGMENTREFERENCE,
            IS_PRESENT,
            DESCRIPTION_COLUMN,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

