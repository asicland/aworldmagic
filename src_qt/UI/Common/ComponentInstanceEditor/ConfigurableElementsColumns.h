//-----------------------------------------------------------------------------
// File: ConfigurableElementColumns.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 30.01.2015
//
// Description:
// Common declarations for editing configurable element values.
//-----------------------------------------------------------------------------
#pragma once

namespace AL_UI
{
    namespace ConfigurableElementsColumns
    {
        //-----------------------------------------------------------------------------
        // Constants defining which column represents what kind of information.
        //-----------------------------------------------------------------------------
        enum Columns
        {
            NAME,               //!< Column for the name of the configurable element.
            // Changed: 23.10.2026 — Evaluated result only. The edited expression is EXPRESSION.
            VALUE,              //!< Column for the evaluated configurable value.
            //! User-edited expression. Display shows parameter names; edit stores the id. Added: 23.10.2026
            EXPRESSION,
            DEFAULT_VALUE,      //!< Column for the original value of the parameter.
            CHOICE,             //!< Column for the selected choice of the parameter.
            ARRAY_LEFT,         //!< Column for the left side of the parameters array.
            ARRAY_RIGHT,        //!< Column for the right side of the parameters array.
            TYPE,               //!< Column for the type of the parameter.
            COLUMN_COUNT
        };
    }

}; // end of 'namespace AL_UI'