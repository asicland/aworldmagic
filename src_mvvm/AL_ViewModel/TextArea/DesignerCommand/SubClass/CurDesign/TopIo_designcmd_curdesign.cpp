#include <AL_ViewModel/BuildOptions.h>

#include <AL_Behavior/Factory.h>
#include <AL_Behavior/CurDesign/TopIO.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Context.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/TopIo.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace CurDesign
            {
                namespace
                {
                    namespace Local
                    {
                        //-----
                        // Function: Local::CanonicalWord()
                        // Date: 17.12.2026
                        // Return the allowed spelling that matches text, or an empty string.
                        //-----
                        QString CanonicalWord(QString const& text, QStringList const& allowed)
                        {
                            for (QString const& word : allowed)
                            {
                                if (text.compare(word, Qt::CaseInsensitive) == 0)
                                {
                                    return word;
                                }
                            }

                            return QString();
                        }
                    }
                }

                //-----
                // Function: TopIo::TopIo()
                // Date: 17.12.2026
                // Leaves the model empty. The other constructor attaches it.
                //-----
                TopIo::TopIo()
                {
                }

                //-----
                // Function: TopIo::TopIo()
                // Date: 17.12.2026
                // Stores the application model. The interpreter is unused.
                //-----
                TopIo::TopIo(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: TopIo::Help()
                // Changed: 17.12.2026 — Describe the boundary bus as a bus interface
                // of the focused design's component.
                // Date: 17.12.2026
                // Usage for curdesign topio.
                //-----
                QString TopIo::Help()
                {
                    return QStringLiteral(
                        "Show port maps of one boundary bus on the focused design.\n"
                        "\n"
                        "Usage:\n"
                        "  curdesign topio -bus_name=BUS [-action=show|get|set]\n"
                        "\n"
                        "-bus_name is required. An omitted -action is show.\n"
                        "A boundary bus is a bus interface on the focused design's component.\n"
                        "show prints each port map of that bus interface.\n"
                        "get and set log the request and do not change the design.\n");
                }

                //-----
                // Function: TopIo::Execute()
                // Changed: 17.12.2026 — Load the boundary bus and port maps through CurDesign::TopIO.
                // Changed: 17.12.2026 — Match -bus_name against the focused design's
                // component bus interfaces. A design hierInterface is not required.
                // Date: 17.12.2026
                // show prints boundary-bus port maps. get and set only log.
                //-----
                QPair<int, QString> TopIo::Execute(int argc, const char* argv[])
                {
                    if (argc < 2
                        || QString::fromUtf8(argv[1]).compare(QStringLiteral("topio"), Qt::CaseInsensitive) != 0)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | Command error.\n"
                            "    : Unknown command.\n"
                            "    : Type \"help curdesign\" or \"? curdesign\" to get command information."));
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("action"),
                        QStringLiteral("bus_name"),
                    };
                    DashParseResult const dash = ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                    if (!dash.Ok)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | topio | Argument error.\n"
                            "    : %1\n"
                            "    : Type \"help curdesign topio\" or \"? curdesign topio\" to get command information.")
                            .arg(dash.Error));
                    }

                    if (!dash.Values.contains(QStringLiteral("bus_name"))
                        || dash.Values.value(QStringLiteral("bus_name")).trimmed().isEmpty())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | topio | Argument error.\n"
                            "    : -bus_name is required.\n"
                            "    : Type \"help curdesign topio\" or \"? curdesign topio\" to get command information."));
                    }

                    static QStringList const actions = {
                        QStringLiteral("show"),
                        QStringLiteral("get"),
                        QStringLiteral("set"),
                    };
                    QString const action = dash.Values.contains(QStringLiteral("action"))
                        ? Local::CanonicalWord(dash.Values.value(QStringLiteral("action")).trimmed(), actions)
                        : QStringLiteral("show");
                    if (dash.Values.contains(QStringLiteral("action")) && action.isEmpty())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | topio | Argument error.\n"
                            "    : -action is show, get, or set.\n"
                            "    : Type \"help curdesign topio\" or \"? curdesign topio\" to get command information."));
                    }

                    QString resolveError;
                    CurDesignVlnvPair vlnvPair;
                    if (!ResolveCurDesignVlnvs(_ModelMain, vlnvPair, resolveError))
                    {
                        return qMakePair(TCL_ERROR, resolveError);
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | topio | Model error.\n"
                            "    : ModelProject is not available."));
                    }

                    // Design handler passed into TopIO. Added: 17.12.2026
                    QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const projectDesignHandler =
                        _ModelMain->ModelProject()->GetProjectDesignHandler();
                    if (projectDesignHandler.isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | topio | Model error.\n"
                            "    : Project design handler is not available."));
                    }

                    // Changed: 17.12.2026 — Query the boundary bus through Factory::CreateTopIO.
                    // show reads port maps. get and set only need the stored bus name.
                    // Boundary-bus behavior. The command does not construct TopIO. Added: 17.12.2026
                    QSharedPointer<AL_Behavior::CurDesign::TopIO> const topIo =
                        AL_Behavior::CurDesign::Factory::CreateTopIO(
                            projectDesignHandler,
                            _ModelMain->ModelProject()->GetProjectLibraryHandler());
                    // Requested bus interface name. Added: 17.12.2026
                    QString const requestedBusName = dash.Values.value(QStringLiteral("bus_name")).trimmed();
                    // show collects port maps. get and set only resolve the bus name. Added: 17.12.2026
                    bool const includePortMaps = action == QStringLiteral("show");
                    AL_Behavior::CurDesign::TopIO::QueryResult const query = topIo->Query(
                        vlnvPair.DesignVlnv,
                        vlnvPair.ComponentVlnv,
                        requestedBusName,
                        includePortMaps);
                    if (!query._Ok)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | CurDesign | topio | %1.\n"
                            "    : %2").arg(query._ErrorTitle, query._ErrorDetail));
                    }

                    if (!includePortMaps)
                    {
                        QString const logText = QStringLiteral("CurDesign | topio %1 bus_name=%2")
                            .arg(action, query._BusName);
                        ALOGD(logText);
                        return qMakePair(TCL_OK, QStringLiteral("[ INFO ] | %1").arg(logText));
                    }

                    QString resultText = QStringLiteral("[ INFO ] | CurDesign | topio show %1\n"
                        "    port maps (%2):\n")
                        .arg(query._BusName)
                        .arg(query._PortMapLines.size());
                    for (QString const& line : query._PortMapLines)
                    {
                        resultText += QStringLiteral("    %1\n").arg(line);
                    }

                    return qMakePair(TCL_OK, resultText);
                }
            }
        }
    }
}
