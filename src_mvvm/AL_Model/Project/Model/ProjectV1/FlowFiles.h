#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>

#include <AL_Model/Project/Model/RemoteFileSync.h>
#include <AL_Sim/Header.h>

#include "Base_prjv1.h"

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace ProjectV1
			{
				/*!
				 * Inventory of every file under the project flow directory.
				 * Added: 14.12.2026
				 */
				class FlowFiles : public Base
				{
					Q_OBJECT

				private:
					//! Files found under Project_Default_flow()->Dir(). Added: 14.12.2026
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemList;

				public:
					/*!
					 * Create the flow file inventory.
					 * Added: 14.12.2026
					 *
					 * @param [in] remoteFileSyncModel Queue that receives files marked for upload.
					 * @param [in] parent QObject parent.
					 */
					FlowFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent = nullptr);

					/*!
					 * Destroy the flow file inventory.
					 * Added: 14.12.2026
					 */
					~FlowFiles();

				public:
					/*!
					 * Rescan the flow directory for every file.
					 * Added: 14.12.2026
					 */
					void UpdateData() override final;

					/*!
					 * Queue inventoried flow files that need upload.
					 * Added: 14.12.2026
					 *
					 * @return Number of flow files queued for upload.
					 */
					int Sync() override final;

					/*!
					 * Mark every inventoried flow file as needing upload.
					 * Added: 14.12.2026
					 *
					 * Does not rescan the disk. Also skips the remote hash cache.
					 */
					void MarkAllNeedSync();

				private:
					/*!
					 * Find the inventoried item whose local path matches.
					 * Added: 14.12.2026
					 *
					 * @param [in] pathFileName Local file path to match.
					 * @return Matching item, or a null pointer when none matches.
					 */
					QSharedPointer<AL_Sim::FileSync::Item> GetFileSyncItem(const QString& pathFileName);
				};

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
