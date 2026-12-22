#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Factory.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Synthesis/make_syn.h>
#include <AL_Behavior/IPXActModels/Sdc.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::WriteSdcFileList()
		// Date: 14.12.2026
		// Writes one stored file name per line. ${...} in those names is not resolved.
		// An empty list still creates the file. An empty path returns false.
		//-----
		bool WriteSdcFileList(
			const QString& pathFileName,
			const QVector<AL_Behavior::IPXActModels::Sdc::ComponentSdcFile>& files)
		{
			if (pathFileName.isEmpty())
			{
				return false;
			}

			const QFileInfo fileInfo(pathFileName);
			if (!QDir().mkpath(fileInfo.absolutePath()))
			{
				return false;
			}

			QFile outFile(pathFileName);
			if (!outFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
			{
				return false;
			}

			QTextStream stream(&outFile);
			for (AL_Behavior::IPXActModels::Sdc::ComponentSdcFile const& file : files)
			{
				stream << file._FileName << QLatin1Char('\n');
			}
			stream.flush();
			const bool wrote = stream.status() == QTextStream::Ok && outFile.error() == QFile::NoError;
			outFile.close();
			return wrote;
		}

		//-----
		// Function: Local::QueueAwmFile()
		// Date: 14.12.2026
		// Marks one generated list for the AWM file sync. An empty path is skipped.
		//-----
		void QueueAwmFile(
			QSharedPointer<AL_Model::Project::Model::ProjectV1::AwmFiles> const& awmFiles,
			const QString& pathFileName)
		{
			if (awmFiles.isNull() || pathFileName.isEmpty())
			{
				return;
			}
			if (!awmFiles->IsThisFile(pathFileName))
			{
				awmFiles->UpdateData();
			}
			awmFiles->SavedThisFile(pathFileName);
		}
	}
}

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
				// Changed: 15.12.2026 — Connect make all and make only stub slots.
				// Changed: 13.09.2026 — Linux-only: connect Synthesis Break to slotBreak.
				// Changed: 13.09.2026 — Windows: connect Synthesis Break for remote agent kill.
				//-----
				make_syn::make_syn(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
					, _FutrueWatcher(new QFutureWatcher<void>(this))
					
				{
					// Changed: 15.12.2026 — Make signals carry chip VLNV and view from Select Design View.
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeSyn, this, &make_syn::slotMakeSyn);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeAll, this, &make_syn::slotMakeAll);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeSdcPrep, this, &make_syn::slotMakeSdcPrep);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeSdcAudit, this, &make_syn::slotMakeSdcAudit);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeSdcLift, this, &make_syn::slotMakeSdcLift);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeSdcAll, this, &make_syn::slotMakeSdcAll);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeVcSdc, this, &make_syn::slotMakeVcSdc);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeSta, this, &make_syn::slotMakeSta);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSynthesisMakeVcStatic, this, &make_syn::slotMakeVcStatic);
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

				//-----
				// Function: make_syn::RunSynthesisCommand()
				// Changed: 15.12.2026 — syn_list.f from ViewFileList using chip VLNV and view.
				// Date: 15.12.2026
				// Write list files, sync on Windows, and run remote make_syn with synthesisCommand.
				//-----
				void make_syn::RunSynthesisCommand(
					const VLNV& chipVlnv,
					const QString& selectedView,
					const QString& synthesisCommand)
				{
					// One clock for the synthesis exports and the monitored log path. Added: 24.11.2026
					const QDateTime dateTime = QDateTime::currentDateTime();

					// Changed: 14.12.2026 — Read the synthesis item before the list files are written.
					// The worker below uses the same pointer.
					const QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis =
						this->GetModelSet()->SimulationSynthesisModel()->GetSimConfigSynthesis();
					// Changed: 15.12.2026 — Tool server roots match simulation ViewFileList path rewrite.
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServerForList =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();
					QString sdcListPath;
					QString verilogListPath;
					if (!synthesis.isNull())
					{
						sdcListPath = synthesis->GetAwmGenFileSdcListLocalPathFileName();
						verilogListPath = synthesis->GetAwmGenFileVerilogListLocalPathFileName();
					}

					// Changed: 14.12.2026 — Write the SDC list from ListComponentSdcFiles before the Verilog list.
					// Stored file names are not resolved.
					if (synthesis.isNull())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral(
								"make_syn: cannot write sdc_list.f or syn_list.f (synthesis config is missing)."));
						return;
					}

					if (sdcListPath.isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral(
								"make_syn: cannot write sdc_list.f (synthesis.awm_gen_file_sdc_list is empty)."));
					}
					else
					{
						AL_Behavior::IPXActModels::Sdc const behaviorSdc(
							this->GetModelSet()->ProjectDesignHandler());
						QVector<AL_Behavior::IPXActModels::Sdc::ComponentSdcFile> const sdcFiles =
							behaviorSdc.ListComponentSdcFiles(
								this->GetModelSet()->ProjectLibraryHandler());
						if (!Local::WriteSdcFileList(sdcListPath, sdcFiles))
						{
							emit AwmSignal::GetInst()->signalLogWork(
								eWorkType,
								ELogType::Error,
								QStringLiteral("make_syn: cannot write sdc_list.f: %1").arg(sdcListPath));
							sdcListPath.clear();
						}
					}

					// Changed: 15.12.2026 — ViewFileList on the Select Design View chip VLNV and view.
					// Changed: 13.09.2026 — Do not emit generate_syn_list_f menu signal (demo
					//   writes synthesis/f_list). Regenerate analyze/system_rtl.f for Run Synthesis.
					// Changed: 22.09.2026 — Drop CA53 Adapt; always IP-XACT-generate system_rtl.f.
					// Changed: 14.12.2026 — Write awm_gen_file_verilog_list. Stored ${REPO_*} stays.
					QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentChip> chip =
						AL_Behavior::IPXact::Factory::ChipComponent(
							this->GetModelSet()->ProjectDesignHandler(),
							this->GetModelSet()->ProjectLibraryHandler());
					if (verilogListPath.isEmpty())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral(
								"make_syn: cannot write syn_list.f (synthesis.awm_gen_file_verilog_list is empty)."));
						return;
					}
					if (!chip || !chip->IsValid())
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral(
								"make_syn: cannot regenerate syn_list.f (invalid Chip)."));
						return;
					}

					QString listError;
					if (!chip->SynthesisGenerateVerilogListFromView(
							chipVlnv,
							selectedView,
							verilogListPath,
							toolServerForList,
							&listError))
					{
						emit AwmSignal::GetInst()->signalLogWork(
							eWorkType,
							ELogType::Error,
							QStringLiteral("make_syn: cannot write syn_list.f: %1")
								.arg(listError.isEmpty() ? verilogListPath : listError));
						return;
					}

