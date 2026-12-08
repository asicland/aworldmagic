#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Client/Synthesis/Analyze.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Synthesis
        {

            //-----
            // Function: Analyze::Analyze()
            // Changed: 30.11.2026 — Forward the loaded tool-server item to Synthesis::Base.
            //-----
            Analyze::Analyze(
                const QString& srvAddr,
                int srvPortNum,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Base(srvAddr, srvPortNum
                , EWorkType::Synthesis_Analyze
                , AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__analyze_config()
                , AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__analyze_tcl()
                , AwmProperties::Inst()->Project_Default_awm()->synthesis_output_dcshell__analyze_log()
                , AwmProperties::Inst()->RemoteProject_Default_awm()->synthesis_output_dcshell__analyze_log()
                , toolServer
                )
            {
                
            }

        } // end of 'namespace Synthesis'
    } // end of 'namespace Client'
} // end of 'namespace AL_Behavior'
