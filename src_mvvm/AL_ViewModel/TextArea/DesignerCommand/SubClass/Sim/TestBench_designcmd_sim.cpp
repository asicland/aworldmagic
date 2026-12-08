#include <AL_ViewModel/BuildOptions.h>

#include <AL_Interface/Model.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Client/Utils/TestBench.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/TestBench.h>
#include <UI/Dialogs/MakeTestBenchOptionDialog/MetroMakeTestBenchOptionDialog.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Sim
            {
                namespace
                {
                    namespace Local
                    {
                        //-----
                        // Function: Local::ProjectModel()
                        // Date: 16.11.2026
                        // Returns the project model that owns the simulation config items.
                        //-----
                        QSharedPointer<AL_Interface::ModelProject> ProjectModel(
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            if (modelMain.isNull())
                            {
                                return QSharedPointer<AL_Interface::ModelProject>();
                            }
                            return modelMain->ModelProject();
                        }

                        //-----
                        // Function: Local::FileName()
                        // Changed: 19.11.2026 — The verb is sim tb filename.
                        // Date: 16.11.2026
                        // Prints the make-testbench script path stored on the project model.
                        //-----
                        QPair<int, QString> FileName(
                            int argc,
                            const char* argv[],
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            const bool filenameToken = (argc == 3)
                                && (QString::fromUtf8(argv[2]).compare(QStringLiteral("filename"), Qt::CaseInsensitive) == 0);
                            if (!filenameToken)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            const QSharedPointer<AL_Interface::ModelProject> project = ProjectModel(modelMain);
                            if (project.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before reading awm.sim_cfg.json."));
                            }

                            // Make-testbench script path stored by the project model. Added: 16.11.2026
                            const QSharedPointer<AL_Sim::Config::Item::TestBench> config = project->GetSimConfigTestBench();
                            // Changed: 18.11.2026 — Read test_bench.sh_path_file through GetShLocalPathFileName()
                            // and GetShRemotePathFileName().
                            // Changed: 18.11.2026 — Script getters no longer take a clock. Tokens stay in the path.
                            // Changed: 18.11.2026 — Pass now into the test_bench script getters.
                            const QString localPath = config.isNull() ? QString() : config->GetShLocalPathFileName();
                            if (localPath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_bench.sh_path_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_AWM root."));
                            }

#if (AWM_OS == AWM_OS_WIN)
                            const QString remotePath = config->GetShRemotePathFileName();
                            if (remotePath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Remote test_bench.sh_path_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the remote REPO_AWM root."));
                            }

                            return qMakePair(TCL_OK, QStringLiteral("LocalPath: %1\nRemotePath: %2").arg(localPath, remotePath));
#else
                            return qMakePair(TCL_OK, localPath);
#endif
                        }

                        //-----
                        // Function: Local::Shell()
                        // Changed: 19.11.2026 — sim tb sh is handled with sim tb filename.
                        // Date: 16.11.2026
                        // Prints the testbench shell path and the text of the local script.
                        // Windows also prints the remote path.
                        //-----
                        QPair<int, QString> Shell(
                            int argc,
                            const char* argv[],
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            const bool shToken = (argc == 3)
                                && (QString::fromUtf8(argv[2]).compare(QStringLiteral("sh"), Qt::CaseInsensitive) == 0);
                            if (!shToken)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            const QSharedPointer<AL_Interface::ModelProject> project = ProjectModel(modelMain);
                            if (project.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before reading awm.sim_cfg.json."));
                            }

                            // Make-testbench script path stored by the project model. Added: 16.11.2026
                            const QSharedPointer<AL_Sim::Config::Item::TestBench> config = project->GetSimConfigTestBench();
                            // Changed: 18.11.2026 — Read test_bench.sh_path_file through GetShLocalPathFileName()
                            // and GetShRemotePathFileName().
                            // Changed: 18.11.2026 — Script getters no longer take a clock. Tokens stay in the path.
                            // Changed: 18.11.2026 — Pass now into the test_bench script getters.
                            const QString localPath = config.isNull() ? QString() : config->GetShLocalPathFileName();
                            if (localPath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_bench.sh_path_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_AWM root."));
                            }

                            if (!QFileInfo(localPath).isFile())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testbench shell file does not exist.\n"
                                    "    : %1").arg(localPath));
                            }

#if (AWM_OS == AWM_OS_WIN)
                            const QString remotePath = config->GetShRemotePathFileName();
                            if (remotePath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Remote test_bench.sh_path_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the remote REPO_AWM root."));
                            }
#endif

                            QFile shellFile(localPath);
                            if (!shellFile.open(QIODevice::ReadOnly))
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testbench shell file could not be read.\n"
                                    "    : %1").arg(localPath));
                            }

                            // Script text from the local testbench shell file. Added: 16.11.2026
                            const QString shellText = QString::fromUtf8(shellFile.readAll());
                            shellFile.close();

