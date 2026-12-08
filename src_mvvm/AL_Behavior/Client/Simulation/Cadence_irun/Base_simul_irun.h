#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Behavior/Client/Simulation/Base_simul.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {

                class Base : public Simulation::Base
                {
                protected:
                    // Changed: 30.11.2026 — Forward the loaded tool-server item to Simulation::Base.
                    explicit Base(
                        EWorkType eWorkType,
                        const QString& srvAddr,
                        int srvPortNum,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
                };

            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

