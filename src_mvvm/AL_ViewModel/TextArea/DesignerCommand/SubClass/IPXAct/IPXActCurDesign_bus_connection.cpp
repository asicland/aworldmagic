#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesign_bus_connection.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace IPXActCommand
            {
                IPXActCurDesign_bus_connection::IPXActCurDesign_bus_connection()
                {
                }

                IPXActCurDesign_bus_connection::IPXActCurDesign_bus_connection(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                    Q_UNUSED(modelMain)
                }

                QString IPXActCurDesign_bus_connection::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help ipxact curdesign bus_connection" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help ipxact curdesign bus_connection\n"
                        "  ipxact curdesign bus_connection show all\n"
                        "\n"
                        "Bus interface connections in the current design.\n"
                        "\n"
                        "Commands:\n"
                        "  - ipxact curdesign bus_connection show all\n"
                        "  : List bus connections (stub; not implemented yet).\n");
                }

                QPair<int, QString> IPXActCurDesign_bus_connection::Execute(int argc, const char* argv[])
                {
                    if (argc >= 4) {
                        const QString busSubCommand = QString::fromUtf8(argv[3]);
                        if (busSubCommand == QStringLiteral("help") || busSubCommand == QStringLiteral("?")) {
                            return { TCL_OK, Help() };
                        }
                    }

                    if (argc == 5
                        && QString::fromUtf8(argv[3]) == QStringLiteral("show")
                        && QString::fromUtf8(argv[4]) == QStringLiteral("all")) {
                        ALOGD("IPXAct | curdesign bus_connection show all");
                        return {
                            TCL_OK,
                            QString("[ INFO ] | IPXAct | curdesign bus_connection show all\n"
                                "    (command received; not implemented yet)")
                        };
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | IPXAct | curdesign bus_connection | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help ipxact curdesign bus_connection\" to get command information.")
                    };
                }
            }
        }
    }
}
