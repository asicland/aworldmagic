//-----------------------------------------------------------------------------
// File: BusInterfaceTableAutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 13.02.2019
//
// Description:
// Automatically connects bus interfaces of two components.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/ComponentItemAutoConnector/BusInterfaceTableAutoConnector.h>

#include <KactusAPI/BusInterfaceUtilities.h>
#include <KactusAPI/LibraryInterface.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::BusInterfaceTableAutoConnector()
    //-----------------------------------------------------------------------------
    BusInterfaceTableAutoConnector::BusInterfaceTableAutoConnector():
    TableAutoConnector()
    {

    }

    BusInterfaceTableAutoConnector::BusInterfaceTableAutoConnector(AL_KactusAPI::LibraryInterface* library) :
        TableAutoConnector(),
        library_(library)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::findPossibleCombinations()
    // Changed: 15.09.2026 — ALOGD when library/bus definition lookup yields no candidates.
    //-----------------------------------------------------------------------------
    QVector<QPair<QString, QVector<QString> > > BusInterfaceTableAutoConnector::findPossibleCombinations(
        QSharedPointer<AL_IPXACTModels::Component> firstComponent,
        AL_KactusAPI::LibraryInterface* firstCompLibrary,
        QSharedPointer<AL_IPXACTModels::Component> secondComponent,
        AL_KactusAPI::LibraryInterface* secondCompLibrary
    ) const
    {
        QVector<QPair<QString, QVector<QString> > > possibleCombinations;

        if (!firstComponent || !secondComponent || !firstCompLibrary || !secondCompLibrary)
        {
            ALOGD(QStringLiteral("findPossibleCombinations aborted: null component/library"));
            return possibleCombinations;
        }

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > firstInterfaces = firstComponent->getBusInterfaces();
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > secondInterface = secondComponent->getBusInterfaces();

        ALOGD(QStringLiteral("findPossibleCombinations: firstIF=%1 secondIF=%2")
            .arg(firstInterfaces ? firstInterfaces->size() : 0)
            .arg(secondInterface ? secondInterface->size() : 0));

        for (auto const& currentBus : *firstInterfaces)
        {
            if (currentBus->getInterfaceMode() != General::MONITOR)
            {
                QVector<QString> connectibleBuses = getConnectableBusInterfaceNames(
                    currentBus, firstCompLibrary, secondInterface, secondCompLibrary);

                ALOGD(QStringLiteral("findPossibleCombinations: %1 connectible=%2")
                    .arg(currentBus->name())
                    .arg(connectibleBuses.size()));

                if (!connectibleBuses.isEmpty())
                {
                    QPair<QString, QVector<QString> > newCombinationPair;
                    newCombinationPair.first = currentBus->name();
                    newCombinationPair.second = connectibleBuses;

                    possibleCombinations.append(newCombinationPair);
                }
            }
        }

        return possibleCombinations;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::findAlreadyConnectedItems()
    //-----------------------------------------------------------------------------
    QList<QPair<QString, QString > > BusInterfaceTableAutoConnector::findAlreadyConnectedItems(
        QString const& firstInstanceName,
        QString const& secondInstanceName,
        QSharedPointer<AL_IPXACTModels::Design> design) const
    {
        QList<QPair<QString, QString>> foundConnections;

        if (!design || !design->getInterconnections())
        {
            return foundConnections;
        }

        for (auto const& interconnection : *design->getInterconnections())
        {
            auto startInterface = interconnection->getStartInterface();

            if (!startInterface)
            {
                continue;
            }

            QString startComponent = startInterface->getComponentReference();

            QString startBus = startInterface->getBusReference();

            for (auto const& activeInterface : *interconnection->getActiveInterfaces())
            {
                if (!activeInterface)
                {
                    continue;
                }

                QString activeComponent = activeInterface->getComponentReference();

                QString activeBus = activeInterface->getBusReference();

                if (startComponent == firstInstanceName && activeComponent == secondInstanceName)
                {
                    foundConnections.append(qMakePair(startBus, activeBus));
                }
                else if (startComponent == secondInstanceName && activeComponent == firstInstanceName)
                {
                    foundConnections.append(qMakePair(activeBus, startBus));
                }
            }
        }

        return foundConnections;
    }

    //QList<QPair<QString, QString > > BusInterfaceTableAutoConnector::findAlreadyConnectedItems(
    //    QString const& firstInstanceName, QString const& secondInstanceName,
    //    QSharedPointer<AL_IPXACTModels::Design> design) const
    //{
    //    QList<QPair<QString, QString > > foundConnections;

    //    // Find connections between component instance bus interfaces.
    //    for (auto const& interconnection : *design->getInterconnections())
    //    {
    //        auto startInterface = interconnection->getStartInterface();

    //        auto const& startComponentReference = startInterface->getComponentReference();

    //        if (startComponentReference == firstInstanceName ||
    //            startComponentReference == secondInstanceName)
    //        {
    //            bool startIsFirst = startComponentReference == firstInstanceName;

    //            for (auto const& activeInterface : *interconnection->getActiveInterfaces())
    //            {
    //                if (startIsFirst && activeInterface->getComponentReference() == secondInstanceName)
    //                {
    //                    foundConnections.emplace_back(startInterface->getBusReference(), activeInterface->getBusReference());
    //                }
    //                else if (!startIsFirst && activeInterface->getComponentReference() == firstInstanceName)
    //                {
    //                    foundConnections.emplace_back(activeInterface->getBusReference(), startInterface->getBusReference());
    //                }
    //            }
    //        }
    //    }

    //    return foundConnections;
    //}

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::getConnectableBusInterfaceNames()
    //-----------------------------------------------------------------------------
    QVector<QString> BusInterfaceTableAutoConnector::getConnectableBusInterfaceNames(
        QSharedPointer<AL_IPXACTModels::BusInterface> currentBus,
        AL_KactusAPI::LibraryInterface* currentBusLibrary,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface>>> secondItemBusInterfaces,
        AL_KactusAPI::LibraryInterface* secondBusLibrary
    ) const
    {
        QVector<QString> possibleInterfaces;

        AL_IPXACTModels::ConfigurableVLNVReference busReference = currentBus->getBusType();

        if (busReference.isValid())
        {
            QSharedPointer<const AL_IPXACTModels::BusDefinition> busType = currentBusLibrary->getModelReadOnly(busReference).dynamicCast<const AL_IPXACTModels::BusDefinition>();
            
            if (busType)
            {
                General::InterfaceMode busMode = currentBus->getInterfaceMode();

                QVector<General::InterfaceMode> compatibleInterfaces;

                if (busMode == General::MONITOR)
                {
                    compatibleInterfaces.append(currentBus->getMonitor()->interfaceMode_);
                }
                else
                {
                    compatibleInterfaces = getCompatibleInterfaceModes(busMode);
                }

                for (auto comparisonBus : *secondItemBusInterfaces)
                {
                    bool is_interfacesAreCompatible = interfacesAreCompatible(comparisonBus, compatibleInterfaces);
                    bool is_hasMatchingBusDefinitions = AL_KactusAPI::BusInterfaceUtilities::hasMatchingBusDefinitions(busType, comparisonBus->getBusType(), currentBusLibrary);
                    
                    if (is_interfacesAreCompatible && is_hasMatchingBusDefinitions)
                    {
                        possibleInterfaces.append(comparisonBus->name());
                    }
                }
            }
        }

        return possibleInterfaces;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::getCompatibleInterfaceModes()
    //-----------------------------------------------------------------------------
    QVector<General::InterfaceMode> BusInterfaceTableAutoConnector::getCompatibleInterfaceModes(General::InterfaceMode const& busMode) const
    {
        return General::getCompatibleInterfaceModesForActiveInterface(busMode);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::interfacesAreCompatible()
    //-----------------------------------------------------------------------------
    bool BusInterfaceTableAutoConnector::interfacesAreCompatible(QSharedPointer<AL_IPXACTModels::BusInterface> comparisonBus,
        QVector<General::InterfaceMode> compatibleModes) const
    {
        General::InterfaceMode comparisonMode = comparisonBus->getInterfaceMode();

        if (comparisonMode == General::MONITOR)
        {
            return false;
        }

        return compatibleModes.contains(comparisonMode);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceTableAutoConnector::createTableWidgetItem()
    // Changed: 15.09.2026 — Skip icon when getBusInterface is null.
    //-----------------------------------------------------------------------------
    QTableWidgetItem* BusInterfaceTableAutoConnector::createTableWidgetItem(QString const& itemName,
        QSharedPointer<AL_IPXACTModels::Component> containingComponent) const
    {
        if (!containingComponent)
        {
            return nullptr;
        }

        QSharedPointer<AL_IPXACTModels::BusInterface> itemBus = containingComponent->getBusInterface(itemName);
        if (!itemBus)
        {
            return nullptr;
        }

        QTableWidgetItem* newTableItem = TableAutoConnector::createTableWidgetItem(itemName, containingComponent);
        QIcon busItemIcon(AL_KactusAPI::BusInterfaceUtilities::getIconPath(itemBus->getInterfaceMode()));
        newTableItem->setIcon(busItemIcon);
        return newTableItem;
    }
}; // end of 'namespace AL_UI'
