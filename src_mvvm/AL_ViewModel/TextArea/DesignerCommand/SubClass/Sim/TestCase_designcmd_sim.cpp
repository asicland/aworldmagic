#include <AL_ViewModel/BuildOptions.h>

#include <AL_Interface/Model.h>
#include <AL_Comm/Utils/String/Filter.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/TestCase.h>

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
                        // Changed: 19.11.2026 — The verb is sim tc filename.
                        // Changed: 16.11.2026 — Read GetSimConfigTestCase(). Do not create a config loader.
                        // Changed: 14.11.2026 — File-local function in an anonymous namespace.
                        // Date: 14.11.2026
                        // Resolves awm.sim_cfg.json. Windows also resolves the remote repo roots.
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

                            // XML path stored by the project model. Added: 16.11.2026
                            const QSharedPointer<AL_Sim::Config::Item::TestCase> config = project->GetSimConfigTestCase();
                            // Changed: 18.11.2026 — XML getters no longer take a clock. Tokens stay in the path.
                            // Changed: 18.11.2026 — Pass now into the test_case XML getters.
                            const QString localPath = config.isNull() ? QString() : config->GetXmlLocalPathFileName();
                            if (localPath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_case.xml_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_SIM root."));
                            }

#if (AWM_OS == AWM_OS_WIN)
                            const QString remotePath = config->GetXmlRemotePathFileName();
                            if (remotePath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Remote test_case.xml_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the remote REPO_SIM root."));
                            }

                            return qMakePair(TCL_OK, QStringLiteral("LocalPath: %1\nRemotePath: %2").arg(localPath, remotePath));
#else
                            return qMakePair(TCL_OK, localPath);
#endif
                        }

                        //-----
                        // Function: Local::Path()
                        // Changed: 19.11.2026 — The verb is sim tc path.
                        // Changed: 16.11.2026 — Read GetSourceLocalPathName() from the project model.
                        // Date: 16.11.2026
                        // Prints the testcase directory from awm.sim_cfg.json testcase_path.
                        // Windows also resolves that directory against the remote repo roots.
                        //-----
                        QPair<int, QString> Path(
                            int argc,
                            const char* argv[],
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            const bool pathToken = (argc == 3)
                                && (QString::fromUtf8(argv[2]).compare(QStringLiteral("path"), Qt::CaseInsensitive) == 0);
                            if (!pathToken)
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

                            // Source directory stored by the project model. Added: 16.11.2026
                            const QSharedPointer<AL_Sim::Config::Item::TestCase> config = project->GetSimConfigTestCase();
                            // Changed: 18.11.2026 — Source getters no longer take a clock. Tokens stay in the path.
                            // Changed: 18.11.2026 — Pass now into the test_case source getters.
                            const QString localPath = config.isNull() ? QString() : config->GetSourceLocalPathName();
                            if (localPath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_case.path was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_SIM root."));
                            }

#if (AWM_OS == AWM_OS_WIN)
                            const QString remotePath = config->GetSourceRemotePathName();
                            if (remotePath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Remote test_case.path was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the remote REPO_SIM root."));
                            }

                            return qMakePair(TCL_OK, QStringLiteral("LocalPath: %1\nRemotePath: %2").arg(localPath, remotePath));
#else
                            return qMakePair(TCL_OK, localPath);
#endif
                        }

                        //-----
                        // Function: Local::All()
                        // Changed: 19.11.2026 — The verb is sim tc all.
                        // Changed: 16.11.2026 — Read GetSimTestCaseItemList() from the project model.
                        // Changed: 16.11.2026 — Print index, name, plusargs, and the absolute directory.
                        // Windows prints the local directory and the remote directory.
                        // Changed: 16.11.2026 — Pass the resolved testcase_path into TestCase::Loader::Base.
                        // Date: 14.11.2026
                        // Loads the local testcase XML and prints every name with its plusargs.
                        //-----
                        QPair<int, QString> All(
                            int argc,
                            const char* argv[],
                            const QSharedPointer<AL_Interface::ModelMain>& modelMain)
                        {
                            const bool allToken = (argc == 3)
                                && (QString::fromUtf8(argv[2]).compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0);
                            if (!allToken)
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

                            // XML path stored by the project model. Added: 16.11.2026
                            const QSharedPointer<AL_Sim::Config::Item::TestCase> config = project->GetSimConfigTestCase();
                            // Changed: 18.11.2026 — XML getters no longer take a clock. Tokens stay in the path.
                            // Changed: 18.11.2026 — Pass now into the test_case XML getters.
                            const QString localPath = config.isNull() ? QString() : config->GetXmlLocalPathFileName();
                            if (localPath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_case.xml_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_SIM root."));
                            }

                            if (!QFileInfo(localPath).isFile())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testcase XML file does not exist.\n"
                                    "    : %1").arg(localPath));
                            }

                            // Source directory stored by the project model. Added: 16.11.2026
                            // Changed: 18.11.2026 — Source getter no longer takes a clock. Tokens stay in the path.
                            // Changed: 18.11.2026 — Pass now into the test_case source getters.
                            const QString testCaseDirectory = config->GetSourceLocalPathName();
                            if (testCaseDirectory.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_case.path was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_SIM root."));
                            }

                            // Testcase rows stored by the project model. Added: 16.11.2026
                            const QSharedPointer<AL_Sim::TestCase::ItemList> itemList = project->GetSimTestCaseItemList();
                            if (itemList.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testcase XML could not be loaded.\n"
                                    "    : %1").arg(localPath));
                            }

                            if (itemList->Count() == 0)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testcase XML has no testcases.\n"
                                    "    : %1").arg(localPath));
                            }

