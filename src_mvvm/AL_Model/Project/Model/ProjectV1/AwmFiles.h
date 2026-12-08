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
				class AwmFiles : public Base
				{
					Q_OBJECT

				private:
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemList;
									
				public:
					AwmFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent = nullptr);
					~AwmFiles();
				
				public:
					void UpdateData() override final;
					// Changed: 20.11.2026 — Returns the number of AWM files queued for upload.
					int Sync() override final;

					/*!
					 * Queue awm files whose names match nameFilters and that still need upload.
					 * Added: 19.11.2026
					 *
					 * Scans the awm root for names that UpdateData() does not inventory, such as
					 * *.py. An existing AL_Sim::FileSync::Item is reused so an unchanged file is not uploaded
					 * again. An empty list queues nothing.
					 *
					 * @param [in] nameFilters QDir file-name filters.
					 */
					void Sync(const QStringList& nameFilters);

					/*!
					 * Mark every inventoried AWM file as needing upload.
					 * Added: 20.11.2026
					 *
					 * Does not rescan the disk. Sync() then queues the whole inventory.
					 */
					void MarkAllNeedSync();
					
				private:
					QSharedPointer<AL_Sim::FileSync::Item> GetFileSyncItem(const QString& pathFileName);
				};

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'


