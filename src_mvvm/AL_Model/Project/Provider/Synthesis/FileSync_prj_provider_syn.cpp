#include <AL_Model/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Model/Project/Provider/Synthesis/FileSync_syn.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				//-----
				// Function: FileSync::FileSync()
				// Date: 23.11.2026
				// Connects the manual Sync Files and Force Sync Files signals.
				//-----
				FileSync::FileSync(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent)
					: Base(modelSet, parent)
				{
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSynthesisFileSync, this, &FileSync::slotFileSync);
					connect(AwmSignal2::GetInst(), &AwmSignal2::signalSynthesisFileSyncForce, this, &FileSync::slotFileSyncForce);
				}

				//-----
				// Function: FileSync::SyncImpl()
				// Date: 23.11.2026
				// Saves dirty impl editors, queues files that need sync, and starts the Windows worker.
				//-----
				void FileSync::SyncImpl()
				{
					// Number of implementation files queued for upload. Added: 23.11.2026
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
				// Function: FileSync::slotFileSync()
				// Date: 23.11.2026
				// Queues implementation files already marked as needing sync.
				//-----
				void FileSync::slotFileSync()
				{
					this->SyncImpl();
				}

				//-----
				// Function: FileSync::slotFileSyncForce()
				// Date: 23.11.2026
				// Marks the implementation inventory, then queues every file in it.
				//-----
				void FileSync::slotFileSyncForce()
				{
					// Project models that own the implementation inventory. Added: 23.11.2026
					QSharedPointer<AL_Model::Project::ModelSet> modelSet = this->GetModelSet();
					if (modelSet.isNull())
					{
						return;
					}

					// Implementation inventory under REPO_IMPL. Added: 23.11.2026
					QSharedPointer<Model::ProjectV1::ImplFiles> implFiles = modelSet->ImplFilesModel();
					if (!implFiles.isNull())
					{
						implFiles->MarkAllNeedSync();
					}

					this->SyncImpl();
				}
			}
		}
	}
}
