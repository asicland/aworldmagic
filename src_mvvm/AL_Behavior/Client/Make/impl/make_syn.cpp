#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/Project/Define.h>
#include <AL_Comm/Utils/String/Sh.h>
#include <AL_Behavior/Client/Make/impl/make_syn.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Sim/Header.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::ExpandSynthesisLogPath()
		// Date: 24.11.2026
		// Replaces ${AWM_DATE_MMDD}, ${AWM_TIME_HHmm}, and ${AWM_TIME_HHmmss}
		// with the same clock the shell exports. Other tokens stay.
		//-----
		QString ExpandSynthesisLogPath(const QString& path, const QDateTime& dt)
		{
			QString expanded = path;
			expanded.replace(QStringLiteral("${AWM_DATE_MMDD}"), dt.toString(QStringLiteral("MMdd")));
			expanded.replace(QStringLiteral("${AWM_TIME_HHmmss}"), dt.toString(QStringLiteral("HHmmss")));
			expanded.replace(QStringLiteral("${AWM_TIME_HHmm}"), dt.toString(QStringLiteral("HHmm")));
			return expanded;
		}
	}
}

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace impl
            {

                //-----
                // Function: make_syn::make_syn()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Make::impl::Base.
                //-----
                //-----
                // Function: make_syn::make_syn()
                // Changed: 15.12.2026 — Export AWM_SYNTHESIS_COMMAND from synthesisCommand.
                // Changed: 14.12.2026 — Export AWM_GEN_FILE_PATH, AWM_GEN_FILE_SDC_LIST, and
                // AWM_GEN_FILE_VERILOG_LIST from the resolved remote synthesis paths.
                // Changed: 24.11.2026 — Use the caller's dt for exports and the monitored log path.
                // Changed: 24.11.2026 — Export the regression variable set plus REPO_IMPL,
                // then source synthesis.sh. The monitored log is awm_log_path_file with
                // the date and time tokens replaced. synthesis.sh already runs make syn.
                //-----
                make_syn::make_syn(
                    const QString& srvAddr,
                    int srvPortNum,
                    const VLNV& simulVlnv,
                    QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                    const QDateTime& dt,
                    const QString& synthesisCommand)
                    : Base(srvAddr, srvPortNum, simulVlnv, EWorkType::Synthesis_Compile, toolServer)
                {
                    AwmProperties* props = AwmProperties::Inst();

#if (AWM_OS == AWM_OS_LINUX)
                    // Always the user-facing compile.log (not compile_remote.log). Added: 13.09.2026
                    _CompileLogPathFileName = QDir(props->Project_Default_awm()->synthesis_output_dcshell())
                        .filePath(QStringLiteral(DIR_Project_synthesis_output_dcshell__compile_log));
                    _ConsoleLogAccum.clear();
#endif

                    // Changed: 12.09.2026 — Always full re-synthesis: wipe local/remote
                    // synthesis/output (dcshell artifacts live under this folder).
                    const QString localSynOutDir =
                        props->Project_Default_awm()->synthesis_output();
                    const QString remoteSynOutDir =
                        props->RemoteProject_Default_awm()->synthesis_output();

                    QDir localSynDir(localSynOutDir);
                    if (localSynDir.exists())
                    {
                        if (!localSynDir.removeRecursively())
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                this->eWorkType(),
                                ELogType::Warning,
                                QStringLiteral("Failed to remove local synthesis output: %1")
                                    .arg(localSynOutDir));
                        }
                        else
                        {
                            emit AwmSignal::GetInst()->signalLogWork(
                                this->eWorkType(),
                                ELogType::Info,
                                QStringLiteral("Removed local synthesis output for full re-synthesis: %1")
                                    .arg(localSynOutDir));
                        }
                    }

                    // Changed: 24.11.2026 — A null item or a missing project tree leaves the command empty.
                    if (synthesis.isNull() || toolServer.isNull())
                    {
                        return;
                    }

                    const QSharedPointer<AL_Comm::Props::Project::Default const> projectRoot =
                        toolServer->Project_Default();
                    const QSharedPointer<AL_Comm::Props::Project::Default_awm const> projectAwm =
                        toolServer->Project_Default_awm();
                    const QSharedPointer<AL_Comm::Props::Project::Default_sim const> projectSim =
                        toolServer->Project_Default_sim();
                    const QSharedPointer<AL_Comm::Props::Project::Default_tool const> projectTool =
                        toolServer->Project_Default_tool();
                    const QSharedPointer<AL_Comm::Props::Project::Default_design const> projectDesign =
                        toolServer->Project_Default_design();
                    const QSharedPointer<AL_Comm::Props::Project::Default_impl const> projectImpl =
                        toolServer->Project_Default_impl();
                    if (projectAwm.isNull()
                        || projectSim.isNull()
                        || projectTool.isNull()
                        || projectDesign.isNull()
                        || projectImpl.isNull())
                    {
                        return;
                    }

                    // Changed: 24.11.2026 — dt is the clock sampled by the provider.
                    _RemoteLogPathFileName = Local::ExpandSynthesisLogPath(
                        synthesis->GetAwmLogRemotePathFileName(), dt);
                    _LocalLogPathFileName = Local::ExpandSynthesisLogPath(
                        synthesis->GetAwmLogLocalPathFileName(), dt);
                    const QString remoteLogPath = _RemoteLogPathFileName.isEmpty()
                        ? QString()
                        : QFileInfo(_RemoteLogPathFileName).path();

                    // Changed: 27.11.2026 — Shell run text follows ToolServer::ShellOs(). Local_Win is Windows.
                    const EOS toolOs = toolServer->ShellOs();
                    const QString sourceCmd = AL_Comm::Utils::String::Sh::GenRunShCommand(
                        toolOs, synthesis->GetShRemotePathFileName());

                    QString fullCmd;
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DATE_MMDD"), dt.toString(QStringLiteral("MMdd")), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TIME_HHmm"), dt.toString(QStringLiteral("HHmm")), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TIME_HHmmss"), dt.toString(QStringLiteral("HHmmss")), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DESIGN_TOP"), simulVlnv.getName(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_OUTPUT_DIR"), projectAwm->synthesis_output(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_PRJ_VLNV_VENDOR"), props->Project_Default()->Vendor(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_BENCH"), QString(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_CASE"), QString(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("MAIN_APP"), QStringLiteral("AWorldMagic"), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_SYNTHESIS_LOG_PATH"), remoteLogPath, true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_SYNTHESIS_LOG_PATH_FILE"), _RemoteLogPathFileName, true);
                    // Changed: 14.12.2026 — Export the resolved remote awm_gen paths. Raw ${REPO_*}
                    // would expand empty because REPO_* is exported below this line.
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_GEN_FILE_PATH"), synthesis->GetAwmGenFilePathRemote(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_GEN_FILE_SDC_LIST"), synthesis->GetAwmGenFileSdcListRemotePathFileName(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_GEN_FILE_VERILOG_LIST"), synthesis->GetAwmGenFileVerilogListRemotePathFileName(), true);
                    // Changed: 15.12.2026 — Export the make target chosen by the Synthesis menu.
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_SYNTHESIS_COMMAND"), synthesisCommand, true);

                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_PROJECT"), projectRoot->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_AWM"), projectAwm->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_SIM"), projectSim->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_TOOL"), projectTool->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_DESIGN"), projectDesign->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_IMPL"), projectImpl->Dir(), true);
                    fullCmd += sourceCmd;
                    // Changed: 24.11.2026 — Keep the remote synthesis/output wipe in front of the exports.
                    const QString cleanRemoteSynOut =
                        QStringLiteral("rm -rf '%1'; mkdir -p '%1'").arg(remoteSynOutDir);
                    fullCmd = cleanRemoteSynOut + QStringLiteral(";") + fullCmd;
                    _Command.reset(new Protocol::Command(this->eWorkType(), fullCmd));
                }

                QString make_syn::LocalLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    if (((repeatIdx == 0) && (threadIndex == 0))
                        || ((repeatIdx == 0) && (threadIndex == 1)))
                    {
                        return _LocalLogPathFileName;
                    }
                    return QString();
                }

                QString make_syn::RemoteLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    if (((repeatIdx == 0) && (threadIndex == 0))
                        || ((repeatIdx == 0) && (threadIndex == 1)))
                    {
                        return _RemoteLogPathFileName;
                    }
                    return QString();
                }

                QSharedPointer<Protocol::Command> make_syn::Command(int repeatIdx, int threadIndex)
                {
                    if ((repeatIdx == 0) && (threadIndex == 1))
                    {
                        return _Command;
                    }
                    return QSharedPointer<Protocol::Command>();
                }

                //-----
                // Function: make_syn::PrintMonitorLogChunk()
                // Changed: 13.09.2026 — Linux: accumulate Console bytes for compile.log mirror.
                //-----
                void make_syn::PrintMonitorLogChunk(const QByteArray& chunk)
                {
                    if (!chunk.isEmpty())
                    {
                        AwmConsole::GetInst()->Print(chunk);
#if (AWM_OS == AWM_OS_LINUX)
                        // Mirror every Console byte for Break-safe compile.log. Added: 13.09.2026
                        _ConsoleLogAccum.append(chunk);
#endif
                    }
                }

                void make_syn::FlushMonitorLogToConsole()
                {
                    // Linux compile.log persist runs after Base::ServiceMonitor closes its QFile
                    // (same path as compile.log). Do not write here. Added: 13.09.2026
                }

