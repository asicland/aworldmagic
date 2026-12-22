#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>   
#include "DesignFiles.h"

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

				DesignFiles::DesignFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent)
					: Base(remoteFileSyncModel, parent)
				{

				}

				DesignFiles::~DesignFiles()
				{

				}
				
				void DesignFiles::UpdateData() 
				{
					Base::UpdateData();
					
					this->UpdateData_RtlList();
					this->UpdateData_Verilog();
					this->UpdateData_Cmd();
					
				}
								
				void DesignFiles::UpdateData_RtlList()
				{
					_FileSyncItemListRtlList.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_design()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.f");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListRtlList);
				}

				void DesignFiles::UpdateData_Verilog()
				{
					_FileSyncItemListVerilog.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_design()->Dir();
					QStringList nameFilters;
					// Changed: 05.11.2026 — Queue *.pat with Verilog sources so pattern files
					// upload during Windows simulation file sync.
					// Changed: 05.11.2026 — Queue *.sv and *.svh with Verilog sources so
					// SystemVerilog files upload during Windows simulation file sync.
					// Changed: 04.11.2026 — Queue *.inc with Verilog sources so `include files
					// upload during Windows Make Test Bench file sync.
					nameFilters << QStringLiteral("*.v") << QStringLiteral("*.vh") << QStringLiteral("*.sv") << QStringLiteral("*.svh")
						<< QStringLiteral("*.h") << QStringLiteral("*.c") << QStringLiteral("*.hpp") << QStringLiteral("*.cpp") << QStringLiteral("Makefile") << QStringLiteral("*.ld")
						<< QStringLiteral("*.inc") << QStringLiteral("*.sdc")
						<< QStringLiteral("*.pat");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListVerilog);
				}

				
				void DesignFiles::UpdateData_Cmd()
				{
					_FileSyncItemListCmd.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_design()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.cmd");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListCmd);
				}
				
				//-----
				// Function: DesignFiles::Sync()
				// Changed: 20.11.2026 — Return the number of design files queued for upload.
				//-----
				int DesignFiles::Sync()
				{
					QList<QSharedPointer<AL_Sim::FileSync::Item>>  fileSyncItemList;

					//RtlList
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListRtlList)
						{
							if (fileSyncItem->IsNeedSync()) {
								fileSyncItemList.append(fileSyncItem);
							}
						}
					}

					//Verilog
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListVerilog)
						{
							if (fileSyncItem->IsNeedSync()) {
								fileSyncItemList.append(fileSyncItem);
							}
						}
					}

					//Cmd
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListCmd)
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
				// Function: DesignFiles::MarkAllNeedSync()
				// Date: 20.11.2026
				// Marks the RTL, Verilog, and command inventories. Does not rescan the disk.
				//-----
				void DesignFiles::MarkAllNeedSync()
				{
					Local::MarkNeedSync(_FileSyncItemListRtlList);
					Local::MarkNeedSync(_FileSyncItemListVerilog);
					Local::MarkNeedSync(_FileSyncItemListCmd);
				}

				QSharedPointer<AL_Sim::FileSync::Item> DesignFiles::GetFileSyncItem(const QString& pathFileName)
				{
					//RtlList
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListRtlList)
						{
							if (fileSyncItem->IsThisLocalPathFileName(pathFileName)) {
								return fileSyncItem;
							}
						}
					}

					//Verillog
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListVerilog)
						{
							if (fileSyncItem->IsThisLocalPathFileName(pathFileName)) {
								return fileSyncItem;
							}
						}
					}

					//Cmd
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListCmd)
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




