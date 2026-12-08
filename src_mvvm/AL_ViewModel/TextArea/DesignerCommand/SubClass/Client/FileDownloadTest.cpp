#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/FileDownloadTest.h>
#include <AL_Behavior/Factory.h>

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::ToolServerEndpoint()
        // Changed: 30.11.2026 — Return the loaded item so FileDownload receives it.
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

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                FileDownloadTest::FileDownloadTest()
                {
                }

                FileDownloadTest::FileDownloadTest(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString FileDownloadTest::Help()
                {
                // Changed: 19.11.2026 — Usage names client dntest. The previous text was a copy of ipxact flist.
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  client dntest\n"
                        "\n"
                        "File download test.\n");

                    return helpText;
                }

                QPair<int, QString> FileDownloadTest::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argc)
                    Q_UNUSED(argv)

                    int resultValue = TCL_OK;
                    QString resultText = "Done";

                    QFuture<void> future = QtConcurrent::run([this]() {

                        // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                        QString srvAddr;
                        int srvPortNum = 0;
                        // Changed: 30.11.2026 — Pass the loaded tool-server item into FileDownload.
                        const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                            Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);
                        //QString remotePathFileName = "/home/awmroot/work/meson-1.3.2.tar.gz";
                        QString remotePathFileName = "/home/awmroot/bin/AWorldMagic/Project/al00284/CM3_Sample11/simulation/output/irun_regress_smoke/top_gpio0_input/grun_top_gpio0_input.log";

                        QList<QSharedPointer<AL_Interface::BehaviorClient>> behaviorClientList;
                        
                        int dnTryCnt = 1;
                        int dnDoneCnt = 0;

                        for (int i = 0; i < dnTryCnt; i++) {
                            QString locaPathFileName = QStringLiteral("c:/work/awm%1.bin").arg(i);
                            QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::FileDownload(srvAddr, srvPortNum,
                                EWorkType::App,
                                remotePathFileName,
                                locaPathFileName,
                                toolServer
                                );
                            Q_ASSERT(behavior);
                            behavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                            behaviorClientList.append(behavior);
                            behavior->RunAsync();
                        }

                        while (1) {
                            dnDoneCnt = 0;
                            for (auto b : behaviorClientList) {
                                if (b->IsFinish()) {
                                    dnDoneCnt++;
                                }
                            }

                            if (dnDoneCnt == dnTryCnt) {
                                emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Info, "FileDownload Test Done");
                                break;
                            }
                        }

                    });

                    return { resultValue, resultText };
                }
            }
        }
    }
}

