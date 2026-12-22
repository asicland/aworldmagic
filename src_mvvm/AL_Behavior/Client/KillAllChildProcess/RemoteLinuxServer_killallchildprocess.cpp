#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/KillAllChildProcess/RemoteLinuxServer.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            namespace
            {
                namespace Local
                {
                    //-----
                    // Function: BashDescendantKillCommand()
                    // Date: 09.12.2026
                    // RemoteLinuxServer always sends this bash script, including synthesis.
                    // Walks pgrep -P, then SIGKILLs parentPID. Same text as
                    // Base::DescendantSigKillCommand. A free function cannot call that protected method.
                    //-----
                    QString BashDescendantKillCommand(qint32 parentPID)
                    {
                        return QStringLiteral(
                            "bash -c 'f(){ for c in $(pgrep -P \"$1\" 2>/dev/null); do f \"$c\"; done; "
                            "kill -9 \"$1\" 2>/dev/null; }; f %1'")
                            .arg(parentPID);
                    }
                }
            }

            //-----
            // Function: Base::RemoteLinuxServer::RemoteLinuxServer()
            // Changed: 09.12.2026 — Wire command is Local::BashDescendantKillCommand, including synthesis.
            // Changed: 09.12.2026 — Renamed from Base::Remote::Remote.
            //-----
            //-----
            // Function: Base::Remote::Remote()
            // Date: 09.12.2026
            // Remote Break sends the shared Wire kill script. A null tool server also uses this class.
            //-----
            Base::RemoteLinuxServer::RemoteLinuxServer(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType eWorkType,
                qint32 parentPID,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Base(srvAddr, srvPortNum, eWorkType, parentPID, toolServer)
                , _Command(new Protocol::Command(
                    eWorkType,
                    Local::BashDescendantKillCommand(parentPID)))
            {
            }

            //-----
            // Function: Base::RemoteLinuxServer::ServiceOneThread()
            // Changed: 09.12.2026 — Qualified name follows the RemoteLinuxServer rename.
            //-----
            //-----
            // Function: Base::Remote::ServiceOneThread()
            // Date: 09.12.2026
            // Runs the Wire kill and logs "Remote Break kill" for non-synthesis work.
            //-----
            bool Base::RemoteLinuxServer::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                Q_UNUSED(repeatIdx);
                Q_UNUSED(threadIndex);

                _Command->Run(wire);
                LogWireKill(_Command->GetCommandString(), QStringLiteral("Remote Break kill: "));
                return true;
            }

        }
    }
};
