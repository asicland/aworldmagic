#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/KillAllChildProcess/LocalWin.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            //-----
            // Function: Base::LocalWin::LocalWin()
            // Date: 09.12.2026
            // Local_Win Break kills the Windows cmd.exe PID. The kill is not sent through VirSocket.
            //-----
            Base::LocalWin::LocalWin(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType eWorkType,
                qint32 parentPID,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Base(srvAddr, srvPortNum, eWorkType, parentPID, toolServer)
            {
            }

            //-----
            // Function: Base::LocalWin::ServiceOneThread()
            // Date: 09.12.2026
            // Runs host taskkill and logs "Local_Win Break kill".
            //-----
            bool Base::LocalWin::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                Q_UNUSED(wire);
                Q_UNUSED(repeatIdx);
                Q_UNUSED(threadIndex);
                return RunHostTaskKill(QStringLiteral("Local_Win"));
            }

        }
    }
};
