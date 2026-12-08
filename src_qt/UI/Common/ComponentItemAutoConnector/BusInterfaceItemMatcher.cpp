#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceItemMatcher.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 25.02.2019
//
// Description:
// Automatically defines possible matches between two bus interfaces.
//-----------------------------------------------------------------------------

#include "BusInterfaceItemMatcher.h"






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceItemMatcher::BusInterfaceItemMatcher()
    //-----------------------------------------------------------------------------
    BusInterfaceItemMatcher::BusInterfaceItemMatcher(AL_KactusAPI::LibraryInterface* library):
    TableItemMatcher(),
    library_(library)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceItemMatcher::itemsCanBeConnected()
    //-----------------------------------------------------------------------------
    bool BusInterfaceItemMatcher::itemsCanBeConnected(QString const& firstItem,
        QSharedPointer<AL_IPXACTModels::Component> firstComponent, QString const& secondItem,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> firstBus = firstComponent->getBusInterface(firstItem);
        QSharedPointer<AL_IPXACTModels::BusInterface> secondBus = secondComponent->getBusInterface(secondItem);
        if (firstBus && secondBus)
        {
            AL_IPXACTModels::ConfigurableVLNVReference firstBusDefinitionVLNV = firstBus->getBusType();
            if (firstBusDefinitionVLNV.isValid())
            {
                QSharedPointer<const AL_IPXACTModels::BusDefinition> firstBusDefinition =
                    library_->getModelReadOnly(firstBusDefinitionVLNV).dynamicCast<const AL_IPXACTModels::BusDefinition>();
                if (firstBusDefinition)
                {
                    General::InterfaceMode busMode = firstBus->getInterfaceMode();
                    General::InterfaceMode secondBusMode = secondBus->getInterfaceMode();
                    if (busMode != General::MONITOR && secondBusMode != General::MONITOR)
                    {
                        QVector<General::InterfaceMode> compatibleModes = getCompatibleModes(busMode);

                        return compatibleModes.contains(secondBusMode) &&
                            AL_KactusAPI::BusInterfaceUtilities::hasMatchingBusDefinitions(
                                firstBusDefinition, secondBus->getBusType(), library_);
                    }
                }
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceItemMatcher::getCompatibleModes()
    //-----------------------------------------------------------------------------
    QVector<General::InterfaceMode> BusInterfaceItemMatcher::getCompatibleModes(General::InterfaceMode busMode) const
    {
        return General::getCompatibleInterfaceModesForActiveInterface(busMode);
    }

}; // end of 'namespace AL_UI'