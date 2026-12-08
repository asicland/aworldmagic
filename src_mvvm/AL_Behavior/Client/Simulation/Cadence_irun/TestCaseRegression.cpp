#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/Simulation/Cadence_irun/TestCaseRegression.h>

#include <AL_Behavior/Client/Protocol/Command.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

#include <AL_Behavior/Factory.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {

                //-----
                // Function: TestCaseRegression::TestCaseRegression()
                // Changed: 30.11.2026 — Forward the loaded tool-server item.
                //-----
                TestCaseRegression::TestCaseRegression(const QString& srvAddr, int srvPortNum,
                    const QStringList& tcNameList,
                    const VLNV& designVlnv,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer) :
                    TestCaseRegression(srvAddr, srvPortNum, tcNameList, /*cov enable*/true, QStringLiteral("func"), designVlnv, toolServer)
                {

                }

                //-----
                // Function: TestCaseRegression::TestCaseRegression()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Cadence_irun::Base.
                //-----
                TestCaseRegression::TestCaseRegression(const QString& srvAddr, int srvPortNum,
                    const QStringList& tcNameList,
                    bool covEnable,
                    const QString& tbName,
                    const VLNV& designVlnv,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer) :
                    Base(EWorkType::Simulation_TestCaseRegression, srvAddr, srvPortNum, toolServer)
                    , _TcNameList(tcNameList)
                    , _covEnable(covEnable)
                    , _tbName(tbName)
                    , _designVlnv(designVlnv)
                {
                    _platformName = _designVlnv.getName();
                    _platformName.replace(QStringLiteral("system"), QStringLiteral("platform"));

                    _CommandVecotr.resize(_TcNameList.count());
                    _FileDownloaderLogVector.resize(_TcNameList.count());
                    _IsServiceRunVector.resize(_TcNameList.count());
                    _IsServiceDoneVector.resize(_TcNameList.count());
                    _Result.resize(_TcNameList.count());

                    _ServiceDoneCount = 0;

                    for (int tcIdx = 0; tcIdx < _TcNameList.count(); tcIdx++) {

                        QSharedPointer<Protocol::Command> command;
                        QSharedPointer<Protocol::FileDownloader> fileDownloaderLog;
                        this->GenerateProtocol(_TcNameList[tcIdx], /*OUT*/command, /*OUT*/fileDownloaderLog);
                        _CommandVecotr[tcIdx] = command;
                        _FileDownloaderLogVector[tcIdx] = fileDownloaderLog;

                        _IsServiceRunVector[tcIdx] = false;
                        _IsServiceDoneVector[tcIdx] = false;
                        _Result[tcIdx] = EResult::None;
                    }


                    _ParallelWorkerCount = qMin(_TcNameList.count(), this->GetParallelMaxWorkerCount());
                    Q_ASSERT(_ParallelWorkerCount > 0);
                    _RoundCount = (_TcNameList.count() + _ParallelWorkerCount - 1) / _ParallelWorkerCount;
                }

                int TestCaseRegression::GetParallelWorkerCount() const
                {
                    return _ParallelWorkerCount;
                }

                int TestCaseRegression::GetRoundCount() const
                {
                    return _RoundCount;
                }

                int TestCaseRegression::GetParallelWorkerCountForRound(int roundIdx) const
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

                bool TestCaseRegression::IsNeedMonitor()
                {
                    return true;
                }

                void TestCaseRegression::ServicePrepare()
                {
                    Base::ServicePrepare();

                    QStringList msgList;
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_TestCaseRegression, ELogType::Seperator, msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral("=================================================="));
                    msgList.append(QStringLiteral("Starting Regression now: %1 test case(s).").arg(_TcNameList.count()));
                    msgList.append(QStringLiteral("=================================================="));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_TestCaseRegression, ELogType::Info, msgList);
                    emit AwmSignal::GetInst()->signalMenuActionChecked(EMainMenu::Simulation_Regression_Select_TestCase);
                }

                void TestCaseRegression::ServiceFinished()
                {
                    int totalErrors = 0;
                    int n = _Result.count();
                    for (int i = 0; i < n; ++i)
                        totalErrors += _Result[i] == EResult::Regression_Pass ? 0 : 1;

                    QList<AwmLog> msgList;

                    msgList.append(AwmLog(this->eWorkType(), ELogType::Info, QStringLiteral("-------------------------------------")));

                    for (int i = 0; i < n; ++i) {
                        ELogType logType;
                        QString resStr;
                        QString tcName = _TcNameList[i];
                        if(_Result[i] == EResult::Regression_Pass) {
                            resStr = QStringLiteral("Regression Pass");
                            logType = ELogType::Info;
                        }
                        else if (_Result[i] == EResult::Regression_Fail) {
                            resStr = QStringLiteral("Regression Fail");
                            logType = ELogType::Error;
                        }
                        else if (_Result[i] == EResult::Download_Fail) {
                            resStr = QStringLiteral("Download Fail");
                            logType = ELogType::Error;
                        }
                        else {
                            resStr = QStringLiteral("Unknown Error");
                            logType = ELogType::Error;
                        }
                        msgList.append(AwmLog(this->eWorkType(), logType, QStringLiteral("[%3/%4 %1] %2").arg(tcName).arg(resStr).arg(i).arg(n)));
                    }

                    msgList.append(AwmLog(this->eWorkType(), ELogType::Info, QStringLiteral("======== All TestCase Regression Done ========")));
                    msgList.append(AwmLog(this->eWorkType(), ELogType::Info, QStringLiteral("  Summary: %1 case(s), %2 error(s) in total.")
                        .arg(n)
                        .arg(totalErrors)));

                    msgList.append(AwmLog(this->eWorkType()));
                    msgList.append(AwmLog(this->eWorkType()));
                    msgList.append(AwmLog(this->eWorkType()));

                    emit AwmSignal::GetInst()->signalLogWork(msgList);

                    Base::ServiceFinished();
                }

                QString TestCaseRegression::testCaseNC(const QString& tcName) const
                {
                    AwmProperties* props = AwmProperties::Inst();
                    if (!props)
                        return QString();

                    QString memCodePath = props->RemoteProject_Default_awm()->simulation_testcase(tcName) + QStringLiteral("/main.hex");
                    QString extraParams;
                    if (tcName == QStringLiteral("test_top_gpio0_reset"))
                        extraParams = QStringLiteral(" +gpio_reset");
                    else if (tcName == QStringLiteral("test_top_gpio0_input"))
                        extraParams = QStringLiteral(" +gpio_input_intr");
                    else if (tcName == QStringLiteral("test_top_gpio0_output"))
                        extraParams = QStringLiteral(" +gpio_output_toggle");

                    return QStringLiteral("+MEM_CODE=%1%2").arg(memCodePath, extraParams);
                }

                QStringList TestCaseRegression::readLogLinesRun(const QString& localLogPath) const
                {
                    QStringList lineList;
                    const int maxErrCount = 30;
                    const int maxWarnCount = 30;

                    QFile f(localLogPath);
                    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
                        return lineList;

                    QStringList allLines;
                    QTextStream in(&f);
                    while (!in.atEnd())
                        allLines.append(in.readLine());
                    f.close();

                    const int lineCount = allLines.size();
                    int errCnt = 0;
                    int warnCnt = 0;

                    for (int lineIdx = 0; lineIdx < allLines.size(); ++lineIdx)
                    {
                        const QString& s = allLines.at(lineIdx);

                        if (s.startsWith(QStringLiteral("ncvlog: *W")))
                        {
                            if (warnCnt < maxWarnCount)
                                lineList.append(s);
                            ++warnCnt;
                        }
                        else if (s.startsWith(QStringLiteral("ncvlog: *E")))
                        {
                            if (errCnt < maxErrCount)
                                lineList.append(s);
                            ++errCnt;
                        }
                        else if (s.startsWith(QStringLiteral("ncelab: *W")))
                        {
                            if (warnCnt < maxWarnCount)
                                lineList.append(s);
                            ++warnCnt;
                        }
                        else if (s.startsWith(QStringLiteral("ncelab: *E")))
                        {
                            if (errCnt < maxErrCount)
                                lineList.append(s);
                            ++errCnt;
                        }
                        else if (s.startsWith(QStringLiteral("irun: *W")))
                        {
                            if (warnCnt < maxWarnCount)
                                lineList.append(s);
                            ++warnCnt;
                        }
                        else if (s.startsWith(QStringLiteral("irun: *E")))
                        {
                            if (errCnt < maxErrCount)
                                lineList.append(s);
                            ++errCnt;
                        }
                        else if (s.startsWith(QStringLiteral("PASS")))
                        {
                            lineList.append(s);
                        }
                        else if (s.startsWith(QStringLiteral("FAIL")))
                        {
                            lineList.append(s);
                        }
                        else if (lineIdx > lineCount - 30)
                        {
                            lineList.append(s);
                        }
                    }

                    return lineList;
                }

                bool TestCaseRegression::IsPass(const QString& localLogPath) const
                {
                    QFile f(localLogPath);
                    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
                        return false;
                    const qint64 fileSize = f.size();
                    const qint64 tailBytes = 128 * 1024; // 128KB, enough for last 100 lines in typical logs
                    const qint64 readStart = qMax(0LL, fileSize - tailBytes);
                    f.seek(readStart);
                    if (readStart > 0)
                        f.readLine(); // discard partial line at boundary
                    QTextStream in(&f);
                    QStringList tailLines;
                    while (!in.atEnd())
                        tailLines.append(in.readLine());
                    f.close();

                    const int total = tailLines.count();
                    const int startIdx = qMax(0, total - 100);
                    for (int i = startIdx; i < total; ++i) {
                        const QString& line = tailLines[i];
                        QString onlyAlpha;
                        for (const QChar& c : line) {
                            if (c.isLetter())
                                onlyAlpha.append(c);
                        }
                        if (onlyAlpha == QStringLiteral("PASS"))
                            return true;
                    }
                    return false;
                }

                bool TestCaseRegression::GenerateProtocol(QString tcName,
                    /*OUT*/QSharedPointer<Protocol::Command>& irunCommand,
                    /*OUT*/QSharedPointer<Protocol::FileDownloader>& fileDownloaderLog)
                {
                    QString remoteTcResultPath = AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke(tcName);
                    QString remoteTbDir = AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testbench();
                    QString localTcResultPath = AwmProperties::Inst()->Project_Default_awm()->simulation_output_irun_regress_smoke(tcName);

                    QString historyFilename = QStringLiteral("grun_%1.history").arg(tcName);
                    QString logFilename = QStringLiteral("grun_%1.log").arg(tcName);
                    QString remoteHistory = remoteTcResultPath + QStringLiteral("/") + historyFilename;
                    QString remoteLog = remoteTcResultPath + QStringLiteral("/") + logFilename;
                    QString localHistory = localTcResultPath + QStringLiteral("/") + historyFilename;
                    QString localLog = localTcResultPath + QStringLiteral("/") + logFilename;

                    QDir().mkpath(localTcResultPath);
                    if (QFile::exists(localLog)) {
                        QFile::remove(localLog);
                    }

                    QString ncArg = testCaseNC(tcName);
                    if (ncArg.isEmpty())
                        return false;

                    QString irunCmd = QStringLiteral("irun -64bit -licqueue -mess -access +rw -timescale '1ns/1ps' -sv -l grun_%1.log -notimingcheck ")
                        .arg(tcName);
                    //irunCmd += QStringLiteral("-vlog_ext .v -vlog_ext .vh -vlog_ext .svh -vlog_ext .vp -vlog_ext .sv -vlog_ext .svp ");
                    irunCmd += QStringLiteral("-nclibdirname %1/%2 -r %2_TB -snapshot %2_TB ")
                        .arg(remoteTbDir, _tbName);
                    irunCmd += ncArg;
                    if (_covEnable)
                    {
                        QString covWorkDir = AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke() + QStringLiteral("/dv/coverage/cov_work");
                        irunCmd += QStringLiteral(" -covdut %1 -coverage T -covworkdir %2 -covscope scope -covtest %3 -covoverwrite ")
                            .arg(_platformName, covWorkDir, tcName);
                    }

                    QString cmdMakeDir = QStringLiteral("mkdir -p ") + remoteTcResultPath;
                    QString cmdSource = QStringLiteral("source ") + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_simulation__testcaseregression_config();
                    QString cmdCd = QStringLiteral("cd ") + remoteTcResultPath;
                    QString cmdRmLog = QStringLiteral("rm ") + remoteLog;
                    QString fullCmd = cmdMakeDir + QStringLiteral(";")
                        + cmdSource + QStringLiteral(";")
                        + cmdCd + QStringLiteral(";")
                        + cmdRmLog + QStringLiteral(";")
                        + irunCmd + QStringLiteral(" > %1/cmdres.log").arg(remoteTcResultPath);


                    QSharedPointer<Protocol::Command> command(new Protocol::Command(this->eWorkType(), fullCmd));
                    irunCommand = command;

                    QSharedPointer<Protocol::FileDownloader> fileDownloaderLogImpl(new Protocol::FileDownloader(this->eWorkType(), remoteLog, localLog));
                    fileDownloaderLog = fileDownloaderLogImpl;

                    return true;
                }

                bool TestCaseRegression::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
                {
                    int tcIdx = repeatIdx * _ParallelWorkerCount + threadIndex;
                    if (tcIdx >= _TcNameList.count()) {
                        return true;
                    }

                    QString msg;
                    const QString tcName = _TcNameList.at(tcIdx);

                    msg = QStringLiteral("[%1] Regression Start ...").arg(tcName);
                    emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Info, msg);

                    auto command = _CommandVecotr[threadIndex];
                    Q_ASSERT(command != nullptr);
                    command->Run(wire);

                    msg = QStringLiteral("[%1] Regression Done").arg(tcName);
                    emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Info, msg);

            
                    auto fileDownloaderLog = _FileDownloaderLogVector[tcIdx];
                    Q_ASSERT(fileDownloaderLog != nullptr);
                    bool isDn = fileDownloaderLog->Run(wire);
                    if (isDn) {

                        bool isPass = this->IsPass(fileDownloaderLog->LocalPathFileName());

                        if (isPass) {
                            emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Info, QStringLiteral("[%1] Regression PASS").arg(tcName));
                            _Result[tcIdx] = EResult::Regression_Pass;
                        }
                        else {
                            emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Error, QStringLiteral("[%1] Regression FAIL").arg(tcName));
                            _Result[tcIdx] = EResult::Regression_Fail;
                        }
                    }
                    else {
                        emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Error, QStringLiteral("[%1] Log Download Fail ").arg(tcName));
                        _Result[tcIdx] = EResult::Download_Fail;
                    }
            
            
                    if (QFile::exists(fileDownloaderLog->LocalPathFileName())) {
                        emit AwmSignal::GetInst()->signalSimulationTestCaseRegressionDone(tcName, fileDownloaderLog->LocalPathFileName());
                    }


                    _ServiceDoneCount++;

                    return true;
                }
               
                
                bool TestCaseRegression::Monitor()
                {
                    int tcCount = _TcNameList.count();

                    while (true) {

                        QString unFinishTcNames = QStringLiteral("");
                        int doneCnt = 0;
                        int unDoneCnt = 0;
                        for (int tcIdx = 0; tcIdx < tcCount; tcIdx++) {
                    
                            auto command = _CommandVecotr[tcIdx];
                            Q_ASSERT(command != nullptr);
                            if (!command->IsFinish()) {
                                unFinishTcNames += QStringLiteral("%1 ").arg(_TcNameList[tcIdx]);
                                unDoneCnt++;
                            }
                            else {
                                doneCnt++;
                            }
                        }

                        if (doneCnt == tcCount) {
                            break;
                        }

                        QStringList msgList;

                        msgList.append(QStringLiteral("wait regression.. (%1/%2)%4 runingTc=[%3]").arg(doneCnt).arg(tcCount).arg(unFinishTcNames).arg(unDoneCnt));
                        msgList.append(QStringLiteral("To Break, press F10"));

                        emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

                        QThread::msleep(2000);
                    }

                    return true;
                }

                bool TestCaseRegression::Break()
                {
                    for (int tcIdx = 0; tcIdx < _TcNameList.count(); tcIdx++) {

                        auto command = _CommandVecotr[tcIdx];
                        if (command->IsValidLastPid() && !command->IsFinish()) {
                            // send 'pkill -P [PID]'
                            // Changed: 30.11.2026 — Pass the tool server stored on this client.
                            auto cliCmd = AL_Behavior::Client::Factory::KillAllChildProcess(
                                this->ServerAddr(),
                                this->ServerPortNum(),
                                this->eWorkType(),
                                command->GetLastPid(),
                                this->LoadedToolServer());
                            cliCmd->RunAsync();
                        }
                    }

                    return true;
                }

            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
