#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/BusConnection.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                //-----
                // Function: BusConnection::BusConnection()
                // Date: 17.12.2026
                // Leaves the model empty. The other constructor attaches it.
                //-----
                BusConnection::BusConnection()
                {
                }

                //-----
                // Function: BusConnection::BusConnection()
                // Date: 17.12.2026
                // Stores the application model. The interpreter is unused.
                //-----
                BusConnection::BusConnection(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                    Q_UNUSED(modelMain)
                }

                //-----
                // Function: BusConnection::Help()
                // Changed: 17.12.2026 — Usage names the top-level curdesign command.
                //-----
                QString BusConnection::Help()
                {
                // Changed: 17.12.2026 — Usage names the top-level curdesign command.
                // Changed: 05.10.2026 — Usage points at "help ipxact curdesign bus_connection" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help curdesign bus_connection\n"
                        "  curdesign bus_connection show all\n"
                        "\n"
                        "Bus interface connections in the current design.\n"
                        "\n"
                        "Commands:\n"
                        "  - curdesign bus_connection show all\n"
                        "  : List bus connections (stub; not implemented yet).\n");
                }

                //-----
                // Function: BusConnection::Execute()
                // Changed: 17.12.2026 — Top-level curdesign. show all is argv[2] and argv[3].
                //-----
                QPair<int, QString> BusConnection::Execute(int argc, const char* argv[])
                {
                    if (argc >= 3) {
                        const QString busSubCommand = QString::fromUtf8(argv[2]);
                        if (busSubCommand == QStringLiteral("help") || busSubCommand == QStringLiteral("?")) {
                            return { TCL_OK, Help() };
                        }
                    }

                    if (argc == 4
                        && QString::fromUtf8(argv[2]) == QStringLiteral("show")
                        && QString::fromUtf8(argv[3]) == QStringLiteral("all")) {
                        ALOGD("CurDesign | bus_connection show all");
                        return {
                            TCL_OK,
                            QString("[ INFO ] | CurDesign | bus_connection show all\n"
                                "    (command received; not implemented yet)")
                        };
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | CurDesign | bus_connection | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help curdesign bus_connection\" to get command information.")
                    };
                }
            }
        }
    }
}
