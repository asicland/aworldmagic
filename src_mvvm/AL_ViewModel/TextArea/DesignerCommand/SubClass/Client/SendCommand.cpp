#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/SendCommand.h>

namespace
{
    namespace Local
    {
        //-----
        // Function: Local::ToolServerEndpoint()
        // Changed: 30.11.2026 — Return the loaded item so SendCommand receives it.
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
                SendCommand::SendCommand()
                {
                }

                SendCommand::SendCommand(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString SendCommand::Help()
                {
                // Changed: 19.11.2026 — Usage names client cmd. The previous text was a copy of ipxact flist.
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  client cmd\n"
                        "\n"
                        "Send a remote command.\n");

                    return helpText;
                }

                QPair<int, QString> SendCommand::Execute(int argc, const char* argv[])
                {
                    Q_UNUSED(argc)
                    Q_UNUSED(argv)

                    int resultValue = TCL_OK;
                    QString resultText = "Done";

                    // Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
                    QString srvAddr;
                    int srvPortNum = 0;
                    // Changed: 30.11.2026 — Pass the loaded tool-server item into SendCommand.
                    const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
                        Local::ToolServerEndpoint(_ModelMain, &srvAddr, &srvPortNum);
                    
                    int dnTryCnt = 1;
                    int dnDoneCnt = 0;

                    
                    QString cmd ="ls /home";
                    QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SendCommand(srvAddr, srvPortNum, EWorkType::App, cmd, toolServer);
                    Q_ASSERT(behavior);
                    behavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
                    behavior->RunAsync();

                    return { resultValue, resultText };
                }
            }
        }
    }
}

