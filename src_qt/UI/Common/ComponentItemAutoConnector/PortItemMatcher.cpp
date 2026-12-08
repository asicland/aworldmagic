#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortItemMatcher.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 25.02.2019
//
// Description:
// Automatically defines possible matches between two ports.
//-----------------------------------------------------------------------------

#include "PortItemMatcher.h"

#include <UI/Common/PortUtilities.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortItemMatcher::itemsCanBeConnected()
    //-----------------------------------------------------------------------------
    bool PortItemMatcher::itemsCanBeConnected(QString const& firstItem, QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        QString const& secondItem, QSharedPointer<AL_IPXACTModels::Component> secondComponent) const
    {
        QSharedPointer<AL_IPXACTModels::Port> firstPort = firstComponent->getPort(firstItem);
        QSharedPointer<AL_IPXACTModels::Port> secondPort = secondComponent->getPort(secondItem);
        if (firstPort && secondPort)
        {
            QVector<AL_IPXACTModels::DirectionTypes::Direction> connectableDirections =
                getConnectableDirections(firstPort->getDirection());

            return connectableDirections.contains(secondPort->getDirection());
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortItemMatcher::getConnectableDirections()
    //-----------------------------------------------------------------------------
    QVector<AL_IPXACTModels::DirectionTypes::Direction> PortItemMatcher::getConnectableDirections(
        AL_IPXACTModels::DirectionTypes::Direction portDirection) const
    {
        return PortUtilities::getConnectableDirections(portDirection);
    }

}; // end of 'namespace AL_UI'