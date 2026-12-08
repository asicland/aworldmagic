#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HierarchicalBusInterfaceItemMatcher.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.03.2019
//
// Description:
// Automatically defines possible matches between an active and a hierarchical bus interface.
//-----------------------------------------------------------------------------

#include "HierarchicalBusInterfaceItemMatcher.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemMatcher::HierarchicalBusInterfaceItemMatcher()
    //-----------------------------------------------------------------------------
    HierarchicalBusInterfaceItemMatcher::HierarchicalBusInterfaceItemMatcher(AL_KactusAPI::LibraryInterface* library):
    BusInterfaceItemMatcher(library)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemMatcher::getCompatibleModes()
    //-----------------------------------------------------------------------------
    QVector<General::InterfaceMode> HierarchicalBusInterfaceItemMatcher::getCompatibleModes(
        General::InterfaceMode busMode) const
    {
        return General::getCompatibleInterfaceModeForHierarchicalInterface(busMode);
    }

}; // end of 'namespace AL_UI'