//-----------------------------------------------------------------------------
// File: BusInterfaceColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 27.07.2015
//
// Description:
// Common declarations for editing bus interfaces table columns.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace BusInterfaceColumns
{
    //! Defines the columns for the bus interfaces table.
    enum Column {
        NAME = 0,
        BUSDEF,
        ABSDEF,
        INTERFACE_MODE,
        DESCRIPTION,
        COLUMN_COUNT
    };
}

}; // end of 'namespace AL_UI'
