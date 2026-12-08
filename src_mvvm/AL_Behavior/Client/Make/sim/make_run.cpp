#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Utils/String/Sh.h>
#include <AL_Behavior/Client/Make/sim/make_run.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Sim/Header.h>

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::ExpandRegressionLogPath()
        // Date: 17.11.2026
        // Replaces ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} left in regression_log_path
        // after REPO_AWM resolution. An empty template stays empty.
        //-----
        QString ExpandRegressionLogPath(
            const QString& pathTemplate,
            const QString& testBenchName,
            const QString& testCaseName)
        {
            if (pathTemplate.isEmpty())
            {
                return QString();
            }

            QString path = pathTemplate;
            path.replace(QStringLiteral("${AWM_TEST_BENCH}"), testBenchName);
            path.replace(QStringLiteral("${AWM_TEST_CASE}"), testCaseName);
            return QDir::cleanPath(path);
        }
    }
}

namespace AL_Behavior
{
    namespace Client
    {
        namespace
        {
            bool IsMonitorConsoleNoiseLine(const QString& line)
            {
                static const QRegularExpression patterns[] = {
                    QRegularExpression(QStringLiteral(
                        R"(^\[\d+ ns\] Data are going to be output: .+\. \[Read Memory\. Address [0-9a-fA-F]+ \(byte \d+ of page \d+, subsector \d+ sector \d+\)\] \d+ \d+$)")),
                    QRegularExpression(QStringLiteral(R"(^\[\d+ ns\] COMMAND DECODED: .+)")),
                    QRegularExpression(QStringLiteral(R"(^\[\d+ ns\]\s+1\.COMMAND RECOGNIZED: .+)")),
                    QRegularExpression(QStringLiteral(R"(^\[\d+ ns\] Address latched: .+)")),
                    QRegularExpression(QStringLiteral(R"(^\[\d+ ns\].*Dummy clock cycles expected .+)")),
                    QRegularExpression(QStringLiteral(R"(^\[\d+ ns\] Dummy clock cycles latched .+)")),
                    QRegularExpression(QStringLiteral(R"(^\[\d+\]---DEBUG--- .+)")),
                };

                for (const QRegularExpression& pattern : patterns)
                {
                    if (pattern.match(line).hasMatch())
                    {
                        return true;
                    }
                }
                return false;
            }

            bool ShouldSkipMonitorConsoleLine(const QByteArray& lineBytes)
            {
                const QString line = QString::fromUtf8(lineBytes).trimmed();
                if (line.isEmpty())
                {
                    return false;
                }
                return IsMonitorConsoleNoiseLine(line);
            }

            QByteArray FilterMonitorConsoleChunk(QByteArray& pending, const QByteArray& chunk)
            {
                pending.append(chunk);

                QByteArray filtered;
                int lineStart = 0;
                for (int i = 0; i < pending.size(); ++i)
                {
                    if (pending.at(i) != '\n')
                    {
                        continue;
                    }

                    const QByteArray line = pending.mid(lineStart, i - lineStart + 1);
                    if (!ShouldSkipMonitorConsoleLine(line))
                    {
                        filtered.append(line);
                    }
                    lineStart = i + 1;
                }
                pending = pending.mid(lineStart);
                return filtered;
            }

            QByteArray FlushMonitorConsolePending(QByteArray& pending)
            {
                if (pending.isEmpty())
                {
                    return QByteArray();
                }

                const QByteArray line = pending;
                pending.clear();
                if (ShouldSkipMonitorConsoleLine(line))
                {
                    return QByteArray();
                }
                return line;
            }

            QByteArray& MonitorConsolePendingBuffer()
            {
                thread_local QByteArray pending;
                return pending;
            }

        }

        namespace Make
        {
            namespace sim
            {

