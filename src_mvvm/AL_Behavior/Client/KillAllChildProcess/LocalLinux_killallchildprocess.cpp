#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/KillAllChildProcess/LocalLinux.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            //-----
            // Function: Base::LocalLinux::LocalLinux()
            // Date: 09.12.2026
            // Local_Linux Break sends the shared Wire kill script. Synthesis pkill still follows the app OS.
            //-----
            Base::LocalLinux::LocalLinux(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType eWorkType,
                qint32 parentPID,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Base(srvAddr, srvPortNum, eWorkType, parentPID, toolServer)
                , _Command(new Protocol::Command(
                    eWorkType,
                    BuildWireKillCommand(eWorkType, parentPID)))
            {
            }

            //-----
            // Function: Base::LocalLinux::ServiceOneThread()
            // Date: 09.12.2026
            // Runs the Wire kill and logs "Local_Linux Break kill" for non-synthesis work.
            //-----
            bool Base::LocalLinux::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                Q_UNUSED(repeatIdx);
                Q_UNUSED(threadIndex);

                _Command->Run(wire);
                LogWireKill(_Command->GetCommandString(), QStringLiteral("Local_Linux Break kill: "));
                return true;
            }

        }
    }
};
