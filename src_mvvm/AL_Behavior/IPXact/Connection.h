#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        class Connection : public AL_Interface::BehaviorIPXact_Connection
        {
        private:

        public:
            explicit Connection();

        public:
            QList<QPair<QString, QString>> FindAlreadyConnectedItems(QString const& firstInstanceName, QString const& secondInstanceName, QSharedPointer<AL_IPXACTModels::Design> design) override final;
        };
    }
};