                //-----
                // Function: make_run::make_run()
                // Changed: 08.12.2026 — Delete each local regression log before the command
                // list is built, so the monitor does not read a previous run.
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Make::sim::Base.
                //-----
                //-----
                // Function: make_run::make_run()
                // Changed: 23.11.2026 — Take the loaded tool-server item. Output and REPO_*
                // use Project_Default_*. A null item leaves the command list empty.
                // Changed: 19.11.2026 — Also export AWM_TIME_HHmmss. ss is the two-digit second.
                // Changed: 19.11.2026 — testBenchName fills AWM_TEST_BENCH and the log paths.
                // AWM_DESIGN_TOP stays simulVlnv.getName().
                // Changed: 18.11.2026 — Shell and log file come from the regression item.
                // A null regression item leaves the command list empty.
                // Changed: 18.11.2026 — dt is exported as AWM_DATE_MMDD and AWM_TIME_HHmm.
                // Getters leave those tokens. This function still fills test-bench and test-case.
                // Changed: 18.11.2026 — Pass dt into TestCase getters so date and time
                // tokens share one clock. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay here.
                // Changed: 17.11.2026 — Take the shared test_case item. Each test case
                // sources regression.sh and monitors its expanded log file. A null item
                // leaves the command list empty.
                //-----
                make_run::make_run(
                    const QString& srvAddr,
                    int srvPortNum,
                    const VLNV& simulVlnv,
                    const QStringList& tcNameList,
                    const QString& testBenchName,
                    QSharedPointer<AL_Sim::Config::Item::TestCase> testCase,
                    QSharedPointer<AL_Sim::Config::Item::Regression> regression,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                    const QDateTime& dt)
                    : Base(srvAddr, srvPortNum, simulVlnv, EWorkType::Simulation_TestCaseRegression, toolServer)
                    , _TcNameList(tcNameList)
                {
#if 0
                    Q_ASSERT_X(tcNameList.count() > 0,
                        "Make::sim::make_run::make_run",
                        "tcNameList.count is larger than ZERO");

                    _TcSlotCount = qMin(_TcNameList.count(), this->GetParallelMaxWorkerCount() / 2);
                    Q_ASSERT(_TcSlotCount > 0);
                    _RoundCount = (_TcNameList.count() + _TcSlotCount - 1) / _TcSlotCount;

                    AwmProperties* props = AwmProperties::Inst();
                    const QString tbName = this->TestBenchName();

                    for (const QString& tcName : tcNameList)
                    {
                        const QString remoteLogPathFileName =
                            toolServer->Project_Default_awm()->simulation_output_testcaseregression_log(tbName, tcName);
                        const QString localLogPathFileName =
                            props->Project_Default_awm()->simulation_output_testcaseregression_log(tbName, tcName);

                        _RemoteLogPathFileNameList.append(remoteLogPathFileName);
                        _LocalLogPathFileNameList.append(localLogPathFileName);

                        QMap<QString, QString> exportEnvMap = _ExportEnvMap;
                        exportEnvMap.insert(QStringLiteral("AWM_TEST_CASE"), tcName);
                        exportEnvMap.insert(QStringLiteral("AWM_TEST_TIME"), "latest");
                        exportEnvMap.insert(QStringLiteral("AWM_OUTPUT_DIR"), toolServer->Project_Default_awm()->simulation_output());      //3. Resuout Output Dir

                        const QString fullCmd = BuildMakeRemoteShellCommand(
                            QStringLiteral("make awm_run"),
                            remoteLogPathFileName,
                            QString(),
                            exportEnvMap);

                        _CommandList.append(QSharedPointer<Protocol::Command>(
                            new Protocol::Command(this->eWorkType(), fullCmd)));
                    }

                    Q_ASSERT(_CommandList.count() == _TcNameList.count());
                    Q_ASSERT(_LocalLogPathFileNameList.count() == _TcNameList.count());
                    Q_ASSERT(_RemoteLogPathFileNameList.count() == _TcNameList.count());
#else
                    // Changed: 23.11.2026 — A null tool-server item leaves the command list empty.
                    // Changed: 18.11.2026 — A null regression item leaves the command list empty.
                    // The shell is sh_path_file. The log file is awm_log_path_file.
                    Q_UNUSED(testCase);
                    if (regression.isNull() || toolServer.isNull())
                    {
                        return;
                    }

                    Q_ASSERT_X(tcNameList.count() > 0,
                        "Make::sim::make_run::make_run",
                        "tcNameList.count is larger than ZERO");

                    _TcSlotCount = qMin(_TcNameList.count(), this->GetParallelMaxWorkerCount() / 2);
                    Q_ASSERT(_TcSlotCount > 0);
                    _RoundCount = (_TcNameList.count() + _TcSlotCount - 1) / _TcSlotCount;

                    AwmProperties* props = AwmProperties::Inst();
                    // Selected project trees for AWM_OUTPUT_DIR and REPO_*. Added: 23.11.2026
                    const QSharedPointer<AL_Comm::Props::Project::Default_awm const> projectAwm = toolServer->Project_Default_awm();
                    const QSharedPointer<AL_Comm::Props::Project::Default_sim const> projectSim = toolServer->Project_Default_sim();
                    const QSharedPointer<AL_Comm::Props::Project::Default_tool const> projectTool = toolServer->Project_Default_tool();
                    const QSharedPointer<AL_Comm::Props::Project::Default_design const> projectDesign = toolServer->Project_Default_design();
                    if (props == nullptr || projectAwm.isNull() || projectSim.isNull() || projectTool.isNull() || projectDesign.isNull())
                    {
                        return;
                    }
                    // Design top stays the simulation VLNV name. Added: 19.11.2026
                    const QString designTopName = simulVlnv.getName();
                    // Changed: 27.11.2026 — Shell run text follows ToolServer::ShellOs(). Local_Win is Windows.
                    // Changed: 23.11.2026 — Shell run text follows the tool-server OS.
                    // Changed: 18.11.2026 — Script and log file come from the regression item.
                    // The log directory is the parent of awm_log_path_file. ${AWM_TEST_BENCH}
                    // and ${AWM_TEST_CASE} are still filled here.
                    const EOS toolOs = toolServer->ShellOs();
                    const QString sourceCmd = AL_Comm::Utils::String::Sh::GenRunShCommand(
                        toolOs, regression->GetShRemotePathFileName());
                    // Changed: 23.11.2026 — Output dir follows tool-server.remote on the loaded item.
                    const QString outputDir = projectAwm->simulation_output();

                    for (const QString& tcName : tcNameList)
                    {
                        // Changed: 19.11.2026 — Expand ${AWM_TEST_BENCH} with the selected bench name.
                        const QString remoteLogPathFileName = Local::ExpandRegressionLogPath(
                            regression->GetAwmLogRemotePathFileName(),
                            testBenchName,
                            tcName);
                        const QString localLogPathFileName = Local::ExpandRegressionLogPath(
                            regression->GetAwmLogLocalPathFileName(),
                            testBenchName,
                            tcName);
                        // Changed: 08.12.2026 — Remove the previous local log. An empty path is skipped.
                        if (!localLogPathFileName.isEmpty())
                        {
                            QFile::remove(localLogPathFileName);
                        }
                        // Parent directory of the remote log file. Empty when the file path is empty. Added: 18.11.2026
                        const QString remoteLogPath = remoteLogPathFileName.isEmpty()
                            ? QString()
                            : QFileInfo(remoteLogPathFileName).path();

                        _RemoteLogPathFileNameList.append(remoteLogPathFileName);
                        _LocalLogPathFileNameList.append(localLogPathFileName);

                        QString fullCmd;
                        // Changed: 23.11.2026 — Export text follows the tool-server OS. Each export ends with ';'.
                        // Changed: 18.11.2026 — Export the job clock. The remote shell expands
                        // ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm} left in the path strings.
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DATE_MMDD"), dt.toString(QStringLiteral("MMdd")), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TIME_HHmm"), dt.toString(QStringLiteral("HHmm")), true);
                        // Changed: 19.11.2026 — Export AWM_TIME_HHmmss so the remote shell can expand
                        // ${AWM_TIME_HHmmss}. ss is the two-digit second.
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TIME_HHmmss"), dt.toString(QStringLiteral("HHmmss")), true);
                        // Changed: 19.11.2026 — AWM_DESIGN_TOP stays the VLNV name. AWM_TEST_BENCH is the selected bench.
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DESIGN_TOP"), designTopName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_OUTPUT_DIR"), outputDir, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_PRJ_VLNV_VENDOR"), props->Project_Default()->Vendor(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_BENCH"), testBenchName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_CASE"), tcName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("MAIN_APP"), QStringLiteral("AWorldMagic"), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_REGRESSION_LOG_PATH_FILE"), remoteLogPathFileName, true);
                        // Changed: 23.11.2026 — REPO_* follows tool-server.remote on the loaded item.
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_AWM"), projectAwm->Dir(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_SIM"), projectSim->Dir(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_TOOL"), projectTool->Dir(), true);
                        // Changed: 19.11.2026 — Export REPO_DESIGN so the remote regression shell can expand the design repo path.
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_DESIGN"), projectDesign->Dir(), true);
                        fullCmd += sourceCmd;

                        _CommandList.append(QSharedPointer<Protocol::Command>(
                            new Protocol::Command(this->eWorkType(), fullCmd)));
                    }

                    Q_ASSERT(_CommandList.count() == _TcNameList.count());
                    Q_ASSERT(_LocalLogPathFileNameList.count() == _TcNameList.count());
                    Q_ASSERT(_RemoteLogPathFileNameList.count() == _TcNameList.count());
