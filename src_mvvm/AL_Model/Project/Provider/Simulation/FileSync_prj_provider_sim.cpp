#include <AL_Model/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Simulation/FileSync.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				//-----
				// Function: FileSync::FileSync()
				// Changed: 14.12.2026 — Also connects Synthesis files and Flow Files signals.
				// Date: 20.11.2026
				// Connects the manual Sync Files and Force Sync Files signals.
				//-----
				FileSync::FileSync(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
				{
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSimulationFileSync, this, &FileSync::slotFileSync);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSimulationFileSyncForce, this, &FileSync::slotFileSyncForce);
					// Changed: 14.12.2026 — Synthesis file sync is handled here for both menus.
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSynthesisFileSync, this, &FileSync::slotFileSyncImpl);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSynthesisFileSyncForce, this, &FileSync::slotFileSyncForceImpl);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSynthesisFileSyncFlow, this, &FileSync::slotFileSyncFlow);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSynthesisFileSyncForceFlow, this, &FileSync::slotFileSyncForceFlow);
				}

				//-----
				// Function: FileSync::MarkRepos()
				// Changed: 14.12.2026 — All also marks Flow Files and Impl Files.
				// Date: 20.11.2026
				// Marks the chosen inventories so the following Sync() uploads every file.
				//-----
				void FileSync::MarkRepos(ESimulationFileSyncRepo repo)
				{
					// Project models that own the file inventories. Added: 20.11.2026
					QSharedPointer<AL_Model::Project::ModelSet> modelSet = this->GetModelSet();
					if (modelSet.isNull())
					{
						return;
					}

					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Awm)
					{
						// AWM inventory. Added: 20.11.2026
						QSharedPointer<Model::ProjectV1::AwmFiles> awmFiles = modelSet->AwmFilesModel();
						if (!awmFiles.isNull())
						{
							awmFiles->MarkAllNeedSync();
						}
					}
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Design)
					{
						// Design inventory. Added: 20.11.2026
						QSharedPointer<Model::ProjectV1::DesignFiles> designFiles = modelSet->DesignFilesModel();
						if (!designFiles.isNull())
						{
							designFiles->MarkAllNeedSync();
						}
					}
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Sim)
					{
						// Simulation inventory. Added: 20.11.2026
						QSharedPointer<Model::ProjectV1::SimFiles> simFiles = modelSet->SimFilesModel();
						if (!simFiles.isNull())
						{
							simFiles->MarkAllNeedSync();
						}
					}
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Tool)
					{
						// Tool inventory. Added: 20.11.2026
						QSharedPointer<Model::ProjectV1::ToolFiles> toolFiles = modelSet->ToolFilesModel();
						if (!toolFiles.isNull())
						{
							toolFiles->MarkAllNeedSync();
						}
					}
					if (repo == ESimulationFileSyncRepo::All)
					{
						// Impl inventory included by All repositories. Added: 14.12.2026
						QSharedPointer<Model::ProjectV1::ImplFiles> implFiles = modelSet->ImplFilesModel();
						if (!implFiles.isNull())
						{
							implFiles->MarkAllNeedSync();
						}

						// Flow inventory included by All repositories. Added: 14.12.2026
						QSharedPointer<Model::ProjectV1::FlowFiles> flowFiles = modelSet->FlowFilesModel();
						if (!flowFiles.isNull())
						{
							flowFiles->MarkAllNeedSync();
						}
					}
				}

				//-----
				// Function: FileSync::SyncRepos()
				// Changed: 14.12.2026 — All also queues Flow Files and Impl Files.
				// Changed: 20.11.2026 — Sum the queued file counts. On Windows, skip Run()
				// when the total is zero; otherwise log the count and start the worker.
				// Date: 20.11.2026
				// Saves dirty editors, queues files that need sync, and starts the Windows worker.
				//-----
				void FileSync::SyncRepos(ESimulationFileSyncRepo repo)
				{
					// Sum of files queued by the selected repositories. Added: 20.11.2026
					int syncFileCount = 0;
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Awm)
					{
						syncFileCount += this->Sync_AwmFiles();
					}
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Design)
					{
						syncFileCount += this->Sync_DesignFiles();
					}
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Sim)
					{
						syncFileCount += this->Sync_SimFiles();
					}
					if (repo == ESimulationFileSyncRepo::All || repo == ESimulationFileSyncRepo::Tool)
					{
						syncFileCount += this->Sync_ToolFiles();
					}
					if (repo == ESimulationFileSyncRepo::All)
					{
						// Changed: 14.12.2026 — All repositories also queues Impl and Flow files.
						syncFileCount += this->Sync_ImplFiles();
						syncFileCount += this->Sync_FlowFiles();
					}