#if (AWM_OS == AWM_OS_WIN)
                            return qMakePair(TCL_OK, QStringLiteral("LocalPath: %1\nRemotePath: %2\n\n%3")
                                .arg(localPath, remotePath, shellText));
#else
                            return qMakePair(TCL_OK, QStringLiteral("%1\n\n%2").arg(localPath, shellText));
#endif
                        }

                        //-----
                        // Function: Local::List()
                        // Date: 19.11.2026
                        // Lists remote test-bench directories the same way as client tb list.
                        // An empty list is the no-match info line.
                        //-----
                        QPair<int, QString> List(
                            int argc,
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            if (argc != 3)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            const QString projectPath = AwmProperties::Inst()->Project_Default()->Dir();
                            const QSharedPointer<AL_Interface::ModelProject> project = ProjectModel(modelMain);
                            if (projectPath.isEmpty() || project.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before listing test benches."));
                            }

                            const QSharedPointer<AL_Sim::Config::Item::TestBench> testBench = project->GetSimConfigTestBench();
                            if (testBench.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before listing test benches."));
                            }

                            // Matching remote directory names. Empty covers no match, an unresolved path, and a failed remote command. Added: 19.11.2026
                            const QStringList names = AL_Behavior::Client::Utils::TestBench::ListEx1(
                                testBench,
                                project->GetSimConfigToolServer());
                            if (names.isEmpty())
                            {
                                return qMakePair(TCL_OK, QStringLiteral("[ INFO ] | Sim | tb list - no test bench matched."));
                            }

                            return qMakePair(TCL_OK, names.join(QLatin1Char('\n')) + QLatin1Char('\n'));
                        }

                        //-----
                        // Function: Local::Delete()
                        // Changed: 20.11.2026 — Emit the shared delete signal. MakeTestBench calls Delete.
                        // Date: 20.11.2026
                        // Requests deletion of one remote test-bench directory named by -name=.
                        // The log line is written by Utils::TestBench::Delete.
                        //-----
                        QPair<int, QString> Delete(
                            int argc,
                            const char* argv[],
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            static QSet<QString> const allowedKeys = {
                                QStringLiteral("name"),
                            };
                            const DashParseResult dash = ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                            // Child directory name from -name=. Added: 20.11.2026
                            const QString name = dash.Ok
                                ? dash.Values.value(QStringLiteral("name")).trimmed()
                                : QString();
                            if (!dash.Ok || name.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            const QString projectPath = AwmProperties::Inst()->Project_Default()->Dir();
                            const QSharedPointer<AL_Interface::ModelProject> project = ProjectModel(modelMain);
                            if (projectPath.isEmpty() || project.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before deleting a test bench."));
                            }

                            const QSharedPointer<AL_Sim::Config::Item::TestBench> testBench = project->GetSimConfigTestBench();
                            if (testBench.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before deleting a test bench."));
                            }

                            // Changed: 20.11.2026 — One delete path. The slot calls TestBench::Delete.
                            emit AwmSignal2::GetInst()->signalProjectDesignSimulationDeleteTestBench(
                                QStringList{ name });
                            return qMakePair(TCL_OK, QStringLiteral("[ INFO ] | Sim | tb delete - requested %1.\n").arg(name));
                        }

                        //-----
                        // Function: Local::Build()
                        // Date: 19.11.2026
                        // Starts Make TestBench for one system component and one view.
                        // Legacy stays unchecked. The select card is not opened.
                        //-----
                        QPair<int, QString> Build(
                            int argc,
                            const char* argv[],
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            const QSharedPointer<AL_Interface::ModelProject> project = ProjectModel(modelMain);
                            if (project.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Project is not open.\n"
                                    "    : Open a project before reading awm.sim_cfg.json."));
                            }

                            static QSet<QString> const allowedKeys = {
                                QStringLiteral("vlnv"),
                                QStringLiteral("view"),
                            };
                            const DashParseResult dash = ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                            const QString vlnvText = dash.Ok
                                ? dash.Values.value(QStringLiteral("vlnv")).trimmed()
                                : QString();
                            const QString viewName = dash.Ok
                                ? dash.Values.value(QStringLiteral("view")).trimmed()
                                : QString();
                            if (!dash.Ok || vlnvText.isEmpty() || viewName.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            // vendor:library:name:version for a component. Added: 19.11.2026
                            const VLNV vlnv(VLNV::COMPONENT, vlnvText);
                            if (!vlnv.isValid() || !vlnv.IsLibrary_system_component())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | VLNV must be a system component vendor:library:name:version.\n"
                                    "    : %1").arg(vlnvText));
                            }

                            const QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = project->GetProjectDesignHandler();
                            if (handler.isNull() || !handler->contains(vlnv))
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | System component was not found.\n"
                                    "    : %1").arg(vlnv.toString()));
                            }

                            // Same clock make_tb uses for the bench name and the shell. Added: 19.11.2026
                            emit AwmSignal2::GetInst()->signalProjectDesignSimulationMakeTestBench(
                                vlnv,
                                viewName,
                                false,
                                QDateTime::currentDateTime());

                            return qMakePair(TCL_OK, QStringLiteral("VLNV: %1\nView: %2")
                                .arg(vlnv.toString(), viewName));
                        }

                        //-----
                        // Function: Local::OptionOnOff()
                        // Date: 20.11.2026
                        // Prints on or off for one Make TestBench file-sync flag.
                        //-----
                        QString OptionOnOff(bool enabled)
                        {
                            return enabled ? QStringLiteral("on") : QStringLiteral("off");
                        }

                        //-----
                        // Function: Local::OptionKnown()
                        // Date: 20.11.2026
                        // True for the four Make TestBench option tokens.
                        //-----
                        bool OptionKnown(const QString& name)
                        {
                            return name.compare(QStringLiteral("awm"), Qt::CaseInsensitive) == 0
                                || name.compare(QStringLiteral("design"), Qt::CaseInsensitive) == 0
                                || name.compare(QStringLiteral("sim"), Qt::CaseInsensitive) == 0
                                || name.compare(QStringLiteral("tool"), Qt::CaseInsensitive) == 0;
                        }

                        //-----
                        // Function: Local::OptionRead()
                        // Date: 20.11.2026
                        // Reads one named Make TestBench option. Unknown names fail.
                        //-----
                        bool OptionRead(const QString& name, bool* enabled)
                        {
                            if (name.compare(QStringLiteral("awm"), Qt::CaseInsensitive) == 0)
                            {
                                *enabled = AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncAwmFile();
                                return true;
                            }
                            if (name.compare(QStringLiteral("design"), Qt::CaseInsensitive) == 0)
                            {
                                *enabled = AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncDesignFile();
                                return true;
                            }
                            if (name.compare(QStringLiteral("sim"), Qt::CaseInsensitive) == 0)
                            {
                                *enabled = AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncSimFile();
                                return true;
                            }
                            if (name.compare(QStringLiteral("tool"), Qt::CaseInsensitive) == 0)
                            {
                                *enabled = AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncToolFile();
                                return true;
                            }
                            return false;
                        }

                        //-----
                        // Function: Local::OptionWrite()
                        // Date: 20.11.2026
                        // Stores one named Make TestBench option. Unknown names fail.
                        //-----
                        bool OptionWrite(const QString& name, bool enabled)
                        {
                            if (name.compare(QStringLiteral("awm"), Qt::CaseInsensitive) == 0)
                            {
                                AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncAwmFile(enabled);
                                return true;
                            }
                            if (name.compare(QStringLiteral("design"), Qt::CaseInsensitive) == 0)
                            {
                                AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncDesignFile(enabled);
                                return true;
                            }
                            if (name.compare(QStringLiteral("sim"), Qt::CaseInsensitive) == 0)
                            {
                                AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncSimFile(enabled);
                                return true;
                            }
                            if (name.compare(QStringLiteral("tool"), Qt::CaseInsensitive) == 0)
                            {
                                AL_Comm::Props::Project::Default_sim::Set_MakeTbOption_SyncToolFile(enabled);
                                return true;
                            }
                            return false;
                        }

                        //-----
                        // Function: Local::OptionStateLine()
                        // Date: 20.11.2026
                        // One line "awm: on" for a known option token.
                        //-----
                        QString OptionStateLine(const QString& name)
                        {
                            bool enabled = false;
                            OptionRead(name, &enabled);
                            return QStringLiteral("%1: %2").arg(name.toLower(), OptionOnOff(enabled));
                        }

                        //-----
                        // Function: Local::OptionAllStates()
                        // Date: 20.11.2026
                        // The four Make TestBench option lines, one per token.
                        //-----
                        QString OptionAllStates()
                        {
                            return QStringLiteral("awm: %1\ndesign: %2\nsim: %3\ntool: %4\n")
                                .arg(OptionOnOff(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncAwmFile()),
                                    OptionOnOff(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncDesignFile()),
                                    OptionOnOff(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncSimFile()),
                                    OptionOnOff(AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncToolFile()));
                        }

                        //-----
                        // Function: Local::Option()
                        // Changed: 20.11.2026 — sim tb option with no arguments prints every option.
                        // Date: 20.11.2026
                        // sim tb option prints all flags. -name= -action= and -gui follow.
                        // Linux rejects every form except the bare sim tb option list.
                        // A missing -action is show.
                        //-----
                        QPair<int, QString> Option(int argc, const char* argv[])
                        {
                            // Bare sim tb option lists awm, design, sim, and tool. Added: 20.11.2026
                            if (argc == 3)
                            {
                                return qMakePair(TCL_OK, OptionAllStates());
                            }
#if (AWM_OS != AWM_OS_WIN)
                            Q_UNUSED(argv)
                            return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Make TestBench options are available on Windows only.\n"
                                "    : Type \"help sim tb\" or \"? sim tb\" to get command information."));
