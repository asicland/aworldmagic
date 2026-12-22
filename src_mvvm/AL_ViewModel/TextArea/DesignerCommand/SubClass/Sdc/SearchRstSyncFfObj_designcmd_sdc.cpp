#include <AL_ViewModel/BuildOptions.h>

#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXActModels/DesignCommon.h>
#include <AL_Interface/Model.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sdc/SearchRstSyncFfObj.h>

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
                    }
                }

                //-----
                // Function: SearchRstSyncFfObj::SearchRstSyncFfObj()
                // Date: 16.12.2026
                // Leaves the model empty. The other constructor attaches it.
                //-----
                SearchRstSyncFfObj::SearchRstSyncFfObj()
                {
                }

                //-----
                // Function: SearchRstSyncFfObj::SearchRstSyncFfObj()
                // Date: 16.12.2026
                // Stores the application model. The interpreter is unused.
                //-----
                SearchRstSyncFfObj::SearchRstSyncFfObj(
                    Tcl_Interp* tcl_Interp,
                    QSharedPointer<AL_Interface::ModelMain> modelMain)
                {
                    Q_UNUSED(tcl_Interp);
                    _ModelMain = modelMain;
                }

                //-----
                // Function: SearchRstSyncFfObj::Help()
                // Date: 16.12.2026
                // Usage for sdc search rst_sync_ff_obj.
                //-----
                QString SearchRstSyncFfObj::Help()
                {
                    return QStringLiteral(
                        "List instances of one component under a design root.\n"
                        "\n"
                        "Usage:\n"
                        "  sdc search rst_sync_ff_obj -design_root_vlnv=vendor:library:name:version -comp_vlnv=vendor:library:name:version\n"
                        "\n"
                        "The first hierarchical view of the design root is searched.\n"
                        "The first line is the instance count. Each following line is\n"
                        "one instance path from the design root.\n");
                }

                //-----
                // Function: SearchRstSyncFfObj::Execute()
                // Date: 16.12.2026
                // Calls DesignCommon::GetComponentInstancePaths and prints the lines.
                //-----
                QPair<int, QString> SearchRstSyncFfObj::Execute(int argc, const char* argv[])
                {
                    if (argc < 3 || QString::fromUtf8(argv[2]).compare(QStringLiteral("rst_sync_ff_obj"), Qt::CaseInsensitive) != 0)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Command error.\n"
                            "    : Unknown command : search\n"
                            "    : Type \"help sdc\" or \"? sdc\" to get command information."));
                    }

                    if (_ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Project is not open.\n"
                            "    : Open a project before searching rst_sync_ff_obj."));
                    }

                    static QSet<QString> const allowedKeys = {
                        QStringLiteral("design_root_vlnv"),
                        QStringLiteral("comp_vlnv"),
                    };
                    DashParseResult const dash = ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                    if (!dash.Ok)
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help sdc search rst_sync_ff_obj\" or \"? sdc search rst_sync_ff_obj\" to get command information."));
                    }

                    QString const designRootText = dash.Values.value(QStringLiteral("design_root_vlnv")).trimmed();
                    QString const componentText = dash.Values.value(QStringLiteral("comp_vlnv")).trimmed();
                    if (designRootText.isEmpty() || componentText.isEmpty())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : -design_root_vlnv and -comp_vlnv are required.\n"
                            "    : Type \"help sdc search rst_sync_ff_obj\" or \"? sdc search rst_sync_ff_obj\" to get command information."));
                    }

                    VLNV designRootVlnv;
                    QString designRootError;
                    if (!Local::ComponentVlnv(designRootText, designRootVlnv, designRootError))
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : %1").arg(designRootError));
                    }

                    VLNV componentVlnv;
                    QString componentError;
                    if (!Local::ComponentVlnv(componentText, componentVlnv, componentError))
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Argument error.\n"
                            "    : %1").arg(componentError));
                    }

                    QSharedPointer<AL_Behavior::IPXActModels::DesignBase> const design =
                        AL_Behavior::IPXActModels::Factory::CreateDesignCommon(
                            _ModelMain->ModelProject()->GetProjectDesignHandler(),
                            _ModelMain->ModelProject()->GetProjectLibraryHandler());
                    if (design.isNull())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | Design behavior was not created."));
                    }

                    QString error;
                    QStringList const paths = design->GetComponentInstancePaths(
                        designRootVlnv,
                        componentVlnv,
                        &error);
                    if (!error.isEmpty())
                    {
                        return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sdc | %1").arg(error));
                    }

                    QStringList lines;
                    lines.append(QStringLiteral("[ INFO ] | Sdc | search rst_sync_ff_obj - %1").arg(paths.size()));
                    lines.append(paths);
                    return qMakePair(TCL_OK, lines.join(QStringLiteral("\n")));
                }
            }
        }
    }
}