#if (AWM_OS == AWM_OS_WIN)
                            // Remote source directory stored by the project model. Added: 16.11.2026
                            const QString remoteTestCaseDirectory = config->GetSourceRemotePathName();
                            if (remoteTestCaseDirectory.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Remote test_case.path was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the remote REPO_SIM root."));
                            }
#endif

                            // Changed: 16.11.2026 — Index, name, plusargs, then the absolute directory.
                            // Windows adds the remote directory on the next line.
                            QStringList lines;
                            const QList<AL_Sim::TestCase::Item>& items = itemList->GetItems();
                            for (int index = 0; index < items.size(); ++index)
                            {
                                const AL_Sim::TestCase::Item& item = items.at(index);
                                lines.append(QStringLiteral("%1.  %2").arg(index).arg(item.GetName()));
                                lines.append(QStringLiteral("      %1").arg(item.GetPlusargList().join(QStringLiteral("  "))));
#if (AWM_OS == AWM_OS_WIN)
                                lines.append(QStringLiteral("      %1").arg(item.GetAbsolutePath()));
                                lines.append(QStringLiteral("      %1").arg(
                                    QDir(remoteTestCaseDirectory).absoluteFilePath(item.GetName())));
#else
                                lines.append(QStringLiteral("      %1").arg(item.GetAbsolutePath()));
#endif
                            }

                            return qMakePair(TCL_OK, lines.join(QStringLiteral("\n")));
                        }

                        //-----
                        // Function: Local::List()
                        // Date: 19.11.2026
                        // Prints test-case names. -filter uses the same wildcard as the regression select card.
                        // An empty filter and "*" show every name. No match is Tcl OK.
                        //-----
                        QPair<int, QString> List(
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
                                QStringLiteral("filter"),
                            };
                            const DashParseResult dash = ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys);
                            if (!dash.Ok)
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            // Name filter. Empty and "*" show every name. Added: 19.11.2026
                            const QString nameFilter = dash.Values.value(QStringLiteral("filter")).trimmed();

                            const QSharedPointer<AL_Sim::Config::Item::TestCase> config = project->GetSimConfigTestCase();
                            const QString localPath = config.isNull() ? QString() : config->GetXmlLocalPathFileName();
                            if (localPath.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | test_case.xml_file was not resolved.\n"
                                    "    : Check awm.sim_cfg.json and the REPO_SIM root."));
                            }

                            if (!QFileInfo(localPath).isFile())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testcase XML file does not exist.\n"
                                    "    : %1").arg(localPath));
                            }

                            const QSharedPointer<AL_Sim::TestCase::ItemList> itemList = project->GetSimTestCaseItemList();
                            if (itemList.isNull())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Testcase XML could not be loaded.\n"
                                    "    : %1").arg(localPath));
                            }

                            QStringList names;
                            const QList<AL_Sim::TestCase::Item>& items = itemList->GetItems();
                            for (const AL_Sim::TestCase::Item& item : items)
                            {
                                const QString name = item.GetName();
                                if (!AL_Comm::Utils::String::Filter::IsAvail(nameFilter, name))
                                {
                                    continue;
                                }
                                names.append(name);
                            }

                            if (names.isEmpty())
                            {
                                return qMakePair(TCL_OK, QStringLiteral("[ INFO ] | Sim | tc list - no test case matched."));
                            }

                            return qMakePair(TCL_OK, names.join(QStringLiteral("\n")));
                        }
                    }
                }

                //-----
                // Function: TestCase::TestCase()
                // Date: 19.11.2026
                // Default constructor. The model is attached by the other constructor.
                //-----
                TestCase::TestCase()
                {
                }

                //-----
                // Function: TestCase::TestCase()
                // Date: 19.11.2026
                // Stores the project model used to read the test-case config.
                //-----
                TestCase::TestCase(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: TestCase::Help()
                // Changed: 19.11.2026 — Document sim tc list and optional -filter.
                // Date: 19.11.2026
                // Usage for sim tc filename, sim tc path, sim tc all, and sim tc list.
                //-----
                QString TestCase::Help()
                {
#if (AWM_OS == AWM_OS_WIN)
                    return QStringLiteral(
                        "Usage:\n"
                        "  sim tc filename\n"
                        "  sim tc path\n"
                        "  sim tc all\n"
                        "  sim tc list [-filter=<wildcard>]\n"
                        "\n"
                        "filename: Print LocalPath and RemotePath of the testcase XML from awm.sim_cfg.json.\n"
                        "path: Print LocalPath and RemotePath of the testcase directory from awm.sim_cfg.json.\n"
                        "all: Print every testcase index, name, plusargs, local directory, and remote directory.\n"
                        "list: Print every testcase name, one per line. -filter uses the regression card wildcard. Empty and * show every name.\n"
                        "Type \"help sim tc\" for details.\n");
#else
                    return QStringLiteral(
                        "Usage:\n"
                        "  sim tc filename\n"
                        "  sim tc path\n"
                        "  sim tc all\n"
                        "  sim tc list [-filter=<wildcard>]\n"
                        "\n"
                        "filename: Print the absolute testcase XML path from awm.sim_cfg.json.\n"
                        "path: Print the absolute testcase directory from awm.sim_cfg.json.\n"
                        "all: Print every testcase index, name, plusargs, and absolute directory.\n"
                        "list: Print every testcase name, one per line. -filter uses the regression card wildcard. Empty and * show every name.\n"
                        "Type \"help sim tc\" for details.\n");
#endif
                }

                //-----
                // Function: TestCase::Execute()
                // Changed: 19.11.2026 — Dispatch sim tc list.
                // Date: 19.11.2026
                // Dispatches sim tc filename, path, all, and list.
                //-----
                QPair<int, QString> TestCase::Execute(int argc, const char* argv[])
                {
                    const QString subCommand = (argc >= 3)
                        ? QString::fromUtf8(argv[2])
                        : QString();
                    if (subCommand.compare(QStringLiteral("list"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::List(argc, argv, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::All(argc, argv, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("path"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::Path(argc, argv, _ModelMain);
                    }
                    if (subCommand.compare(QStringLiteral("filename"), Qt::CaseInsensitive) == 0)
                    {
                        return Local::FileName(argc, argv, _ModelMain);
                    }

                    return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                        "    : Too few or many argument.\n"
                        "    : Type \"help sim\" or \"? sim\" to get command information."));
                }
            }
        }
    }
}
