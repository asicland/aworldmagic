#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Settings/Settings.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Settings/SettingsAll.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Settings/SettingsFileTypes.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            //-----
            // Function: Settings::Settings()
            // Date: 05.10.2026
            // Register the "settings" Designer Shell command set.
            //-----
            Settings::Settings(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base("settings", "Settings related command set.", tcl_Interp, Help())
            {
                _TCL_Interp = tcl_Interp;
                _ModelMain = modelMain;
            }

            //-----
            // Function: Settings::Help()
            // Changed: 05.10.2026 — Document settings all -gui beside file_types.
            // Date: 05.10.2026
            // Usage for the settings command set.
            //-----
            QString Settings::Help()
            {
                // Changed: 05.10.2026 — User-facing help text uses "help COMMAND" instead of "COMMAND help".
                return QStringLiteral(
                    "Usage:\n"
                    "  settings file_types -gui\n"
                    "  settings all -gui\n"
                    "\n"
                    "Settings related command set.\n"
                    "Type \"help settings SUBCOMMAND\" for details.\n");
            }

            //-----
            // Function: Settings::CmdProc()
            // Changed: 05.10.2026 — Dispatch settings all the same way as file_types.
            // Date: 05.10.2026
            // Dispatch settings help and settings file_types.
            //-----
            QSharedPointer<ResponseR> Settings::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());

                int resultValue = TCL_ERROR;
                QString resultText = QString("[ ERROR ] | Settings | Not intended error.\n"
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

                            if (subCommandType == "file_types")
                            {
                                QSharedPointer<SettingsCommand::SettingsFileTypes> cmd =
                                    QSharedPointer<SettingsCommand::SettingsFileTypes>::create(_TCL_Interp, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd->Help();
                            }
                            else if (subCommandType == "all")
                            {
                                QSharedPointer<SettingsCommand::SettingsAll> cmd =
                                    QSharedPointer<SettingsCommand::SettingsAll>::create(_TCL_Interp, _ModelMain);
                                resultValue = TCL_OK;
                                resultText = cmd->Help();
                            }
                            else
                            {
                                resultValue = TCL_ERROR;
                                resultText = QString("[ ERROR ] | Settings | Command error.\n"
                                    "    : No help for unknown command : %1\n"
                                    "    : Type \"help settings\" or \"? settings\" to get command information.").arg(subCommandType);
                            }
                        }
                        else
                        {
                            resultValue = TCL_OK;
                            resultText = Help();
                        }
                    }
                    else if (commandType == "file_types")
                    {
                        QSharedPointer<SettingsCommand::SettingsFileTypes> cmd =
                            QSharedPointer<SettingsCommand::SettingsFileTypes>::create(_TCL_Interp, _ModelMain);
                        _Result = cmd->Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else if (commandType == "all")
                    {
                        QSharedPointer<SettingsCommand::SettingsAll> cmd =
                            QSharedPointer<SettingsCommand::SettingsAll>::create(_TCL_Interp, _ModelMain);
                        _Result = cmd->Execute(argc, argv);
                        resultValue = _Result.first;
                        resultText = _Result.second;
                    }
                    else
                    {
                        resultValue = TCL_ERROR;
                        resultText = QString("[ ERROR ] | Settings | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help settings\" or \"? settings\" to get command information.").arg(commandType);
                    }
                }
                else
                {
                    resultValue = TCL_ERROR;
                    resultText = QString("[ ERROR ] | Settings | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help settings\" or \"? settings\" to get command information.");
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                resR = QSharedPointer<ResponseR>(new ResponseR(resW));

                return resR;
            }

            //-----
            // Function: Settings::CmdDeleteProc()
            // Date: 05.10.2026
            // Tcl delete callback. The command holds no extra resources.
            //-----
            void Settings::CmdDeleteProc()
            {
            }
        }
    }
}
