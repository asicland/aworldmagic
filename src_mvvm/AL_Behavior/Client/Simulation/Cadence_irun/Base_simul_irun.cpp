#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/Simulation/Cadence_irun/Base_simul_irun.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {
                //-----
                // Function: Base::Base()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Simulation::Base.
                //-----
                Base::Base(
                    EWorkType eWorkType,
                    const QString& srvAddr,
                    int srvPortNum,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                    : Simulation::Base(eWorkType, srvAddr, srvPortNum, toolServer)
                {

                }

            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

