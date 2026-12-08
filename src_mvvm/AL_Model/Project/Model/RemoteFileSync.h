#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/Model/Simulation/ToolServer.h>
#include <AL_Sim/Header.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			class RemoteFileSync : public QAbstractItemModel
			{
				Q_OBJECT

			private:
				static const int _ColumnCount = 2;
				static const int kDoneQueueMaxSize = 100;

				QQueue<QSharedPointer<AL_Sim::FileSync::Item>> _WaitQueue;
				QList<QSharedPointer<AL_Sim::FileSync::Item>> _DoneQueue;
				mutable QMutex _mutex;
				QWaitCondition _waitCondition;
				QThread* _workerThread;
				QObject* _workerObject;
				volatile bool _stopRequested;
				volatile bool _IsBusy;


			public:
				RemoteFileSync(QObject* parent = nullptr);
				~RemoteFileSync();

			public:
				QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
				QModelIndex parent(const QModelIndex& child) const override;
				int rowCount(const QModelIndex& parent = QModelIndex()) const override;
				int columnCount(const QModelIndex& parent = QModelIndex()) const override;
				QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
				QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

			public:
				void AddFile(QSharedPointer<AL_Sim::FileSync::Item> fileSyncItem);
				void AddFile(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList);
				bool IsWaitQueueEmpty();

				void Run();

				/*!
				 * Store the tool-server model used when a queued file is uploaded.
				 * Added: 27.11.2026
				 *
				 * The worker reads this at upload time so a project reload is visible.
				 * A null model uses the soc_awm host.
				 *
				 * @param [in] toolServerModel Simulation tool-server model that owns the config item.
				 */
				void SetToolServerModel(QSharedPointer<Simulation::ToolServer> toolServerModel);

			signals:
				void signalItemUploaded();

			private slots:
				void onItemUploaded();
				
			};

			class RemoteFileSyncWorker : public QObject
			{
				Q_OBJECT
				friend class RemoteFileSync;

			public slots:
				void runLoop();

			signals:
				void signalItemUploaded();

			private:
				RemoteFileSyncWorker(
					QQueue<QSharedPointer<AL_Sim::FileSync::Item>>* waitQueue,
					QList<QSharedPointer<AL_Sim::FileSync::Item>>* doneQueue,
					QMutex* mutex,
					QWaitCondition* waitCondition,
					int doneQueueMaxSize,
					volatile bool* stopRequested,
					volatile bool* isBusy,
					QObject* parent = nullptr);

				QQueue<QSharedPointer<AL_Sim::FileSync::Item>>* _waitQueue;
				QList<QSharedPointer<AL_Sim::FileSync::Item>>* _doneQueue;
				QMutex* _mutex;
				QWaitCondition* _waitCondition;
				int _doneQueueMaxSize;
				volatile bool* _stopRequested;
				volatile bool* _IsBusy;

				//! Tool-server model read when an upload starts. Added: 27.11.2026
				QSharedPointer<Simulation::ToolServer> _ToolServerModel;
			};

		}//end of namespace 'Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

