#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Client/Utils/TestBench.h>
#include <UI/Dialogs/SimRegressionSelectDialog/MetroSimRegressionSelectDialog.h>

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/RegressionSelect.h>

namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            namespace Client
            {
                //-----
                // Function: RegressionSelect::RegressionSelect()
                // Date: 19.11.2026
                // Default constructor. The model is attached by the other constructor.
                //-----
                RegressionSelect::RegressionSelect()
                {
                }

                //-----
                // Function: RegressionSelect::RegressionSelect()
                // Date: 19.11.2026
                // Stores the project model used to read the test bench and test cases.
                //-----
                RegressionSelect::RegressionSelect(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain) :
                    _ModelMain(modelMain)
                {
                    Q_UNUSED(tcl_Interp)
                }

                //-----
                // Function: RegressionSelect::Help()
                // Date: 19.11.2026
                // Usage for client regression test_select_dialog.
                //-----
                QString RegressionSelect::Help()
                {
                    return QStringLiteral(
                        "Usage:\n"
                        "  client regression test_select_dialog\n"
                        "\n"
                        "Open the Simulation Regression select dialog.\n"
                        "Cancel prints canceled. OK prints the selected test bench and test cases.\n");
                }

                //-----
                // Function: RegressionSelect::Execute()
                // Date: 19.11.2026
                // Opens the Metro select card. Cancel and OK are both Tcl OK; the text differs.
                //-----
                QPair<int, QString> RegressionSelect::Execute(int argc, const char* argv[])
                {
                    const bool selectToken = (argc == 3)
                        && (QString::fromUtf8(argv[1]) == QStringLiteral("regression"))
                        && (QString::fromUtf8(argv[2]) == QStringLiteral("test_select_dialog"));
                    if (!selectToken)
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

                    // Remote directory names that match test_bench.tb_name. Added: 19.11.2026
                    const QStringList testBenchNames = AL_Behavior::Client::Utils::TestBench::ListEx1(
                        testBench,
                        _ModelMain->ModelProject()->GetSimConfigToolServer());
                    // Keep the model alive while the card snapshots its rows. Added: 19.11.2026
                    const QSharedPointer<QAbstractItemModel> testCaseModel =
                        _ModelMain->ModelProject()->GetSimulatonTestCaseModel();

                    QString selectedTestBench;
                    QStringList selectedTestCases;
                    const bool accepted = AL_UI2::MetroSimRegressionSelectDialog::Exec(
                        QApplication::activeWindow(),
                        testBenchNames,
                        testCaseModel.get(),
                        &selectedTestBench,
                        &selectedTestCases);
                    if (!accepted)
                    {
                        return { TCL_OK, QStringLiteral("[ INFO ] | Client | regression test_select_dialog - canceled.\n") };
                    }

                    QString text = QStringLiteral("TestBench: %1\nTestCase:\n").arg(selectedTestBench);
                    if (!selectedTestCases.isEmpty())
                    {
                        text += selectedTestCases.join(QLatin1Char('\n'));
                        text += QLatin1Char('\n');
                    }
                    return { TCL_OK, text };
                }
            }
        }
    }
}
