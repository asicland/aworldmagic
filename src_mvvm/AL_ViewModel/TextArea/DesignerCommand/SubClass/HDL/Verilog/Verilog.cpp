#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/Verilog/Verilog.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/Verilog/VerilogImport.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace HDLCommand
            {
                Verilog::Verilog()
                    : _TCL_Interp(nullptr)
                {
                }

                Verilog::Verilog(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain)
                    : _TCL_Interp(tcl_Interp)
                    , _ModelMain(modelMain)
                {
                }

                QString Verilog::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help hdl verilog" instead of "hdl verilog [help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    QString helpText = QStringLiteral(
                        "Verilog HDL related commands.\n"
                        "\n"
                        "Commands:\n"
                        "  - help hdl verilog [SUBCOMMAND] : Get information about a subcommand.\n"
                        "  - hdl verilog import <absolutePath> [moduleName] : Import Verilog and dump wire ports.\n");

                    return helpText;
                }

                QPair<int, QString> Verilog::Execute(int argc, const char* argv[])
                {
                    if (argc < 3)
                    {
                        return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog | Argument error.\n"
                            "    : Too few argument.\n"
                            "    : Type \"help hdl verilog\" to get command information.") };
                    }

                    QString commandType = QString::fromUtf8(argv[2]);

                    if (commandType == "help" || commandType == "?")
                    {
                        if (argc >= 4)
                        {
                            QString subCommandType = QString::fromUtf8(argv[3]);

                            if (subCommandType == "import")
                            {
                                VerilogCommand::Import cmd(_TCL_Interp, _ModelMain);
                                return { TCL_OK, cmd.Help() };
                            }

                            return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog | Command error.\n"
                                "    : No help for unknown command : %1\n"
                                "    : Type \"help hdl verilog\" to get command information.").arg(subCommandType) };
                        }

                        return { TCL_OK, Help() };
                    }

                    if (commandType == "import")
                    {
                        VerilogCommand::Import cmd(_TCL_Interp, _ModelMain);
                        return cmd.Execute(argc, argv);
                    }

                    return { TCL_ERROR, QString("[ ERROR ] | HDL - Verilog | Command error.\n"
                        "    : Unknown command : %1\n"
                        "    : Type \"help hdl verilog\" to get command information.").arg(commandType) };
                }
            }
        }
    }
}
