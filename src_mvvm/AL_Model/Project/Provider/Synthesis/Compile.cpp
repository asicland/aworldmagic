#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Synthesis/Compile.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

#define eWorkType EWorkType::Synthesis_Compile

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				Compile::Compile(QSharedPointer<ModelSet> modelSet, QObject* parent)
					: QObject(parent)
					, _ModelSet(modelSet)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
					
				{
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisCompile, this, &Compile::slotCompile);
					
				}
				
				void Compile::slotCompile_func_V0()
				{
					AL_UI::DrawingBoard* designTab = _ModelSet->DesignTab();
					QSharedPointer<Model::Simulation::TestBenchFiles> simuationTestBenchFilesModel = _ModelSet->SimuationTestBenchFilesModel();

					QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel = _ModelSet->RemoteFileSyncModel();

					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();
							QString ext = QFileInfo(vFilePathName).suffix();
							if (ext == QStringLiteral("v") || ext == QStringLiteral("vh"))
							{
								if (document->isModified())
								{
									document->save();
									simuationTestBenchFilesModel->SavedThisFile(vFilePathName);
								}
							}
						}
					}
					simuationTestBenchFilesModel->Sync();


					QFuture<void> future = QtConcurrent::run([this](QSharedPointer<Model::Simulation::TestBenchFiles> simuationTestBenchFilesModel
						) {

							bool bRet;

							while (!simuationTestBenchFilesModel->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (true) {

								// Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
								// A null item uses the soc_awm host.
								const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
									_ModelSet->SimulationToolServerModel()->GetSimConfigToolServer();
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
								// Changed: 30.11.2026 — Pass the tool server stored at project load.
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SynthesisCompile(serverAddr, serverPortNum, toolServer);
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

						}, simuationTestBenchFilesModel);
					_FutrueWatcher->setFuture(future);
				}

				void Compile::slotCompile_func_V1()
				{
					// One clock for the synthesis exports and the monitored log path. Added: 24.11.2026
					const QDateTime dateTime = QDateTime::currentDateTime();

					AL_UI::DrawingBoard* designTab = _ModelSet->DesignTab();
					QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel = _ModelSet->RemoteFileSyncModel();

					//Sync TestBench File
					QSharedPointer<Model::Simulation::TestBenchFiles> simuationTestBenchFilesModel = _ModelSet->SimuationTestBenchFilesModel();
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();
							QString ext = QFileInfo(vFilePathName).suffix();
							if (ext == QStringLiteral("v") || ext == QStringLiteral("vh"))
							{
								if (document->isModified())
								{
									document->save();
									simuationTestBenchFilesModel->SavedThisFile(vFilePathName);
								}
							}
						}
					}
					simuationTestBenchFilesModel->Sync();

					//Sync ImplFiles
					QSharedPointer<Model::ProjectV1::ImplFiles> implFiles = _ModelSet->ImplFilesModel();
					QString implPath = AwmProperties::Inst()->Project_Default_impl()->Dir();
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();

							QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
							QString basePath = QFileInfo(implPath).canonicalFilePath();

							Q_ASSERT(!filePath.isEmpty());
							Q_ASSERT(!basePath.isEmpty());
							// if canonical fail(not exist/failt to access), fallback
							//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
							//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(implPath).absoluteFilePath());
							bool bIsImpl =
								(filePath == basePath) ||
								filePath.startsWith(basePath + QDir::separator());
							if (bIsImpl)
							{
								bool bIsMakefile = QFileInfo(vFilePathName).fileName().compare(QStringLiteral("Makefile"), Qt::CaseInsensitive) == 0;

								QString ext = QFileInfo(vFilePathName).suffix();
								// Changed: 14.12.2026 — Also save a modified *.mk editor under REPO_IMPL.
								if (ext == QStringLiteral("sdc") 
									|| ext == QStringLiteral("sgdc")
									|| ext == QStringLiteral("tcl")
									|| ext == QStringLiteral("mk")
									|| bIsMakefile
									)
								{
									if (document->isModified())
									{
										document->save();
										implFiles->SavedThisFile(vFilePathName);
									}
								}
							}
						}
					}
					implFiles->Sync();


					//Sync ToolFiles
					QSharedPointer<Model::ProjectV1::ToolFiles> toolFiles = _ModelSet->ToolFilesModel();
					QString toolPath = AwmProperties::Inst()->Project_Default_tool()->Dir();
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();

							QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
							QString basePath = QFileInfo(toolPath).canonicalFilePath();

							Q_ASSERT(!filePath.isEmpty());
							Q_ASSERT(!basePath.isEmpty());
							// if canonical fail(not exist/failt to access), fallback
							//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
							//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(implPath).absoluteFilePath());
							bool bIsImpl =
								(filePath == basePath) ||
								filePath.startsWith(basePath + QDir::separator());
							if (bIsImpl)
							{
								QString ext = QFileInfo(vFilePathName).suffix();
								if (ext == QStringLiteral("py")
									|| ext == QStringLiteral("tcl")
									)
								{
									if (document->isModified())
									{
										document->save();
										toolFiles->SavedThisFile(vFilePathName);
									}
								}
							}
						}
					}
					toolFiles->Sync();

