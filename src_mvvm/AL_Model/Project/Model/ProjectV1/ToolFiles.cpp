#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>   
#include "ToolFiles.h"

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::MarkNeedSync()
		// Changed: 20.11.2026 — Also skip the remote hash cache. Only Force Sync calls this helper.
		// Date: 20.11.2026
		// Marks each inventoried file so the next Sync() queues it.
		//-----
		void MarkNeedSync(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& items)
		{
			for (const QSharedPointer<AL_Sim::FileSync::Item>& item : items)
			{
				if (!item.isNull())
				{
					item->Saved();
					// Changed: 20.11.2026 — Force Sync uploads even when the cached hash matches.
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

				ToolFiles::ToolFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent)
					: Base(remoteFileSyncModel, parent)
				{

				}

				ToolFiles::~ToolFiles()
				{

				}
				
				void ToolFiles::UpdateData() 
				{
					Base::UpdateData();

					this->UpdateData_Py();
					this->UpdateData_TCL();
				}

				void ToolFiles::UpdateData_Py()
				{
					_FileSyncItemListPy.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_tool()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.py");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListPy);
				}

				void ToolFiles::UpdateData_TCL()
				{
					_FileSyncItemListTCL.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_tool()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.tcl");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListTCL);
				}
				
				
				//-----
				// Function: ToolFiles::Sync()
				// Changed: 20.11.2026 — Return the number of tool files queued for upload.
				//-----
				int ToolFiles::Sync()
				{
					QList<QSharedPointer<AL_Sim::FileSync::Item>>  fileSyncItemList;

					//Py
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListPy)
						{
							if (fileSyncItem->IsNeedSync()) {
								fileSyncItemList.append(fileSyncItem);
							}
						}
					}

					//TCL
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListTCL)
						{
							if (fileSyncItem->IsNeedSync()) {
								fileSyncItemList.append(fileSyncItem);
							}
						}
					}
					
					this->RemoteFileSyncAddFile(fileSyncItemList);
					return static_cast<int>(fileSyncItemList.size());
				}

				//-----
				// Function: ToolFiles::MarkAllNeedSync()
				// Date: 20.11.2026
				// Marks the Python and Tcl inventories. Does not rescan the disk.
				//-----
				void ToolFiles::MarkAllNeedSync()
				{
					Local::MarkNeedSync(_FileSyncItemListPy);
					Local::MarkNeedSync(_FileSyncItemListTCL);
				}

				QSharedPointer<AL_Sim::FileSync::Item> ToolFiles::GetFileSyncItem(const QString& pathFileName)
				{
					//SDC
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListPy)
						{
							if (fileSyncItem->IsThisLocalPathFileName(pathFileName)) {
								return fileSyncItem;
							}
						}
					}

					//TCL
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListTCL)
						{
							if (fileSyncItem->IsThisLocalPathFileName(pathFileName)) {
								return fileSyncItem;
							}
						}
					}
					
					return QSharedPointer<AL_Sim::FileSync::Item>();
				}
				

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'




