#include <UI/BuildOptions.h>

#include "AutoConnectorFactorySelector.h"

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorFactory.h>
#include <UI/Common/ComponentItemAutoConnector/ComponentConnectionFactory.h>
#include <UI/Common/ComponentItemAutoConnector/DesignConnectionFactory.h>

#include <IPXACTModels/Design/Design.h>



namespace AL_UI
{
    std::unique_ptr<AutoConnectorFactory> AutoConnectorFactorySelector::createConnections(
        QSharedPointer<AL_IPXACTModels::Design> design,
        QSharedPointer<AL_IPXACTModels::Component>,
        QSharedPointer<AL_IPXACTModels::Component>)
    {
        if (design && design->getInterconnections() && !design->getInterconnections()->isEmpty())
        {
            return std::make_unique<DesignConnectionFactory>();
        }

        return std::make_unique<ComponentConnectionFactory>();
    }
}
