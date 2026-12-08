#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/ComponentEditorCur.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/ComponentEditor_businterface.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                ComponentEditorCur::ComponentEditorCur()
                {
                }

                ComponentEditorCur::ComponentEditorCur(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString ComponentEditorCur::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help componenteditor cur" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help componenteditor cur\n"
                        "  componenteditor cur businterface ...\n"
                        "\n"
                        "Operates on the focused Component Editor tab in DesignTab.\n"
                        "\n"
                        "Commands:\n"
                        "  - businterface\n"
                        "  : Bus interface commands. Type \"help componenteditor cur businterface\".\n"
                        "\n"
                        "Notes:\n"
                        "  - Supported tabs: ComponentEditorByProject, ComponentEditorEx.\n"
                        "  - Design diagram and other tab types are not supported.\n");
                }

                QPair<int, QString> ComponentEditorCur::Execute(int argc, const char* argv[])
                {
                    if (argc < 3) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | ComponentEditor | cur | Argument error.\n"
                                "    : Too few argument.\n"
                                "    : Type \"help componenteditor cur\" to get command information.")
                        };
                    }

                    const QString subCommand = QString::fromUtf8(argv[2]);
                    if (subCommand == QStringLiteral("help") || subCommand == QStringLiteral("?")) {
                        return { TCL_OK, Help() };
                    }

                    if (subCommand == QStringLiteral("businterface")) {
                        ComponentEditor_businterface cmd(nullptr, _ModelMain);
                        return cmd.Execute(argc, argv);
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | ComponentEditor | cur | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help componenteditor cur\" to get command information.")
                            .arg(subCommand)
                    };
                }
            }
        }
    }
}
