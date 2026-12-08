#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>   
#include "ImplFiles.h"

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::MarkNeedSync()
		// Date: 23.11.2026
		// Marks each inventoried file so the next Sync() queues it and skips the hash cache.
		//-----
		void MarkNeedSync(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& items)
		{
			for (const QSharedPointer<AL_Sim::FileSync::Item>& item : items)
			{
				if (!item.isNull())
				{
					item->Saved();
					// Force Sync uploads even when the cached hash matches. Added: 23.11.2026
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

				ImplFiles::ImplFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent)
					: Base(remoteFileSyncModel, parent)
				{

				}

				ImplFiles::~ImplFiles()
				{

				}
				
				void ImplFiles::UpdateData() 
				{
					Base::UpdateData();

					this->UpdateData_Makefile();

					this->UpdateData_SDC();
					this->UpdateData_TCL();
					this->UpdateData_SGDC();
					
				}
								
				//-----
				// Function: ImplFiles::UpdateData_Makefile()
				// Changed: 26.11.2026 — Ver1 REPO_IMPL Makefile is optional for every CPU
				// type. Drop Q_ASSERT when the file is missing; register only when it exists.
				// Changed: 25.08.2026 — Only Custom may omit impl Makefile; other CPU types still assert.
				// Changed: 11.09.2026 — CpuType from project Origin (json / awm.conf fallback via Props).
				//-----
				void ImplFiles::UpdateData_Makefile()
				{
					const QString makefilePathFileName = QStringLiteral("%1/Makefile")
						.arg(AwmProperties::Inst()->Project_Default_impl()->Dir())
						;
					QFileInfo fInfo(makefilePathFileName);
					_FileSyncItemMakefile.clear();
					if (fInfo.exists()) {
						QSharedPointer<AL_Sim::FileSync::Item> fileSyncItem(new AL_Sim::FileSync::Item(EWorkType::App, makefilePathFileName));
						this->FileWatcherAddPath(makefilePathFileName);
						_FileSyncItemMakefile = fileSyncItem;
					}
				}

				void ImplFiles::UpdateData_SDC()
				{
					_FileSyncItemListSDC.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_impl()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.sdc");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListSDC);
				}

				void ImplFiles::UpdateData_TCL()
				{
					_FileSyncItemListTCL.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_impl()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.tcl");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListTCL);
				}

				
				void ImplFiles::UpdateData_SGDC()
				{
					_FileSyncItemListSGDC.clear();

					QString rootPath = AwmProperties::Inst()->Project_Default_impl()->Dir();
					QStringList nameFilters;
					nameFilters << QStringLiteral("*.sgdc");

					this->UpdateDataList(rootPath, nameFilters, _FileSyncItemListSGDC);
				}
				
				//-----
				// Function: ImplFiles::Sync()
				// Changed: 20.11.2026 — Return the number of implementation files queued for upload.
				//-----
				int ImplFiles::Sync()
				{
					QList<QSharedPointer<AL_Sim::FileSync::Item>>  fileSyncItemList;

					//Makefile
					if (true) {
						// Changed: 26.11.2026 — Makefile is optional under REPO_IMPL for all Ver1 CPU types.
						// Changed: 25.08.2026 — Makefile is optional for empty Custom V1 projects.
						if (_FileSyncItemMakefile && _FileSyncItemMakefile->IsNeedSync()) {
							fileSyncItemList.append(_FileSyncItemMakefile);
						}
					}

					//SDC
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListSDC)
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

					//SGDC
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListSGDC)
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
				// Function: ImplFiles::MarkAllNeedSync()
				// Date: 23.11.2026
				// Marks the current implementation inventory. Does not rescan the disk.
				//-----
				void ImplFiles::MarkAllNeedSync()
				{
					// Changed: 26.11.2026 — Makefile is optional under REPO_IMPL for all Ver1 CPU types.
					// Makefile is optional for Custom. Added: 23.11.2026
					QList<QSharedPointer<AL_Sim::FileSync::Item>> makefileItems;
					if (!_FileSyncItemMakefile.isNull())
					{
						makefileItems.append(_FileSyncItemMakefile);
					}
					Local::MarkNeedSync(makefileItems);
					Local::MarkNeedSync(_FileSyncItemListSDC);
					Local::MarkNeedSync(_FileSyncItemListTCL);
					Local::MarkNeedSync(_FileSyncItemListSGDC);
				}

				QSharedPointer<AL_Sim::FileSync::Item> ImplFiles::GetFileSyncItem(const QString& pathFileName)
				{
					//Makefile
					if (true) {
						// Changed: 26.11.2026 — Makefile may be absent under REPO_IMPL for all Ver1 CPU types.
						// Changed: 25.08.2026 — Makefile may be absent for empty Custom V1 projects.
						if (_FileSyncItemMakefile && _FileSyncItemMakefile->IsThisLocalPathFileName(pathFileName)) {
							return _FileSyncItemMakefile;
						}
					}

					//SDC
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListSDC)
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

					//SGDC
					if (true)
					{
						for (auto fileSyncItem : _FileSyncItemListSGDC)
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




