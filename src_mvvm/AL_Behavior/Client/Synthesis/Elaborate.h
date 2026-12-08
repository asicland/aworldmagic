#pragma once

#include <AL_Behavior/Client/Synthesis/Base_syn.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Synthesis
        {
            class Elaborate : public Base
            {
            public:
                // Changed: 30.11.2026 — Take the loaded tool-server item.
                explicit Elaborate(
                    const QString& srvAddr,
                    int srvPortNum,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
            };
        }
    }
};

