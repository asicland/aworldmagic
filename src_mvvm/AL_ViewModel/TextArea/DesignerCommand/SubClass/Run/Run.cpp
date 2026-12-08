#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/Run.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/RunFPGA.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/RunSim.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/RunSynth.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/RunTcl.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            Run::Run(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("run", "Run related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;

                _GlobalLibraryHandler = modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
                _ProjectDesignHandler = modelMain->ModelProject()->GetProjectDesignHandler();
                _ProjectLibraryHandler = modelMain->ModelProject()->GetProjectLibraryHandler();
            }

            QString Run::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.
                // Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
                return QStringLiteral(
                    "Usage:\n"
                    "  run tcl FILE\n"
                    "  run sim VENDOR LIBRARY NAME VERSION\n"
                    "  run synth VENDOR LIBRARY NAME VERSION\n"
                    "  run fpga VENDOR LIBRARY NAME VERSION\n"
                    "\n"
                    "Run related command set.\n"
                    "Type \"help run SUBCOMMAND\" for details.\n");
            }

            QSharedPointer<ResponseR> Run::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | Run | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (argc >= 2)
                {
                    QSharedPointer<ResponseR> resR;
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    QString commandType = QString::fromUtf8(argv[1]);

                    if (commandType == "help" || commandType == "?")
                    {
                        if (argc >= 3)
                        {
                            QString subCommandType = QString::fromUtf8(argv[2]);

                            if (subCommandType == "tcl")
                            {
                                QSharedPointer<RunCommand::RunTcl> _RunTcl = QSharedPointer<RunCommand::RunTcl>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _RunTcl->Help();
                            }
                            else if (subCommandType == "sim")
                            {
                                QSharedPointer<RunCommand::RunSim> _RunSim = QSharedPointer<RunCommand::RunSim>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _RunSim->Help();
                            }
                            else if (subCommandType == "synth")
                            {
                                QSharedPointer<RunCommand::RunSynth> _RunSynth = QSharedPointer<RunCommand::RunSynth>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _RunSynth->Help();
                            }
                            else if (subCommandType == "fpga")
                            {
                                QSharedPointer<RunCommand::RunFPGA> _RunFPGA = QSharedPointer<RunCommand::RunFPGA>::create(_TCL_Interp, _ModelMain);

                                resultValue = TCL_OK;
                                resultText = _RunFPGA->Help();
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Library | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help library\" or \"? library\" to get command information.").arg(commandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "tcl")
                    {
                        QSharedPointer<RunCommand::RunTcl> _RunTcl = QSharedPointer<RunCommand::RunTcl>::create(_TCL_Interp, _ModelMain);

                        _Result = _RunTcl->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "sim")
                    {
                        QSharedPointer<RunCommand::RunSim> _RunSim = QSharedPointer<RunCommand::RunSim>::create(_TCL_Interp, _ModelMain);

                        _Result = _RunSim->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "synth")
                    {
                        QSharedPointer<RunCommand::RunSynth> _RunSynth = QSharedPointer<RunCommand::RunSynth>::create(_TCL_Interp, _ModelMain);

                        _Result = _RunSynth->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "fpga")
                    {
                        QSharedPointer<RunCommand::RunFPGA> _RunFPGA = QSharedPointer<RunCommand::RunFPGA>::create(_TCL_Interp, _ModelMain);

                        _Result = _RunFPGA->Execute(argc, argv);

                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Run | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help run\" or \"? run\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | Run | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help run\" or \"? run\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            void Run::CmdDeleteProc()
            {

            }
        }
    }
}
