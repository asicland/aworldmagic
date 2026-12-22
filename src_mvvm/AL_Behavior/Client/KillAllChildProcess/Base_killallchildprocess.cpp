#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/KillAllChildProcess/Base.h>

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

                    //-----
                    // Function: SynthesisPkillCommand()
                    // Date: 13.09.2026
                    // Same command the user verified on sws07. pkill -9 -f dc_main.tcl,
                    // then the project make syn_awm / script pattern.
                    //-----
                    QString SynthesisPkillCommand(const QString& dcMainAbs)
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

#if (AWM_OS == AWM_OS_LINUX)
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
#elif (AWM_OS == AWM_OS_WIN)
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
#endif
                }
            }

            //-----
            // Function: Base::Base()
            // Date: 09.12.2026
            // Stores the parent PID and forwards the loaded tool-server item to Client::Base.
            //-----
            Base::Base(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType eWorkType,
                qint32 parentPID,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Client::Base(eWorkType, srvAddr, srvPortNum, toolServer)
                , _ParentPID(parentPID)
            {
            }

            //-----
            // Function: Base::HostTaskKillCommand()
            // Date: 08.12.2026
            // Windows host kill of the VirSocket shell tree. LastPid is a Windows PID.
            //-----
            QString Base::HostTaskKillCommand(qint32 parentPID)
            {
                return QStringLiteral("taskkill /F /T /PID %1").arg(parentPID);
            }

            //-----
            // Function: Base::RunHostTaskKill()
            // Date: 09.12.2026
            // Host PID kill. Must not go through VirSocket WSL/cmd.
            //-----
            bool Base::RunHostTaskKill(const QString& typeLabel)
            {
                const QString cmd = HostTaskKillCommand(_ParentPID);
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

                emit AwmSignal::GetInst()->signalLogWork(
                    this->eWorkType(),
                    ELogType::Info,
                    QStringLiteral("%1 Break kill: %2").arg(typeLabel, cmd));
                return true;
            }

            //-----
            // Function: Base::DescendantSigKillCommand()
            // Changed: 20.11.2026 — Default command walks every descendant, then SIGKILLs
            // parentPID. pkill -P only SIGTERMs direct children, so script and simv survive.
            // Date: 09.12.2026
            // Remote and Local_Linux: Linux PID via Wire.
            //-----
            QString Base::DescendantSigKillCommand(qint32 parentPID)
            {
                // Changed: 20.11.2026 — Kill parentPID and every descendant. pkill -P left
                // the script parent and grandchildren (script → shell → make → simv).
                return QStringLiteral(
                    "bash -c 'f(){ for c in $(pgrep -P \"$1\" 2>/dev/null); do f \"$c\"; done; "
                    "kill -9 \"$1\" 2>/dev/null; }; f %1'")
                    .arg(parentPID);
            }

            //-----
            // Function: Base::IsSynthesisForceKillWorkType()
            // Date: 13.09.2026
            // make_syn client registers as Synthesis_Compile (not Synthesis_make_syn).
            //-----
            bool Base::IsSynthesisForceKillWorkType(EWorkType eWorkType)
            {
                return eWorkType == EWorkType::Synthesis_Compile
                    || eWorkType == EWorkType::Synthesis_make_syn;
            }

            //-----
            // Function: Base::BuildWireKillCommand()
            // Changed: 09.12.2026 — LocalLinux only. RemoteLinuxServer sends its own bash script.
            // Changed: 09.12.2026 — Shared by LocalLinux and RemoteLinuxServer. Remote was renamed.
            // Changed: 09.12.2026 — Shared by LocalLinux and Remote. Host taskkill stays on WSL and LocalWin.
            // Changed: 20.11.2026 — Default command walks every descendant, then SIGKILLs
            // parentPID. pkill -P only SIGTERMs direct children, so script and simv survive.
            // Date: 13.09.2026
            // Changed: 13.09.2026 — Match Synthesis_Compile; recurse descendants then SIGKILL.
            // Changed: 13.09.2026 — Linux synthesis: pkill -9 -f <project>/bin/dc_main.tcl
            //   (LastPid / pgrep -P does not reach script-session dc_shell; proven on sws07).
            // Changed: 13.09.2026 — Windows synthesis: same pkill -f via remote agent
            //   (RemoteProject_Default_tool); Linux #if block unchanged.
            //-----
            QString Base::BuildWireKillCommand(EWorkType eWorkType, qint32 parentPID)
            {
#if (AWM_OS == AWM_OS_LINUX)
                // Force-stop Run Synthesis on native Linux only. Added: 13.09.2026
                if (IsSynthesisForceKillWorkType(eWorkType))
                {
                    const QString dcMainAbs = Local::LinuxSynthesisDcMainTclPath();
                    if (dcMainAbs.isEmpty())
                    {
                        // Fallback if project paths unavailable.
                        // Changed: 13.09.2026
                        return DescendantSigKillCommand(parentPID);
                    }

                    return Local::SynthesisPkillCommand(dcMainAbs);
                }
#elif (AWM_OS == AWM_OS_WIN)
                // Windows app → remote Linux: force-kill synthesis by remote path. Added: 13.09.2026
                if (IsSynthesisForceKillWorkType(eWorkType))
                {
                    const QString dcMainAbs = Local::WinRemoteSynthesisDcMainTclPath();
                    if (dcMainAbs.isEmpty())
                    {
                        // No remote tool path: keep legacy soft child kill if LastPid known.
                        // Added: 13.09.2026
                        return QStringLiteral("pkill -P %1").arg(parentPID);
                    }

                    return Local::SynthesisPkillCommand(dcMainAbs);
                }
#endif
                // Remote and Local_Linux: Linux PID via Wire. Added: 08.12.2026
                return DescendantSigKillCommand(parentPID);
            }

            //-----
            // Function: Base::LogWireKill()
            // Date: 09.12.2026
            // Synthesis force-kill is a Warning. Other work uses the subclass Info prefix.
            //-----
            void Base::LogWireKill(const QString& commandString, const QString& nonSynthesisPrefix)
            {
#if (AWM_OS == AWM_OS_LINUX)
                // Changed: 13.09.2026 — Synthesis force-kill command line as Warning in the work log.
                if (IsSynthesisForceKillWorkType(this->eWorkType()))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        this->eWorkType(),
                        ELogType::Warning,
                        QStringLiteral("Synthesis Break kill: %1").arg(commandString));
                }
                else
#elif (AWM_OS == AWM_OS_WIN)
                // Changed: 13.09.2026 — Windows remote synthesis force-kill as Warning.
                if (IsSynthesisForceKillWorkType(this->eWorkType()))
                {
                    emit AwmSignal::GetInst()->signalLogWork(
                        this->eWorkType(),
                        ELogType::Warning,
                        QStringLiteral("Synthesis Break remote kill: %1").arg(commandString));
                }
                else
#endif
                {
                    // Local_Linux / Remote simulation Break. Added: 08.12.2026
                    emit AwmSignal::GetInst()->signalLogWork(
                        this->eWorkType(),
                        ELogType::Info,
                        nonSynthesisPrefix + commandString);
                }
            }

            //-----
            // Function: Base::GetParallelWorkerCountForRound()
            // Date: 09.12.2026
            // One round uses the client worker count. roundIdx is unused.
            //-----
            int Base::GetParallelWorkerCountForRound(int roundIdx) const
            {
                Q_UNUSED(roundIdx);
                return GetParallelWorkerCount();
            }

        }
    }
};
