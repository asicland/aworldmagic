//-----------------------------------------------------------------------------
// File: HierarchicalBusInterfaceTableAutoConnector.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.03.2019
//
// Description:
// Automatically connects active and hierarchical bus interfaces.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceTableAutoConnector.h>



class LibraryInterface;



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceTableAutoConnector::HierarchicalBusInterfaceTableAutoConnector()
    //-----------------------------------------------------------------------------
    HierarchicalBusInterfaceTableAutoConnector::HierarchicalBusInterfaceTableAutoConnector() //:
    //BusInterfaceTableAutoConnector()
    {

    }

    HierarchicalBusInterfaceTableAutoConnector::HierarchicalBusInterfaceTableAutoConnector(AL_KactusAPI::LibraryInterface* library) :
        BusInterfaceTableAutoConnector(library)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceTableAutoConnector::getCompatibleInterfaceModes()
    //-----------------------------------------------------------------------------
    QVector<General::InterfaceMode> HierarchicalBusInterfaceTableAutoConnector::getCompatibleInterfaceModes(
        General::InterfaceMode const& busMode) const
    {
        return General::getCompatibleInterfaceModeForHierarchicalInterface(busMode);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceTableAutoConnector::findAlreadyConnectedItems()
    //-----------------------------------------------------------------------------
    QList<QPair<QString, QString > > HierarchicalBusInterfaceTableAutoConnector::findAlreadyConnectedItems(QString const& firstInstanceName, QString const& secondInstanceName, QSharedPointer<AL_IPXACTModels::Design> design) const
    {
        QList<QPair<QString, QString > > foundConnections;

        for (auto const& interconnection : *design->getInterconnections())
        {
            auto startInterface = interconnection->getStartInterface();

            if (startInterface->getComponentReference() == firstInstanceName)
            {
                for (auto const& hierInterface : *interconnection->getHierInterfaces())
                {
                    foundConnections.emplace_back(startInterface->getBusReference(), hierInterface->getBusReference());
                }
            }
        }

        return foundConnections;
    }
} // end of 'namespace AL_UI'
