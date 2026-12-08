#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Utils/String/Sh.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/Make/sim/make_tc.h>
#include <AL_Sim/Header.h>

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::ExpandTcBuildLogPath()
        // Date: 17.11.2026
        // Replaces ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} left in tc_build_log_path
        // after REPO_AWM resolution. An empty template stays empty.
        //-----
        QString ExpandTcBuildLogPath(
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
        namespace Make
        {
            namespace sim
            {

                //-----
                // Function: make_tc::make_tc()
                // Changed: 08.12.2026 — Delete each local test-case build log before the
                // command list is built, so the monitor does not read a previous run.
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Make::sim::Base.
                //-----
                //-----
                // Function: make_tc::make_tc()
                // Changed: 23.11.2026 — Take the loaded tool-server item. Output and REPO_*
                // use Project_Default_*. A null item leaves the command list empty.
                // Changed: 19.11.2026 — Also export AWM_TIME_HHmmss. ss is the two-digit second.
                // Changed: 18.11.2026 — dt is exported as AWM_DATE_MMDD and AWM_TIME_HHmm.
                // Getters leave those tokens. This function still fills test-bench and test-case.
                // Changed: 18.11.2026 — Pass dt into TestCase getters so date and time
                // tokens share one clock. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay here.
                // Changed: 17.11.2026 — Take the shared test_case item. Each test case
                // sources tc_build.sh and monitors its expanded log file. A null item
                // leaves the command list empty.
                //-----
                make_tc::make_tc(
                    const QString& srvAddr,
                    int srvPortNum,
                    const VLNV& simulVlnv,
                    const QStringList& tcNameList,
                    QSharedPointer<AL_Sim::Config::Item::TestCase> testCase,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                    const QDateTime& dt)
                    : Base(srvAddr, srvPortNum, simulVlnv, EWorkType::Simulation_TestCaseBuild, toolServer)
                    , _TcNameList(tcNameList)
                {
                    // Changed: 23.11.2026 — A null tool-server item leaves the command list empty.
                    // Changed: 17.11.2026 — A null item leaves the command list empty.
                    // Otherwise each test case sources tc_build.sh with expanded log paths.
                    if (testCase.isNull() || toolServer.isNull())
                    {
                        return;
                    }

                    Q_ASSERT_X(tcNameList.count() > 0,
                        "Make::sim::make_tc::make_tc",
                        "tcNameList.count is larger than ZERO");

                    _TcSlotCount = qMin(_TcNameList.count(), this->GetParallelMaxWorkerCount() / 2);
                    Q_ASSERT(_TcSlotCount > 0);
                    _RoundCount = (_TcNameList.count() + _TcSlotCount - 1) / _TcSlotCount;

                    AwmProperties* props = AwmProperties::Inst();
                    // Selected project trees for AWM_OUTPUT_DIR, REPO_AWM, and REPO_SIM. Added: 23.11.2026
                    const QSharedPointer<AL_Comm::Props::Project::Default_awm const> projectAwm = toolServer->Project_Default_awm();
                    const QSharedPointer<AL_Comm::Props::Project::Default_sim const> projectSim = toolServer->Project_Default_sim();
                    const QSharedPointer<AL_Comm::Props::Project::Default_design const> projectDesign = toolServer->Project_Default_design();
                    const QSharedPointer<AL_Comm::Props::Project::Default_tool const> projectTool = toolServer->Project_Default_tool();
                    if (props == nullptr || projectAwm.isNull() || projectSim.isNull() || projectDesign.isNull() || projectTool.isNull())
                    {
                        return;
                    }

                    const QString testBenchName = simulVlnv.getName();
                    // Changed: 27.11.2026 — Shell run text follows ToolServer::ShellOs(). Local_Win is Windows.
                    // Changed: 23.11.2026 — Shell run text follows the tool-server OS.
                    // Changed: 18.11.2026 — Getters leave date and time tokens. This still fills
                    // ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} in the log paths.
                    // Changed: 18.11.2026 — dt expands ${AWM_DATE_*} and ${AWM_TIME_*} before
                    // ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} are filled.
                    const EOS toolOs = toolServer->ShellOs();
                    const QString sourceCmd = AL_Comm::Utils::String::Sh::GenRunShCommand(
                        toolOs, testCase->GetTcBuildShRemotePathFileName());
                    // Changed: 23.11.2026 — Output dir follows tool-server.remote on the loaded item.
                    const QString outputDir = projectAwm->simulation_output();

                    for (const QString& tcName : tcNameList)
                    {
                        const QString remoteLogPath = Local::ExpandTcBuildLogPath(
                            testCase->GetTcBuildLogRemotePath(),
                            testBenchName,
                            tcName);
                        const QString remoteLogPathFileName = Local::ExpandTcBuildLogPath(
                            testCase->GetTcBuildLogRemotePathFileName(),
                            testBenchName,
                            tcName);
                        const QString localLogPathFileName = Local::ExpandTcBuildLogPath(
                            testCase->GetTcBuildLogLocalPathFileName(),
                            testBenchName,
                            tcName);
                        // Changed: 08.12.2026 — Remove the previous local log. An empty path is skipped.
                        if (!localLogPathFileName.isEmpty())
                        {
                            QFile::remove(localLogPathFileName);
                        }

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
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_DESIGN_TOP"), testBenchName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_PRJ_VLNV_VENDOR"), props->Project_Default()->Vendor(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_BENCH"), testBenchName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_CASE"), tcName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TEST_TIME"), QStringLiteral("latest"), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_OUTPUT_DIR"), outputDir, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TC_BUILD_LOG_PATH"), remoteLogPath, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TC_BUILD_LOG_PATH_FILE"), remoteLogPathFileName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("AWM_TC_BUILD_LOG_FILE"), remoteLogPathFileName, true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("MAIN_APP"), QStringLiteral("AWorldMagic"), true);
                        // Changed: 23.11.2026 — REPO_* follows tool-server.remote on the loaded item.
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_AWM"), projectAwm->Dir(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_SIM"), projectSim->Dir(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_DESIGN"), projectDesign->Dir(), true);
                        fullCmd += AL_Comm::Utils::String::Sh::GenExportString(toolOs, QStringLiteral("REPO_TOOL"), projectTool->Dir(), true);
                        fullCmd += sourceCmd;

                        _CommandList.append(QSharedPointer<Protocol::Command>(
                            new Protocol::Command(this->eWorkType(), fullCmd)));
                    }

                    Q_ASSERT(_CommandList.count() == _TcNameList.count());
                    Q_ASSERT(_LocalLogPathFileNameList.count() == _TcNameList.count());
                    Q_ASSERT(_RemoteLogPathFileNameList.count() == _TcNameList.count());
                }

                int make_tc::GetParallelWorkerCount() const
                {
                    return _TcSlotCount * 2;
                }

                int make_tc::GetRoundCount() const
                {
                    return _RoundCount;
                }

                int make_tc::GetParallelWorkerCountForRound(int roundIdx) const
                {
                    const int totalTc = _TcNameList.count();
                    const int slotsPerRound = _TcSlotCount;
                    const int slotsThisRound = qMin(slotsPerRound, totalTc - roundIdx * slotsPerRound);
                    if (slotsThisRound <= 0) {
                        Q_ASSERT(false);
                        return 0;
                    }
                    return slotsThisRound * 2;
                }

                bool make_tc::IsMonitorThread(int threadIndex) const
                {
                    return (threadIndex % 2) != 0;
                }

                int make_tc::CommandIndex(int repeatIdx, int threadIndex) const
                {
                    return repeatIdx * _TcSlotCount + (threadIndex / 2);
                }

                QString make_tc::TcName(int repeatIdx, int threadIndex) const
                {
                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _LocalLogPathFileNameList.count()))
                    {
                        Q_ASSERT(false);
                        return QString();
                    }
                    return _TcNameList.at(commandIndex);
                }

                QString make_tc::LocalLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _LocalLogPathFileNameList.count()))
                    {
                        Q_ASSERT(false);
                        return QString();
                    }
                    return _LocalLogPathFileNameList.at(commandIndex);
                }

                QString make_tc::RemoteLogPathFileName(int repeatIdx, int threadIndex) const
                {
                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _RemoteLogPathFileNameList.count()))
                    {
                        Q_ASSERT(false);
                        return QString();
                    }
                    return _RemoteLogPathFileNameList.at(commandIndex);
                }

                QSharedPointer<Protocol::Command> make_tc::Command(int repeatIdx, int threadIndex)
                {
                    if (IsMonitorThread(threadIndex))
                    {
                        return QSharedPointer<Protocol::Command>();
                    }

                    const int commandIndex = CommandIndex(repeatIdx, threadIndex);
                    if ((commandIndex < 0) || (commandIndex >= _CommandList.count()))
                    {
                        Q_ASSERT(false);
                        return QSharedPointer<Protocol::Command>();
                    }
                    return _CommandList.at(commandIndex);
                }

                bool make_tc::ServiceOneThread(
                    QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
                {
                    bool bflag;

                    if (IsMonitorThread(threadIndex))
                    {
                        int cmdRepeateIdx = repeatIdx;
                        int cmdThreadIdx = threadIndex - 1;
                        const QString tcName = this->TcName(cmdRepeateIdx, cmdThreadIdx);
                        const QString localLogPathFileName = this->LocalLogPathFileName(cmdRepeateIdx, cmdThreadIdx);
                        QDateTime compileStartTime = QDateTime::currentDateTime();

                        bflag = ServiceMonitor(wire, cmdRepeateIdx, cmdThreadIdx);

                        QDateTime compileEndTime = QDateTime::currentDateTime();

                        if (bflag) {

                            QStringList existingLogLines;
                            int errorLineCount = 0;
                            QFile localLogFile(localLogPathFileName);
                            if (localLogFile.open(QIODevice::ReadOnly | QIODevice::Text))
                            {
                                QTextStream in(&localLogFile);
                                while (!in.atEnd()) {
                                    QString line = in.readLine();
                                    existingLogLines.append(line);
                                    if (line.contains(QStringLiteral("error:"), Qt::CaseInsensitive))
                                        errorLineCount++;
                                }
                                localLogFile.close();
                            }

                            if (errorLineCount > 0) {
                                QString msg = QStringLiteral("[%1] Build failed: %2 error(s).")
                                    .arg(tcName)
                                    .arg(errorLineCount);
                                emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Error, msg);

                                _TotoalErrorCount++;
                            }
                            else {
                                QString msg = QStringLiteral("[%1] Build succeeded.").arg(tcName);
                                emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
                            }
                            if (localLogFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
                            {
                                QTextStream out(&localLogFile);
                                out << "========== TestCase Compile ==========" << '\n';
                                out << QStringLiteral("TestCase : %1").arg(tcName) << '\n';
                                out << QStringLiteral("Start   : %1").arg(compileStartTime.toString("yyyy-MM-dd hh:mm:ss")) << '\n';
                                out << QStringLiteral("End     : %1").arg(compileEndTime.toString("yyyy-MM-dd hh:mm:ss")) << '\n';
                                out << "======================================" << '\n';
                                out << '\n';
                                for (const QString& line : existingLogLines) {
                                    out << line << '\n';
                                }
                                localLogFile.close();
                            }

                            emit AwmSignal::GetInst()->signalSimulationTestCaseBuildDone(tcName, localLogPathFileName);
                        }
                    }
                    else {

                        QSharedPointer<Protocol::Command> command = Command(repeatIdx, threadIndex);
                        Q_ASSERT(!command.isNull());
                        QStringList resultList = ServiceCommand(wire, repeatIdx, threadIndex);
                        ParsingResult(resultList);

                        bflag = true;
                    }

                    return bflag;
                }

                void make_tc::ParsingResult(const QStringList& resultList)
                {
                    Q_UNUSED(resultList);
                }

                void make_tc::PrintMonitorLogChunk(const QByteArray& chunk)
                {
                    if (!chunk.isEmpty())
                    {
                        AwmConsole::GetInst()->Print(chunk);
                    }
                }

                void make_tc::FlushMonitorLogToConsole()
                {
                    
                }

                //-----
                // Function: make_tc::MonitorLogIndicatesFinished()
                // Date: 12.09.2026
                // script(1) appends "Script done on <timestamp>" when make awm_tc ends.
                //-----
                bool make_tc::MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const
                {
                    return filteredChunk.contains("Script done on");
                }

                void make_tc::ServiceAllThreadFinished(int repeatIdx)
                {

                }

                void make_tc::ServiceFinished()
                {
                    Base::ServiceFinished();


                    QStringList msgList;
                    msgList.append(QStringLiteral("======== TestCase Build Done ========"));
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
