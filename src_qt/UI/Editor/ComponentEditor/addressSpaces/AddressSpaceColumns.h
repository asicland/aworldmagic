#pragma once

#include <UI/BuildOptionsH.h>


namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: AddressSpaceColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 11.05.2015
//
// Description:
// Common declarations for editing memory map table columns.
//-----------------------------------------------------------------------------


namespace AddressSpaceColumns
{
    //! Defines the columns for the address space table.
    enum Column
    {
        NAME = 0,		
        AUB,	
        RANGE,
        WIDTH,
        INTERFACE_BINDING,
        IS_PRESENT,
        DESCRIPTION,
        COLUMN_COUNT
    };
}


} // namespace AL_UI
