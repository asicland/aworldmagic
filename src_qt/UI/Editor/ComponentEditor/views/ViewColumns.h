//-----------------------------------------------------------------------------
// File: ViewColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 26.10.2015
//
// Description:
// Common declarations for columns editing views.
//-----------------------------------------------------------------------------
#pragma once

namespace AL_UI
{

    namespace ViewColumns
{
    //! Defines the columns for the views table.
    enum Column
    {
        NAME_COLUMN = 0,
        TYPE_COLUMN,
        DESCRIPTION_COLUMN,
        COLUMN_COUNT
    };
}

}; // end of 'namespace AL_UI'