#endif
                }

                int make_run::GetParallelWorkerCount() const
                {
                    return _TcSlotCount * 2;
                }

                int make_run::GetRoundCount() const
                {
                    return _RoundCount;
                }

                int make_run::GetParallelWorkerCountForRound(int roundIdx) const
                {
                    const int totalTc = _TcNameList.count();
                    const int slotsPerRound = _TcSlotCount;
                    const int slotsThisRound = qMin(slotsPerRound, totalTc - roundIdx * slotsPerRound);
                    if (slotsThisRound <= 0) {
                        return 0;
                    }
                    return slotsThisRound * 2;
                }

                bool make_run::IsMonitorThread(int threadIndex) const
                {
                    return (threadIndex % 2) != 0;
                }

                int make_run::CommandIndex(int repeatIdx, int threadIndex) const
                {
                    return repeatIdx * _TcSlotCount + (threadIndex / 2);
                }

                QString make_run::LocalLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _LocalLogPathFileNameList.count()))
                    {
                        return QString();
                    }
                    return _LocalLogPathFileNameList.at(commandIndex);
                }

                QString make_run::RemoteLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _RemoteLogPathFileNameList.count()))
                    {
                        return QString();
                    }
                    return _RemoteLogPathFileNameList.at(commandIndex);
                }

                QSharedPointer<Protocol::Command> make_run::Command(int repeatIdx, int threadIndex)
                {
                    if (IsMonitorThread(threadIndex))
                    {
                        return QSharedPointer<Protocol::Command>();
                    }

                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _CommandList.count()))
                    {
                        return QSharedPointer<Protocol::Command>();
                    }
                    return _CommandList.at(commandIndex);
                }

                QString make_run::TcName(int repeatIdx, int threadIndex) const
                {
                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _TcNameList.count()))
                    {
                        Q_ASSERT(false);
                        return QString();
                    }
                    return _TcNameList.at(commandIndex);
                }

                bool make_run::ServiceOneThread(
                    QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
                {
                    if (IsMonitorThread(threadIndex))
                    {
                        int cmdRepeateIdx = repeatIdx;
                        int cmdThreadIdx = threadIndex - 1;
                        const QString tcName = this->TcName(cmdRepeateIdx, cmdThreadIdx);
                        const QString localLogPathFileName = this->LocalLogPathFileName(cmdRepeateIdx, cmdThreadIdx);

                        bool bret;
                        bret = ServiceMonitor(wire, repeatIdx, threadIndex - 1);
                        if (bret) {
                            
                            bool isPass = false;
                            QFile localLogFile(localLogPathFileName);
                            if (localLogFile.open(QIODevice::ReadOnly | QIODevice::Text))
                            {
                                QTextStream in(&localLogFile);
                                while (!in.atEnd()) {
                                    QString line = in.readLine();
                                    const QString trimmed = line.trimmed();

                                    // Changed: 13.09.2026 — VCS TB prints a lone "PASS" line
                                    // (not CM3 "Test Ended, PASS"). Exact trimmed match avoids
                                    // false hits such as "bypass".
                                    if (trimmed.compare(QStringLiteral("PASS"), Qt::CaseInsensitive) == 0
                                        || trimmed.contains(
                                            QStringLiteral("Test Ended, PASS"), Qt::CaseInsensitive))
                                    {
                                        isPass = true;
                                        break;
                                    }
                                }
                                localLogFile.close();
                            }

                            if (isPass) {

                                QString msg = QStringLiteral("[%1] Regression succeeded.").arg(tcName);
                                emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseRegression, ELogType::Info, msg);
                            }
                            else {
                                QString msg = QStringLiteral("[%1] Regression failed.").arg(tcName);
                                emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseRegression, ELogType::Error, msg);
                                _TotoalErrorCount++;
                            }

                            emit AwmSignal::GetInst()->signalSimulationTestCaseRegressionDone(tcName, localLogPathFileName);
                        }
                    }

                    QSharedPointer<Protocol::Command> command = Command(repeatIdx, threadIndex);
                    if (command.isNull())
                    {
                        return false;
                    }

                    QStringList resultList = ServiceCommand(wire, repeatIdx, threadIndex);
                    ParsingResult(resultList);
                    return true;
                }

                void make_run::ParsingResult(const QStringList& resultList)
                {
                    Q_UNUSED(resultList);
                }

                void make_run::PrintMonitorLogChunk(const QByteArray& chunk)
                {
                    QByteArray& pending = MonitorConsolePendingBuffer();
                    const QByteArray filtered = FilterMonitorConsoleChunk(pending, chunk);
                    if (!filtered.isEmpty())
                    {
                        AwmConsole::GetInst()->Print(filtered);
                    }
                }

                void make_run::FlushMonitorLogToConsole()
                {
                    QByteArray& pending = MonitorConsolePendingBuffer();
                    const QByteArray tail = FlushMonitorConsolePending(pending);
                    if (!tail.isEmpty())
                    {
                        AwmConsole::GetInst()->Print(tail);
                    }
                }

                //-----
                // Function: make_run::MonitorLogIndicatesFinished()
                // Date: 12.09.2026
                // script(1) appends "Script done on <timestamp>" when make awm_run ends.
                //-----
                bool make_run::MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const
                {
                    return filteredChunk.contains("Script done on");
                }

                void make_run::ServiceAllThreadFinished(int repeatIdx)
                {

                }

                void make_run::ServiceFinished()
                {
                    Base::ServiceFinished();

                    
                    QStringList msgList;
                    msgList.append(QStringLiteral("======== TestCase Regression Done ========"));
                    msgList.append(QStringLiteral("  Summary: %1 error(s) in total.")
                        .arg(_TotoalErrorCount));
                    emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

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
