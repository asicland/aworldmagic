#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Synthesis/TestSynthesis.h>

#ifdef Q_OS_WIN
#include <windows.h>
#include <cstdio>
#endif

#if 0 //def _DEBUG

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Synthesis
            {
                namespace
                {
                    namespace Local
                    {
                        //-----
                        // Function: Local::ToolServerEndpoint()
                        // Changed: 30.11.2026 — Return the loaded item so clients receive it.
                        // Date: 27.11.2026
                        // Reads the loaded tool-server endpoint. A null project or item uses the soc_awm host.
                        //-----
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> ToolServerEndpoint(
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain,
                            QString* serverAddr,
                            int* serverPortNum)
                        {
                            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer;
                            if (!modelMain.isNull() && !modelMain->ModelProject().isNull())
                            {
                                toolServer = modelMain->ModelProject()->GetSimConfigToolServer();
                            }

                            if (toolServer.isNull())
                            {
                                *serverAddr = AwmConst::Inst()->GetRemoveServerAddr_soc_awm();
                                *serverPortNum = AwmConst::Inst()->GetRemoveServerPort_soc_awm();
                            }
                            else
                            {
                                // Changed: 27.11.2026 — Read ToolServer::RemoteServerAddr() and RemoteServerPortNum().
                                *serverAddr = toolServer->RemoteServerAddr();
                                *serverPortNum = toolServer->RemoteServerPortNum();
                            }

                            return toolServer;
                        }
                    }
                }

                TestSynthesis::TestSynthesis()
                {
                }

                TestSynthesis::TestSynthesis(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString TestSynthesis::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  ipxact flist\n"
                        "\n"
                        "File List (flist).\n");

                    return helpText;
                }

                //-----
                // Function: TestSynthesis::Execute()
                // Changed: 17.09.2026 — Test number via ArgParse -n= after verb test (startIndex=2).
                //-----
                QPair<int, QString> TestSynthesis::Execute(int argc, const char* argv[])
                {
                    int resultValue = TCL_OK;
                    QString resultText = "Synthesis Test";

                    int testNumber = 0;

                    // argv: [0]=syn [1]=test [-n=...]
                    if (argc >= 3) {
                        static QSet<QString> const allowedKeys = {
                            QStringLiteral("n"),
                        };
                        DashParseResult const dash =
                            ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                        if (!dash.Ok)
                        {
                            return {
                                TCL_ERROR,
                                QStringLiteral("[ ERROR ] | Synthesis Test | %1").arg(dash.Error)
                            };
                        }
                        const QString nToken = dash.Values.value(QStringLiteral("n")).trimmed();
                        if (!nToken.isEmpty())
                        {
                            bool ok = false;
                            testNumber = nToken.toInt(&ok);
                            if (!ok)
                            {
                                return {
                                    TCL_ERROR,
                                    QStringLiteral("[ ERROR ] | Synthesis Test | Argument error.\n"
                                        "    : -n= must be an integer (got \"%1\").").arg(nToken)
                                };
                            }
                        }
                    }
                    
#if 1
                    QFuture f = QtConcurrent::run([this](int testNumber) {

                        switch (testNumber) {

                        case 1:
                            this->Test_RUN__dc_shell_xg_t_1();
                            break;

                        case 2:
                            this->Test_RUN__dc_shell_xg_t_2();
                            break;

                        case 3:
                            this->Test_RUN__dc_shell_xg_t_3_analyze();
                            break;

                        case 4:
                            this->Test_RUN__4_WinConsol();
                            break;

                        default:
                            this->Test_RUN__dc_shell_xg_t();
                            break;
                        }
                        
                    }, testNumber);
#else

                    QThreadPool::start([this](int testNumber) {

                        switch (testNumber) {

                        case 1:
                            this->Test_RUN__dc_shell_xg_t_1();
                            break;

                        default:
                            this->Test_RUN__dc_shell_xg_t();
                            break;
                        }

                        }, testNumber);

#endif

                    return { resultValue, resultText };
                }

                void TestSynthesis::UploadConfig()
                {
#if 0
                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Keep the loaded tool-server item for the client.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);

                    //Upload Config
                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;
                    localPathFileNameList.append(AwmProperties::Inst()->Project_Default_sh_remote_synthesis__synopsys_config());
                    remotePathFileNameList.append(AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config());
                    QSharedPointer<AL_Interface::BehaviorClient> uploadBehavior = AL_Behavior::Client::Factory::FileUpload(
                        srvAddr, srvPortNum,
                        EWorkType::App,
                        localPathFileNameList,
                        remotePathFileNameList,
                        /* isPrintLog*/true,
                        toolServer
                    );
                    Q_ASSERT(uploadBehavior);
                    uploadBehavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    uploadBehavior->RunAsync();
                    while (!uploadBehavior->IsFinish()) {
                        QThread::msleep(100);
                    }
