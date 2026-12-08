#pragma once

#include <UI/BuildOptionsH.h>


namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: MemoryMapsColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 17.04.2015
//
// Description:
// Common declarations for columns in memory maps editor.
//-----------------------------------------------------------------------------


namespace MemoryMapsColumns
{
    //! Defines the columns for the memory map table.
    enum Column
    {
        NAME_COLUMN = 0,
        AUB_COLUMN,
        INTERFACE_COLUMN,
        REMAPSTATE_COLUMN,
        IS_PRESENT,       
        DESCRIPTION_COLUMN,
        COLUMN_COUNT
    };
}


} // namespace AL_UI
