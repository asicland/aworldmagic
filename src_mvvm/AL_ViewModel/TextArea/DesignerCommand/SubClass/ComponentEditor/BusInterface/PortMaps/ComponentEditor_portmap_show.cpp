#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/BusInterface/PortMaps/ComponentEditor_portmap_show.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/ComponentEditorCurContext.h>


namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace ComponentEditorCommand
            {
                ComponentEditor_portmap_show::ComponentEditor_portmap_show()
                {
                }

                ComponentEditor_portmap_show::ComponentEditor_portmap_show(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                QString ComponentEditor_portmap_show::Help()
                {
                // Changed: 17.09.2026 — Linux-style Usage help.

                    return QStringLiteral(
                        "Usage:\n"
                        "  componenteditor cur businterface portmap show {logicalPort}\n"
                        "\n"
                        "  Prerequisites :\n"
                        "  Focused tab: ComponentEditorByProject or ComponentEditorEx.\n"
                        "  Navigation tree: a bus interface item selected.\n"
                        "  Bus interface editor: \"Port maps\" tab active.\n"
                        "\n"
                        "Shows physical or tie-off mapping for a logical port in the current abstraction.\n"
                        "\n"
                        "Notes:\n"
                        "  - Uses the abstraction selected in the Port maps tab combo.\n"
                        "  - Logical port name match is case-sensitive.\n");
                }

                //-----
                // Function: ComponentEditor_portmap_show::Execute()
                // Changed: 17.09.2026 — Logical port via ArgParse -logicalport= (drop positional).
                //-----
                QPair<int, QString> ComponentEditor_portmap_show::Execute(int argc, const char* argv[])
                {
                    if (argc < 6) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | ComponentEditor | cur businterface portmap show | Argument error.\n"
                                "    : Expected -logicalport= after show.\n"
                                "    : Usage: componenteditor cur businterface portmap show -logicalport=PORT\n"
                                "    : Type \"help componenteditor cur businterface portmap\" for command information.")
                        };
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("logicalport"),
                        QStringLiteral("port"),
                    };
                    DashParseResult const dash =
                        ArgParse::ParseDashKeyValues(argc, argv, 5, allowedKeys);
                    if (!dash.Ok)
                    {
                        return {
                            TCL_ERROR,
                            QStringLiteral("ComponentEditor | portmap show: %1").arg(dash.Error)
                        };
                    }

                    QString logicalPort = dash.Values.value(QStringLiteral("logicalport")).trimmed();
                    if (logicalPort.isEmpty())
                    {
                        logicalPort = dash.Values.value(QStringLiteral("port")).trimmed();
                    }
                    if (logicalPort.isEmpty()) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | ComponentEditor | cur businterface portmap show | Argument error.\n"
                                "    : Logical port name must not be empty (-logicalport=).")
                        };
                    }

                    AL_UI::BusInterfacePortMapViewContext viewContext;
                    QString resolveError;
                    if (!TryResolveBusInterfacePortMapView(_ModelMain, viewContext, resolveError)) {
                        return { TCL_ERROR, resolveError };
                    }

                    AL_KactusAPI::PortMapInterface* portMapInterface = viewContext.PortMapInterface;
                    if (!portMapInterface) {
                        return {
                            TCL_ERROR,
                            QString("[ ERROR ] | ComponentEditor | cur businterface portmap show | View error.\n"
                                "    : Port map interface is not available.")
                        };
                    }

                    const std::string logicalPortStd = logicalPort.toStdString();
                    QStringList mappingLines;
                    const int itemCount = portMapInterface->itemCount();
                    for (int i = 0; i < itemCount; ++i) {
                        if (portMapInterface->getLogicalPortName(i) != logicalPortStd) {
                            continue;
                        }

                        if (portMapInterface->hasPhysicalPort(i)) {
                            const QString physicalPort =
                                QString::fromStdString(portMapInterface->getPhysicalPortName(i));
                            mappingLines.append(QStringLiteral("    - physical: %1").arg(physicalPort));
                            continue;
                        }

                        const QString tieOff =
                            QString::fromStdString(portMapInterface->getLogicalTieOffExpression(i));
                        if (!tieOff.isEmpty()) {
                            mappingLines.append(QStringLiteral("    - tieoff: %1").arg(tieOff));
                        }
                        else {
                            mappingLines.append(QStringLiteral("    - (unmapped)"));
                        }
                    }

                    const VLNV componentVlnv = viewContext.Component
                        ? viewContext.Component->getVlnv()
                        : VLNV();

                    if (mappingLines.isEmpty()) {
                        return {
                            TCL_OK,
                            QString("[ INFO ] | ComponentEditor | cur businterface portmap show %1\n"
                                "    component: %2\n"
                                "    bus interface: %3\n"
                                "    abstraction: %4\n"
                                "    (no port map for logical \"%1\")")
                                .arg(logicalPort)
                                .arg(componentVlnv.toString())
                                .arg(viewContext.BusInterfaceName)
                                .arg(viewContext.AbstractionReference)
                        };
                    }

                    QString resultText = QString("[ INFO ] | ComponentEditor | cur businterface portmap show %1\n"
                        "    component: %2\n"
                        "    bus interface: %3\n"
                        "    abstraction: %4\n"
                        "    mapping(s) for logical \"%1\":\n")
                        .arg(logicalPort)
                        .arg(componentVlnv.toString())
                        .arg(viewContext.BusInterfaceName)
                        .arg(viewContext.AbstractionReference);

                    for (const QString& line : mappingLines) {
                        resultText += line + QLatin1Char('\n');
                    }

                    return { TCL_OK, resultText };
                }
            }
        }
    }
}
