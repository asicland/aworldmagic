#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/Provider/Simulation/Base_simul.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				// Changed: 14.12.2026 — Also handles Synthesis file-sync signals. Synthesis FileSync was removed.
				// Changed: 23.11.2026 — This header stays FileSync.h. Synthesis uses FileSync_syn.h
				// so the two Q_OBJECT classes do not both emit moc_FileSync.cpp.
				class FileSync : public Base
				{
					Q_OBJECT

				public:
					// Changed: 14.12.2026 — Also connects Synthesis Sync Files and Force Sync Files signals.
					/*!
					 * Connect the manual simulation file-sync signals.
					 * Added: 20.11.2026
					 *
					 * @param [in] modelSet Project models that own the file inventories.
					 * @param [in] parent Facade that owns this provider.
					 */
					explicit FileSync(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);

				private:
					// Changed: 14.12.2026 — All also marks Flow Files and Impl Files.
					/*!
					 * Mark every inventoried file in the chosen repository.
					 * Added: 20.11.2026
					 *
					 * @param [in] repo All, or one of AWM, Design, Simulation, and Tool.
					 */
					void MarkRepos(ESimulationFileSyncRepo repo);

					// Changed: 14.12.2026 — All also queues Flow Files and Impl Files.
					// Changed: 20.11.2026 — Start the Windows worker only when at least one file was queued, and log that count.
					/*!
					 * Save dirty editors and queue files that need sync, then start the worker on Windows.
					 * Added: 20.11.2026
					 *
					 * The worker starts only when the queued file count is greater than zero.
					 * That count is written to the log window.
					 *
					 * @param [in] repo All, or one of AWM, Design, Simulation, and Tool.
					 */
					void SyncRepos(ESimulationFileSyncRepo repo);

					/*!
					 * Save dirty impl editors and queue files that need sync, then start the worker on Windows.
					 * Added: 14.12.2026
					 *
					 * The worker starts only when the queued file count is greater than zero.
					 * That count is written to the log window.
					 */
					void SyncImpl();

					/*!
					 * Save dirty flow editors and queue flow files that need sync, then start the worker on Windows.
					 * Added: 14.12.2026
					 *
					 * The worker starts only when the queued file count is greater than zero.
					 * That count is written to the log window.
					 */
					void SyncFlow();

				private slots:
					/*!
					 * Queue files already marked as needing sync.
					 * Added: 20.11.2026
					 *
					 * @param [in] repo Repository selected from Sync Files.
					 */
					void slotFileSync(ESimulationFileSyncRepo repo);

					/*!
					 * Mark the inventory, then queue every file in it.
					 * Added: 20.11.2026
					 *
					 * @param [in] repo Repository selected from Force Sync Files.
					 */
					void slotFileSyncForce(ESimulationFileSyncRepo repo);

					/*!
					 * Queue implementation files already marked as needing sync.
					 * Added: 14.12.2026
					 */
					void slotFileSyncImpl();

					/*!
					 * Mark the implementation inventory, then queue every file in it.
					 * Added: 14.12.2026
					 */
					void slotFileSyncForceImpl();

					/*!
					 * Queue flow files already marked as needing sync.
					 * Added: 14.12.2026
					 */
					void slotFileSyncFlow();

					/*!
					 * Mark the flow inventory, then queue every file in it.
					 * Added: 14.12.2026
					 */
					void slotFileSyncForceFlow();
				};
			}
		}
	}
}
