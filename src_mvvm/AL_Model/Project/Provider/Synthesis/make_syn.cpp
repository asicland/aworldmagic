#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Synthesis/make_syn.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

#define eWorkType EWorkType::Synthesis_make_syn

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				//-----
				// Function: make_syn::make_syn()
				// Changed: 13.09.2026 — Linux-only: connect Synthesis Break to slotBreak.
				// Changed: 13.09.2026 — Windows: connect Synthesis Break for remote agent kill.
				//-----
				make_syn::make_syn(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
					
				{
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesis_make_syn, this, &make_syn::slot_make_syn);
#if (AWM_OS == AWM_OS_LINUX)
					// Linux native: menu Synthesis→Break had no receiver; wire force stop.
					// Added: 13.09.2026
					connect(AwmSignal2::GetInst(),
						&AwmSignal2::signalProjectDesignSynthesisBreak,
						this,
						&make_syn::slotBreak);
#elif (AWM_OS == AWM_OS_WIN)
					// Windows: Break sends pkill to remote Linux agent (soc_awm). Added: 13.09.2026
					connect(AwmSignal2::GetInst(),
						&AwmSignal2::signalProjectDesignSynthesisBreak,
						this,
						&make_syn::slotBreak);
#endif
				}

				//-----
				// Function: make_syn::slotBreak()
				// Changed: 27.11.2026 — Kill uses the loaded tool-server address and port.
				// A null item uses the soc_awm host.
				// Date: 13.09.2026
				// Changed: 13.09.2026 — Always send Linux pkill -f dc_main.tcl via KillAllChildProcess;
				//   MassMgr::BreakAll alone may skip when LastPid invalid or Command already finished.
				// Changed: 13.09.2026 — Emit Warning logs when the user requests Synthesis Break.
				// Changed: 13.09.2026 — Windows: same remote KillAllChildProcess path (Linux block unchanged).
				//-----
				void make_syn::slotBreak()
				{
					// Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
					// A null item uses the soc_awm host.
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();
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
#if (AWM_OS == AWM_OS_LINUX)
					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Warning,
						QStringLiteral(
							"======== Synthesis Break (user) ======== "
							"Force-stopping Run Synthesis (dc_shell / make syn_awm)."));

					// Best-effort for any in-flight Behavior that still has LastPid.
					AL_Behavior::MassMgr::GetInst()->BreakAll();

					// Always pattern-kill project dc_shell / make syn_awm (does not need LastPid).
					// Added: 13.09.2026
					// Changed: 30.11.2026 — Pass the tool server stored at project load.
					QSharedPointer<AL_Interface::BehaviorClient> killCmd =
						AL_Behavior::Client::Factory::KillAllChildProcess(
							serverAddr,
							serverPortNum,
							EWorkType::Synthesis_Compile,
							/*parentPID unused for Linux synthesis pattern kill:*/ 0,
							toolServer);
					if (killCmd)
					{
						killCmd->RunAsync();
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral(
								"Synthesis Break: sent force-kill (pkill -9 -f dc_main.tcl / make syn_awm). "
								"Incomplete synthesis results may remain."));
					}
					else
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral(
								"Synthesis Break: could not start force-kill client "
								"(application may be busy)."));
					}
#elif (AWM_OS == AWM_OS_WIN)
					// Remote Linux agent runs pkill -f on soc_awm paths. Added: 13.09.2026
					emit AwmSignal::GetInst()->signalLogWork(
						eWorkType,
						ELogType::Warning,
						QStringLiteral(
							"======== Synthesis Break (user) ======== "
							"Force-stopping remote Run Synthesis (dc_shell / make syn_awm)."));

					AL_Behavior::MassMgr::GetInst()->BreakAll();

					// Changed: 30.11.2026 — Pass the tool server stored at project load.
					QSharedPointer<AL_Interface::BehaviorClient> killCmd =
						AL_Behavior::Client::Factory::KillAllChildProcess(
							serverAddr,
							serverPortNum,
							EWorkType::Synthesis_Compile,
							/*parentPID unused for remote synthesis pattern kill:*/ 0,
							toolServer);
					if (killCmd)
					{
						killCmd->RunAsync();
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral(
								"Synthesis Break: sent remote force-kill "
								"(pkill -9 -f dc_main.tcl / make syn_awm). "
								"Incomplete synthesis results may remain."));
					}
					else
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Warning,
							QStringLiteral(
								"Synthesis Break: could not start remote force-kill client "
								"(application may be busy)."));
					}
#endif
				}

				void make_syn::slot_make_syn()
				{
					// One clock for the synthesis exports and the monitored log path. Added: 24.11.2026
					const QDateTime dateTime = QDateTime::currentDateTime();

					// Changed: 13.09.2026 — Do not emit generate_syn_list_f menu signal (demo
					//   writes synthesis/f_list). Regenerate analyze/system_rtl.f for Run Synthesis.
					// Changed: 22.09.2026 — Drop CA53 Adapt; always IP-XACT-generate system_rtl.f.
					{
						QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponent> chip =
							AL_Behavior::IPXact::Factory::ChipComponent(
								this->GetModelSet()->ProjectDesignHandler(),
								this->GetModelSet()->ProjectLibraryHandler());
						if (chip && chip->IsValid())
						{
							// Default overload → synthesis_analyze__system_rtl_f (remote paths).
							chip->SynthesisGenerateVerilogList(/*isRemote:*/ true);
						}
						else
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Error,
								QStringLiteral(
									"make_syn: cannot regenerate system_rtl.f (invalid Chip)."));
						}
					}

#if (AWM_OS == AWM_OS_WIN)
					// Changed: 11.09.2026 — Ensure adapted/generated synthesis system_rtl.f is queued.
					// Changed: 22.09.2026 — Drop CA53 AdaptSynthesisSystemRtlCm3FToSystemRtlF.
					{
						const QString rtlF = AwmProperties::Inst()
							->Project_Default_awm()
							->synthesis_analyze__system_rtl_f();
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

					this->Sync_AwmFiles();
					this->Sync_DesignFiles();
					this->Sync_ImplFiles();
					this->Sync_ToolFiles();
					//this->Sync_DesignFiles();

					this->GetModelSet()->RemoteFileSyncModel()->Run();
#endif

					VLNV synVlnv = this->GetModelSet()->GetSimulationDesignSystemVlnvFromSystemVlnv(VLNV());

					// Changed: 24.11.2026 — Read the owned synthesis item and the tool-server item
					// before the worker starts. make_syn exports them and sources synthesis.sh.
					const QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis =
						this->GetModelSet()->SimulationSynthesisModel()->GetSimConfigSynthesis();
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();

					QFuture<void> future = QtConcurrent::run([this](
						const VLNV& synVlnv,
						QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
						QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
						QDateTime dateTime) {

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


							while (!this->GetModelSet()->ImplFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}

							while (!this->GetModelSet()->ToolFilesModel()->IsSyncDone()) {
								emit AwmSignal::GetInst()->signalLogWork(EWorkType::App, ELogType::Warning, "Waiting for file sync");
								QThread::msleep(1000);
							}
#endif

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
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::impl_make_syn(
									serverAddr,
									serverPortNum,
									synVlnv,
									synthesis,
									toolServer,
									dateTime);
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

						}, synVlnv, synthesis, toolServer, dateTime);
					_FutrueWatcher->setFuture(future);
				}

				

			}// end of 'namespace Synthesis'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
