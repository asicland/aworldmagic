#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorFactory.h>



namespace AL_UI
{
    class ComponentConnectionFactory : public AutoConnectorFactory
    {
    public:
        QVector<QPair<QString, QString>> createConnections(
            QSharedPointer<AL_IPXACTModels::Design> design,
            QSharedPointer<AL_IPXACTModels::Component> first,
            QString firstInstance,
            QSharedPointer<AL_IPXACTModels::Component> second,
            QString secondInstance);
    };
}
