#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Simulation/TestCaseRegression.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

#define eWorkType EWorkType::Simulation_TestCaseRegression

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				TestCaseRegression::TestCaseRegression(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
				{

					
					//Build TestCase
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseRegression, this, &TestCaseRegression::slotTestCaseRegression);
					// Changed: 19.11.2026 — Regression All and Regression Current are hidden.
					//connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseRegressionAll, this, &TestCaseRegression::slotTestCaseRegressionAll);
					//connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseRegressionCurrent, this, &TestCaseRegression::slotTestCaseRegressionCurrent);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationBreak, this, &TestCaseRegression::slotBreak);
				}

				//-----
				// Function: TestCaseRegression::slotTestCaseRegression()
				// Changed: 08.12.2026 — Return before file sync when WSL Ubuntu is not the default distribution.
				// Changed: 19.11.2026 — Sync only Makefile, *.sh, *.py, and *.f under the awm root.
				// Changed: 19.11.2026 — Sync only Makefile, *.sh, *.py, and *.f under the sim
				// root, and do not wait on design files.
				// Changed: 19.11.2026 — Forward the selected test-bench name into make_run.
				//-----
				void TestCaseRegression::slotTestCaseRegression(const QStringList& tcNameList, const QString& testBenchName, const VLNV& systemVlnv)
				{
					// Changed: 08.12.2026 — WSL must already have Ubuntu as the default distribution.
					if (!RequireWslUbuntuDefault())
					{
						return;
					}

#if (AWM_OS == AWM_OS_WIN)
					// Changed: 19.11.2026 — Queue only Makefile, *.sh, *.py, and *.f under the awm root.
					this->Sync_AwmFiles(QStringLiteral("Makefile;*.sh;*.py;*.f"));
					// Changed: 19.11.2026 — Regression does not upload ${REPO_DESIGN}.
					//this->Sync_DesignFiles();
					// Changed: 19.11.2026 — Queue only Makefile, *.sh, *.py, and *.f under the sim root.
					this->Sync_SimFiles(QStringLiteral("Makefile;*.sh;*.py;*.f"));
					this->Sync_ToolFiles();

					this->GetModelSet()->RemoteFileSyncModel()->Run();
#endif

					VLNV simulVlnv = this->GetModelSet()->GetSimulationDesignSystemVlnvFromSystemVlnv(systemVlnv);

					// Changed: 18.11.2026 — Require the shared regression item, its remote shell,
					// and its remote log file before the worker starts.
					const QSharedPointer<AL_Sim::Config::Item::TestCase> testCase =
						this->GetModelSet()->SimuationTestCaseModel()->GetSimConfigTestCase();
					const QSharedPointer<AL_Sim::Config::Item::Regression> regression =
						this->GetModelSet()->SimulationRegressionModel()->GetSimConfigRegression();
					// Loaded tool-server item. remote was decided when the project was loaded. Added: 23.11.2026
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();
					if (regression.isNull()
						|| regression->GetShRemotePathFileName().isEmpty()
						|| regression->GetAwmLogRemotePathFileName().isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							EWorkType::Simulation_TestCaseRegression,
							ELogType::Error,
							QStringLiteral("TestCase regression failed: regression.sh_path_file or regression.awm_log_path_file was not resolved."));
						return;
					}

					// Changed: 19.11.2026 — Copy the selected test-bench name into the worker.
					QFuture<void> future = QtConcurrent::run([this](const VLNV& simulVlnv, QStringList tcNameList, QString testBenchName, QSharedPointer<AL_Sim::Config::Item::TestCase> testCase, QSharedPointer<AL_Sim::Config::Item::Regression> regression, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer) {

							bool bRet;

#if (AWM_OS == AWM_OS_WIN)
							while (!this->GetModelSet()->AwmFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseRegression, ELogType::Warning, "Waiting for file sync [awm]");
								QThread::msleep(1000);
							}

							// Changed: 19.11.2026 — Do not wait on design files. Regression does not queue ${REPO_DESIGN}.

							while (!this->GetModelSet()->SimFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseRegression, ELogType::Warning, "Waiting for file sync [sim]");
								QThread::msleep(1000);
							}

							while (!this->GetModelSet()->ToolFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseRegression, ELogType::Warning, "Waiting for file sync [tool] ");
								QThread::msleep(1000);
							}
