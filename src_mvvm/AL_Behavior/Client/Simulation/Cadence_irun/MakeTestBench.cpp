#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/Simulation/Cadence_irun/MakeTestBench.h>

#include <AL_Behavior/Client/Protocol/Command.h>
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
                // Function: MakeTestBench::MakeTestBench()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Cadence_irun::Base.
                //-----
                MakeTestBench::MakeTestBench(
                    const QString& srvAddr,
                    int srvPortNum,
                    const VLNV& designVlnv,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                    : Base(EWorkType::Simulation_MakeTestBench, srvAddr, srvPortNum, toolServer)
                    , _tbName("func")
                    , _covEnable(true)
                    , _designVlnv(designVlnv)
                {
                    _platformName = _designVlnv.getName();
                    _platformName.replace(QStringLiteral("system"), QStringLiteral("platform"));
                }

                //-----
                // Function: MakeTestBench::MakeTestBench()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Cadence_irun::Base.
                //-----
                MakeTestBench::MakeTestBench(
                    const QString& srvAddr,
                    int srvPortNum,
                    const QString& tbName,
                    bool covEnable,
                    const VLNV& designVlnv,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer) :
                    Base(EWorkType::Simulation_MakeTestBench, srvAddr, srvPortNum, toolServer)
                    , _tbName(tbName)
                    , _covEnable(covEnable)
                    , _designVlnv(designVlnv)
                {
                    _platformName = _designVlnv.getName();
                    _platformName.replace(QStringLiteral("system"), QStringLiteral("platform"));
                }

                void MakeTestBench::ServicePrepare()
                {
                    Base::ServicePrepare();

                    QStringList msgList;
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_MakeTestBench, ELogType::Seperator, msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral("=================================================="));
                    msgList.append(QStringLiteral("Starting Make TestBench"));
                    msgList.append(QStringLiteral("=================================================="));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_MakeTestBench, ELogType::Info, msgList);
                }

                void MakeTestBench::ServiceAllThreadFinished(int repeatIdx)
                {
                    QStringList msgList;
                    msgList.append(QStringLiteral("======== All TestCase Build Done ========"));
                    msgList.append(QStringLiteral("  Summary: %1 error(s) in total.")
                        .arg(_ErrorCount));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_MakeTestBench, ELogType::Info, msgList);

                    msgList.clear();
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    msgList.append(QStringLiteral(" "));
                    emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_MakeTestBench, ELogType::Seperator, msgList);

                    emit AwmSignal::GetInst()->signalMenuActionChecked(EMainMenu::Simulation_Make_TestBench);
                }

                bool MakeTestBench::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
                {
                    Q_UNUSED(threadIndex)

                    if (_tbName.isEmpty())
                        return false;

                    AwmProperties* props = AwmProperties::Inst();
                    if (!props)
                        return false;
                        
                    QString remoteResultDir = props->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke();
                    QString remoteTbDir = props->RemoteProject_Default_awm()->simulation_testbench();
            
                    QString historyFilename = QStringLiteral("maketb_%1.history").arg(_tbName);
                    QString logFilename = QStringLiteral("maketb_%1.log").arg(_tbName);
            
                    QString remoteHistory = remoteResultDir + QStringLiteral("/") + historyFilename;
                    QString remoteLog = remoteResultDir + QStringLiteral("/") + logFilename;
            
                    QString localResultDir = props->Project_Default_awm()->simulation_output_irun_regress_smoke();
                    QDir().mkpath(localResultDir);
                    QString localHistory = localResultDir + QStringLiteral("/") + historyFilename;
                    QString localLog = localResultDir + QStringLiteral("/") + logFilename;

                    QString cmd = QStringLiteral("");
                    cmd += QStringLiteral("mkdir -p ") + remoteResultDir + QStringLiteral(";");
                    //cmd += QStringLiteral("rm ") + remoteHistory + QStringLiteral(";");  //comment by hthwang 26/03/05  :  not need delete history file
                    cmd += QStringLiteral("rm ") + remoteLog;

                    QScopedPointer<Protocol::Command> commandMkDirAndRm(new Protocol::Command(this->eWorkType(), cmd));
                    commandMkDirAndRm->Run(wire);
                    //Proc_Command(socket, cmd);


                    QString irunCmd = QStringLiteral("irun -64bit -licqueue -mess -access +rw -timescale '1ns/1ps' -sv -l maketb_%1.log -elaborate -notimingcheck -allowredefinition ")
                        .arg(_tbName);
                    irunCmd += QStringLiteral("-f %1 ").arg(AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testbench__system_rtl_f());
                    //irunCmd += QStringLiteral("-vlog_ext .v -vlog_ext .vh -vlog_ext .svh -vlog_ext .vp -vlog_ext .sv -vlog_ext .svp ");
                    irunCmd += QStringLiteral("-nclibdirname %1/%2 -snapshot %2_TB ")
                        .arg(remoteTbDir, _tbName);
                    if (_covEnable)
                        irunCmd += QStringLiteral("-covdut %1 -coverage all -covoverwrite ").arg(_platformName);

                    QString cmd0 = "source " + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_simulation__maketestbench_config();
                    QString cmd1 = "cd " + remoteResultDir;
                    QString cmd2 = irunCmd + QStringLiteral(" > ") + AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_output_irun_regress_smoke() + QStringLiteral("/tbcmd.log");
                    QString fullCmd = cmd0 + ";" + cmd1 + ";" + cmd2;
                    //QString fullCmd = QStringLiteral("cd %1;%2").arg(remoteResultDir, irunCmd);
                    //emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Starting to make Test Bench"));
                    QScopedPointer<Protocol::Command> commandIRun(new Protocol::Command(this->eWorkType(), fullCmd));
                    commandIRun->Run(wire);
                    //resultList.append(Proc_Command(socket, fullCmd));
            

                    QScopedPointer<Protocol::FileDownloader> fileDonwloaderHistory(new Protocol::FileDownloader(this->eWorkType(), remoteHistory, localHistory));
                    fileDonwloaderHistory->Run(wire);
                    //Proc_FileDownload(socket, remoteHistory, localHistory);

                    QScopedPointer<Protocol::FileDownloader> fileDonwloaderLog(new Protocol::FileDownloader(this->eWorkType(), remoteLog, localLog));
                    fileDonwloaderLog->Run(wire);
                    //Proc_FileDownload(socket, remoteLog, localLog);

                    QStringList existingLogLines;
                    int errorLineCount = 0;
                    QFile localLogFile(localLog);
                    if (localLogFile.open(QIODevice::ReadOnly | QIODevice::Text))
                    {
                        QTextStream in(&localLogFile);
                        while (!in.atEnd()) {
                            QString line = in.readLine();
                            existingLogLines.append(line);
                            if (line.contains(QStringLiteral("*E,"), Qt::CaseInsensitive))
                                errorLineCount++;
                        }
                        localLogFile.close();
                    }
                    if (errorLineCount > 0) {
                        QString msg = QStringLiteral("Make TestBench failed: %1 error(s).")
                            .arg(errorLineCount);
                        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_MakeTestBench, ELogType::Error, msg);
                    }
                    else {
                        QString msg = QStringLiteral("Make TestBench succeeded.");
                        emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_MakeTestBench, ELogType::Info, msg);
                    }
                    _ErrorCount = errorLineCount;
            
                    //emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Simulation_MakeTestBench, ELogType::Info, resultList);
                    emit AwmSignal::GetInst()->signalSimulationMakeTestBenchDone(localLog);

                    return (_ErrorCount == 0);
                }

            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
