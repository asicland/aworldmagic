#include <UI/BuildOptions.h>

#include "DesignConnectionFactory.h"

#include <IPXACTModels/Design/Design.h>
#include <IPXACTModels/Design/Interconnection.h>

#include <UI/Common/graphicsItems/ComponentItem.h>



namespace AL_UI
{
    QVector<QPair<QString, QString>> DesignConnectionFactory::createConnections(
        QSharedPointer<AL_IPXACTModels::Design> design,
        QSharedPointer<AL_IPXACTModels::Component> first,
        QString firstInstance,
        QSharedPointer<AL_IPXACTModels::Component> second,
        QString secondInstance)
    {
        QVector<QPair<QString, QString>> result;

        if (!design || !first || !second)
        {
            return result;
        }

        auto interconnections = design->getInterconnections();

        for (auto const& interconnection : *interconnections)
        {
            auto start = interconnection->getStartInterface();
            auto ends = interconnection->getHierInterfaces();

            if (!start || !ends)
            {
                continue;
            }

            if (start->getComponentReference() != firstInstance)
            {
                continue;
            }

            QString startBus = start->getBusReference();

            for (auto const& end : *ends)
            {
                if (!end)
                {
                    continue;
                }

                result.append({ firstInstance + ":" + startBus, secondInstance + ":" + end->getBusReference() });
            }
        }

        return result;
    }
}
