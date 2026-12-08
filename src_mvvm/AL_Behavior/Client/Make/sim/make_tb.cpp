#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Utils/String/Sh.h>
#include <AL_Behavior/Client/Make/sim/make_tb.h>
#include <AL_Sim/Header.h>
#include <AL_Comm/AwmSignal.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace sim
            {

                //-----
                // Function: make_tb::make_tb()
                // Changed: 08.12.2026 — Delete the local Make TestBench log before the
                // command is built, so the monitor does not read a previous run.
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Make::sim::Base.
                //-----
                //-----
                // Function: make_tb::make_tb()
                // Changed: 23.11.2026 — Take the loaded tool-server item. REPO_* uses
                // Project_Default_*. A null item leaves the command unset.
                // Changed: 18.11.2026 — Read sh_path_file, awm_log_path_file, and
                // GetTBRemotePathName(dt). AWM_MAKE_TB_LOG_PATH is the log file's directory.
                // Changed: 18.11.2026 — dt is exported as AWM_DATE_MMDD and AWM_TIME_HHmm.
                // Getters leave those tokens for the remote shell.
                // Changed: 18.11.2026 — Pass dt into TestBench getters. Date and time tokens
                // are replaced there. ExpandTbPath still fills ${AWM_TEST_BENCH}.
                // Changed: 18.11.2026 — Export the remote sim_rtl.f path as AWM_MAKE_TB_RTL_FILE_LIST.
                // Changed: 18.11.2026 — Rename the path export from AWM_TB_PATH to AWM_MAKE_TB_PATH.
                // Changed: 18.11.2026 — Export expanded test_bench.path as AWM_TB_PATH.
                // Changed: 17.11.2026 — Export the remote log directory and the joined log file
                // from test_bench.log_path and test_bench.log_file_name.
                // Changed: 17.11.2026 — Take the shared test_bench item. Source its remote shell
                // and monitor its log_file paths. A null item leaves the command unset.
                // Changed: 16.11.2026 — Accept the remote shell path and send "source <path>".
                //-----
                make_tb::make_tb(
                    const QString& srvAddr,
                    int srvPortNum,
                    const VLNV& simulVlnv,
                    QSharedPointer<AL_Sim::Config::Item::TestBench> testBench,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                    const QDateTime& dt)
                    : Base(srvAddr, srvPortNum, simulVlnv, EWorkType::Simulation_MakeTestBench, toolServer)
                {

                    // Changed: 23.11.2026 — A null tool-server item leaves the command unset.
                    // Changed: 18.11.2026 — awm_log_path_file is the log file. AWM_MAKE_TB_LOG_PATH
                    // is that file's directory. The bench directory is GetTBRemotePathName(dt).
                    // Changed: 17.11.2026 — Directory comes from GetMakeTBLogRemotePath().
                    // Monitored files are the joined local and remote log paths.
                    // Changed: 17.11.2026 — A null item leaves the log paths empty and does not
                    // build a source command. Otherwise both paths come from test_bench.
                    if (testBench.isNull() || toolServer.isNull())
                    {
                        return;
                    }

                    AwmProperties* props = AwmProperties::Inst();
                    // Selected project trees for REPO_AWM, REPO_SIM, and REPO_DESIGN. Added: 23.11.2026
                    const QSharedPointer<AL_Comm::Props::Project::Default_awm const> projectAwm = toolServer->Project_Default_awm();
                    const QSharedPointer<AL_Comm::Props::Project::Default_sim const> projectSim = toolServer->Project_Default_sim();
                    const QSharedPointer<AL_Comm::Props::Project::Default_design const> projectDesign = toolServer->Project_Default_design();
                    const QSharedPointer<AL_Comm::Props::Project::Default_tool const> projectTool = toolServer->Project_Default_tool();
                    if (props == nullptr || projectAwm.isNull() || projectSim.isNull() || projectDesign.isNull() || projectTool.isNull())
                    {
                        return;
                    }

                    _DesignTopName = simulVlnv.getName();

                    // Changed: 27.11.2026 — Shell run text follows ToolServer::ShellOs(). Local_Win is Windows.
                    const EOS toolOs = toolServer->ShellOs();

                    // Changed: 18.11.2026 — Log file comes from awm_log_path_file. Date tokens
                    // in the bench directory are replaced by GetTBRemotePathName(dt).
                    // ${AWM_TEST_BENCH} stays for the remote shell.
                    // Changed: 18.11.2026 — Getters return stored tokens. The shell expands the date.
                    // Changed: 18.11.2026 — One dt expands every test_bench path. ExpandTbPath
                    // fills ${AWM_TEST_BENCH} after the date and time tokens are gone.
                    _RemoteLogPathFileName = testBench->GetAwmLogRemotePathFileName();
                    _LocalLogPathFileName = testBench->GetAwmLogLocalPathFileName();
                    // Changed: 08.12.2026 — Remove the previous local log. An empty path is skipped.
                    if (!_LocalLogPathFileName.isEmpty())
                    {
                        QFile::remove(_LocalLogPathFileName);
                    }

                    // Parent directory of the remote log file. Empty when the file path is empty. Added: 18.11.2026
                    const QString remoteLogPath = _RemoteLogPathFileName.isEmpty()
                        ? QString()
                        : QFileInfo(_RemoteLogPathFileName).path();
                    // Changed: 18.11.2026 — Resolve ${AWM_DESIGN_TOP} and the job clock in the bench path.
                    const QString tbPath = testBench->GetTBRemotePathName(_DesignTopName, dt);
                    // Changed: 18.11.2026 — Resolve ${AWM_DESIGN_TOP} and the job clock in the RTL file list.
                    // Changed: 18.11.2026 — Date and time tokens stay for the remote shell.
                    // Remote sim_rtl.f path. Date and time tokens are already replaced. Added: 18.11.2026
                    const QString rtlFileList = testBench->GetSimRtlFileListRemotePathFileName(_DesignTopName, dt);

                    //QMap<QString, QString> exportEnvMap = _ExportEnvMap;
                    //exportEnvMap.insert(QStringLiteral("AWM_DESIGN_TOP"), _DesignTopName);
                    //exportEnvMap.insert(QStringLiteral("AWM_OUTPUT_DIR"), remoteTbOutDir);

                    // Changed: 23.11.2026 — Shell run text follows the tool-server OS.
                    // Changed: 18.11.2026 — Shell path is test_bench.sh_path_file.
                    
                    const QString sourceCmd = AL_Comm::Utils::String::Sh::GenRunShCommand(toolOs, testBench->GetShRemotePathFileName());
                    QString fullCmd;

                    // Changed: 23.11.2026 — Export text follows the tool-server OS. Each export ends with ';'.
                    // Changed: 18.11.2026 — Export the job clock. The remote shell expands
                    // ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm} left in the path strings.
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DATE_MMDD"), dt.toString(QStringLiteral("MMdd")), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TIME_HHmm"), dt.toString(QStringLiteral("HHmm")), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TIME_HHmmss"), dt.toString(QStringLiteral("HHmmss")), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DESIGN_TOP"), _DesignTopName, true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_PRJ_VLNV_VENDOR"), props->Project_Default()->Vendor(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_BENCH"), _DesignTopName, true);
                    // Changed: 17.11.2026 — Export the directory and the joined file.
                    // AWM_MAKE_TB_LOG_FILE stays the joined remote file path.
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_MAKE_TB_LOG_PATH"), remoteLogPath, true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_MAKE_TB_LOG_PATH_FILE"), _RemoteLogPathFileName, true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_MAKE_TB_LOG_FILE"), _RemoteLogPathFileName, true);
                    // Changed: 23.11.2026 — REPO_* follows tool-server.remote on the loaded item.
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_AWM"), projectAwm->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_SIM"), projectSim->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_DESIGN"), projectDesign->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_TOOL"), projectTool->Dir(), true);
                    fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_MAKE_TB_PATH"), tbPath, true);
                    fullCmd += sourceCmd;
                    
                    // Changed: 16.11.2026 — Remote make-testbench command is "source <shell path>".
                    
                    _Command.reset(new Protocol::Command(this->eWorkType(), fullCmd));
                }

                QString make_tb::LocalLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    if (((repeatIdx == 0) && (threadIndex == 0))
                        || ((repeatIdx == 0) && (threadIndex == 1)))
                    {
                        return _LocalLogPathFileName;
                    }
                    return QString();
                }

                QString make_tb::RemoteLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    if (((repeatIdx == 0) && (threadIndex == 0))
                        || ((repeatIdx == 0) && (threadIndex == 1)))
                    {
                        return _RemoteLogPathFileName;
                    }
                    return QString();
                }

                QSharedPointer<Protocol::Command> make_tb::Command(int repeatIdx, int threadIndex)
                {
                    if ((repeatIdx == 0) && (threadIndex == 1))
                    {
                        return _Command;
                    }
                    return QSharedPointer<Protocol::Command>();
                }

                void make_tb::PrintMonitorLogChunk(const QByteArray& chunk)
                {
                    if (!chunk.isEmpty())
                    {
                        AwmConsole::GetInst()->Print(chunk);
                    }
                }

                void make_tb::FlushMonitorLogToConsole()
                {
                }

                //-----
                // Function: make_tb::MonitorLogIndicatesFinished()
                // Date: 12.09.2026
                // script(1) appends "Script done on <timestamp>" when make awm_tb ends.
                // Changed: 12.09.2026 — Caller may pass rolling-tail+chunk window.
                //-----
                bool make_tb::MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const
                {
                    return filteredChunk.contains("Script done on");
                }

                //-----
                // Function: make_tb::CountLogFailures()
                // Date: 12.09.2026
                // One count per line that shows a VCS crash or Error-[ (see header).
                // Changed: 21.09.2026 — Skip cfs_ident_exec Segmentation fault / core dumped
                // lines (known VCS TAPI side-step; line/PID numbers are not matched).
                //-----
                int make_tb::CountLogFailures(const QString& localLogPathFileName) const
                {
                    int errorLineCount = 0;
                    QFile localLogFile(localLogPathFileName);
                    if (!localLogFile.open(QIODevice::ReadOnly | QIODevice::Text))
                    {
                        return 0;
                    }

                    QTextStream in(&localLogFile);
                    while (!in.atEnd())
                    {
                        const QString line = in.readLine();
                        // Changed: 21.09.2026 — VCS cfs_ident_exec TAPI crash is not a Make TB fail.
                        // Stable anchors only: cfs_ident_exec + segfault/core dumped (ignore line/PID).
                        const bool isIgnoredCfsIdentSegfault =
                            line.contains(QStringLiteral("cfs_ident_exec"))
                            && (line.contains(QStringLiteral("Segmentation fault"))
                                || line.contains(QStringLiteral("core dumped")));
                        if (isIgnoredCfsIdentSegfault)
                        {
                            continue;
                        }
                        // Changed: 12.09.2026 — Treat segfault / core dump / VCS Error-[ as fail.
                        // Do not match +error+100 or liberrorinf.so.
                        if (line.contains(QStringLiteral("Segmentation fault"))
                            || line.contains(QStringLiteral("core dumped"))
                            || line.contains(QStringLiteral("Error-[")))
                        {
                            errorLineCount++;
                        }
                    }
                    return errorLineCount;
                }

                //-----
                // Function: make_tb::ServiceMonitor()
                // Changed: 12.09.2026 — After download, scan log; skip menu success if
                // VCS crash (non-cfs_ident) or Error-[.
                // Changed: 21.09.2026 — cfs_ident_exec segfault lines ignored in CountLogFailures.
                // Changed: 22.09.2026 — Drop CA53 force-success path; always CountLogFailures.
                //-----
                bool make_tb::ServiceMonitor(
                    QSharedPointer<Protocol::Wire> wire,
                    int commandRepeatIdx,
                    int commandThreadIndex)
                {
                    bool bret;
                    bret = Base::ServiceMonitor(wire, commandRepeatIdx, commandThreadIndex);
                    if (bret) {
                        _LogErrorCount = CountLogFailures(_LocalLogPathFileName);
                        emit AwmSignal::GetInst()->signalSimulationMakeTestBenchDone(_LocalLogPathFileName);
                        if (_LogErrorCount > 0)
                        {
                            const QString msg = QStringLiteral(
                                "Make TestBench failed: %1 error line(s) "
                                "(Segmentation fault / core dumped / Error-[).")
                                .arg(_LogErrorCount);
                            emit AwmSignal::GetInst()->signalLogWork(
                                this->eWorkType(), ELogType::Error, msg);
                        }
                        else
                        {
                            emit AwmSignal::GetInst()->signalMenuRequestChecked(
                                EMainMenu::Simulation_Make_TestBench, true, 0);
                        }
                    }

                    return bret;
                }

                //-----
                // Function: make_tb::ServiceFinished()
                // Changed: 12.09.2026 — Report _LogErrorCount instead of hardcoded 0.
                //-----
                void make_tb::ServiceFinished()
                {
                    QStringList msgList;
                    msgList.append(QStringLiteral("======== Make TestBench Done ========"));
                    msgList.append(QStringLiteral("  Summary: %1 error(s) in total.")
                        .arg(_LogErrorCount));
                    emit AwmSignal::GetInst()->signalLogWorkList(
                        this->eWorkType(),
                        _LogErrorCount > 0 ? ELogType::Error : ELogType::Info,
                        msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);
                }

            }; // end of 'namespace sim'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
