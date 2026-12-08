#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/PortMaps/ComponentEditor_portmap.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/PortMaps/ComponentEditor_portmap_show.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                ComponentEditor_portmap::ComponentEditor_portmap()
                {
                }

                ComponentEditor_portmap::ComponentEditor_portmap(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString ComponentEditor_portmap::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help componenteditor cur businterface portmap" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help componenteditor cur businterface portmap\n"
                        "  componenteditor cur businterface portmap show {logicalPort}\n"
                        "\n"
                        "Port map commands for the focused bus interface Port maps view.\n"
                        "\n"
                        "Commands:\n"
                        "  - show {logicalPort}\n"
                        "  : Show physical or tie-off mapping for the logical port.\n"
                        "\n"
                        "  Prerequisites :\n"
                        "  - ComponentEditorByProject or ComponentEditorEx tab focused.\n"
                        "  - Bus interface selected in navigation tree.\n"
                        "  - \"Port maps\" tab active in the bus interface editor.\n");
                }

                QPair<int, QString> ComponentEditor_portmap::Execute(int argc, const char* argv[])
                {
                    if (argc < 5) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | ComponentEditor | cur businterface portmap | Argument error.\n"
                                "    : Too few argument.\n"
                                "    : Type \"help componenteditor cur businterface portmap\" to get command information.")
                        };
                    }

                    const QString subCommand = QString::fromUtf8(argv[4]);
                    if (subCommand == QStringLiteral("help") || subCommand == QStringLiteral("?")) {
                        return { TCL_OK, Help() };
                    }

                    if (subCommand == QStringLiteral("show")) {
                        ComponentEditor_portmap_show cmd(nullptr, _ModelMain);
                        return cmd.Execute(argc, argv);
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | ComponentEditor | cur businterface portmap | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help componenteditor cur businterface portmap\" to get command information.")
                            .arg(subCommand)
                    };
                }
            }
        }
    }
}
