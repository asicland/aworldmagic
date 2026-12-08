#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/Simulation/Base_simul.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            //-----
            // Function: Base::Base()
            // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
            //-----
            Base::Base(
                EWorkType eWorkType,
                const QString& srvAddr,
                int srvPortNum,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Client::Base(eWorkType, srvAddr, srvPortNum, toolServer)
            {

            }

            int Base::GetParallelWorkerCountForRound(int roundIdx) const
            {
                Q_UNUSED(roundIdx);
                return GetParallelWorkerCount();
            }
          
        }
    }
};

