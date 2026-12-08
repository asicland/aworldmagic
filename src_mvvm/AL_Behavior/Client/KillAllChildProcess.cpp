#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/KillAllChildProcess.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace
        {
            namespace Local
            {
                using ToolServerType = AL_Sim::Config::Item::ToolServer::EType;

                //-----
                // Function: UsesHostTaskKill()
                // Date: 08.12.2026
                // WSL and Local_Win store a Windows host QProcess PID (wsl.exe / cmd.exe).
                // Those must not go through VirSocket as a Linux pgrep/kill script.
                //-----
                bool UsesHostTaskKill(ToolServerType toolType)
                {
                    return toolType == ToolServerType::WSL
                        || toolType == ToolServerType::Local_Win;
                }

                //-----
                // Function: HostTaskKillCommand()
                // Date: 08.12.2026
                // Windows host kill of the VirSocket shell tree. LastPid is a Windows PID.
                //-----
                QString HostTaskKillCommand(qint32 parentPID)
                {
                    return QStringLiteral("taskkill /F /T /PID %1").arg(parentPID);
                }

                //-----
                // Function: ResolveToolServerType()
                // Date: 08.12.2026
                // Null tool server stays Remote, matching Client::Base::ToolServerType().
                //-----
                ToolServerType ResolveToolServerType(
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer>& toolServer)
                {
                    if (toolServer.isNull())
                    {
                        return ToolServerType::Remote;
                    }

                    return toolServer->GetType();
                }
            }

#if (AWM_OS == AWM_OS_LINUX)
            //-----
            // Function: IsLinuxSynthesisForceKillWorkType()
            // Date: 13.09.2026
            // make_syn client registers as Synthesis_Compile (not Synthesis_make_syn).
            //-----
            bool IsLinuxSynthesisForceKillWorkType(EWorkType eWorkType)
            {
                return eWorkType == EWorkType::Synthesis_Compile
                    || eWorkType == EWorkType::Synthesis_make_syn;
            }

            //-----
            // Function: LinuxSynthesisDcMainTclPath()
            // Date: 13.09.2026
            // Absolute dc_main.tcl under [SOC]_tool/bin (remote project root on the agent host).
            //-----
            QString LinuxSynthesisDcMainTclPath()
            {
                AwmProperties* props = AwmProperties::Inst();
                if (!props)
                {
                    return QString();
                }

                QSharedPointer<AL_Comm::Props::Project::Default_tool const> tool =
                    props->RemoteProject_Default_tool();
                if (!tool || tool->Dir().isEmpty())
                {
                    tool = props->Project_Default_tool();
                }
                if (!tool || tool->Dir().isEmpty())
                {
                    return QString();
                }

                return QDir(tool->Dir()).filePath(QStringLiteral("bin/dc_main.tcl"));
            }

            //-----
            // Function: EscapePkillPathPattern()
            // Date: 13.09.2026
            // Escape '.' for pkill -f ERE so path segments match literally.
            //-----
            QString EscapePkillPathPattern(const QString& absPath)
            {
                QString pattern = absPath;
                pattern.replace(QLatin1Char('.'), QStringLiteral("\\."));
                return pattern;
            }
#elif (AWM_OS == AWM_OS_WIN)
            //-----
            // Function: IsWinSynthesisForceKillWorkType()
            // Date: 13.09.2026
            // Windows client → remote Linux agent; same work types as make_syn.
            //-----
            bool IsWinSynthesisForceKillWorkType(EWorkType eWorkType)
            {
                return eWorkType == EWorkType::Synthesis_Compile
                    || eWorkType == EWorkType::Synthesis_make_syn;
            }

            //-----
            // Function: WinRemoteSynthesisDcMainTclPath()
            // Date: 13.09.2026
            // Remote Linux [SOC]_tool/bin/dc_main.tcl (agent host path, not Windows local).
            //-----
            QString WinRemoteSynthesisDcMainTclPath()
            {
                AwmProperties* props = AwmProperties::Inst();
                if (!props)
                {
                    return QString();
                }

                QSharedPointer<AL_Comm::Props::Project::Default_tool const> tool =
                    props->RemoteProject_Default_tool();
                if (!tool || tool->Dir().isEmpty())
                {
                    return QString();
                }

                return QDir(tool->Dir()).filePath(QStringLiteral("bin/dc_main.tcl"));
            }

            //-----
            // Function: EscapeWinPkillPathPattern()
            // Date: 13.09.2026
            // Escape '.' for pkill -f ERE on the remote Linux agent.
            //-----
            QString EscapeWinPkillPathPattern(const QString& absPath)
            {
                QString pattern = absPath;
                pattern.replace(QLatin1Char('.'), QStringLiteral("\\."));
                return pattern;
            }
#endif

            //-----
            // Function: KillCommandForParentPid()
            // Changed: 08.12.2026 — WSL and Local_Win return host taskkill text for logs.
            //   Wire bash kill stays for Remote and Local_Linux only.
            // Changed: 20.11.2026 — Default command walks every descendant, then SIGKILLs
            // parentPID. pkill -P only SIGTERMs direct children, so script and simv survive.
            // Date: 13.09.2026
            // Changed: 13.09.2026 — Match Synthesis_Compile; recurse descendants then SIGKILL.
            // Changed: 13.09.2026 — Linux synthesis: pkill -9 -f <project>/bin/dc_main.tcl
            //   (LastPid / pgrep -P does not reach script-session dc_shell; proven on sws07).
            // Changed: 13.09.2026 — Windows synthesis: same pkill -f via remote agent
            //   (RemoteProject_Default_tool); Linux #if block unchanged.
            //-----
            QString KillCommandForParentPid(
                EWorkType eWorkType,
                qint32 parentPID,
                Local::ToolServerType toolType)
            {
                // Host PID space (wsl.exe / cmd.exe). Do not build a Linux kill script. Added: 08.12.2026
                if (Local::UsesHostTaskKill(toolType))
                {
                    return Local::HostTaskKillCommand(parentPID);
                }

#if (AWM_OS == AWM_OS_LINUX)
                // Force-stop Run Synthesis on native Linux only. Added: 13.09.2026
                if (IsLinuxSynthesisForceKillWorkType(eWorkType))
                {
                    const QString dcMainAbs = LinuxSynthesisDcMainTclPath();
                    if (!dcMainAbs.isEmpty())
                    {
                        // .../SOC_tool/bin → project root for make/script cleanup pattern.
                        // Added: 13.09.2026
                        QDir binDir(QFileInfo(dcMainAbs).absolutePath());
                        QDir toolDir(binDir);
                        toolDir.cdUp();
                        QDir projectDir(toolDir);
                        projectDir.cdUp();

                        const QString dcPattern = EscapePkillPathPattern(dcMainAbs);
                        const QString projectPattern =
                            EscapePkillPathPattern(projectDir.absolutePath());

                        // Same command the user verified on sws07. Changed: 13.09.2026
                        return QStringLiteral(
                            "pkill -9 -f '%1'; "
                            "pkill -9 -f '%2.*(make syn_awm|script -q -f -c make syn_awm)'")
                            .arg(dcPattern, projectPattern);
                    }

                    // Fallback if project paths unavailable.
                    // Changed: 13.09.2026
                    return QStringLiteral(
                        "bash -c 'f(){ for c in $(pgrep -P \"$1\" 2>/dev/null); do f \"$c\"; done; "
                        "kill -9 \"$1\" 2>/dev/null; }; f %1'")
                        .arg(parentPID);
                }
#elif (AWM_OS == AWM_OS_WIN)
                // Windows app → remote Linux: force-kill synthesis by remote path. Added: 13.09.2026
                if (IsWinSynthesisForceKillWorkType(eWorkType))
                {
                    const QString dcMainAbs = WinRemoteSynthesisDcMainTclPath();
                    if (!dcMainAbs.isEmpty())
                    {
                        QDir binDir(QFileInfo(dcMainAbs).absolutePath());
                        QDir toolDir(binDir);
                        toolDir.cdUp();
                        QDir projectDir(toolDir);
                        projectDir.cdUp();

                        const QString dcPattern = EscapeWinPkillPathPattern(dcMainAbs);
                        const QString projectPattern =
                            EscapeWinPkillPathPattern(projectDir.absolutePath());

                        return QStringLiteral(
                            "pkill -9 -f '%1'; "
                            "pkill -9 -f '%2.*(make syn_awm|script -q -f -c make syn_awm)'")
                            .arg(dcPattern, projectPattern);
                    }

                    // No remote tool path: keep legacy soft child kill if LastPid known.
                    // Added: 13.09.2026
                    return QStringLiteral("pkill -P %1").arg(parentPID);
                }
#endif
                // Changed: 20.11.2026 — Kill parentPID and every descendant. pkill -P left
                // the script parent and grandchildren (script → shell → make → simv).
                // Remote and Local_Linux: Linux PID via Wire. Added: 08.12.2026
                return QStringLiteral(
                    "bash -c 'f(){ for c in $(pgrep -P \"$1\" 2>/dev/null); do f \"$c\"; done; "
                    "kill -9 \"$1\" 2>/dev/null; }; f %1'")
                    .arg(parentPID);
            }
        }

        //-----
        // Function: KillAllChildProcess::KillAllChildProcess()
        // Changed: 08.12.2026 — Kill command text follows tool_server.type (host taskkill
        //   vs Wire bash kill).
        // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
        //-----
        //-----
        // Function: KillAllChildProcess::KillAllChildProcess()
        // Changed: 13.09.2026 — Linux Synthesis_make_syn uses pkill/kill -9 (Windows unchanged).
        // Changed: 13.09.2026 — Linux Synthesis_Compile recursive SIGKILL tree (make_syn eWorkType).
        // Changed: 13.09.2026 — Linux synthesis uses pkill -9 -f dc_main.tcl (Windows still pkill -P).
        // Changed: 13.09.2026 — Windows synthesis uses remote pkill -9 -f dc_main.tcl.
        //-----
        KillAllChildProcess::KillAllChildProcess(
            const QString& srvAddr,
            int srvPortNum,
            EWorkType eWorkType,
            qint32 parentPID,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            : Base(eWorkType, srvAddr, srvPortNum, toolServer)
            , _ParentPID(parentPID)
            , _Command(new Protocol::Command(
                this->eWorkType(),
                KillCommandForParentPid(
                    eWorkType,
                    parentPID,
                    Local::ResolveToolServerType(toolServer))))
        {

        }

        int KillAllChildProcess::GetParallelWorkerCountForRound(int roundIdx) const
        {
            Q_UNUSED(roundIdx);
            return GetParallelWorkerCount();
        }

        //-----
        // Function: KillAllChildProcess::ServiceOneThread()
        // Changed: 08.12.2026 — WSL and Local_Win run host taskkill. Do not send that
        //   kill through VirSocket. Remote and Local_Linux keep Wire bash/pkill kill.
        //-----
        bool KillAllChildProcess::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
        {
            Q_UNUSED(repeatIdx);
            Q_UNUSED(threadIndex);

            const auto toolType = ToolServerType();

#if (AWM_OS == AWM_OS_WIN)
            // Host PID kill. Must not go through VirSocket WSL/cmd. Added: 08.12.2026
            if (Local::UsesHostTaskKill(toolType))
            {
                const QString cmd = Local::HostTaskKillCommand(_ParentPID);
                QProcess killer;
                killer.start(
                    QStringLiteral("taskkill"),
                    {
                        QStringLiteral("/F"),
                        QStringLiteral("/T"),
                        QStringLiteral("/PID"),
                        QString::number(_ParentPID)
                    });
                killer.waitForFinished(5000);

                const QString typeLabel = (toolType == AL_Sim::Config::Item::ToolServer::EType::WSL)
                    ? QStringLiteral("WSL")
                    : QStringLiteral("Local_Win");
                emit AwmSignal::GetInst()->signalLogWork(
                    this->eWorkType(),
                    ELogType::Info,
                    QStringLiteral("%1 Break kill: %2").arg(typeLabel, cmd));
            }
            else
#endif
            {
            // Remote / Local_Linux: Linux PID kill via Wire. Added: 08.12.2026
            _Command->Run(wire);
#if (AWM_OS == AWM_OS_LINUX)
            // Changed: 13.09.2026 — Synthesis force-kill command line as Warning in the work log.
            if (this->eWorkType() == EWorkType::Synthesis_Compile
                || this->eWorkType() == EWorkType::Synthesis_make_syn)
            {
                emit AwmSignal::GetInst()->signalLogWork(
                    this->eWorkType(),
                    ELogType::Warning,
                    QStringLiteral("Synthesis Break kill: %1").arg(_Command->GetCommandString()));
            }
            else
#elif (AWM_OS == AWM_OS_WIN)
            // Changed: 13.09.2026 — Windows remote synthesis force-kill as Warning.
            if (this->eWorkType() == EWorkType::Synthesis_Compile
                || this->eWorkType() == EWorkType::Synthesis_make_syn)
            {
                emit AwmSignal::GetInst()->signalLogWork(
                    this->eWorkType(),
                    ELogType::Warning,
                    QStringLiteral("Synthesis Break remote kill: %1")
                        .arg(_Command->GetCommandString()));
            }
            else
#endif
            {
                // Local_Linux / Remote simulation Break. Added: 08.12.2026
                const QString typeLabel = (toolType == AL_Sim::Config::Item::ToolServer::EType::Local_Linux)
                    ? QStringLiteral("Local_Linux Break kill: ")
                    : QStringLiteral("Remote Break kill: ");
                emit AwmSignal::GetInst()->signalLogWork(
                    this->eWorkType(),
                    ELogType::Info,
                    typeLabel + _Command->GetCommandString());
            }
            }

            return true;
        }

    } // end of 'namespace Client'

} // end of 'namespace AL_Behavior'
