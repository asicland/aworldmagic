#include <AL_ViewModel/BuildOptions.h>

#include <AL_Interface/Model.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/Regression.h>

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
                        // Date: 19.11.2026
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
                        // Function: Local::Run()
                        // Date: 19.11.2026
                        // Starts regression for one test bench and one test case.
                        // Emits signalProjectDesignSimulationTestCaseRegression with an empty design VLNV.
                        //-----
                        QPair<int, QString> Run(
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
                                QStringLiteral("tb"),
                                QStringLiteral("tc"),
                            };
                            const DashParseResult dash = ArgParse::ParseDashKeyValues(argc, argv, 2, allowedKeys);
                            const QString testBenchName = dash.Ok
                                ? dash.Values.value(QStringLiteral("tb")).trimmed()
                                : QString();
                            const QString testCaseName = dash.Ok
                                ? dash.Values.value(QStringLiteral("tc")).trimmed()
                                : QString();
                            if (!dash.Ok || testBenchName.isEmpty() || testCaseName.isEmpty())
                            {
                                return qMakePair(TCL_ERROR, QStringLiteral("[ ERROR ] | Sim | Argument error.\n"
                                    "    : Too few or many argument.\n"
                                    "    : Type \"help sim\" or \"? sim\" to get command information."));
                            }

                            // One test-case name. A path such as peri/gpio stays a single list entry. Added: 19.11.2026
                            QStringList testCaseNames;
                            testCaseNames.append(testCaseName);
                            emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseRegression(
                                testCaseNames,
                                testBenchName,
                                VLNV());

                            return qMakePair(TCL_OK, QStringLiteral("TestBench: %1\nTestCase: %2")
                                .arg(testBenchName, testCaseName));
                        }
                    }
                }

                //-----
                // Function: Regression::Regression()
                // Date: 19.11.2026
                // Default constructor. The model is attached by the other constructor.
                //-----
                Regression::Regression()
                {
                }

                //-----
                // Function: Regression::Regression()
                // Date: 19.11.2026
                // Stores the project model used before regression starts.
                //-----
                Regression::Regression(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: Regression::Help()
                // Date: 19.11.2026
                // Usage for sim regression -tb= -tc=. The select card is not opened.
                //-----
                QString Regression::Help()
                {
                    return QStringLiteral(
                        "Usage:\n"
                        "  sim regression -tb=<TestBench> -tc=<TestCase>\n"
                        "\n"
                        "regression: Start regression for that test bench and test case. The select card is not opened.\n"
                        "Type \"help sim regression\" for details.\n");
                }

                //-----
                // Function: Regression::Execute()
                // Date: 19.11.2026
                // Requires -tb and -tc, then emits the regression signal.
                //-----
                QPair<int, QString> Regression::Execute(int argc, const char* argv[])
                {
                    return Local::Run(argc, argv, _ModelMain);
                }
            }
        }
    }
}
