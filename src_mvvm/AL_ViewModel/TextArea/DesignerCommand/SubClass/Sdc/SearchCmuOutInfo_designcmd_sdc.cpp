#include <AL_ViewModel/BuildOptions.h>

#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXActModels/DesignCommon.h>
#include <AL_Interface/Model.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sdc/SearchCmuOutInfo.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sdc
            {
                namespace
                {
                    namespace Local
                    {
                        //-----
                        // Function: Local::ComponentVlnv()
                        // Date: 16.12.2026
                        // Split vendor:library:name:version into a component VLNV.
                        //-----
                        bool ComponentVlnv(QString const& text, VLNV& vlnv, QString& error)
                        {
                            QStringList const parts = text.trimmed().split(QLatin1Char(':'));
                            if (parts.size() != 4)
                            {
                                error = QStringLiteral("VLNV must be vendor:library:name:version.");
                                return false;
                            }

                            QString const vendor = parts.at(0).trimmed();
                            QString const library = parts.at(1).trimmed();
                            QString const name = parts.at(2).trimmed();
                            QString const version = parts.at(3).trimmed();
                            if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty())
                            {
                                error = QStringLiteral("VLNV must be vendor:library:name:version.");
                                return false;
                            }

                            vlnv = VLNV(VLNV::COMPONENT, vendor, library, name, version);
                            return true;
                        }

                        //-----
                        // Function: Local::IsOneOf()
                        // Date: 16.12.2026
                        // True when text matches one allowed word without case.
                        //-----
                        bool IsOneOf(QString const& text, QStringList const& allowed)
                        {
                            for (QString const& word : allowed)
                            {
                                if (text.compare(word, Qt::CaseInsensitive) == 0)
                                {
                                    return true;
                                }
                            }

                            return false;
                        }
                    }
                }

                //-----
                // Function: SearchCmuOutInfo::SearchCmuOutInfo()
                // Date: 16.12.2026
                // Leaves the model empty. The other constructor attaches it.
                //-----
                SearchCmuOutInfo::SearchCmuOutInfo()
                {
                }

                //-----
                // Function: SearchCmuOutInfo::SearchCmuOutInfo()
                // Date: 16.12.2026
                // Stores the application model. The interpreter is unused.
                //-----
                SearchCmuOutInfo::SearchCmuOutInfo(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    Q_UNUSED(tcl_Interp);
                    _ModelMain = modelMain;
                }

                //-----
                // Function: SearchCmuOutInfo::Help()
                // Changed: 16.12.2026 — Document optional -mode and -dir. Omitted values are all.
                // Date: 16.12.2026
                // Usage for sdc search cmu_out_info.
                //-----
                QString SearchCmuOutInfo::Help()
                {
                    return QStringLiteral(
                        "List if_clock physical ports on one component instance.\n"
                        "\n"
                        "Usage:\n"
                        "  sdc search cmu_out_info -chip_vlnv=vendor:library:name:version -view=VIEW -cmu_unit=INSTANCE [-mode=MODE] [-dir=DIR]\n"
                        "\n"
                        "MODE is master, slave, system, or all. DIR is in, out, inout, or all.\n"
                        "Omitted -mode and -dir are all. The bus type is asicland:if_clock:clock:1.0.\n"
                        "The first line is the port count. Each following line is\n"
                        "the bus name and one physical port, including names that end in _en.\n");
                }

                //-----
                // Function: SearchCmuOutInfo::Execute()
                // Changed: 16.12.2026 — Pass -mode and -dir. A missing key is all.
                // Date: 16.12.2026
                // Calls DesignCommon::GetBusInterfacePhysicalPortNames and prints the lines.
                //-----
                QPair<int, QString> SearchCmuOutInfo::Execute(int argc, const char* argv[])
                {
                    if (argc < 3 || QString::fromUtf8(argv[2]).compare(QStringLiteral("cmu_out_info"), Qt::CaseInsensitive) != 0)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Command error.\n"
                            "    : Unknown command : search\n"
                            "    : Type \"help sdc\" or \"? sdc\" to get command information."));
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Project is not open.\n"
                            "    : Open a project before searching cmu_out_info."));
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("chip_vlnv"),
                        QStringLiteral("view"),
                        QStringLiteral("cmu_unit"),
                        QStringLiteral("mode"),
                        QStringLiteral("dir"),
                    };
                    DashParseResult const dash = ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                    if (!dash.Ok)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help sdc search cmu_out_info\" or \"? sdc search cmu_out_info\" to get command information."));
                    }

                    QString const chipVlnvText = dash.Values.value(QStringLiteral("chip_vlnv")).trimmed();
                    QString const viewName = dash.Values.value(QStringLiteral("view")).trimmed();
                    QString const cmuUnit = dash.Values.value(QStringLiteral("cmu_unit")).trimmed();
                    // Changed: 16.12.2026 — A missing -mode or -dir is all. An empty value is an error.
                    QString const interfaceMode = dash.Values.contains(QStringLiteral("mode"))
                        ? dash.Values.value(QStringLiteral("mode")).trimmed()
                        : QStringLiteral("all");
                    QString const direction = dash.Values.contains(QStringLiteral("dir"))
                        ? dash.Values.value(QStringLiteral("dir")).trimmed()
                        : QStringLiteral("all");
                    if (chipVlnvText.isEmpty() || viewName.isEmpty() || cmuUnit.isEmpty())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : -chip_vlnv, -view, and -cmu_unit are required.\n"
                            "    : Type \"help sdc search cmu_out_info\" or \"? sdc search cmu_out_info\" to get command information."));
                    }

                    if (!Local::IsOneOf(interfaceMode, {
                            QStringLiteral("master"),
                            QStringLiteral("slave"),
                            QStringLiteral("system"),
                            QStringLiteral("all"),
                        })
                        || !Local::IsOneOf(direction, {
                            QStringLiteral("in"),
                            QStringLiteral("out"),
                            QStringLiteral("inout"),
                            QStringLiteral("all"),
                        }))
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : -mode is master, slave, system, or all. -dir is in, out, inout, or all.\n"
                            "    : Type \"help sdc search cmu_out_info\" or \"? sdc search cmu_out_info\" to get command information."));
                    }

                    VLNV chipVlnv;
                    QString vlnvError;
                    if (!Local::ComponentVlnv(chipVlnvText, chipVlnv, vlnvError))
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : %1").arg(vlnvError));
                    }

                    QSharedPointer<AL_Behavior::IPXActModels::DesignBase> const design =
                        AL_Behavior::IPXActModels::Factory::CreateDesignCommon(
                            _ModelMain->ModelProject()->GetProjectDesignHandler(),
                            _ModelMain->ModelProject()->GetProjectLibraryHandler());
                    if (design.isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Design behavior was not created."));
                    }

                    VLNV const busIfVlnv(
                        VLNV::BUSDEFINITION,
                        QStringLiteral("asicland"),
                        QStringLiteral("if_clock"),
                        QStringLiteral("clock"),
                        QStringLiteral("1.0"));
                    QString error;
                    QStringList const ports = design->GetBusInterfacePhysicalPortNames(
                        chipVlnv,
                        viewName,
                        cmuUnit,
                        busIfVlnv,
                        interfaceMode,
                        direction,
                        &error);
                    if (!error.isEmpty())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | %1").arg(error));
                    }

                    QStringList lines;
                    lines.append(QStringLiteral("[ INFO ] | Sdc | search cmu_out_info - %1").arg(ports.size()));
                    lines.append(ports);
                    return qMakePair(TCL_OK, lines.join(QStringLiteral("\n")));
                }
            }
        }
    }
}