#if (AWM_OS == AWM_OS_WIN)
					// Changed: 14.12.2026 — Queue the generated SDC and Verilog lists instead of system_rtl.f.
					// Changed: 11.09.2026 — Ensure adapted/generated synthesis system_rtl.f is queued.
					// Changed: 22.09.2026 — Drop CA53 AdaptSynthesisSystemRtlCm3FToSystemRtlF.
					{
						QSharedPointer<Model::ProjectV1::AwmFiles> awmFiles =
							this->GetModelSet()->AwmFilesModel();
						Local::QueueAwmFile(awmFiles, sdcListPath);
						Local::QueueAwmFile(awmFiles, verilogListPath);
					}

					this->Sync_AwmFiles();
					this->Sync_DesignFiles();
					this->Sync_ImplFiles();
					this->Sync_ToolFiles();
					//this->Sync_DesignFiles();

					this->GetModelSet()->RemoteFileSyncModel()->Run();
#endif

					VLNV synVlnv = this->GetModelSet()->GetSimulationDesignSystemVlnvFromSystemVlnv(VLNV());

					// Changed: 14.12.2026 — The synthesis item was read above and is passed into the worker.
					// Changed: 24.11.2026 — Read the owned synthesis item and the tool-server item
					// before the worker starts. make_syn exports them and sources synthesis.sh.
					const QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer =
						this->GetModelSet()->SimulationToolServerModel()->GetSimConfigToolServer();

					QFuture<void> future = QtConcurrent::run([this](
						const VLNV& synVlnv,
						QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
						QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
						QDateTime dateTime,
						QString synthesisCommand) {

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
								// Changed: 15.12.2026 — Pass synthesisCommand for AWM_SYNTHESIS_COMMAND.
								QSharedPointer<AL_Interface::BehaviorClient> behavior = AL_Behavior::Client::Factory::impl_make_syn(
									serverAddr,
									serverPortNum,
									synVlnv,
									synthesis,
									toolServer,
									dateTime,
									synthesisCommand);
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

						}, synVlnv, synthesis, toolServer, dateTime, synthesisCommand);
					_FutrueWatcher->setFuture(future);
				}

				//-----
				// Function: make_syn::slotMakeSyn()
				// Changed: 15.12.2026 — Renamed from slot_make_syn; takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Changed: 14.12.2026 — Write awm_gen_file_sdc_list and awm_gen_file_verilog_list.
				//-----
				void make_syn::slotMakeSyn(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make syn\""));
				}

				//-----
				// Function: make_syn::slotMakeAll()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeAll(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make all\""));
				}

				//-----
				// Function: make_syn::slotMakeSdcPrep()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeSdcPrep(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make sdc_prep\""));
				}

				//-----
				// Function: make_syn::slotMakeSdcAudit()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeSdcAudit(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make sdc_audit\""));
				}

				//-----
				// Function: make_syn::slotMakeSdcLift()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeSdcLift(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make sdc_lift\""));
				}

				//-----
				// Function: make_syn::slotMakeSdcAll()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeSdcAll(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make sdc_all\""));
				}

				//-----
				// Function: make_syn::slotMakeVcSdc()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeVcSdc(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make vc_sdc\""));
				}

				//-----
				// Function: make_syn::slotMakeSta()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeSta(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make sta\""));
				}

				//-----
				// Function: make_syn::slotMakeVcStatic()
				// Changed: 15.12.2026 — Takes chip VLNV and view.
				// Changed: 15.12.2026 — Quote so GenExportString keeps the space in the value.
				// Date: 15.12.2026
				//-----
				void make_syn::slotMakeVcStatic(const VLNV& chipVlnv, const QString& selectedView)
				{
					RunSynthesisCommand(chipVlnv, selectedView, QStringLiteral("\"make vc_static\""));
				}

			}// end of 'namespace Synthesis'
		}// end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
