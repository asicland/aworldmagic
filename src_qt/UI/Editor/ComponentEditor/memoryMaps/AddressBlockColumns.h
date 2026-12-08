//-----------------------------------------------------------------------------
// File: AddressBlockColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 27.01.2015
//
// Description:
// Common declarations for editing address block table columns.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

    namespace AddressBlockColumns
    {
        //! Defines the columns for the address block table.
        enum Column
        {
            NAME = 0,
            REGISTER_OFFSET,
            REGISTER_SIZE,
            REGISTER_DIMENSION,
            VOLATILE,
            REGISTER_ACCESS,
            IS_PRESENT,
            DESCRIPTION,
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'

