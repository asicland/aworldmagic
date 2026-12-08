#include <AL_Model/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Behavior/Factory.h>   
#include "Base_prjv1.h"


namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace ProjectV1
			{

				Base::Base(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent)
					: QAbstractItemModel(parent)
					, _RemoteFileSyncModel(remoteFileSyncModel)
					, _fileWatcher(new QFileSystemWatcher(this))
				{
					Q_ASSERT(_RemoteFileSyncModel != nullptr);

					connect(_fileWatcher, &QFileSystemWatcher::fileChanged, this, &Base::slotWatchedFileChanged);
				}

				Base::~Base()
				{

				}

				QModelIndex Base::index(int row, int column, const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					Q_ASSERT(false);
					return QModelIndex();
				}

				QModelIndex Base::parent(const QModelIndex& child) const
				{
					Q_UNUSED(child)
					// This is a flat list, so no parent
					return QModelIndex();
				}

				int Base::rowCount(const QModelIndex& parent) const
				{
					Q_UNUSED(parent)
					Q_ASSERT(false);
					return 0;
				}

				int Base::columnCount(const QModelIndex& parent) const
				{
					Q_ASSERT(false);
					return 0;
				}

				QVariant Base::data(const QModelIndex& index, int role) const
				{
					Q_ASSERT(false);
					return QVariant();
				}

				QVariant Base::headerData(int section, Qt::Orientation orientation, int role) const
				{
					Q_ASSERT(false);
					return QVariant();
				}
				
				void Base::UpdateData()
				{
					_fileWatcher->removePaths(_fileWatcher->files());
				}
				
				void Base::slotWatchedFileChanged(const QString& path)
				{
					ALOGD(path);
					QString canonicalPath = QFileInfo(path).canonicalFilePath();
					if (canonicalPath.isEmpty())
						return;

					ALOGD(path);
					auto fileSyncItem = this->GetFileSyncItem(canonicalPath);
					if (fileSyncItem != nullptr) {
						ALOGD(path);
						fileSyncItem->Saved();
						_fileWatcher->addPath(path);
					}
					ALOGD(path);
				}

				void Base::SavedThisFile(const QString& pathFileName)
				{
					auto fileSyncItem = this->GetFileSyncItem(pathFileName);
					if (fileSyncItem != nullptr) {
						fileSyncItem->Saved();
					}
				}

				bool Base::IsThisFile(const QString& pathFileName)
				{
					auto fileSyncItem = this->GetFileSyncItem(pathFileName);
					return  (fileSyncItem != nullptr);
				}

				bool Base::IsSyncDone()
				{
					return _RemoteFileSyncModel->IsWaitQueueEmpty();
				}

				void Base::FileWatcherAddPath(const QString& filePathName)
				{
					_fileWatcher->addPath(filePathName);
				}

				void Base::RemoteFileSyncAddFile(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList)
				{
					_RemoteFileSyncModel->AddFile(fileSyncItemList);
				}

				//-----
				// Function: Base::UpdateDataList()
				// Changed: 26.11.2026 — Missing Ver1 roots ({soc}_sim / _impl / _tool /
				// _design) are allowed. Do not Q_ASSERT; leave fileSyncItemList empty.
				//-----
				void Base::UpdateDataList(const QString& rootPath, QStringList nameFilters, QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList)
				{
					//QString simulTestPath = AwmProperties::Inst()->getDir_Project_output_simulation_test(prjRootPath);
					QDir rootDir(rootPath);
					if (rootPath.isEmpty() || !rootDir.exists())
					{
						return;
					}

					//QStringList nameFilters;
					//nameFilters << QStringLiteral("*.v") << QStringLiteral("*.vh") << QStringLiteral("*.h");
					QDirIterator it(rootPath, nameFilters, QDir::Files, QDirIterator::Subdirectories);
					while (it.hasNext())
					{
						QString filePathName = it.next();
						QSharedPointer<AL_Sim::FileSync::Item> fileSyncItem(new AL_Sim::FileSync::Item(EWorkType::App, filePathName));
						fileSyncItemList.append(fileSyncItem);

						this->FileWatcherAddPath(filePathName);
					}
				}

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'




