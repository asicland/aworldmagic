#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/HDL.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/Verilog/Verilog.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/Verilog/VerilogImport.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            HDL::HDL(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("hdl", "HDL related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;
            }

            QString HDL::Help()
            {
                // Changed: 05.10.2026 — Usage points at "help hdl" instead of "hdl [help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "HDL related command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help hdl [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - hdl verilog import <absolutePath> [moduleName] : Import Verilog and dump wire ports.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> HDL::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | HDL | Not intended error.\n"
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

                            if (subCommandType == "verilog")
                            {
                                if (argc >= 4)
                                {
                                    QString verilogSubCommand = QString::fromUtf8(argv[3]);

                                    if (verilogSubCommand == "import")
                                    {
                                        HDLCommand::VerilogCommand::Import cmd(_TCL_Interp, _ModelMain);
                                        resultValue = TCL_OK;
                                        resultText = cmd.Help();
                                    }
                                    else
                                    {
                                        resultValue = TCL_ERROR;
                                        resultText = QString("[ ERROR ] | HDL | Command error.\n"
                                            "    : No help for unknown command : %1\n"
                                            "    : Type \"help hdl verilog\" to get command information.").arg(verilogSubCommand);
                                    }
                                }
                                else
                                {
                                    QSharedPointer<HDLCommand::Verilog> cmd =
                                        QSharedPointer<HDLCommand::Verilog>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | HDL | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help hdl\" or \"? hdl\" to get command information.").arg(subCommandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "verilog")
                    {
                        QSharedPointer<HDLCommand::Verilog> cmd =
                            QSharedPointer<HDLCommand::Verilog>::create(_TCL_Interp, _ModelMain);
                        _Result = cmd->Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | HDL | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help hdl\" or \"? hdl\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | HDL | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help hdl\" or \"? hdl\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void HDL::CmdDeleteProc()
            {
            }
        }
    }
}
