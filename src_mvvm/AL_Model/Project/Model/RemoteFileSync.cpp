#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Factory.h>
#include "RemoteFileSync.h"

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			RemoteFileSyncWorker::RemoteFileSyncWorker(
				QQueue<QSharedPointer<AL_Sim::FileSync::Item>>* waitQueue,
				QList<QSharedPointer<AL_Sim::FileSync::Item>>* doneQueue,
				QMutex* mutex,
				QWaitCondition* waitCondition,
				int doneQueueMaxSize,
				volatile bool* stopRequested,
				volatile bool* isBusy,
				QObject* parent)
				: QObject(parent)
				, _waitQueue(waitQueue)
				, _doneQueue(doneQueue)
				, _mutex(mutex)
				, _waitCondition(waitCondition)
				, _doneQueueMaxSize(doneQueueMaxSize)
				, _stopRequested(stopRequested)
				, _IsBusy(isBusy)
			{
			}
						
			void RemoteFileSyncWorker::runLoop()
			{
				for (;;)
				{
					QSharedPointer<AL_Sim::FileSync::Item> fileSyncItem;
					{
						QMutexLocker lock(_mutex);
						while (_waitQueue->isEmpty() && !*_stopRequested)
							_waitCondition->wait(_mutex);
						if (*_stopRequested)
							return;
						fileSyncItem = _waitQueue->dequeue();
					}

					
					{
						QMutexLocker lock(_mutex);

						*_IsBusy = true;

						// Changed: 20.11.2026 — Pass fileSyncItemList into FileUpload. Each item carries
						// its paths, work type, and print flag.
						QList<QSharedPointer<AL_Sim::FileSync::Item>> fileSyncItemList;

						fileSyncItemList.append(fileSyncItem);

						while (!_waitQueue->isEmpty()) {
							fileSyncItem = _waitQueue->dequeue();
							fileSyncItemList.append(fileSyncItem);
						}

						// Changed: 27.11.2026 — Address and port come from the loaded tool-server item.
						// A null model or item uses the soc_awm host.
						QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer;
						if (!_ToolServerModel.isNull())
						{
							toolServer = _ToolServerModel->GetSimConfigToolServer();
						}
						QString serverAddr;
						int serverPortNum = 0;
						if (toolServer.isNull())
						{
							serverAddr = AwmConst::Inst()->GetRemoveServerAddr_soc_awm();
							serverPortNum = AwmConst::Inst()->GetRemoveServerPort_soc_awm();
						}
						else
						{
							// Changed: 27.11.2026 — Read ToolServer::RemoteServerAddr() and RemoteServerPortNum().
							serverAddr = toolServer->RemoteServerAddr();
							serverPortNum = toolServer->RemoteServerPortNum();
						}
						// Changed: 30.11.2026 — Pass the tool server stored at project load.
						auto behavior = AL_Behavior::Client::Factory::FileUpload(serverAddr, serverPortNum,
							fileSyncItemList,
							toolServer
						);
						behavior->moveToThread(QCoreApplication::instance()->thread());  //move To Main Thread  for recevie thread finish signal
						behavior->RunAsync();
						while (!behavior->IsFinish()) {
							ALOGD("Wait for multi upload thread finished..");
							QThread::msleep(1000);
						}

						for (auto fileSyncItem : fileSyncItemList) {
							fileSyncItem->Uploaded();
						}

						*_IsBusy = false;
					}

					ALOGD(QStringLiteral("fileSyncItem->Uploaded() file=[%1]").arg(fileSyncItem->GetLocalPathFileName()));
					{
						QMutexLocker lock(_mutex);
						_doneQueue->append(fileSyncItem);
						while (_doneQueue->size() > _doneQueueMaxSize)
							_doneQueue->removeFirst();
					}
					//emit signalItemUploaded();
					
				}
			}

			RemoteFileSync::RemoteFileSync(QObject* parent)
				: QAbstractItemModel(parent)
				, _workerThread(nullptr)
				, _workerObject(nullptr)
				, _stopRequested(false)
				, _IsBusy(false)
			{
				RemoteFileSyncWorker* worker = new RemoteFileSyncWorker(
					&_WaitQueue, &_DoneQueue, &_mutex, &_waitCondition,
					kDoneQueueMaxSize, &_stopRequested, &_IsBusy, nullptr);
				_workerObject = worker;
				_workerThread = new QThread(this);
				worker->moveToThread(_workerThread);
				connect(_workerThread, &QThread::started, worker, &RemoteFileSyncWorker::runLoop, Qt::QueuedConnection);
				//connect(worker, &RemoteFileSyncWorker::signalItemUploaded, this, &RemoteFileSync::onItemUploaded, Qt::QueuedConnection);
				_workerThread->start();
				
			}

			//-----
			// Function: RemoteFileSync::SetToolServerModel()
			// Date: 27.11.2026
			// The upload loop reads this model under the same mutex.
			//-----
			void RemoteFileSync::SetToolServerModel(QSharedPointer<Simulation::ToolServer> toolServerModel)
			{
				QMutexLocker lock(&_mutex);
				static_cast<RemoteFileSyncWorker*>(_workerObject)->_ToolServerModel = toolServerModel;
			}

			RemoteFileSync::~RemoteFileSync()
			{
				_stopRequested = true;
				_waitCondition.wakeOne();
				if (_workerThread && _workerThread->isRunning())
				{
					_workerThread->quit();
					_workerThread->wait(3000);
				}
			}
			
			QModelIndex RemoteFileSync::index(int row, int column, const QModelIndex& parent) const
			{
				Q_UNUSED(parent)

					if (row < 0 || row >= _DoneQueue.size() || column < 0 || column >= _ColumnCount)
						return QModelIndex();

				return createIndex(row, column);
			}

			QModelIndex RemoteFileSync::parent(const QModelIndex& child) const
			{
				Q_UNUSED(child)

					// This is a flat list, so no parent
					return QModelIndex();
			}

			int RemoteFileSync::rowCount(const QModelIndex& parent) const
			{
				Q_UNUSED(parent)
					return _DoneQueue.size();
			}

			int RemoteFileSync::columnCount(const QModelIndex& parent) const
			{
				return _ColumnCount;
			}

			QVariant RemoteFileSync::data(const QModelIndex& index, int role) const
			{
#if 1
				Q_ASSERT(false);
				return QVariant();
	
#else
				if (!index.isValid() || index.row() < 0 || index.row() >= _DoneQueue.size())
					return QVariant();

				const RemoteFileSyncItem& item = _DoneQueue.at(index.row());

				if (role == Qt::DisplayRole || role == Qt::EditRole)
				{
					if (index.column() == 0)
						return QVariant(item.PathFileName);
					if (index.column() == 1)
						return QVariant(item.ModifyTimeLast.toString(Qt::ISODate));
				}

				return QVariant();
#endif
			}

			QVariant RemoteFileSync::headerData(int section, Qt::Orientation orientation, int role) const
			{
				if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
					return QVariant();
				if (section == 0)
					return QVariant(tr("FileName"));
				if (section == 1)
					return QVariant(tr("ModifyTime"));
				return QVariant();
			}
			
			void RemoteFileSync::AddFile(QSharedPointer<AL_Sim::FileSync::Item> fileSyncItem)
			{
				QFileInfo fi(fileSyncItem->GetLocalPathFileName());
				if (!fi.exists()) {
					return;
				}
				
				QMutexLocker lock(&_mutex);
				/*for (const RemoteFileSyncItem& done : _DoneQueue)
				{
					if (done.PathFileName == item.PathFileName && done.ModifyTimeLast == item.ModifyTimeLast)
						return;
				}*/
				_WaitQueue.enqueue(fileSyncItem);
				
				/*int row = _DoneQueue.size();
				beginInsertRows(QModelIndex(), row, row);
				_DoneQueue.append(item);
				endInsertRows();*/
			}

			void RemoteFileSync::AddFile(const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList) {

				QMutexLocker lock(&_mutex);
				for (auto fileSyncItem : fileSyncItemList) {
					_WaitQueue.enqueue(fileSyncItem);
				}
			}
			
			void RemoteFileSync::Run()
			{
				QMutexLocker lock(&_mutex);
				_waitCondition.wakeOne();
			}

			bool RemoteFileSync::IsWaitQueueEmpty()
			{
				QMutexLocker lock(&_mutex);
				return (_WaitQueue.isEmpty()) && (_IsBusy==false);
			}

			void RemoteFileSync::onItemUploaded()
			{
				/*if (_DoneQueue.isEmpty())
					return;
				beginRemoveRows(QModelIndex(), 0, 0);
				_DoneQueue.removeFirst();
				endRemoveRows();*/
			}


		}// end of namespace Model
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'

