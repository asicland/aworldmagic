#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>   
#include "AwmFiles.h"

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::FileNameMatchesFilters()
		// Date: 19.11.2026
		// True when the file name matches a QDir name filter. An empty filter matches nothing.
		//-----
		bool FileNameMatchesFilters(const QString& fileName, const QStringList& nameFilters)
		{
			if (nameFilters.isEmpty())
			{
				return false;
			}
			return QDir::match(nameFilters, fileName);
		}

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

				AwmFiles::AwmFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent)
					: Base(remoteFileSyncModel, parent)
				{

				}

				AwmFiles::~AwmFiles()
				{

				}
				
				void AwmFiles::UpdateData() 
				{
					Base::UpdateData();

					_FileSyncItemList.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_awm()->Dir();
					QStringList nameFilters;
					// Changed: 05.11.2026 — Queue *.pat so pattern files upload during Windows
					// simulation file sync.
					// Changed: 05.11.2026 — Queue *.sv and *.svh so SystemVerilog sources upload
					// during Windows simulation file sync.
					// Changed: 04.11.2026 — Queue *.inc so awm-tree `include files upload
					// during Windows Make Test Bench file sync.
					nameFilters << QStringLiteral("*.f")
						<< QStringLiteral("*.v") << QStringLiteral("*.vh") << QStringLiteral("*.sv") << QStringLiteral("*.svh") << QStringLiteral("*.inc")
						<< QStringLiteral("*.pat")
						<< QStringLiteral("*.c") << QStringLiteral("*.h") << QStringLiteral("*.s") << QStringLiteral("*.ld") << QStringLiteral("*.rc")
						<< QStringLiteral("*.cpp") << QStringLiteral("*.hpp") 
						<< QStringLiteral("*.xml") << QStringLiteral("*.tcl") << QStringLiteral("*.sdc")
						<< QStringLiteral("*.json") << QStringLiteral("*.sh") << QStringLiteral("*.txt") << QStringLiteral("*.py")
						<< QStringLiteral("Makefile") << QStringLiteral("makefile")	<< QStringLiteral("*.vars")	<< QStringLiteral("*.rules") << QStringLiteral("*.mk")
						;

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemList);
				}
								
				//-----
				// Function: AwmFiles::Sync()
				// Changed: 20.11.2026 — Return the number of AWM files queued for upload.
				//-----
				int AwmFiles::Sync()
				{
					QList<QSharedPointer<AL_Sim::FileSync::Item>>  fileSyncItemList;
					
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemList)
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
				// Function: AwmFiles::MarkAllNeedSync()
				// Date: 20.11.2026
				// Marks the current AWM inventory. Does not rescan the disk.
				//-----
				void AwmFiles::MarkAllNeedSync()
				{
					Local::MarkNeedSync(_FileSyncItemList);
				}

				//-----
				// Function: AwmFiles::Sync(const QStringList&)
				// Date: 19.11.2026
				// Queues awm files whose names match nameFilters. *.py is added when
				// UpdateData() did not inventory it. An existing item is reused so an unchanged
				// file is not uploaded again. An empty filter queues nothing.
				//-----
				void AwmFiles::Sync(const QStringList& nameFilters)
				{
					if (nameFilters.isEmpty())
					{
						return;
					}

					QString rootPath = AwmProperties::Inst()->Project_Default_awm()->Dir();
					QDir rootDir(rootPath);
					if (!rootDir.exists())
					{
						return;
					}

					QDirIterator it(rootPath, nameFilters, QDir::Files, QDirIterator::Subdirectories);
					while (it.hasNext())
					{
						QString filePathName = it.next();
						if (!this->GetFileSyncItem(filePathName).isNull())
						{
							continue;
						}

						QSharedPointer<AL_Sim::FileSync::Item> fileSyncItem(new AL_Sim::FileSync::Item(EWorkType::App, filePathName));
						_FileSyncItemList.append(fileSyncItem);
						this->FileWatcherAddPath(filePathName);
					}

					QList<QSharedPointer<AL_Sim::FileSync::Item>> fileSyncItemList;
					for (auto fileSyncItem : _FileSyncItemList)
					{
						QString fileName = QFileInfo(fileSyncItem->GetLocalPathFileName()).fileName();
						if (!Local::FileNameMatchesFilters(fileName, nameFilters))
						{
							continue;
						}
						if (!fileSyncItem->IsNeedSync())
						{
							continue;
						}
						fileSyncItemList.append(fileSyncItem);
					}

					this->RemoteFileSyncAddFile(fileSyncItemList);
				}

				QSharedPointer<AL_Sim::FileSync::Item> AwmFiles::GetFileSyncItem(const QString& pathFileName)
				{
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemList)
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




