#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Design/Design.h>


namespace AL_UI {
    class AutoConnectorFactory
    {
    public:
        virtual ~AutoConnectorFactory() = default;

        virtual QVector<QPair<QString, QString>> createConnections(
            QSharedPointer<AL_IPXACTModels::Design> design,
            QSharedPointer<AL_IPXACTModels::Component> first,
            QString firstInstanceName,
            QSharedPointer<AL_IPXACTModels::Component> second,
            QString secondInstanceName) = 0;
    };
}