#else
                            static QSet<QString> const allowedKeys = {
                                QStringLiteral("name"),
                                QStringLiteral("action"),
                            };
                            static QSet<QString> const flagKeys = {
                                QStringLiteral("gui"),
                            };
                            const DashParseResult dash = ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys, flagKeys);
                            if (!dash.Ok)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : %1"
                                    "    : Names are awm, design, sim, tool.\n"
                                    "    : Type \"help sim tb\" or \"? sim tb\" to get command information.").arg(dash.Error));
                            }

                            const bool gui = dash.Values.contains(QStringLiteral("gui"));
                            const bool hasName = dash.Values.contains(QStringLiteral("name"));
                            const bool hasAction = dash.Values.contains(QStringLiteral("action"));
                            if (gui && (hasName || hasAction))
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : -gui cannot be combined with -name or -action.\n"
                                    "    : Names are awm, design, sim, tool.\n"
                                    "    : Type \"help sim tb\" or \"? sim tb\" to get command information."));
                            }
                            if (gui)
                            {
                                const bool accepted = AL_UI2::MetroMakeTestBenchOptionDialog::Exec(
                                    QApplication::activeWindow());
                                if (!accepted)
                                {
                                    return qMakePair(TCL_OK, QStringLiteral("[ INFO ] | Sim | tb option - canceled.\n"));
                                }
                                return qMakePair(TCL_OK, OptionAllStates());
                            }
                            if (!hasName)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : -name is required unless -gui is used.\n"
                                    "    : Names are awm, design, sim, tool.\n"
                                    "    : Type \"help sim tb\" or \"? sim tb\" to get command information."));
                            }

                            const QString name = dash.Values.value(QStringLiteral("name")).trimmed();
                            if (!OptionKnown(name))
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Unknown option name : %1\n"
                                    "    : Names are awm, design, sim, tool.\n"
                                    "    : Type \"help sim tb\" or \"? sim tb\" to get command information.").arg(name));
                            }

                            const QString action = hasAction
                                ? dash.Values.value(QStringLiteral("action")).trimmed()
                                : QStringLiteral("show");
                            if (action.compare(QStringLiteral("show"), Qt::CaseInsensitive) == 0)
                            {
                                return qMakePair(TCL_OK, OptionStateLine(name) + QLatin1Char('\n'));
                            }
                            if (action.compare(QStringLiteral("on"), Qt::CaseInsensitive) == 0
                                || action.compare(QStringLiteral("off"), Qt::CaseInsensitive) == 0)
                            {
                                if (!OptionWrite(name, action.compare(QStringLiteral("on"), Qt::CaseInsensitive) == 0))
                                {
                                    return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                        "    : Unknown option name : %1\n"
                                        "    : Names are awm, design, sim, tool.\n"
                                        "    : Type \"help sim tb\" or \"? sim tb\" to get command information.").arg(name));
                                }
                                return qMakePair(TCL_OK, OptionStateLine(name) + QLatin1Char('\n'));
                            }

                            return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                "    : -action must be on, off, or show.\n"
                                "    : Names are awm, design, sim, tool.\n"
                                "    : Type \"help sim tb\" or \"? sim tb\" to get command information."));
