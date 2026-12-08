#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesign.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesignContext.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesign_adhoc_connection.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXActCurDesign_bus_connection.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace IPXActCommand
            {
                IPXActCurDesign::IPXActCurDesign()
                {
                }

                IPXActCurDesign::IPXActCurDesign(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString IPXActCurDesign::Help()
                {
                // Changed: 05.10.2026 — Usage points at "help ipxact curdesign" instead of "[help/?]".
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  help ipxact curdesign\n"
                        "  ipxact curdesign vlnv\n"
                        "  ipxact curdesign adhoc_connection ...\n"
                        "  ipxact curdesign bus_connection ...\n"
                        "\n"
                        "Operates on the focused DesignWidget or ComponentEditor tab in DesignTab.\n"
                        "\n"
                        "Commands:\n"
                        "  - ipxact curdesign vlnv\n"
                        "  : Print design VLNV and component VLNV for the focused tab.\n"
                        "  - ipxact curdesign adhoc_connection\n"
                        "  : Ad hoc connection commands. Type \"help ipxact curdesign adhoc_connection\".\n"
                        "  - ipxact curdesign bus_connection\n"
                        "  : Bus connection commands. Type \"help ipxact curdesign bus_connection\".\n"
                        "\n"
                        "Notes:\n"
                        "  - Supported tabs: DesignWidget (design diagram) or ComponentEditor with design configuration.\n"
                        "  - ComponentEditorEx, text editors, and other tab types are not supported.\n"
                        "  - Type \"help ipxact curdesign\" for this message.\n");
                }

                QPair<int, QString> IPXActCurDesign::Execute(int argc, const char* argv[])
                {
                    if (argc < 3) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | IPXAct | curdesign | Argument error.\n"
                                "    : Too few argument.\n"
                                "    : Type \"help ipxact curdesign\" to get command information.")
                        };
                    }

                    const QString subCommand = QString::fromUtf8(argv[2]);
                    if (subCommand == QStringLiteral("help") || subCommand == QStringLiteral("?")) {
                        return { TCL_OK, Help() };
                    }

                    if (subCommand == QStringLiteral("adhoc_connection")) {
                        IPXActCurDesign_adhoc_connection cmd(nullptr, _ModelMain);
                        return cmd.Execute(argc, argv);
                    }

                    if (subCommand == QStringLiteral("bus_connection")) {
                        IPXActCurDesign_bus_connection cmd(nullptr, _ModelMain);
                        return cmd.Execute(argc, argv);
                    }

                    if (subCommand == QStringLiteral("vlnv")) {
                        QString resolveError;
                        CurDesignVlnvPair vlnvPair;
                        if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError)) {
                            return { TCL_ERROR, resolveError };
                        }
                        if (argc != 3) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign vlnv | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help ipxact curdesign\" to get command information.")
                            };
                        }

                        const VLNV designVlnv = vlnvPair.DesignVlnv;
                        const VLNV componentVlnv = vlnvPair.ComponentVlnv;

                        if (!designVlnv.isValid() || !componentVlnv.isValid()) {
                            return {
                                TCL_ERROR,
                                QString("[ ERROR ] | IPXAct | curdesign vlnv | VLNV error.\n"
                                    "    : Could not resolve VLNV from the focused design tab.\n"
                                    "    : design valid: %1, component valid: %2")
                                    .arg(designVlnv.isValid() ? QStringLiteral("yes") : QStringLiteral("no"))
                                    .arg(componentVlnv.isValid() ? QStringLiteral("yes") : QStringLiteral("no"))
                            };
                        }

                        const QString resultText = QString("[ INFO ] | IPXAct | curdesign vlnv\n"
                            "    design: %1\n"
                            "    component: %2")
                            .arg(designVlnv.toDisplayString(), componentVlnv.toDisplayString());

                        return { TCL_OK, resultText };
                    }

                    return {
                        TCL_ERROR,
                        QString("[ ERROR ] | IPXAct | curdesign | Command error.\n"
                            "    : Unknown command : %1\n"
                            "    : Type \"help ipxact curdesign\" to get command information.")
                            .arg(subCommand)
                    };
                }
            }
        }
    }
}
