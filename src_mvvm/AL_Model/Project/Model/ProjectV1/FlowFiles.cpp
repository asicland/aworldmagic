#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>
#include "FlowFiles.h"

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::MarkNeedSync()
		// Date: 14.12.2026
		// Marks each inventoried flow file so the next Sync() queues it.
		// Also skips the remote hash cache so Force Sync uploads even when the hash matches.
		//-----
		void MarkNeedSync(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& items)
		{
			for (const QSharedPointer<AL_Sim::FileSync::Item>& item : items)
			{
				if (!item.isNull())
				{
					item->Saved();
					item->SetSkipHashCache(true);
				}
			}
		}
	}
}

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace ProjectV1
			{

				//-----
				// Function: FlowFiles::FlowFiles()
				// Date: 14.12.2026
				// Creates the flow inventory bound to the shared remote file sync queue.
				//-----
				FlowFiles::FlowFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent)
					: Base(remoteFileSyncModel, parent)
				{

				}

				//-----
				// Function: FlowFiles::~FlowFiles()
				// Date: 14.12.2026
				//-----
				FlowFiles::~FlowFiles()
				{

				}

				//-----
				// Function: FlowFiles::UpdateData()
				// Date: 14.12.2026
				// Collects every file under the flow root. A missing folder leaves the list empty.
				//-----
				void FlowFiles::UpdateData()
				{
					Base::UpdateData();

					_FileSyncItemList.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_flow()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemList);
				}

				//-----
				// Function: FlowFiles::Sync()
				// Date: 14.12.2026
				// Queues inventoried flow files that need upload and returns that count.
				//-----
				int FlowFiles::Sync()
				{
					QList<QSharedPointer<AL_Sim::FileSync::Item>> fileSyncItemList;

					for (auto fileSyncItem : _FileSyncItemList)
					{
						if (fileSyncItem->IsNeedSync()) {
							fileSyncItemList.append(fileSyncItem);
						}
					}

					this->RemoteFileSyncAddFile(fileSyncItemList);
					return static_cast<int>(fileSyncItemList.size());
				}

				//-----
				// Function: FlowFiles::MarkAllNeedSync()
				// Date: 14.12.2026
				// Marks the flow inventory. Does not rescan the disk.
				//-----
				void FlowFiles::MarkAllNeedSync()
				{
					Local::MarkNeedSync(_FileSyncItemList);
				}

				//-----
				// Function: FlowFiles::GetFileSyncItem()
				// Date: 14.12.2026
				// Returns the inventoried item whose local path matches pathFileName.
				//-----
				QSharedPointer<AL_Sim::FileSync::Item> FlowFiles::GetFileSyncItem(const QString& pathFileName)
				{
					for (auto fileSyncItem : _FileSyncItemList)
					{
						if (fileSyncItem->IsThisLocalPathFileName(pathFileName)) {
							return fileSyncItem;
						}
					}

					return QSharedPointer<AL_Sim::FileSync::Item>();
				}

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
