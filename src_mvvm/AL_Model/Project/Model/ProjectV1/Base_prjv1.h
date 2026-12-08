#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>

#include <AL_Model/Project/Model/RemoteFileSync.h>
#include <AL_Sim/Header.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace ProjectV1
			{
				class Base : public QAbstractItemModel
				{
					Q_OBJECT

				private:

				private:
					QSharedPointer<Model::RemoteFileSync> _RemoteFileSyncModel;
					QFileSystemWatcher* _fileWatcher;

				public:
					Base(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent = nullptr);
					~Base();

				public:
					QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
					QModelIndex parent(const QModelIndex& child) const override;
					int rowCount(const QModelIndex& parent = QModelIndex()) const override;
					int columnCount(const QModelIndex& parent = QModelIndex()) const override;
					QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
					QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

				public:
					virtual void UpdateData();
					bool IsThisFile(const QString& pathFileName);
					void SavedThisFile(const QString& pathFileName);
					// Changed: 20.11.2026 — Returns the number of files queued for upload.
					virtual int Sync() = 0;
					bool IsSyncDone();
					
				protected:
					virtual QSharedPointer<AL_Sim::FileSync::Item> GetFileSyncItem(const QString& pathFileName) = 0;
					void FileWatcherAddPath(const QString& filePathName);
					void RemoteFileSyncAddFile(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList);
					void UpdateDataList(const QString& rootPath, QStringList nameFilters, QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList);

				private slots:
					void slotWatchedFileChanged(const QString& path);
				};

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'


