#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Synthesis/Base_syn.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Synthesis/TestSynthesis.h>

#if 0 //def _DEBUG

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Synthesis
            {
                Base::Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    DesignerCommand::Base("syn", "Synthesis related command set.", tcl_Interp, Help())
                {
                    _TCL_Interp = tcl_Interp;
                    _ModelMain = modelMain;
                }

                QString Base::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help ipxact" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "IPXACT related command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help ipxact [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - ipxact flist : File List.\n");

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

                                if (subCommandType == "test")
                                {
                                    //QSharedPointer<Synthesis::TestSynthesis> cmd = QSharedPointer<Synthesis::TestSynthesis>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QString("[ ERROR ] | Base | Command error.\n"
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

                        else if (commandType == "test")
                        {
                            QSharedPointer<Synthesis::TestSynthesis> cmd = QSharedPointer<Synthesis::TestSynthesis>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else
                        {
                            resultValue = TCL_ERROR;
                            resultText = QString("[ ERROR ] | Base | Command error.\n"
                                "    : Unknown command : %1\n"
                                "    : Type \"help ipxact\" or \"? ipxact\" to get command information.").arg(commandType);
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Base | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help ipxact\" or \"? ipxact\" to get command information.");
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

#endif  // end of '#ifdef _DEBUG'
