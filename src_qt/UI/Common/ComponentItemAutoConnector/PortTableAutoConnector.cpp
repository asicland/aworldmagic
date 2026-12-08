#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortTableAutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Automatically connects ports of two components.
//-----------------------------------------------------------------------------

#include "PortTableAutoConnector.h"

#include <UI/Common/PortUtilities.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortTableAutoConnector::findPossibleCombinations()
    //-----------------------------------------------------------------------------
    QVector<QPair<QString, QVector<QString> > > PortTableAutoConnector::findPossibleCombinations(
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        AL_KactusAPI::LibraryInterface* firstCompLibrary,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent,
        AL_KactusAPI::LibraryInterface* secondCompLibrary
    ) const
    {
        QVector<QPair<QString, QVector<QString> > > possibleCombinations;

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > firstPorts = firstComponent->getPorts();
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > secondPorts = secondComponent->getPorts();

        for (auto currentPort : *firstPorts)
        {
            QVector<QString> connectablePorts = getConnectablePortNames(currentPort->getDirection(), secondPorts);
            if (!connectablePorts.isEmpty())
            {
                QPair<QString, QVector<QString> > combination;
                combination.first = currentPort->name();
                combination.second = connectablePorts;

                possibleCombinations.append(combination);
            }
        }

        return possibleCombinations;
    }


    //-----------------------------------------------------------------------------
    // Function: PortTableAutoConnector::getConnectablePorts()
    //-----------------------------------------------------------------------------
    QVector<QString> PortTableAutoConnector::getConnectablePortNames(AL_IPXACTModels::DirectionTypes::Direction portDirection,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port>>> secondItemPorts) const
    {
        QVector<QString> connectablePorts;

        QVector<AL_IPXACTModels::DirectionTypes::Direction> connectableDirections = getConnectableDirections(portDirection);
        if (!connectableDirections.isEmpty())
        {
            for (auto comparisonPort : *secondItemPorts)
            {
                if (connectableDirections.contains(comparisonPort->getDirection()))
                {
                    connectablePorts.append(comparisonPort->name());
                }
            }
        }

        return connectablePorts;
    }

    //-----------------------------------------------------------------------------
    // Function: PortTableAutoConnector::getConnectableDirections()
    //-----------------------------------------------------------------------------
    QVector<AL_IPXACTModels::DirectionTypes::Direction> PortTableAutoConnector::getConnectableDirections(
        AL_IPXACTModels::DirectionTypes::Direction portDirection) const
    {
        return PortUtilities::getConnectableDirections(portDirection);
    }


//-----------------------------------------------------------------------------
// Function: PortTableAutoConnector::findAlreadyConnectedItems()
// Changed: 15.09.2026 — Guard null design / ad-hoc list (now used for
// instance-to-instance Connect DLG populate, not only hierarchical).
//-----------------------------------------------------------------------------
QList<QPair<QString, QString > > PortTableAutoConnector::findAlreadyConnectedItems(QString const& firstInstanceName, QString const& secondInstanceName, QSharedPointer<AL_IPXACTModels::Design> design) const
{
    QList<QPair<QString, QString > > foundConnections;

    if (!design || !design->getAdHocConnections())
    {
        return foundConnections;
    }

    // Find connections connecting both instances.
    for (auto const& adHocConnection : *design->getAdHocConnections())
    {
        bool firstComponentInstanceFound = false;
        bool secondComponentInstanceFound = false;
        
        QSet<QString> firstInstancePorts;
        QSet<QString> secondInstancePorts;

        for (auto const& portReference : *adHocConnection->getInternalPortReferences())
        {
            if (portReference->getComponentRef() == firstInstanceName)
            {
                firstComponentInstanceFound = true;
                firstInstancePorts.insert(portReference->getPortRef());
            }
            else if (portReference->getComponentRef() == secondInstanceName)
            {
                secondComponentInstanceFound = true;
                secondInstancePorts.insert(portReference->getPortRef());
            }
        }

        if (firstComponentInstanceFound && secondComponentInstanceFound)
        {
            for (auto const& firstPort : firstInstancePorts)
            {
                for (auto const& secondPort : secondInstancePorts)
                {
                    foundConnections.emplace_back(firstPort, secondPort);
                }
            }
        }
    }

    return foundConnections;
}

    //-----------------------------------------------------------------------------
    // Function: PortTableAutoConnector::createTableWidgetItem()
    // Changed: 15.09.2026 — Skip icon when getPort is null (bus names must not
    // dereference a null Port in getDirection).
    //-----------------------------------------------------------------------------
    QTableWidgetItem* PortTableAutoConnector::createTableWidgetItem(QString const& itemName,
        QSharedPointer<AL_IPXACTModels::Component> containingComponent) const
    {
        if (!containingComponent)
        {
            return nullptr;
        }

        QSharedPointer<AL_IPXACTModels::Port> itemPort = containingComponent->getPort(itemName);
        if (!itemPort)
        {
            return nullptr;
        }

        QTableWidgetItem* newTableItem = TableAutoConnector::createTableWidgetItem(itemName, containingComponent);
        QIcon portItemIcon(PortUtilities::getDirectionIconPath(itemPort->getDirection()));
        newTableItem->setIcon(portItemIcon);
        return newTableItem;
    }

    //-----
    // Function: PortTableAutoConnector::PrepareConnectedItemNames()
    // Date: 15.09.2026
    // Treat names as ports; swap if the first name lives on the second component.
    //-----
    bool PortTableAutoConnector::PrepareConnectedItemNames(
        QString& firstItemName,
        QString& secondItemName,
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent) const
    {
        if (!firstComponent || !secondComponent)
        {
            return false;
        }

        if (!firstComponent->getPort(firstItemName) && secondComponent->getPort(firstItemName))
        {
            std::swap(firstItemName, secondItemName);
        }

        return firstComponent->getPort(firstItemName) && secondComponent->getPort(secondItemName);
    }

}; // end of 'namespace AL_UI'