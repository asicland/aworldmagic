#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/System/System.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/System/SystemUserID.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/System/SystemInfo.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            System::System(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("system", "System related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;
            }

            QString System::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.
                // Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
                return QStringLiteral(
                    "Usage:\n"
                    "  system userid\n"
                    "  system info\n"
                    "\n"
                    "System related command set.\n"
                    "Type \"help system SUBCOMMAND\" for details.\n");
            }

            QSharedPointer<ResponseR> System::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | System | Not intended error.\n"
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

                            if (subCommandType == "userid")
                            {
                                QSharedPointer<SystemCommand::SystemUserID> cmd = QSharedPointer<SystemCommand::SystemUserID>::create(_TCL_Interp, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd->Help();
                            }
                            else if (subCommandType == "info")
                            {
                                QSharedPointer<SystemCommand::SystemInfo> cmd = QSharedPointer<SystemCommand::SystemInfo>::create(_TCL_Interp, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd->Help();
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | System | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help system\" or \"? system\" to get command information.").arg(subCommandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "userid")
                    {
                        QSharedPointer<SystemCommand::SystemUserID> cmd = QSharedPointer<SystemCommand::SystemUserID>::create(_TCL_Interp, _ModelMain);
                        _Result = cmd->Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "info")
                    {
                        QSharedPointer<SystemCommand::SystemInfo> cmd = QSharedPointer<SystemCommand::SystemInfo>::create(_TCL_Interp, _ModelMain);
                        _Result = cmd->Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | System | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help system\" or \"? system\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | System | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help system\" or \"? system\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void System::CmdDeleteProc()
            {
            }
        }
    }
}
