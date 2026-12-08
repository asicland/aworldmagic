//-----------------------------------------------------------------------------
// File: ComponentInstantiationsColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 28.01.2016
//
// Description:
// Common declarations for columns editing component instantiations.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace ComponentInstantiationsColumns
    {
        //! Defines the columns for the component instantiations table.
        enum Column
        {
            NAME = 0,
            DISPLAY_NAME,
            LANGUAGE,
            DESCRIPTION,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

