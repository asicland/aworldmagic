#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Base.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Vlnv.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/AdHocConnection.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/BusConnection.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/TopIo.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                //-----
                // Function: Base::Base()
                // Date: 17.12.2026
                // Registers the Tcl command curdesign. Subcommands are dispatched from CmdProc.
                //-----
                Base::Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    DesignerCommand::Base("curdesign", "Current design command set.", tcl_Interp, Help())
                {
                    _TCL_Interp = tcl_Interp;
                    _ModelMain = modelMain;
                }

                //-----
                // Function: Base::Help()
                // Changed: 17.12.2026 — Add curdesign topio to the command list.
                // Date: 17.12.2026
                // Lists curdesign subcommands. Details stay on each subcommand.
                //-----
                QString Base::Help()
                {
                    return QStringLiteral(
                        "Current design command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help curdesign [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - curdesign vlnv : Print design and component VLNV for the focused tab.\n"
                        "  - curdesign adhoc_connection : Ad hoc connection commands.\n"
                        "  - curdesign bus_connection : Bus connection commands.\n"
                        "  - curdesign topio : Show port maps of one boundary bus.\n");
                }

                //-----
                // Function: Base::CmdProc()
                // Changed: 17.12.2026 — Dispatch curdesign topio and its help.
                // Date: 17.12.2026
                // Dispatches curdesign vlnv, adhoc_connection, and bus_connection.
                //-----
                QSharedPointer<ResponseR> Base::CmdProc(int argc, const char* argv[])
                {
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    int resultValue = TCL_ERROR;
                    QString resultText = QStringLiteral("[ ERROR ] | CurDesign | Not intended error.\n"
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
                                if (subCommandType.compare(QStringLiteral("vlnv"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<Vlnv> cmd = QSharedPointer<Vlnv>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else if (subCommandType.compare(QStringLiteral("adhoc_connection"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<AdHocConnection> cmd = QSharedPointer<AdHocConnection>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else if (subCommandType.compare(QStringLiteral("bus_connection"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<BusConnection> cmd = QSharedPointer<BusConnection>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else if (subCommandType.compare(QStringLiteral("topio"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<TopIo> cmd = QSharedPointer<TopIo>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QStringLiteral("[ ERROR ] | CurDesign | Command error.\n"
                                        "    : No help for unknown command : %1\n"
                                        "    : Type \"help curdesign\" or \"? curdesign\" to get command information.").arg(subCommandType);
                                }
                            }
                            else
                            {
                                resultValue = TCL_OK;
                                resultText = Help();
                            }
                        }
                        else if (commandType.compare(QStringLiteral("vlnv"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<Vlnv> cmd = QSharedPointer<Vlnv>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else if (commandType.compare(QStringLiteral("adhoc_connection"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<AdHocConnection> cmd = QSharedPointer<AdHocConnection>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else if (commandType.compare(QStringLiteral("bus_connection"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<BusConnection> cmd = QSharedPointer<BusConnection>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else if (commandType.compare(QStringLiteral("topio"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<TopIo> cmd = QSharedPointer<TopIo>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("[ ERROR ] | CurDesign | Command error.\n"
                                "    : Unknown command : %1\n"
                                "    : Type \"help curdesign\" or \"? curdesign\" to get command information.").arg(commandType);
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral("[ ERROR ] | CurDesign | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help curdesign\" or \"? curdesign\" to get command information.");
                    }

                    resW->SetValue(resultValue);
                    resW->SetMsg(resultText);
                    return QSharedPointer<ResponseR>(new ResponseR(resW));
                }

                //-----
                // Function: Base::CmdDeleteProc()
                // Date: 17.12.2026
                // Tcl delete callback. The command holds no extra resources.
                //-----
                void Base::CmdDeleteProc()
                {
                }
            }
        }
    }
}