#else

                    this->UploadFile(AwmProperties::Inst()->Project_Default_awm()->sh_remote_synthesis__synopsys_config(),
                        AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config());
#endif
                }

                void TestSynthesis::UploadFile(const QString& localPathFileName, const QString& remotePathFileName)
                {
                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Keep the loaded tool-server item for the client.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);

                    //Upload Config
                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;
                    localPathFileNameList.append(localPathFileName);
                    remotePathFileNameList.append(remotePathFileName);
                    QSharedPointer<AL_Interface::BehaviorClient> uploadBehavior = AL_Behavior::Client::Factory::FileUpload(
                        srvAddr, srvPortNum,
                        EWorkType::App,
                        localPathFileNameList,
                        remotePathFileNameList,
                        /* isPrintLog*/true,
                        toolServer
                    );
                    Q_ASSERT(uploadBehavior);
                    uploadBehavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    uploadBehavior->RunAsync();
                    while (!uploadBehavior->IsFinish()) {
                        QThread::msleep(100);
                    }
                }

                void TestSynthesis::UploadConfigAndFile(const QString& localPathFileName, const QString& remotePathFileName)
                {
                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Keep the loaded tool-server item for the client.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);

                    //Upload Config
                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;
                    
                    localPathFileNameList.append(AwmProperties::Inst()->Project_Default_awm()->sh_remote_synthesis__synopsys_config());
                    localPathFileNameList.append(localPathFileName);
                    
                    remotePathFileNameList.append(AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config());
                    remotePathFileNameList.append(remotePathFileName);

                    QSharedPointer<AL_Interface::BehaviorClient> uploadBehavior = AL_Behavior::Client::Factory::FileUpload(
                        srvAddr, srvPortNum,
                        EWorkType::App,
                        localPathFileNameList,
                        remotePathFileNameList,
                        /* isPrintLog*/true,
                        toolServer
                    );
                    Q_ASSERT(uploadBehavior);
                    uploadBehavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    uploadBehavior->RunAsync();
                    while (!uploadBehavior->IsFinish()) {
                        QThread::msleep(100);
                    }
                }

                void TestSynthesis::UploadConfigAndFile(const QStringList& localPathFileNameList1, const QStringList& remotePathFileNameList1)
                {
                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Keep the loaded tool-server item for the client.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);

                    //Upload Config
                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;

                    localPathFileNameList.append(AwmProperties::Inst()->Project_Default_awm()->sh_remote_synthesis__synopsys_config());
                    localPathFileNameList.append(localPathFileNameList1);

                    remotePathFileNameList.append(AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config());
                    remotePathFileNameList.append(remotePathFileNameList1);

                    QSharedPointer<AL_Interface::BehaviorClient> uploadBehavior = AL_Behavior::Client::Factory::FileUpload(
                        srvAddr, srvPortNum,
                        EWorkType::App,
                        localPathFileNameList,
                        remotePathFileNameList,
                        /* isPrintLog*/true,
                        toolServer
                    );
                    Q_ASSERT(uploadBehavior);
                    uploadBehavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    uploadBehavior->RunAsync();
                    while (!uploadBehavior->IsFinish()) {
                        QThread::msleep(100);
                    }
                }

                void TestSynthesis::RunCommand(const QString& fullCmd)
                {
                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Keep the loaded tool-server item for the client.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);

                    QSharedPointer<AL_Interface::BehaviorClient> behaviorCommand = AL_Behavior::Client::Factory::SendCommand(srvAddr, srvPortNum, EWorkType::App, fullCmd, toolServer);
                    Q_ASSERT(behaviorCommand);
                    behaviorCommand->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    behaviorCommand->RunAsync();
                    while (!behaviorCommand->IsFinish()) {
                        QThread::msleep(100);
                    }
                }

                void TestSynthesis::RunCommand(const QString& fullCmd, QStringList& resultList)
                {
                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Keep the loaded tool-server item for the client.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);

                    QSharedPointer<AL_Interface::BehaviorClient> behaviorCommand = AL_Behavior::Client::Factory::SendCommand(srvAddr, srvPortNum, EWorkType::App, fullCmd, toolServer);
                    Q_ASSERT(behaviorCommand);
                    behaviorCommand->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    behaviorCommand->RunAsync();
                    while (!behaviorCommand->IsFinish()) {
                        QThread::msleep(100);
                    }
                    behaviorCommand->ResulutStringList(resultList);
                }

                void TestSynthesis::Test_RUN__dc_shell_xg_t()
                {
                    this->UploadConfig();

                    //Run Command 
                    QString cmdSource = QStringLiteral("source ") + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config();
                    QString cmdRun = "dc_shell-xg-t -help";
                    QString fullCmd = cmdSource + QStringLiteral(";")
                        + cmdRun;

                    this->RunCommand(fullCmd);
                }

                void TestSynthesis::Test_RUN__dc_shell_xg_t_1()
                {
                    QString localTCLPath = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagic/tools/cs/dc_main_tcl_emulator/tcl";
                    QString remoteTCLPath = "/home/awmroot/work/SYN/tcl";

                    QString remoteTCLPathFileName = remoteTCLPath + "/" +"mytest.tcl";

                    QStringList tclFileNames = {
                      "mytest.tcl",
                      "mylib_main.tcl",
                      "mylib_common.tcl",
                      "mylib_ROA_TOP.tcl",
                      "mylib_alcluart0100.tcl",
                      "mylib_alcluart0100_wrapper.tcl",
                    };

                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;

                    for(auto tclf : tclFileNames)
                    {
                        localPathFileNameList.append(localTCLPath + "/" + tclf);
                        remotePathFileNameList.append(remoteTCLPath + "/" + tclf);
                    }
                    //localPathFileNameList.append("C:/AsicLand/gitlab/al_sw_tools/AWorldMagic/tools/cs/dc_main_tcl_emulator/tcl/mytest.tcl");
                    //remotePathFileNameList.append(remoteTCLPathFileName);
                    //localPathFileNameList.append("C:/AsicLand/gitlab/al_sw_tools/AWorldMagic/tools/cs/dc_main_tcl_emulator/tcl/mylib_main.tcl");
                    //remotePathFileNameList.append(remoteTCLPath + "/" + "lib_main.tcl");
                    
                    this->UploadConfigAndFile(localPathFileNameList, remotePathFileNameList);

                    //Run Command 
                    QString cmdSource = QStringLiteral("source ") + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config();
                    QString cmdRun = QStringLiteral("dc_shell-xg-t -64 -f %1").arg(remoteTCLPathFileName);
                    QString fullCmd = cmdSource + QStringLiteral(";")
                        + cmdRun;

                    QStringList resultList;

                    this->RunCommand(fullCmd, resultList);

                    for (QString s : resultList) {
                        qDebug() << s;
                    }

                }


                void TestSynthesis::Test_RUN__dc_shell_xg_t_2()
                {
                    QString localTCLPath = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagic/tools/cs/dc_main_tcl_emulator/tcl";
                    QString remoteTCLPath = "/home/awmroot/work/SYN/tcl";
                    QString remoteTCLPathFileName = remoteTCLPath + "/" + "mytest-analyze.tcl";
                    QStringList tclFileNames = {
                      "mytest-analyze.tcl",
                      "mylib_main.tcl",
                      "mylib_common.tcl",
                      "mylib_ROA_TOP.tcl",
                      "mylib_alcluart0100.tcl",
                      "mylib_alcluart0100_wrapper.tcl",
                    };

                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;

                    for (auto tclf : tclFileNames)
                    {
                        localPathFileNameList.append(localTCLPath + "/" + tclf);
                        remotePathFileNameList.append(remoteTCLPath + "/" + tclf);
                    }
                    this->UploadConfigAndFile(localPathFileNameList, remotePathFileNameList);

                    //Run Command 
                    QString cmdSource = QStringLiteral("source ") + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__synopsys_config();
                    QString cmdRun = QStringLiteral("dc_shell-xg-t -64 -f %1").arg(remoteTCLPathFileName);
                    QString fullCmd = cmdSource + QStringLiteral(";")
                        + cmdRun;

                    QStringList resultList;

                    this->RunCommand(fullCmd, resultList);

                    for (QString s : resultList) {
                        qDebug() << s;
                    }

                }

                void TestSynthesis::Test_RUN__dc_shell_xg_t_3_analyze()
                {
                    QStringList localPathFileNameList;
                    QStringList remotePathFileNameList;
                    
                    //analyze.config
                    localPathFileNameList.append(AwmProperties::Inst()->Project_Default_awm()->sh_remote_synthesis__analyze_config());
                    remotePathFileNameList.append(AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__analyze_config());

                    //analyze.tcl
                    localPathFileNameList.append(AwmProperties::Inst()->Project_Default_awm()->sh_remote_synthesis__analyze_tcl());
                    remotePathFileNameList.append(AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__analyze_tcl());

                    //system_rtl.f
                    localPathFileNameList.append(AwmProperties::Inst()->Project_Default_awm()->simulation_testbench__system_rtl_f());
                    remotePathFileNameList.append(AwmProperties::Inst()->RemoteProject_Default_awm()->simulation_testbench__system_rtl_f());

                    
                    this->UploadConfigAndFile(localPathFileNameList, remotePathFileNameList);

                    //Run Command 
                    QString cmdSource = QStringLiteral("source ") + AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__analyze_config();
                    QString cmdMkdir = QStringLiteral("mkdir -p /home/awmroot/work/DCSHELL");
                    QString cmdCD = QStringLiteral("cd /home/awmroot/work/DCSHELL");
                    QString cmdRun = QStringLiteral("dc_shell-xg-t -64 -f %1").arg(AwmProperties::Inst()->RemoteProject_Default_awm()->sh_remote_synthesis__analyze_tcl());
                    
                    QString fullCmd = cmdSource + QStringLiteral(";")
                        + cmdMkdir + QStringLiteral(";")
                        + cmdCD + QStringLiteral(";")
                        + cmdRun;

                    QStringList resultList;

                    this->RunCommand(fullCmd, resultList);

                    for (QString s : resultList) {
                        qDebug() << s;
                    }

                }

                static void WriteToAllocatedConsole(const QString& msg)
                {
#ifdef Q_OS_WIN
                    const HANDLE h = CreateFileW(L"CONOUT$", GENERIC_WRITE, FILE_SHARE_WRITE,
                        nullptr, OPEN_EXISTING, 0, nullptr);
                    if (h == INVALID_HANDLE_VALUE)
                        return;
                    const std::wstring w = msg.toStdWString();
                    DWORD written = 0;
                    WriteConsoleW(h, w.data(), static_cast<DWORD>(w.size()), &written, nullptr);
                    CloseHandle(h);
#endif
                }

                void TestSynthesis::Test_RUN__4_WinConsol()
                {
#ifdef Q_OS_WIN
                    static bool consoleAttached = false;
                    if (!consoleAttached) {
                        if (AllocConsole()) {
                            WriteToAllocatedConsole("AAAAAAAAAAA");
                        }
                    }
#endif
                }

            } // end of 'namespace Synthesis'
        } // end of 'namespace DesignerCommand'
    } // end of 'namespace TextArea'
} // end of 'namespace AL_ViewModel'

#endif  // end of '#ifdef _DEBUG'

