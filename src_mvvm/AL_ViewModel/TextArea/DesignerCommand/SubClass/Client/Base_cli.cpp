#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/Base_cli.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/FileUpload.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/FileDownloadTest.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/SendCommand.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/TbList.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/RegressionSelect.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                Base::Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    DesignerCommand::Base("client", "Client related command set.", tcl_Interp, Help())
                {
                    _TCL_Interp = tcl_Interp;
                    _ModelMain = modelMain;
                }

                QString Base::Help()
                {
                // Changed: 19.11.2026 — List client regression test_select_dialog with the other release client commands.
                // Changed: 19.11.2026 — List client tb list with the other release client commands.
                // Changed: 19.11.2026 — Describe the client command set. The previous text was a copy of the ipxact help.
                // Changed: 05.10.2026 — Usage points at "help ipxact" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Client related command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help client [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - client flist : File List.\n"
                        "  - client tb list : List remote test-bench directories.\n"
                        "  - client regression test_select_dialog : Open the regression select dialog.\n");

#ifdef _DEBUG
                    // Changed: 19.11.2026 — List debug-only client dntest and client cmd. CmdProc registers them under _DEBUG.
                    helpText += QStringLiteral(
                        "  - client dntest : File download test.\n"
                        "  - client cmd : Send a remote command.\n");
#endif

                    return helpText;
                }

                QSharedPointer<ResponseR> Base::CmdProc(int argc, const char* argv[])
                {
                    QSharedPointer<ResponseR> resR;
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    int resultValue = TCL_ERROR;
                    QString resultText = QString("[ ERROR ] | Base | Not intended error.\n"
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

                                // Changed: 19.11.2026 — Help topic is flist, the name CmdProc runs. "upload" was not a client command.
                                if (subCommandType == "flist")
                                {
                                    QSharedPointer<Client::FileUpload> cmd = QSharedPointer<Client::FileUpload>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                // Changed: 19.11.2026 — help client tb prints the test-bench list usage.
                                else if (subCommandType == "tb")
                                {
                                    QSharedPointer<Client::TbList> cmd = QSharedPointer<Client::TbList>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                // Changed: 19.11.2026 — help client regression prints the select-dialog usage.
                                else if (subCommandType == "regression")
                                {
                                    QSharedPointer<Client::RegressionSelect> cmd = QSharedPointer<Client::RegressionSelect>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
#ifdef _DEBUG
                                else if (subCommandType == "dntest")
                                {
                                    QSharedPointer<Client::FileDownloadTest> cmd = QSharedPointer<Client::FileDownloadTest>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else if (subCommandType == "cmd")
                                {
                                    QSharedPointer<Client::SendCommand> cmd = QSharedPointer<Client::SendCommand>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
#endif
                                else
                                {
                                    resultValue = TCL_ERROR;
                                    // Changed: 19.11.2026 — Unknown-subcommand hint names client, not ipxact.
                                    resultText = QString("[ ERROR ] | Base | Command error.\n"
                                        "    : No help for unknown command : %1\n"
                                        "    : Type \"help client\" or \"? client\" to get command information.").arg(subCommandType);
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
                            QSharedPointer<Client::FileUpload> cmd = QSharedPointer<Client::FileUpload>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        // Changed: 19.11.2026 — client tb list lists remote test-bench directories.
                        else if (commandType == "tb")
                        {
                            const bool listToken = (argc == 3)
                                && (QString::fromUtf8(argv[2]) == QStringLiteral("list"));
                            if (!listToken)
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Base | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help client\" or \"? client\" to get command information.");
                            }
                            else
                            {
                                QSharedPointer<Client::TbList> cmd = QSharedPointer<Client::TbList>::create(_TCL_Interp, _ModelMain);
                                _Result = cmd->Execute(argc, argv);
                                resultValue = _Result.first;
                                resultText = _Result.second;
                            }
                        }
                        // Changed: 19.11.2026 — client regression test_select_dialog opens the Simulation Regression card.
                        else if (commandType == "regression")
                        {
                            const bool selectToken = (argc == 3)
                                && (QString::fromUtf8(argv[2]) == QStringLiteral("test_select_dialog"));
                            if (!selectToken)
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Base | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help client\" or \"? client\" to get command information.");
                            }
                            else
                            {
                                QSharedPointer<Client::RegressionSelect> cmd = QSharedPointer<Client::RegressionSelect>::create(_TCL_Interp, _ModelMain);
                                _Result = cmd->Execute(argc, argv);
                                resultValue = _Result.first;
                                resultText = _Result.second;
                            }
                        }
#ifdef _DEBUG
                        else if (commandType == "dntest")
                        {
                            QSharedPointer<Client::FileDownloadTest> cmd = QSharedPointer<Client::FileDownloadTest>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else if (commandType == "cmd")
                        {
                            QSharedPointer<Client::SendCommand> cmd = QSharedPointer<Client::SendCommand>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }

#endif
                        else
                        {
                            resultValue = TCL_ERROR;
                            // Changed: 19.11.2026 — Unknown-command hint names client, not ipxact.
                            resultText = QString("[ ERROR ] | Base | Command error.\n"
                                "    : Unknown command : %1\n"
                                "    : Type \"help client\" or \"? client\" to get command information.").arg(commandType);
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        // Changed: 19.11.2026 — Argument-error hint names client, not ipxact.
                        resultText = QString("[ ERROR ] | Base | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help client\" or \"? client\" to get command information.");
                    }

                    resW->SetValue(resultValue);
                    resW->SetMsg(resultText);
                    resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                    return resR;
                }

                void Base::CmdDeleteProc()
                {
                }

            }
        }
    }
}