#endif
                        }
                    }
                }

                //-----
                // Function: TestBench::TestBench()
                // Date: 19.11.2026
                // Default constructor. The model is attached by the other constructor.
                //-----
                TestBench::TestBench()
                {
                }

                //-----
                // Function: TestBench::TestBench()
                // Date: 19.11.2026
                // Stores the project model used to read the test-bench config.
                //-----
                TestBench::TestBench(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: TestBench::Help()
                // Changed: 20.11.2026 — Document sim tb delete -name=.
                // Changed: 20.11.2026 — Document bare sim tb option, which prints every file-sync flag.
                // Changed: 20.11.2026 — Document sim tb option -name= -action= and sim tb option -gui.
                // Changed: 19.11.2026 — Document sim tb build -vlnv= -view=.
                // Changed: 19.11.2026 — Document sim tb list.
                // Date: 19.11.2026
                // Usage for sim tb filename, sim tb sh, sim tb list, sim tb delete, sim tb build, and sim tb option.
                //-----
                QString TestBench::Help()
                {
#if (AWM_OS == AWM_OS_WIN)
                    return QStringLiteral(
                        "Usage:\n"
                        "  sim tb filename\n"
                        "  sim tb sh\n"
                        "  sim tb list\n"
                        "  sim tb delete -name=<TB Name>\n"
                        "  sim tb build -vlnv=<VLNV> -view=<View>\n"
                        "  sim tb option\n"
                        "  sim tb option -name=<awm|design|sim|tool> [-action=on|off|show]\n"
                        "  sim tb option -gui\n"
                        "\n"
                        "filename: Print LocalPath and RemotePath of the make-testbench script (test_bench.sh_file).\n"
                        "sh: Print LocalPath, RemotePath, and the text of the testbench shell file.\n"
                        "list: List remote test-bench directories whose names match test_bench.tb_name.\n"
                        "delete: Delete one remote test-bench directory by exact name.\n"
                        "build: Start Make TestBench for that system component and view. The select card is not opened.\n"
                        "option: With no arguments, print every file-sync option. -name shows or sets one option.\n"
                        "  Omit -action to show that option. -gui opens the Make TestBench Options dialog.\n"
                        "Type \"help sim tb\" for details.\n");
#else
                    return QStringLiteral(
                        "Usage:\n"
                        "  sim tb filename\n"
                        "  sim tb sh\n"
                        "  sim tb list\n"
                        "  sim tb delete -name=<TB Name>\n"
                        "  sim tb build -vlnv=<VLNV> -view=<View>\n"
                        "  sim tb option\n"
                        "  sim tb option -name=<awm|design|sim|tool> [-action=on|off|show]\n"
                        "  sim tb option -gui\n"
                        "\n"
                        "filename: Print the absolute make-testbench script path (test_bench.sh_file).\n"
                        "sh: Print the testbench shell path and the text of that file.\n"
                        "list: List remote test-bench directories whose names match test_bench.tb_name.\n"
                        "delete: Delete one remote test-bench directory by exact name.\n"
                        "build: Start Make TestBench for that system component and view. The select card is not opened.\n"
                        "option: With no arguments, print every file-sync option. Changing an option is Windows only.\n"
                        "Type \"help sim tb\" for details.\n");
#endif
                }

                //-----
                // Function: TestBench::Execute()
                // Changed: 20.11.2026 — Dispatch sim tb delete.
                // Changed: 20.11.2026 — Dispatch sim tb option.
                // Changed: 19.11.2026 — Dispatch sim tb build.
                // Changed: 19.11.2026 — Dispatch sim tb list.
                // Date: 19.11.2026
                // Dispatches sim tb filename, sim tb sh, sim tb list, sim tb delete, sim tb build, and sim tb option.
                //-----
                QPair<int, QString> TestBench::Execute(int argc, const char* argv[])
                {
                    const QString subCommand = (argc >= 3)
                        ? QString::fromUtf8(argv[2])
                        : QString();
                    if (subCommand.compare(QStringLiteral("option"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::Option(argc, argv);
                    }
                    if (subCommand.compare(QStringLiteral("build"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::Build(argc, argv, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("delete"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::Delete(argc, argv, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("list"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::List(argc, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("filename"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::FileName(argc, argv, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("sh"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::Shell(argc, argv, _ModelMain);
                    }

                    return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help sim\" or \"? sim\" to get command information."));
                }
            }
        }
    }
}
