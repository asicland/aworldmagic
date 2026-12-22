#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXAct.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActFList.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            IPXAct::IPXAct(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("ipxact", "IPXACT related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;
            }

            //-----
            // Function: IPXAct::Help()
            // Changed: 17.12.2026 — Drop curdesign. It is the top-level curdesign command.
            //-----
            QString IPXAct::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.
                // Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
                return QStringLiteral(
                    "Usage:\n"
                    "  ipxact flist\n"
                    "\n"
                    "IP-XACT related command set.\n"
                    "Type \"help ipxact SUBCOMMAND\" for details.\n");
            }

            //-----
            // Function: IPXAct::CmdProc()
            // Changed: 17.12.2026 — curdesign is no longer dispatched. Tell the caller to use curdesign.
            //-----
            QSharedPointer<ResponseR> IPXAct::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | IPXAct | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (argc >= 2)
                {
                    QString commandType = QString::fromUtf8(argv[1]);

                    if (commandType == "help" || commandType == "?")
                    {
                        if (argc >= 3)
                        {
                            QString subCommandType = QString::fromUtf8(argv[2]);

                            if (subCommandType == "flist")
                            {
                                QSharedPointer<IPXActCommand::IPXActFList> cmd = QSharedPointer<IPXActCommand::IPXActFList>::create(_TCL_Interp, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd->Help();
                            }
                            else if (subCommandType == "curdesign")
                            {
                                // Changed: 17.12.2026 — curdesign moved to the top-level command.
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | IPXAct | Command error.\n"
                                    "    : curdesign is a top-level command.\n"
                                    "    : Type \"help curdesign\" or \"? curdesign\" to get command information.");
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | IPXAct | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help ipxact\" or \"? ipxact\" to get command information.").arg(subCommandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "flist")
                    {
                        QSharedPointer<IPXActCommand::IPXActFList> cmd = QSharedPointer<IPXActCommand::IPXActFList>::create(_TCL_Interp, _ModelMain);
                        _Result = cmd->Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "curdesign")
                    {
                        // Changed: 17.12.2026 — curdesign moved to the top-level command.
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | IPXAct | Command error.\n"
                            "    : curdesign is a top-level command.\n"
                            "    : Type \"curdesign ...\" or \"help curdesign\".");
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | IPXAct | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help ipxact\" or \"? ipxact\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | IPXAct | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help ipxact\" or \"? ipxact\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void IPXAct::CmdDeleteProc()
            {
            }
        }
    }
}
