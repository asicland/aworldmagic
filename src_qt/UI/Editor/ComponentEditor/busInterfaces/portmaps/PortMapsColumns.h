//-----------------------------------------------------------------------------
// File: PortMapsColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 23.05.2016
//
// Description:
// Common declarations for port maps.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{

    namespace PortMapsColumns
{
    //! The editable columns in the port maps editor.
    enum columns
    {
        LOGICAL_PRESENCE = 0,
        LOGICAL_WIDTH,
        LOGICAL_LEFT,
        LOGICAL_RIGHT,
        LOGICAL_PORT,
        PHYSICAL_PORT,
        PHYSICAL_WIDTH,
        PHYSICAL_LEFT,
        PHYSICAL_RIGHT,
        INVERT,
        //! Port map ipxact:isPresent expression. Added: 02.11.2026
        PRESENCE,
        ISINFORMATIVE,
        TIEOFF,
        COLUMN_COUNT
    };
}

}; // end of 'namespace AL_UI'