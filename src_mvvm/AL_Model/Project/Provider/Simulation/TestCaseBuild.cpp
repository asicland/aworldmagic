#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Simulation/TestCaseBuild.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

#define eWorkType EWorkType::Simulation_TestCaseBuild

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				TestCaseBuild::TestCaseBuild(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
				{

					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseBuild, this, &TestCaseBuild::slotTestCaseBuild);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseBuildAll, this, &TestCaseBuild::slotTestCaseBuildAll);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseBuildCurrent, this, &TestCaseBuild::slotTestCaseBuildCurrent);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationTestCaseBuildUserEditThisFile, this, &TestCaseBuild::slotTestCaseBuildUserEditThisFile);
				}
				
				//-----
				// Function: TestCaseBuild::slotTestCaseBuild()
				// Changed: 08.12.2026 — Return before file sync when WSL Ubuntu is not the default distribution.
				//-----
				void TestCaseBuild::slotTestCaseBuild(const QStringList& tcNameList, const VLNV& systemVlnv)
				{
					// Changed: 08.12.2026 — WSL must already have Ubuntu as the default distribution.
					if (!RequireWslUbuntuDefault())
					{
						return;
					}

					Q_ASSERT(tcNameList.count() > 0);
					Q_UNUSED(systemVlnv)
					
					// Changed: 13.09.2026 — Save dirty sim editors on Linux too so Build Current
					// compiles the buffer, not the last on-disk main.c. Remote upload wait stays Windows.
					this->Sync_AwmFiles();
					this->Sync_SimFiles();
#if (AWM_OS == AWM_OS_WIN)
					this->Sync_ToolFiles();
					this->GetModelSet()->RemoteFileSyncModel()->Run();
#endif

					VLNV simulVlnv = this->GetModelSet()->GetSimulationDesignSystemVlnvFromSystemVlnv(systemVlnv);

					// Changed: 18.11.2026 — Getters no longer take a clock. Date tokens stay in the path.
					// Changed: 18.11.2026 — Pass QDateTime::currentDateTime() into the test_case getters.
					// Changed: 17.11.2026 — Require the shared test_case item, its remote shell,
					// the remote log directory, and the log file name before the worker starts.
					const QSharedPointer<AL_Sim::Config::Item::TestCase> testCase =
						this->GetModelSet()->SimuationTestCaseModel()->GetSimConfigTestCase();
					// Loaded tool-server item. remote was decided when the project was loaded. Added: 23.11.2026
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();
					if (testCase.isNull()
						|| testCase->GetTcBuildShRemotePathFileName().isEmpty()
						|| testCase->GetTcBuildLogRemotePath().isEmpty()
						|| testCase->GetTcBuildLogFileName().isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							EWorkType::Simulation_TestCaseBuild,
							ELogType::Error,
							QStringLiteral("TestCase build failed: tc_build_sh_file, tc_build_log_path, or tc_build_log_file_name was not resolved."));
						return;
					}

					QFuture<void> future = QtConcurrent::run([this](QStringList tcNameList, VLNV simulVlnv, QSharedPointer<AL_Sim::Config::Item::TestCase> testCase, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer
						) {

							bool bRet;

#if (AWM_OS == AWM_OS_WIN)
							while (!this->GetModelSet()->SimFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!this->GetModelSet()->ToolFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}
#endif

							while (tcNameList.count() > 0) {

								// Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
								// A null item uses the soc_awm host.
								// Changed: 23.11.2026 — Pass the loaded tool-server item into make_tc.
								// Changed: 17.11.2026 — Pass the shared test_case item into make_tc.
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
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SimulationTestCaseBuild(serverAddr, serverPortNum,
									simulVlnv, tcNameList, testCase, toolServer);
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

						}, tcNameList, simulVlnv, testCase, toolServer);
					_FutrueWatcher->setFuture(future);

				}

				void TestCaseBuild::slotTestCaseBuildAll(const VLNV& systemVlnv)
				{
					Q_UNUSED(systemVlnv)

					//AL_UI::DrawingBoard* designTab = _ModelSet->DesignTab();
					QSharedPointer<Model::Simulation::TestCaseList> simuationTestCaseModel = this->GetModelSet()->SimuationTestCaseModel();
					//QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel = _ModelSet->RemoteFileSyncModel();


					QStringList tcNameList = simuationTestCaseModel->GetAllTcNameList();
					slotTestCaseBuild(tcNameList, systemVlnv);
				}

				void TestCaseBuild::slotTestCaseBuildCurrent()
				{
					AL_UI::DrawingBoard* designTab = this->GetModelSet()->DesignTab();
					QSharedPointer<Model::Simulation::TestCaseList> simuationTestCaseModel = this->GetModelSet()->SimuationTestCaseModel();
					QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel = this->GetModelSet()->RemoteFileSyncModel();

					AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->currentWidget());
					if (document != nullptr)
					{
						QString cFilePathName = document->getDocumentName();
						QString tcName = simuationTestCaseModel->GetTcNameFromPathFileName(cFilePathName);
						if (tcName.length() > 0)
						{
							QStringList tcNameList;
							tcNameList.append(tcName);
							this->slotTestCaseBuild(tcNameList, VLNV());
						}
						else {
							emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Warning, "Cannot find current TestCase");
						}
					}
					else {
						emit AwmSignal::GetInst()->signalLogWork(EWorkType::Simulation_TestCaseBuild, ELogType::Warning, "Cannot find current TestCase");
					}

				}

				void TestCaseBuild::slotTestCaseBuildUserEditThisFile(const QString& tcName, const QString& fileName, int lineNo, int columnNo)
				{
					QString pathFileName;
					if (AwmProperties::Inst()->Project_Default()->eProjectVersionType() == EProjectVersionType::Ver_1) {
						pathFileName = AwmProperties::Inst()->Project_Default_sim()->source() + "/" + fileName;
					}
					else {
						pathFileName = AwmProperties::Inst()->Project_Default_awm()->simulation_testcase(tcName) + "/" + fileName;
					}
					pathFileName = QDir::cleanPath(pathFileName);

					if (QFile::exists(pathFileName)) {
						emit AwmSignal::GetInst()->signalOpenTextEditor(pathFileName, lineNo, columnNo);
					}
				}

				
			} // end of 'namespace Simulation'
		} // end of 'namespace Privider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