#if 0
					//Sync DesignFiles
					QSharedPointer<Model::ProjectV1::DesignFiles> designFiles = _ModelSet->DesignFilesModel();
					QString designPath = AwmProperties::Inst()->Project_Default_design()->Dir();
					for (int i = 0; i < designTab->count(); i++)
					{
						AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(designTab->widget(i));
						if (document != nullptr)
						{
							QString vFilePathName = document->getDocumentName();

							QString filePath = QFileInfo(vFilePathName).canonicalFilePath();
							QString basePath = QFileInfo(designPath).canonicalFilePath();

							Q_ASSERT(!filePath.isEmpty());
							Q_ASSERT(!basePath.isEmpty());
							// if canonical fail(not exist/failt to access), fallback
							//if (filePath.isEmpty()) filePath = QDir::cleanPath(QFileInfo(vFilePathName).absoluteFilePath());
							//if (basePath.isEmpty()) basePath = QDir::cleanPath(QFileInfo(implPath).absoluteFilePath());
							bool bIsImpl =
								(filePath == basePath) ||
								filePath.startsWith(basePath + QDir::separator());
							if (bIsImpl)
							{
								QString ext = QFileInfo(vFilePathName).suffix();
								if (ext == QStringLiteral("v")
									|| ext == QStringLiteral("vh")
									|| ext == QStringLiteral("h")
									|| ext == QStringLiteral("f")
									|| ext == QStringLiteral("cmd")
									)
								{
									if (document->isModified())
									{
										document->save();
										designFiles->SavedThisFile(vFilePathName);
									}
								}
							}
						}
					}
					designFiles->Sync();
#endif

					_ModelSet->RemoteFileSyncModel()->Run();

					VLNV synVlnv = _ModelSet->GetSimulationDesignSystemVlnvFromSystemVlnv(VLNV());

					// Changed: 24.11.2026 — Read the owned synthesis item and the tool-server item
					// before the worker starts. make_syn exports them and sources synthesis.sh.
					const QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis =
						_ModelSet->SimulationSynthesisModel()->GetSimConfigSynthesis();
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						_ModelSet->SimulationToolServerModel()->GetSimConfigToolServer();

					QFuture<void> future = QtConcurrent::run([this](QSharedPointer<Model::Simulation::TestBenchFiles> simuationTestBenchFilesModel,
						QSharedPointer<Model::ProjectV1::ImplFiles> implFiles,
						QSharedPointer<Model::ProjectV1::ToolFiles> toolFiles,
						const VLNV& synVlnv,
						QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
						QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
						QDateTime dateTime
#if 0
						,QSharedPointer<Model::ProjectV1::DesignFiles> designFiles
#endif
						) {

							bool bRet;

							while (!simuationTestBenchFilesModel->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!implFiles->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!toolFiles->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

#if 0
							while (!designFiles->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}
#endif

							while (true) {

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
								// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::impl_make_syn(
									serverAddr,
									serverPortNum,
									synVlnv,
									synthesis,
									toolServer,
									dateTime,
									QStringLiteral("\"make syn\""));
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

						}, simuationTestBenchFilesModel, implFiles, toolFiles, synVlnv, synthesis, toolServer, dateTime
#if 0
						, designFiles
#endif
							);
					_FutrueWatcher->setFuture(future);
				}

				void Compile::slotCompile()
				{
					if (AwmProperties::Inst()->Project_Default()->eProjectVersionType() == EProjectVersionType::Ver_1) {
						this->slotCompile_func_V1();
					}
					else {
						this->slotCompile_func_V0();
					}
				}
				

			}// end of 'namespace Synthesis'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

