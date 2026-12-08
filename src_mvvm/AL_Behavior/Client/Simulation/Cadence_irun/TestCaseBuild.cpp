#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/Simulation/Cadence_irun/TestCaseBuild.h>
#include <AL_Behavior/Client/Protocol/Command.h>
#include <AL_Behavior/Client/Protocol/FileUploader.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {

                //-----
                // Function: TestCaseBuild::TestCaseBuild()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Cadence_irun::Base.
                //-----
                TestCaseBuild::TestCaseBuild(
                    const QString& srvAddr,
                    int srvPortNum,
                    const QStringList& tcNameList,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                    : Base(EWorkType::Simulation_TestCaseBuild, srvAddr, srvPortNum, toolServer)
                    ,_TcNameList(tcNameList)
                {
                    _ErrorCount.resize(_TcNameList.count());

                    _ParallelWorkerCount = qMin(_TcNameList.count(), this->GetParallelMaxWorkerCount());
                    Q_ASSERT(_ParallelWorkerCount > 0);
                    _RoundCount = (_TcNameList.count() + _ParallelWorkerCount - 1) / _ParallelWorkerCount;
                }

                TestCaseBuild::~TestCaseBuild()
                {
            
                }

                int TestCaseBuild::GetParallelWorkerCount() const
                {
                    return _ParallelWorkerCount;
                }

                int TestCaseBuild::GetRoundCount() const
                {
                    return _RoundCount;
                }

                int TestCaseBuild::GetParallelWorkerCountForRound(int roundIdx) const
                {
                    const int maxW = GetParallelWorkerCount();
                    const int total = _TcNameList.count();
                    const int start = roundIdx * maxW;
                    const int remaining = total - start;
                    if (remaining <= 0) {
                        return 0;
                    }
                    return qMin(maxW, remaining);
                }

                void TestCaseBuild::ServicePrepare()
                {
                    Base::ServicePrepare();

                    QStringList msgList;
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_TestCaseBuild, ELogType::Seperator, msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral("=================================================="));
                    msgList.append(QStringLiteral("Starting Build now: %1 test case(s).").arg(_TcNameList.count()));
                    msgList.append(QStringLiteral("=================================================="));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msgList);
                }
        
                void TestCaseBuild::ServiceFinished()
                {
                    int totalErrors = 0;
                    const int n = _ErrorCount.size(); 
                    for (int i = 0; i < n; ++i)
                        totalErrors += _ErrorCount[i];

                    QStringList msgList;
                    msgList.append(QStringLiteral("======== All TestCase Build Done ========"));
                    msgList.append(QStringLiteral("  Summary: %1 case(s), %2 error(s) in total.")
                        .arg(n)
                        .arg(totalErrors));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_TestCaseBuild, ELogType::Seperator, msgList);

                    emit AwmSignal::GetInst()->signalMenuActionChecked(EMainMenu::Simulation_Select_Build_TestCase);

                    Base::ServiceFinished();
                }

                bool TestCaseBuild::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
                {
                    if (threadIndex < 0 || threadIndex >= _TcNameList.size())
                        return false;

                    const QString tcName = _TcNameList.at(threadIndex);
                    const int total = _TcNameList.size();

                    QDateTime compileStartTime = QDateTime::currentDateTime();

                    //QStringList resultList;
                    //resultList.append(QStringLiteral(""));
                    //resultList.append(QStringLiteral("========== [TestCase Build] %1 (%2/%3) ==========")
                    //    .arg(tcName).arg(threadIndex + 1).arg(total));
                    //resultList.append(QStringLiteral(""));

                    QString cmd0 = "source " + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_simulation__testcasebuild_config();
                    QString cmd1 = "cd " + AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testcase(tcName);
                    QString cmd2 = QStringLiteral("mkdir -p %1").arg(AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke(tcName));

                    //2>&1 = redirect FileDesc 2(stderr) to 1(stdout)
                    QString cmd3 = QStringLiteral("make > %1 2>&1").arg(AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke_tcname__log(tcName));
                    QString cmd = cmd0 + ";" + cmd1 + ";" + cmd2 + ";" + cmd3;

                    QScopedPointer<Protocol::Command> command(new Protocol::Command(this->eWorkType(), cmd));
                    QStringList respList = command->Run(wire);
                    //QStringList respList = this->Proc_Command(socket, cmd);
        #ifdef _DEBUG
                    for (auto resp : respList) {
                        ALOGD(resp);
                    }
        #endif

                    QDateTime compileEndTime = QDateTime::currentDateTime();
                    //resultList.append(QStringLiteral("  Start : %1").arg(compileStartTime.toString("yyyy-MM-dd hh:mm:ss")));
                    //resultList.append(QStringLiteral("  End   : %1").arg(compileEndTime.toString("yyyy-MM-dd hh:mm:ss")));
                    //emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("TestCase Build Done: %1").arg(tcName));
                    //for (auto s : resultList) {
                      //  ALOGD(s);
                    //}
                    QScopedPointer<Protocol::FileDownloader> fileDonwloaderTcNameLog(new Protocol::FileDownloader( 
                        this->eWorkType(), 
                        AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke_tcname__log(tcName),
                        AwmProperties::Inst()->Project_Default_awm()->simulation_output_irun_regress_smoke_tcname__log(tcName)));
                    fileDonwloaderTcNameLog->Run(wire);
                    //Proc_FileDownload(socket,
                    //    AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke_tcname__log(tcName),
                    //    AwmProperties::Inst()->Project_Default_simulation_output_irun_regress_smoke_tcname__log(tcName));

                    const QString localLogPath =
                        AwmProperties::Inst()->Project_Default_awm()->simulation_output_irun_regress_smoke_tcname__log(tcName);

                    QStringList existingLogLines;
                    int errorLineCount = 0;
                    QFile localLogFile(localLogPath);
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


                    //download 'main.hex'
                    QScopedPointer<Protocol::FileDownloader> fileDonwloaderMainHex(new Protocol::FileDownloader( 
                         this->eWorkType(), 
                         AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testcase(tcName) + "/main.hex",
                         AwmProperties::Inst()->Project_Default_awm()->simulation_output_irun_regress_smoke(tcName) + "/main.hex"));
                    fileDonwloaderMainHex->Run(wire);

                    //Proc_FileDownload(socket,
                    //    AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testcase(tcName) + "/main.hex",
                    //    AwmProperties::Inst()->Project_Default_simulation_output_irun_regress_smoke(tcName) + "/main.hex"
                    //);

                    //download 'main.lst'
                    QScopedPointer<Protocol::FileDownloader> fileDonwloaderMainList(new Protocol::FileDownloader(
                        this->eWorkType(),
                        AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testcase(tcName) + "/main.lst",
                        AwmProperties::Inst()->Project_Default_awm()->simulation_output_irun_regress_smoke(tcName) + "/main.lst"));
                    fileDonwloaderMainList->Run(wire);
                    //Proc_FileDownload(socket,
                    //    AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testcase(tcName) + "/main.lst",
                    //    AwmProperties::Inst()->Project_Default_simulation_output_irun_regress_smoke(tcName) + "/main.lst"
                    //);

                    emit AwmSignal::GetInst()->signalSimulationTestCaseBuildDone(tcName, AwmProperties::Inst()->Project_Default_awm()->simulation_output_irun_regress_smoke_tcname__log(tcName));

                    _ErrorCount[threadIndex] = errorLineCount;

                    return (errorLineCount == 0);
                }
        
            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
