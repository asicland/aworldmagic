#include <UI/BuildOptions.h>

#include "ComponentConnectionFactory.h"



namespace AL_UI
{
    QVector<QPair<QString, QString>> ComponentConnectionFactory::createConnections(
        QSharedPointer<AL_IPXACTModels::Design> design,
        QSharedPointer<AL_IPXACTModels::Component> first,
        QString firstInstance,
        QSharedPointer<AL_IPXACTModels::Component> second,
        QString secondInstance)
    {
        QVector<QPair<QString, QString>> result;

        if (!first || !second)
        {
            return result;
        }

        auto firstIfs = first->getBusInterfaces();
        auto secondIfs = second->getBusInterfaces();

        for (auto const& f : *firstIfs)
        {
            for (auto const& s : *secondIfs)
            {
                if (!f || !s)
                {
                    continue;
                }

                if (f->name() == s->name())
                {
                    result.append({ firstInstance + ":" + f->name(), secondInstance + ":" + s->name() });
                }
            }
        }

        return result;
    }
}
