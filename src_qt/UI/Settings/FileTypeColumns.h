//-----------------------------------------------------------------------------
// File: FileTypeColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 13.03.2017
//
// Description:
// Common declarations for editing file type table columns.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI2
{

    namespace FileTypeColumns
    {
        //! Defines the columns for the file types table.
        enum Columns
        {
            NAME = 0,        
            EXTENSIONS,
            EXECUTABLE,
            EDITABLE_IN_KACTUS,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

