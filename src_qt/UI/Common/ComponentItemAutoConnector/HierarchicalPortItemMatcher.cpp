#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HierarchicalPortItemMatcher.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.03.2019
//
// Description:
// Automatically defines possible matches between an active port and a hierarchical one.
//-----------------------------------------------------------------------------

#include "HierarchicalPortItemMatcher.h"

#include <UI/Common/PortUtilities.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemMatcher::getConnectableDirections()
    //-----------------------------------------------------------------------------
    QVector<AL_IPXACTModels::DirectionTypes::Direction> HierarchicalPortItemMatcher::getConnectableDirections(
        AL_IPXACTModels::DirectionTypes::Direction portDirection) const
    {
        return PortUtilities::getConnectableHierarchicalDirections(portDirection);
    }

}; // end of 'namespace AL_UI'