#endif

							while (tcNameList.count() > 0) {

								// Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
								// A null item uses the soc_awm host.
								// Changed: 23.11.2026 — Pass the loaded tool-server item into make_run.
								// Changed: 19.11.2026 — Pass the selected test-bench name into make_run.
								// Changed: 18.11.2026 — Pass the shared regression item into make_run.
								QString serverAddr;
								int serverPortNum = 0;
								if (toolServer.isNull())
								{
									serverAddr = AwmConst::Inst()->GetRemoveServerAddr_soc_awm();
									serverPortNum = AwmConst::Inst()->GetRemoveServerPort_soc_awm();
								}
								else
								{
									// Changed: 27.11.2026 — Read ToolServer::RemoteServerAddr() and RemoteServerPortNum().
									serverAddr = toolServer->RemoteServerAddr();
									serverPortNum = toolServer->RemoteServerPortNum();
								}
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SimulationTestCaseRegression(serverAddr, serverPortNum,
									tcNameList, testBenchName, simulVlnv, testCase, regression, toolServer);
								if (behavior != nullptr) {
									behavior->moveToThread(QCoreApplication::instance()->thread());  //To Main Thread
									bRet = behavior->RunAsync();
									if (!bRet) {
										return;
									}
									while (!behavior->IsFinish()) {
										QThread::msleep(100);
									}
									break;
								}
								else {
									emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Applicaton is busy now.");
									QThread::msleep(1000);
								}
							}

					}, simulVlnv, tcNameList, testBenchName, testCase, regression, toolServer);
					_FutrueWatcher->setFuture(future);
				}

				// Changed: 19.11.2026 — Regression All TestCase is hidden. The slot stays in source.
				//void TestCaseRegression::slotTestCaseRegressionAll(const VLNV& systemVlnv)
				//{
				//	QSharedPointer<Model::Simulation::TestCaseList> simuationTestCaseModel = this->GetModelSet()->SimuationTestCaseModel();
				//
				//	auto simulVlnv = this->GetModelSet()->GetSimulationDesignSystemVlnvFromSystemVlnv(systemVlnv);
				//	QStringList tcNameList = simuationTestCaseModel->GetAllTcNameList();
				//	this->slotTestCaseRegression(tcNameList, VLNV());
				//}

				// Changed: 19.11.2026 — Regression Current TestCase is hidden. The slot stays in source.
				//void TestCaseRegression::slotTestCaseRegressionCurrent()
				//{
				//	AL_UI::DrawingBoard* designTab = this->GetModelSet()->DesignTab();
				//	QSharedPointer<Model::Simulation::TestCaseList> simuationTestCaseModel = this->GetModelSet()->SimuationTestCaseModel();
				//
				//	AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->currentWidget());
				//	if (document == nullptr) {
				//		emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Warning, "Cannot find current TestCase");
				//		return;
				//	}
				//
				//	if (document->GetFileType() != EFileType::C_Source && document->GetFileType() != EFileType::C_Header) {
				//		emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Warning, "Cannot find current TestCase");
				//		return;
				//	}
				//
				//	QString cFilePathName = document->getDocumentName();
				//	QString tcName = simuationTestCaseModel->GetTcNameFromPathFileName(cFilePathName);
				//	if (tcName.length() == 0) {
				//		emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Warning, "Cannot find current TestCase");
				//		return;
				//	}
				//
				//	QStringList tcNameList;
				//	tcNameList.append(tcName);
				//	this->slotTestCaseRegression(tcNameList, VLNV());
				//}

				void TestCaseRegression::slotBreak()
				{
					AL_Behavior::MassMgr::GetInst()->BreakAll();
				}

			}// end of 'namespace TestCaseRegression'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

