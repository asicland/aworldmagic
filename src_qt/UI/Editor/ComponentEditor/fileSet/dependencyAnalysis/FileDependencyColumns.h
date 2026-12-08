//-----------------------------------------------------------------------------
// File: FileDependencyColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 19.10.2015
//
// Description:
// Common declarations for editing file dependencies.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace FileDependencyColumns
    {
        //! The editable columns in the file dependency editor.
        enum columns
        {
            TREE_EXPAND = 0,
            STATUS,
            PATH,
            FILESETS,
            CREATE_DEPENDENCY,
            DEPENDENCIES,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