#if (AWM_OS == AWM_OS_LINUX)
                //-----
                // Function: make_syn::PersistConsoleLogToCompileLog()
                // Date: 13.09.2026
                // Write accumulated Console output to dcshell/compile.log (Linux only).
                //-----
                void make_syn::PersistConsoleLogToCompileLog()
                {
                    if (_CompileLogPathFileName.isEmpty())
                    {
                        return;
                    }

                    QDir().mkpath(QFileInfo(_CompileLogPathFileName).absolutePath());
                    QFile compileLogFile(_CompileLogPathFileName);
                    if (!compileLogFile.open(QIODevice::WriteOnly | QIODevice::Truncate))
                    {
                        emit AwmSignal::GetInst()->signalLogWork(
                            this->eWorkType(),
                            ELogType::Warning,
                            QStringLiteral("Cannot write compile.log: %1 (%2)")
                                .arg(_CompileLogPathFileName, compileLogFile.errorString()));
                        return;
                    }

                    if (!_ConsoleLogAccum.isEmpty())
                    {
                        compileLogFile.write(_ConsoleLogAccum);
                    }
                    compileLogFile.flush();
                    compileLogFile.close();

                    emit AwmSignal::GetInst()->signalLogWork(
                        this->eWorkType(),
                        ELogType::Info,
                        QStringLiteral("Saved Console output to compile.log (%1 bytes): %2")
                            .arg(_ConsoleLogAccum.size())
                            .arg(_CompileLogPathFileName));
                }
