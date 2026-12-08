#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class AutoConnectorFactory;
    class Component;

    class AutoConnectorFactorySelector
    {
    public:
        static std::unique_ptr<AutoConnectorFactory> createConnections(
            QSharedPointer<AL_IPXACTModels::Design> design,
            QSharedPointer<AL_IPXACTModels::Component>,
            QSharedPointer<AL_IPXACTModels::Component>);
    };
}
