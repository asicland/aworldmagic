#pragma once

#include <UI/BuildOptionsH.h>


namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: SegmentColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 22.10.2015
//
// Description:
// Common declarations for segment table columns.
//-----------------------------------------------------------------------------


namespace SegmentColumns
{
    //! Defines the columns for the address space table.
    enum Column
    {
        NAME = 0,
        OFFSET,
        RANGE,
        IS_PRESENT,
        DESCRIPTION,
        COLUMN_COUNT
    };
}


} // namespace AL_UI
