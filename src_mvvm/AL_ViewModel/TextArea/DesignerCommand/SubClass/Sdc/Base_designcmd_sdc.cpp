#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sdc/Base.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sdc/FileList.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sdc
            {
                //-----
                // Function: Base::Base()
                // Date: 12.12.2026
                // Registers the Tcl command sdc. Subcommands are dispatched from CmdProc.
                //-----
                Base::Base(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    DesignerCommand::Base("sdc", "SDC command set.", tcl_Interp, Help())
                {
                    _TCL_Interp = tcl_Interp;
                    _ModelMain = modelMain;
                }

                //-----
                // Function: Base::Help()
                // Date: 12.12.2026
                // Lists sdc filelist. Details stay on that subcommand.
                //-----
                QString Base::Help()
                {
                    return QStringLiteral(
                        "SDC command set.\n"
                        "\n"
                        "Commands:\n"
                        "  - help sdc [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - sdc filelist : List component files whose fileType is sdc.\n");
                }

                //-----
                // Function: Base::CmdProc()
                // Date: 12.12.2026
                // Dispatches sdc filelist. Unknown verbs point at help sdc.
                //-----
                QSharedPointer<ResponseR> Base::CmdProc(int argc, const char* argv[])
                {
                    QSharedPointer<ResponseW> resW(new ResponseW());

                    int resultValue = TCL_ERROR;
                    QString resultText = QStringLiteral("[ ERROR ] | Sdc | Not intended error.\n"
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
                                if (subCommandType.compare(QStringLiteral("filelist"), Qt::CaseInsensitive) == 0)
                                {
                                    QSharedPointer<FileList> cmd = QSharedPointer<FileList>::create(_TCL_Interp, _ModelMain);
                                    resultValue = TCL_OK;
                                    resultText = cmd->Help();
                                }
                                else
                                {
                                    resultValue = TCL_ERROR;
                                    resultText = QStringLiteral("[ ERROR ] | Sdc | Command error.\n"
                                        "    : No help for unknown command : %1\n"
                                        "    : Type \"help sdc\" or \"? sdc\" to get command information.").arg(subCommandType);
                                }
                            }
                            else
                            {
                                resultValue = TCL_OK;
                                resultText = Help();
                            }
                        }
                        else if (commandType.compare(QStringLiteral("filelist"), Qt::CaseInsensitive) == 0)
                        {
                            QSharedPointer<FileList> cmd = QSharedPointer<FileList>::create(_TCL_Interp, _ModelMain);
                            _Result = cmd->Execute(argc, argv);
                            resultValue = _Result.first;
                            resultText = _Result.second;
                        }
                        else
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("[ ERROR ] | Sdc | Command error.\n"
                                "    : Unknown command : %1\n"
                                "    : Type \"help sdc\" or \"? sdc\" to get command information.").arg(commandType);
                        }
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help sdc\" or \"? sdc\" to get command information.");
                    }

                    resW->SetValue(resultValue);
                    resW->SetMsg(resultText);
                    return QSharedPointer<ResponseR>(new ResponseR(resW));
                }

                //-----
                // Function: Base::CmdDeleteProc()
                // Date: 12.12.2026
                // Tcl delete callback. The command holds no extra resources.
                //-----
                void Base::CmdDeleteProc()
                {
                }
            }
        }
    }
}
