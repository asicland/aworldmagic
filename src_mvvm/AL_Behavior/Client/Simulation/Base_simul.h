#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            class Base : public Client::Base
            {
            protected:
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
                explicit Base(
                    EWorkType eWorkType,
                    const QString& srvAddr,
                    int srvPortNum,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                int GetParallelWorkerCountForRound(int roundIdx) const override;
            };
        }
    }
};

