#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/Connection.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        Connection::Connection()
        {

        }

        QList<QPair<QString, QString>> Connection::FindAlreadyConnectedItems(QString const& firstInstanceName, QString const& secondInstanceName, QSharedPointer<AL_IPXACTModels::Design> design)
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
    }
};

