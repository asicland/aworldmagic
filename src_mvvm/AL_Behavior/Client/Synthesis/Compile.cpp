#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Client/Synthesis/Compile.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Synthesis
        {

            //-----
            // Function: Compile::Compile()
            // Changed: 30.11.2026 — Forward the loaded tool-server item to Synthesis::Base.
            //-----
            Compile::Compile(
                const QString& srvAddr,
                int srvPortNum,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Base(srvAddr, srvPortNum
                    , EWorkType::Synthesis_Compile
                    , AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__compile_config()
                    , AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__compile_tcl()
                    , AwmProperties::Inst()->Project_Default_awm()->synthesis_output_dcshell__compile_log()
                    , AwmProperties::Inst()->RemoteProject_Default_awm()->synthesis_output_dcshell__compile_log()
                    , toolServer
                )
            {

            }

        } // end of 'namespace Synthesis'
    } // end of 'namespace Client'
} // end of 'namespace AL_Behavior'
