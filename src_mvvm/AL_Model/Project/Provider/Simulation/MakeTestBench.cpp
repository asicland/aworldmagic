#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/Client/Utils/TestBench.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Simulation/MakeTestBench.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

#define eWorkType EWorkType::Simulation_MakeTestBench

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::PathIsUnderRoot()
		// Date: 18.11.2026
		// True when path is the root or a file under that root.
		// Windows repo roots are compared without case.
		//-----
		bool PathIsUnderRoot(const QString& path, const QString& root)
		{
			if (path.isEmpty() || root.isEmpty())
			{
				return false;
			}

			const QString cleanPath = QDir::cleanPath(path);
			const QString cleanRoot = QDir::cleanPath(root);
			if (cleanPath.compare(cleanRoot, Qt::CaseInsensitive) == 0)
			{
				return true;
			}

			return cleanPath.startsWith(cleanRoot + QLatin1Char('/'), Qt::CaseInsensitive);
		}
	}
}

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				MakeTestBench::MakeTestBench(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
					
				{
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationMakeTestBench, this, &MakeTestBench::slotMakeTestBench);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationMakeTestBenchUserEditThisFile, this, &MakeTestBench::slotMakeTestBenchUserEditThisFile);
					// Added: 20.11.2026 — Menu and sim tb delete share this delete path.
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationDeleteTestBench, this, &MakeTestBench::slotDeleteTestBench);
				}
				
				//-----
				// Function: MakeTestBench::slotMakeTestBench()
				// Changed: 08.12.2026 — Return before Verilog generation when WSL Ubuntu is not the default distribution.
				// Changed: 08.12.2026 — Stop before make_tb when Verilog generation or the
				// selected-view list fails. generateVerilog replaces the Legacy flag.
				// Changed: 19.11.2026 — Pass dateTime into the worker so make_tb uses the app clock.
				// Changed: 18.11.2026 — Write the Verilog list to the resolved local
				// sim_rtl_flist path and create its parent directory when missing.
				// Changed: 18.11.2026 — Accept selected view, Legacy flag, and timestamp.
				// This slot still starts make_tb from systemVlnv only.
				//-----
				void MakeTestBench::slotMakeTestBench(
					const VLNV& systemVlnv,
					const QString& selectedView,
					bool generateVerilog,
					const QDateTime& dateTime)
				{
					// Changed: 08.12.2026 — WSL must already have Ubuntu as the default distribution.
					if (!RequireWslUbuntuDefault())
					{
						return;
					}

					// Changed: 18.11.2026 — Resolve sim_rtl_flist with the simulation design
					// name and dateTime before the list is written.
					const QSharedPointer<AL_Sim::Config::Item::TestBench> testBench =
						this->GetModelSet()->SimulationTestBenchModel()->GetSimConfigTestBench();
					// Loaded tool-server item. remote was decided when the project was loaded. Added: 23.11.2026
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();
					const VLNV simulVlnv = this->GetModelSet()->GetSimulationDesignSystemVlnvFromSystemVlnv(systemVlnv);
					// Same name make_tb exports as AWM_DESIGN_TOP. Added: 18.11.2026
					const QString designName = simulVlnv.getName();
					const QString rtlListPath = testBench.isNull()
						? QString()
						: testBench->GetSimRtlFileListLocalPathFileName(designName, dateTime);
					if (testBench.isNull() || rtlListPath.isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							EWorkType::Simulation_MakeTestBench,
							ELogType::Error,
							QStringLiteral("Make TestBench failed: test_bench.sim_rtl_flist_path or test_bench.sim_rtl_flist_name was not resolved."));
						return;
					}

					// Parent directory of the RTL file list. Added: 18.11.2026
					const QString rtlListDir = QFileInfo(rtlListPath).path();
					if (!rtlListDir.isEmpty() && !QDir(rtlListDir).exists())
					{
						if (!QDir().mkpath(rtlListDir))
						{
							emit AwmSignal::GetInst()->signalLogWork(
								EWorkType::Simulation_MakeTestBench,
								ELogType::Error,
								QStringLiteral("Make TestBench failed: could not create %1").arg(rtlListDir));
							return;
						}
					}

					// Changed: 08.12.2026 — Generate Verilog, then the selected-view list.
					// A failure leaves listOk false and does not start make_tb.
					bool listOk = false;
					emit AwmSignal2::GetInst()->signalProjectDesignSimulationGenerateVerilogList(
						systemVlnv,
						selectedView,
						generateVerilog,
						rtlListPath,
						&listOk);
					if (!listOk)
					{
						return;
					}

					// Changed: 17.11.2026 — system_rtl.f is written before this signal, after
					// Select Design View. Cancel no longer reaches this slot.

					// Changed: 28.11.2026 — File sync runs only when tool_server.type is Remote.
					if (!toolServer.isNull() && toolServer->IsRemote())
					{
						// Changed: 18.11.2026 — A path under REPO_SIM is marked on SimFiles.
						// AwmFiles::SavedThisFile only finds files under REPO_AWM.
						// Changed: 18.11.2026 — Queue the resolved sim_rtl_flist path instead of system_rtl.f.
						// Changed: 11.09.2026 — Ensure adapted/generated system_rtl.f is in the sync queue
						//   (watcher may miss same-process QFile overwrite; new files need UpdateData).
						// Changed: 22.09.2026 — Drop CA53 AdaptSystemRtlCm3FToSystemRtlF before sync.
						{
							const QString rtlF = rtlListPath;
							const QString awmRoot = AwmProperties::Inst()->Project_Default_awm()->Dir();
							const QString simRoot = AwmProperties::Inst()->Project_Default_sim()->Dir();
							const bool underSim = Local::PathIsUnderRoot(rtlF, simRoot);
							const bool underAwm = Local::PathIsUnderRoot(rtlF, awmRoot);
							// Nested roots use the longer match. Added: 18.11.2026
							const bool useSim = underSim
								&& (!underAwm || QDir::cleanPath(simRoot).size() >= QDir::cleanPath(awmRoot).size());
							if (useSim)
							{
								QSharedPointer<Model::ProjectV1::SimFiles> simFiles =
									this->GetModelSet()->SimFilesModel();
								if (simFiles)
								{
									if (!simFiles->IsThisFile(rtlF))
									{
										simFiles->UpdateData();
									}
									simFiles->SavedThisFile(rtlF);
								}
							}
							else if (underAwm)
							{
								QSharedPointer<Model::ProjectV1::AwmFiles> awmFiles =
									this->GetModelSet()->AwmFilesModel();
								if (awmFiles)
								{
									if (!awmFiles->IsThisFile(rtlF))
									{
										awmFiles->UpdateData();
									}
									awmFiles->SavedThisFile(rtlF);
								}
							}
						}

						// Changed: 20.11.2026 — Each repo sync runs only when its Make TestBench
						// option is on. Run starts only when at least one sync ran.
						// True when at least one repo sync was queued. Added: 20.11.2026
						bool anySync = false;
						if (AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncAwmFile())
						{
							this->Sync_AwmFiles();
							anySync = true;
						}
						if (AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncDesignFile())
						{
							this->Sync_DesignFiles();
							anySync = true;
						}
						if (AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncSimFile())
						{
							this->Sync_SimFiles();
							anySync = true;
						}
						if (AL_Comm::Props::Project::Default_sim::Get_MakeTbOption_SyncToolFile())
						{
							this->Sync_ToolFiles();
							anySync = true;
						}
						if (anySync)
						{
							this->GetModelSet()->RemoteFileSyncModel()->Run();
						}
					}

					// Changed: 18.11.2026 — GetTBRemotePathName takes the simulation design name.
					// Changed: 18.11.2026 — Require sh_path_file, awm_log_path_file, and the joined
					// tb_path/tb_name from GetTBRemotePathName(dateTime).
					// Changed: 18.11.2026 — Getters no longer take a clock. Date tokens stay in the path.
					// Changed: 18.11.2026 — Pass QDateTime::currentDateTime() into the test_bench getters.
					// Changed: 18.11.2026 — Also require test_bench.path before the worker starts.
					// Changed: 17.11.2026 — Reject an empty joined log file from log_path or log_file_name.
					// Changed: 17.11.2026 — Require the shared test_bench item, its remote shell,
					// and both log paths before the worker starts.
					if (testBench.isNull()
						|| testBench->GetShRemotePathFileName().isEmpty()
						|| testBench->GetAwmLogLocalPathFileName().isEmpty()
						|| testBench->GetAwmLogRemotePathFileName().isEmpty()
						|| testBench->GetTBRemotePathName(designName, dateTime).isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							EWorkType::Simulation_MakeTestBench,
							ELogType::Error,
							QStringLiteral("Make TestBench failed: test_bench.sh_path_file, test_bench.awm_log_path_file, test_bench.tb_path, or test_bench.tb_name was not resolved."));
						return;
					}

					QFuture<void> future = QtConcurrent::run([this](VLNV simulVlnv, QSharedPointer<AL_Sim::Config::Item::TestBench> testBench, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer, QDateTime dateTime) {

							bool bRet;

#if (AWM_OS == AWM_OS_WIN)
							while (!this->GetModelSet()->AwmFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!this->GetModelSet()->DesignFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!this->GetModelSet()->SimFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!this->GetModelSet()->ToolFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}
#endif

							while (true) {

								// Changed: 23.11.2026 — Pass the loaded tool-server item into make_tb.
								// Changed: 19.11.2026 — Pass the slot dateTime. The factory does not sample a new clock.
								// Changed: 17.11.2026 — Pass the shared test_bench item into make_tb.
								// Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
								// A null item uses the soc_awm host.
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
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SimulationMakeTestBench(serverAddr, serverPortNum, simulVlnv, testBench, toolServer, dateTime);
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

						}, simulVlnv, testBench, toolServer, dateTime);
					_FutrueWatcher->setFuture(future);
				}
				
				void MakeTestBench::slotMakeTestBenchUserEditThisFile(const QString& localPathFileNamee, int lineNo, int columnNo)
				{
					QString pathFileName = QDir::cleanPath(localPathFileNamee);
					if (QFile::exists(pathFileName)) {
						emit AwmSignal::GetInst()->signalOpenTextEditor(pathFileName, lineNo, columnNo);
					}

				}

				//-----
				// Function: MakeTestBench::slotDeleteTestBench()
				// Date: 20.11.2026
				// Deletes each named remote test-bench directory.
				// TestBench::Delete writes success and failure to the log.
				//-----
				void MakeTestBench::slotDeleteTestBench(const QStringList& testBenchNames)
				{
					const QSharedPointer<AL_Sim::Config::Item::TestBench> testBench =
						this->GetModelSet()->SimulationTestBenchModel()->GetSimConfigTestBench();
					// Loaded tool-server item for the remote delete connection. Added: 27.11.2026
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();
					for (const QString& name : testBenchNames)
					{
						AL_Behavior::Client::Utils::TestBench::Delete(testBench, name, toolServer);
					}
				}

			}// end of 'namespace Simulation'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

