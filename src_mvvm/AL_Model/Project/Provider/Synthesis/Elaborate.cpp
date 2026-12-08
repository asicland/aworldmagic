#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Synthesis/Elaborate.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

#define eWorkType EWorkType::Synthesis_Elaborate

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				Elaborate::Elaborate(QSharedPointer<ModelSet> modelSet, QObject* parent)
					: QObject(parent)
					, _ModelSet(modelSet)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
					
				{
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisElaborate, this, &Elaborate::slotElaborate);
					
				}
				
				void Elaborate::slotElaborate()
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
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::SynthesisElaborate(serverAddr, serverPortNum, toolServer);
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
				
				

			}// end of 'namespace Synthesis'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

