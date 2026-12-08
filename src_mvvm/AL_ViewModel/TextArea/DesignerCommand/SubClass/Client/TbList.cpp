#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Client/Utils/TestBench.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/TbList.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                //-----
                // Function: TbList::TbList()
                // Date: 19.11.2026
                // Default constructor. The model is attached by the other constructor.
                //-----
                TbList::TbList()
                {
                }

                //-----
                // Function: TbList::TbList()
                // Date: 19.11.2026
                // Stores the project model used to read the test-bench config.
                //-----
                TbList::TbList(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: TbList::Help()
                // Date: 19.11.2026
                // Usage for client tb list.
                //-----
                QString TbList::Help()
                {
                    return QStringLiteral(
                        "Usage:\n"
                        "  client tb list\n"
                        "\n"
                        "List remote test-bench directories.\n");
                }

                //-----
                // Function: TbList::Execute()
                // Changed: 19.11.2026 — Print the names from AL_Behavior::Client::Utils::TestBench::List.
                // An empty list is the no-match info line. Path and remote failures use that same line.
                // Date: 19.11.2026
                // Lists remote child directories of test_bench.tb_path and prints names
                // that match the raw test_bench.tb_name template.
                //-----
                QPair<int, QString> TbList::Execute(int argc, const char* argv[])
                {
                    const bool listToken = (argc == 3)
                        && (QString::fromUtf8(argv[1]) == QStringLiteral("tb"))
                        && (QString::fromUtf8(argv[2]) == QStringLiteral("list"));
                    if (!listToken)
                    {
                        return { TCL_ERROR, QStringLiteral("[ ERROR ] | Client | Argument error.\n"
                            "    : Too few or many argument.\n"
                            "    : Type \"help client\" or \"? client\" to get command information.") };
                    }

                    const QString projectPath = AwmProperties::Inst()->Project_Default()->Dir();
                    if (projectPath.isEmpty() || _ModelMain.isNull() || _ModelMain->ModelProject().isNull())
                    {
                        return { TCL_ERROR, QStringLiteral("[ ERROR ] | Client | Project is not open.\n"
                            "    : Open a project before listing test benches.") };
                    }

                    const QSharedPointer<AL_Sim::Config::Item::TestBench> testBench =
                        _ModelMain->ModelProject()->GetSimConfigTestBench();
                    if (testBench.isNull())
                    {
                        return { TCL_ERROR, QStringLiteral("[ ERROR ] | Client | Project is not open.\n"
                            "    : Open a project before listing test benches.") };
                    }

                    // Matching remote directory names. Empty covers no match, an unresolved path, and a failed remote command. Added: 19.11.2026
                    const QStringList names = AL_Behavior::Client::Utils::TestBench::ListEx1(
                        testBench,
                        _ModelMain->ModelProject()->GetSimConfigToolServer());
                    if (names.isEmpty())
                    {
                        return { TCL_OK, QStringLiteral("[ INFO ] | Client | tb list - no test bench matched.") };
                    }

                    return { TCL_OK, names.join(QLatin1Char('\n')) + QLatin1Char('\n') };
                }
            }
        }
    }
}
