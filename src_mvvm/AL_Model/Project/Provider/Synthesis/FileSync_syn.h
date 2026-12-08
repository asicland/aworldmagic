#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/Provider/Synthesis/Base_syn.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				// Changed: 23.11.2026 — Header file is FileSync_syn.h so moc does not
				// collide with Simulation/FileSync.h (both would emit moc_FileSync.cpp).
				class FileSync : public Base
				{
					Q_OBJECT

				public:
					/*!
					 * Connect the manual synthesis file-sync signals.
					 * Added: 23.11.2026
					 *
					 * @param [in] modelSet Project models that own the implementation inventory.
					 * @param [in] parent Facade that owns this provider.
					 */
					explicit FileSync(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);

				private:
					/*!
					 * Save dirty impl editors and queue files that need sync, then start the worker on Windows.
					 * Added: 23.11.2026
					 *
					 * The worker starts only when the queued file count is greater than zero.
					 * That count is written to the log window.
					 */
					void SyncImpl();

				private slots:
					/*!
					 * Queue implementation files already marked as needing sync.
					 * Added: 23.11.2026
					 */
					void slotFileSync();

					/*!
					 * Mark the implementation inventory, then queue every file in it.
					 * Added: 23.11.2026
					 */
					void slotFileSyncForce();
				};
			}
		}
	}
}
