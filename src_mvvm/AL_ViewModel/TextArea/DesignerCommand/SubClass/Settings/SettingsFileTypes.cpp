#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Settings/SettingsFileTypes.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace SettingsCommand
            {
                SettingsFileTypes::SettingsFileTypes()
                {
                }

                SettingsFileTypes::SettingsFileTypes(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                    Q_UNUSED(modelMain)
                }

                //-----
                // Function: SettingsFileTypes::Help()
                // Date: 05.10.2026
                // -gui is a bare flag. -gui=true and -gui=false are rejected.
                //-----
                QString SettingsFileTypes::Help()
                {
                    return QStringLiteral(
                        "Usage:\n"
                        "  settings file_types -gui\n"
                        "\n"
                        "Open the File Types settings dialog.\n"
                        "-gui is a flag and does not take a value.\n");
                }

                //-----
                // Function: SettingsFileTypes::Execute()
                // Date: 05.10.2026
                // Open the dialog only for a single bare -gui token.
                //-----
                QPair<int, QString> SettingsFileTypes::Execute(int argc, const char* argv[])
                {
                    if (argc != 3)
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral(
                                "[ ERROR ] | Settings - File Types | Argument error.\n"
                                "    : Too few or many argument.\n"
                                "    : Type \"help settings file_types\" or \"? settings file_types\" to get command information.")
                        };
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("gui"),
                    };
                    static QSet<QString> const flagKeys = {
                        QStringLiteral("gui"),
                    };

                    DashParseResult const dash = ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys, flagKeys);
                    if (!dash.Ok)
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral(
                                "[ ERROR ] | Settings - File Types | Argument error.\n"
                                "    : %1")
                                .arg(dash.Error)
                        };
                    }

                    // One bare -gui flag stores gui=true. Any other shape is an error. Added: 05.10.2026
                    if (dash.Values.size() != 1
                        || dash.Values.value(QStringLiteral("gui")) != QStringLiteral("true"))
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral(
                                "[ ERROR ] | Settings - File Types | Argument error.\n"
                                "    : Expected a single -gui flag.\n"
                                "    : Type \"help settings file_types\" or \"? settings file_types\" to get command information.")
                        };
                    }

                    emit AwmSignal2::GetInst()->signalWindowDialogSettingsFileTypes();
                    return {
                        TCL_OK,
                        QStringLiteral("[ SYSTEM ] | Settings - File Types | Done.")
                    };
                }
            }
        }
    }
}
