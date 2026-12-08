#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/ComponentEditor_businterface.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/PortMaps/ComponentEditor_portmap.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                ComponentEditor_businterface::ComponentEditor_businterface()
                {
                }

                ComponentEditor_businterface::ComponentEditor_businterface(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString ComponentEditor_businterface::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help componenteditor cur businterface" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help componenteditor cur businterface\n"
                        "  componenteditor cur businterface portmap ...\n"
                        "\n"
                        "Bus interface commands for the focused Component Editor tab.\n"
                        "\n"
                        "Commands:\n"
                        "  - portmap\n"
                        "  : Port map commands. Type \"help componenteditor cur businterface portmap\".\n"
                        "\n"
                        "Notes:\n"
                        "  - Supported tabs: ComponentEditorByProject, ComponentEditorEx.\n");
                }

                QPair<int, QString> ComponentEditor_businterface::Execute(int argc, const char* argv[])
                {
                    if (argc < 4) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | ComponentEditor | cur businterface | Argument error.\n"
                                "    : Too few argument.\n"
                                "    : Type \"help componenteditor cur businterface\" to get command information.")
                        };
                    }

                    const QString subCommand = QString::fromUtf8(argv[3]);
                    if (subCommand == QStringLiteral("help") || subCommand == QStringLiteral("?")) {
                        return { TCL_OK, Help() };
                    }

                    if (subCommand == QStringLiteral("portmap")) {
                        ComponentEditor_portmap cmd(nullptr, _ModelMain);
                        return cmd.Execute(argc, argv);
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | ComponentEditor | cur businterface | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help componenteditor cur businterface\" to get command information.")
                            .arg(subCommand)
                    };
                }
            }
        }
    }
}
