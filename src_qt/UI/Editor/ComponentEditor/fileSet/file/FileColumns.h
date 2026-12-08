//-----------------------------------------------------------------------------
// File: FileColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.10.2015
//
// Description:
// Common declarations for editing files.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace FileColumns
    {
        //! The editable columns in the files editor.
        enum columns
        {
            NAME_COLUMN = 0,
            PATH_COLUMN,
            TYPES_COLUMN,
            DESCRIPTION,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

