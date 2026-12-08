//-----------------------------------------------------------------------------
// File: LogicalPortColumns.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Esko Pekkarinen
// Date: 19.08.2015
//
// Description:
// Common definitions for abstraction definition logical port table.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI_ABSDEF_EDITOR
{

    namespace LogicalPortColumns
{
    //! Enumeration for columns in abstraction definition logical port table.
    enum Columns
    {
        NAME = 0,
        MODE,
        PRESENCE,
        DIRECTION,
        INITIATIVE,
        KIND,
        WIDTH,
        BUSWIDTH,
        DEFAULT_VALUE,
        DRIVER,
        QUALIFIER,
        SYSTEM_GROUP,
        PROTOCOLTYPE,
        PAYLOADNAME,
        PAYLOADTYPE,
        PAYLOADEXTENSION,
        DESCRIPTION,
        COLUMN_COUNT
    };

    enum class AbstractionType
    {
        WIRE,
        TRANSACTIONAL
    };
}

} // namespace AL_UI_ABSDEF_EDITOR

