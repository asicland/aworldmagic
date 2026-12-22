#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/Base.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/TestCase.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/TestBench.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/Regression.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sim
            {
                //-----
                // Function: Base::Base()
                // Date: 19.11.2026
                // Registers the Tcl command sim. Subcommands are dispatched from CmdProc.
                //-----
                Base::Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    DesignerCommand::Base("sim", "Simulation config command set.", tcl_Interp, Help())
                {
                    _TCL_Interp = tcl_Interp;
                    _ModelMain = modelMain;
                }

                //-----
                // Function: Base::Help()
                // Changed: 22.12.2026 — GitHub Release omits sim tb option from the summary.
                // Changed: 20.11.2026 — sim tb summary includes delete.
                // Changed: 20.11.2026 — sim tb summary includes option.
                // Changed: 19.11.2026 — sim tb summary includes build.
                // Changed: 19.11.2026 — sim tb summary includes list.
                // Changed: 19.11.2026 — sim tc summary includes list.
                // Date: 19.11.2026
                // Lists sim tc, sim tb, and sim regression. Details stay on each subcommand.
                //-----
                QString Base::Help()
                {
                    return QStringLiteral(
                        "Simulation config command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help sim [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - sim tc filename|path|all|list : Test-case path and name list.\n"
                        "  - sim tb filename|sh|list|delete|build : Test-bench script, directory list, delete, and Make TestBench.\n"
                        "  - sim regression -tb=<TestBench> -tc=<TestCase> : Start regression.\n");
                }

                //-----
                // Function: Base::CmdProc()
                // Date: 19.11.2026
                // Dispatches sim tc, sim tb, and sim regression. Unknown verbs point at help sim.
                //-----
                QSharedPointer<ResponseR> Base::CmdProc(int argc, const char* argv[])
                {
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    int resultValue = TCL_ERROR;
                    QString resultText = QStringLiteral("[ ERROR ] | Sim | Not intended error.\n"
                        "    : Something not intended action has been occurred.\n"
                        "    : Please contact support center.");

                    if (argc >= 2)
                    {
                        const QString commandType = QString::fromUtf8(argv[1]);

                        if (commandType.compare(QStringLiteral("help"), Qt::CaseInsensitive) == 0
                            || commandType == QStringLiteral("?"))
                        {
                            if (argc >= 3)
                            {
                                const QString subCommandType = QString::fromUtf8(argv[2]);
                                if (subCommandType.compare(QStringLiteral("tc"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<TestCase> cmd = QSharedPointer<TestCase>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else if (subCommandType.compare(QStringLiteral("tb"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<TestBench> cmd = QSharedPointer<TestBench>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else if (subCommandType.compare(QStringLiteral("regression"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<Regression> cmd = QSharedPointer<Regression>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QStringLiteral("[ ERROR ] | Sim | Command error.\n"
                                        "    : No help for unknown command : %1\n"
                                        "    : Type \"help sim\" or \"? sim\" to get command information.").arg(subCommandType);
                                }
                            }
                            else
                            {
                                resultValue = TCL_OK;
                                resultText = Help();
                            }
                        }
                        else if (commandType.compare(QStringLiteral("tc"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<TestCase> cmd = QSharedPointer<TestCase>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else if (commandType.compare(QStringLiteral("tb"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<TestBench> cmd = QSharedPointer<TestBench>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else if (commandType.compare(QStringLiteral("regression"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<Regression> cmd = QSharedPointer<Regression>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("[ ERROR ] | Sim | Command error.\n"
                                "    : Unknown command : %1\n"
                                "    : Type \"help sim\" or \"? sim\" to get command information.").arg(commandType);
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help sim\" or \"? sim\" to get command information.");
                    }

                    resW->SetValue(resultValue);
                    resW->SetMsg(resultText);
                    return QSharedPointer<ResponseR>(new ResponseR(resW));
                }

                //-----
                // Function: Base::CmdDeleteProc()
                // Date: 19.11.2026
                // Tcl delete callback. The command holds no extra resources.
                //-----
                void Base::CmdDeleteProc()
                {
                }
            }
        }
    }
}
