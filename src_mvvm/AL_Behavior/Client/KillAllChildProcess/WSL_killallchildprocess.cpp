#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/KillAllChildProcess/WSL.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            //-----
            // Function: Base::WSL::WSL()
            // Date: 09.12.2026
            // WSL Break kills the Windows wsl.exe PID. The kill is not sent through VirSocket.
            //-----
            Base::WSL::WSL(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType eWorkType,
                qint32 parentPID,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Base(srvAddr, srvPortNum, eWorkType, parentPID, toolServer)
            {
            }

            //-----
            // Function: Base::WSL::ServiceOneThread()
            // Date: 09.12.2026
            // Runs host taskkill and logs "WSL Break kill".
            //-----
            bool Base::WSL::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                Q_UNUSED(wire);
                Q_UNUSED(repeatIdx);
                Q_UNUSED(threadIndex);
                return RunHostTaskKill(QStringLiteral("WSL"));
            }

        }
    }
};
