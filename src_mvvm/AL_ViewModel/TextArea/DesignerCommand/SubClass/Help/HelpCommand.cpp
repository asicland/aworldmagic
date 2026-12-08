#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Help/HelpCommand.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            //-----
            // Function: HelpCommand::HelpCommand()
            // Date: 05.10.2026
            // Registers "help" through Base and aliases "?" to the same command object.
            //-----
            HelpCommand::HelpCommand(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                Base(QStringLiteral("help"),
                    QStringLiteral("Show command help. Does not describe help itself."),
                    tcl_Interp,
                    Help())
                , _CommandList(nullptr)
            {
                Q_UNUSED(modelMain);
                Tcl_CreateCommand(tcl_Interp, "?", QuestionMarkStub, this, nullptr);
            }

            QString HelpCommand::Help()
            {
                return QStringLiteral(
                    "Usage:\n"
                    "  help [COMMAND] [SUBCOMMAND...]\n"
                    "  ? [COMMAND] [SUBCOMMAND...]\n"
                    "\n"
                    "Show Designer Shell command help.\n"
                    "Type \"help\" to list commands. help does not describe itself.\n"
                    "Type \"help COMMAND\" for a command, or \"help COMMAND SUBCOMMAND\" for a subcommand.\n");
            }

            //-----
            // Function: HelpCommand::SetCommandList()
            // Date: 05.10.2026
            // Stores the Manager command list for name lookup.
            //-----
            void HelpCommand::SetCommandList(QList<QSharedPointer<Base>>* commandList)
            {
                _CommandList = commandList;
            }

            void HelpCommand::CmdDeleteProc()
            {
            }

            int HelpCommand::QuestionMarkStub(void* clientData, Tcl_Interp* interp, int argc, const char* argv[])
            {
                Q_UNUSED(interp);
                return static_cast<HelpCommand*>(clientData)->Tcl_CmdProc(argc, argv);
            }

            //-----
            // Function: HelpCommand::CmdProc()
            // Date: 05.10.2026
            // Lists commands, or forwards help COMMAND [SUBCOMMAND...] through QueryHelp.
            //-----
            QSharedPointer<ResponseR> HelpCommand::CmdProc(int argc, const char* argv[])
            {
                QSharedPointer<ResponseW> resW(new ResponseW());
                int resultValue = TCL_ERROR;
                QString resultText = QStringLiteral("[ ERROR ] | Help | Not intended error.\n"
                    "    : Something not intended action has been occurred.\n"
                    "    : Please contact support center.");

                if (_CommandList == nullptr)
                {
                    resultValue = TCL_ERROR;
                    resultText = QStringLiteral("[ ERROR ] | Help | Not intended error.\n"
                        "    : Command list is not set.\n"
                        "    : Please contact support center.");
                }
                else if (argc < 2)
                {
                    resultValue = TCL_OK;
                    resultText = QStringLiteral(
                        "Usage:\n"
                        "  help [COMMAND] [SUBCOMMAND...]\n"
                        "  ? [COMMAND] [SUBCOMMAND...]\n"
                        "\n"
                        "Designer Shell is a Tcl/Tk based command shell.\n"
                        "Type \"help COMMAND\" or \"? COMMAND\" for details.\n"
                        "help does not describe itself.\n"
                        "\n"
                        "Commands:");

                    for (const QSharedPointer<Base>& cmd : *_CommandList)
                    {
                        if (!cmd)
                        {
                            continue;
                        }

                        // Skip this command so "help" is not offered as a topic. Added: 05.10.2026
                        const QString commandString = cmd->GetCommandString();
                        if (commandString.compare(QStringLiteral("help"), Qt::CaseInsensitive) == 0)
                        {
                            continue;
                        }

                        resultText += QStringLiteral("\n  %1  %2").arg(commandString, cmd->GetDescString());
                    }
                }
                else
                {
                    // Target command is argv[1] for both "help" and "?". Added: 05.10.2026
                    const QString targetName = QString::fromUtf8(argv[1]);
                    if (targetName.compare(QStringLiteral("help"), Qt::CaseInsensitive) == 0)
                    {
                        resultValue = TCL_ERROR;
                        resultText = QStringLiteral("[ ERROR ] | Help | Command error.\n"
                            "    : No help for unknown command : help\n"
                            "    : Type \"help\" or \"?\" to get command information.");
                    }
                    else
                    {
                        QSharedPointer<Base> target;
                        for (const QSharedPointer<Base>& cmd : *_CommandList)
                        {
                            if (cmd && cmd->GetCommandString().compare(targetName, Qt::CaseInsensitive) == 0)
                            {
                                target = cmd;
                                break;
                            }
                        }

                        if (!target)
                        {
                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("[ ERROR ] | Help | Command error.\n"
                                "    : No help for unknown command : %1\n"
                                "    : Type \"help\" or \"?\" to get command information.").arg(targetName);
                        }
                        else
                        {
                            const int tailArgc = argc - 2;
                            const char** tailArgv = (tailArgc > 0) ? (argv + 2) : nullptr;
                            QSharedPointer<ResponseR> nested = target->QueryHelp(tailArgc, tailArgv);
                            if (nested)
                            {
                                return nested;
                            }

                            resultValue = TCL_ERROR;
                            resultText = QStringLiteral("[ ERROR ] | Help | Not intended error.\n"
                                "    : Command \"%1\" returned no help.\n"
                                "    : Please contact support center.").arg(targetName);
                        }
                    }
                }

                resW->SetValue(resultValue);
                resW->SetMsg(resultText);
                return QSharedPointer<ResponseR>(new ResponseR(resW));
            }
        }
    }
}