#if (AWM_OS == AWM_OS_WIN)
					// Changed: 20.11.2026 — Skip the worker when nothing was queued. Otherwise
					// log the count and start the upload.
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::App,
						ELogType::Info,
						QStringLiteral("Syncing %1 file(s).").arg(syncFileCount));

					if (syncFileCount > 0)
					{
						this->GetModelSet()->RemoteFileSyncModel()->Run();
					}
#else
					Q_UNUSED(syncFileCount);
#endif
				}

				//-----
				// Function: FileSync::slotFileSync()
				// Date: 20.11.2026
				// Queues files already marked as needing sync for the chosen repository.
				//-----
				void FileSync::slotFileSync(ESimulationFileSyncRepo repo)
				{
					this->SyncRepos(repo);
				}

				//-----
				// Function: FileSync::slotFileSyncForce()
				// Date: 20.11.2026
				// Marks the inventory, then queues every file in the chosen repository.
				//-----
				void FileSync::slotFileSyncForce(ESimulationFileSyncRepo repo)
				{
					this->MarkRepos(repo);
					this->SyncRepos(repo);
				}

				//-----
				// Function: FileSync::SyncImpl()
				// Date: 14.12.2026
				// Saves dirty impl editors, queues files that need sync, and starts the Windows worker.
				//-----
				void FileSync::SyncImpl()
				{
					// Number of implementation files queued for upload. Added: 14.12.2026
					const int syncFileCount = this->Sync_ImplFiles();

#if (AWM_OS == AWM_OS_WIN)
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::App,
						ELogType::Info,
						QStringLiteral("Syncing %1 file(s).").arg(syncFileCount));

					if (syncFileCount > 0)
					{
						this->GetModelSet()->RemoteFileSyncModel()->Run();
					}
#else
					Q_UNUSED(syncFileCount);
#endif
				}

				//-----
				// Function: FileSync::slotFileSyncImpl()
				// Date: 14.12.2026
				// Queues implementation files already marked as needing sync.
				//-----
				void FileSync::slotFileSyncImpl()
				{
					this->SyncImpl();
				}

				//-----
				// Function: FileSync::slotFileSyncForceImpl()
				// Date: 14.12.2026
				// Marks the implementation inventory, then queues every file in it.
				//-----
				void FileSync::slotFileSyncForceImpl()
				{
					// Project models that own the implementation inventory. Added: 14.12.2026
					QSharedPointer<AL_Model::Project::ModelSet> modelSet = this->GetModelSet();
					if (modelSet.isNull())
					{
						return;
					}

					// Implementation inventory under REPO_IMPL. Added: 14.12.2026
					QSharedPointer<Model::ProjectV1::ImplFiles> implFiles = modelSet->ImplFilesModel();
					if (!implFiles.isNull())
					{
						implFiles->MarkAllNeedSync();
					}

					this->SyncImpl();
				}

				//-----
				// Function: FileSync::SyncFlow()
				// Date: 14.12.2026
				// Saves dirty flow editors, queues files that need sync, and starts the Windows worker.
				//-----
				void FileSync::SyncFlow()
				{
					// Number of flow files queued for upload. Added: 14.12.2026
					const int syncFileCount = this->Sync_FlowFiles();

#if (AWM_OS == AWM_OS_WIN)
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::App,
						ELogType::Info,
						QStringLiteral("Syncing %1 file(s).").arg(syncFileCount));

					if (syncFileCount > 0)
					{
						this->GetModelSet()->RemoteFileSyncModel()->Run();
					}
#else
					Q_UNUSED(syncFileCount);
#endif
				}

				//-----
				// Function: FileSync::slotFileSyncFlow()
				// Date: 14.12.2026
				// Queues flow files already marked as needing sync.
				//-----
				void FileSync::slotFileSyncFlow()
				{
					this->SyncFlow();
				}

				//-----
				// Function: FileSync::slotFileSyncForceFlow()
				// Date: 14.12.2026
				// Marks the flow inventory, then queues every file in it.
				//-----
				void FileSync::slotFileSyncForceFlow()
				{
					// Project models that own the flow inventory. Added: 14.12.2026
					QSharedPointer<AL_Model::Project::ModelSet> modelSet = this->GetModelSet();
					if (modelSet.isNull())
					{
						return;
					}

					// Flow inventory under REPO_FLOW. Added: 14.12.2026
					QSharedPointer<Model::ProjectV1::FlowFiles> flowFiles = modelSet->FlowFilesModel();
					if (!flowFiles.isNull())
					{
						flowFiles->MarkAllNeedSync();
					}

					this->SyncFlow();
				}
			}
		}
	}
}