#endif

                //-----
                // Function: make_syn::MonitorLogIndicatesFinished()
                // Date: 12.09.2026
                // script(1) appends "Script done on <timestamp>" when make syn_awm ends.
                //-----
                bool make_syn::MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const
                {
                    return filteredChunk.contains("Script done on");
                }

                //-----
                // Function: make_syn::ServiceMonitor()
                // Changed: 24.11.2026 — Open the expanded awm_log_path_file in the text editor.
                // Changed: 13.09.2026 — Linux: force-write compile.log from Console accum, then open it.
                //-----
                bool make_syn::ServiceMonitor(
                    QSharedPointer<Protocol::Wire> wire,
                    int commandRepeatIdx,
                    int commandThreadIndex)
                {
#if (AWM_OS == AWM_OS_LINUX)
                    _ConsoleLogAccum.clear();
#endif
                    bool bret;
                    bret = Base::ServiceMonitor(wire, commandRepeatIdx, commandThreadIndex);
#if (AWM_OS == AWM_OS_LINUX)
                    // Base may have left compile.log empty after Break shrink; overwrite from Console.
                    // Changed: 13.09.2026
                    PersistConsoleLogToCompileLog();
                    // Changed: 24.11.2026 — The editor opens awm_log_path_file, not compile.log.
                    if (bret)
                    {
                        emit AwmSignal::GetInst()->signalOpenTextEditor(_LocalLogPathFileName, 0, 0);
                    }
#else
                    if (bret) {
                        emit AwmSignal::GetInst()->signalOpenTextEditor(_LocalLogPathFileName, 0, 0);
                    }
#endif

                    return bret;
                }

                void make_syn::ServiceFinished()
                {
                    QStringList msgList;
                    msgList.append(QStringLiteral("======== Synthesish Done ========"));
                    msgList.append(QStringLiteral("  Summary: %1 error(s) in total.")
                        .arg(/*_ErrorCount*/ 0));
                    emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);
                }


            }; // end of 'namespace impl'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
