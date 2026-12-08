#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Client/Base.h>
#include <AL_Behavior/Client/AwmSocket/Base_awmsock.h>

//#define SOC_BUILD3_ADDR "10.10.10.224"
//#define SOC_BUILD3_PORT 29829


namespace AL_Behavior
{
    namespace Client
    {
        //-----
        // Function: Base::ToolServerType()
        // Changed: 30.11.2026 — Return GetType() of the constructor item. A null
        // pointer returns Remote. This no longer builds a config loader.
        // Date: 27.11.2026
        // Reads tool_server.type from awm.sim_cfg.json. No project, no awm root,
        // or a null loader returns Remote.
        //-----
        AL_Sim::Config::Item::ToolServer::EType Base::ToolServerType() const
        {
            if (_ToolServer.isNull())
            {
                return AL_Sim::Config::Item::ToolServer::EType::Remote;
            }

            return _ToolServer->GetType();
        }

        //-----
        // Function: Base::LoadedToolServer()
        // Date: 30.11.2026
        // Returns the tool server passed into the constructor. Break paths forward
        // this same pointer so child clients do not load awm.sim_cfg.json.
        //-----
        QSharedPointer<AL_Sim::Config::Item::ToolServer> Base::LoadedToolServer() const
        {
            return _ToolServer;
        }

        //-----
        // Function: Base::IsToolServerRemote()
        // Changed: 30.11.2026 — Instance method. A null stored item stays Remote.
        // Changed: 27.11.2026 — True only when ToolServerType() is Remote.
        // Date: 26.11.2026
        // Reads tool-server.remote from awm.sim_cfg.json. No project, no awm root,
        // or a null loader keeps true (RealSocket). Otherwise returns
        // GetToolServer().IsRemote(). Promoted from Local::ToolServerRemote so
        // Make::ServiceMonitor can skip the local log mirror when local.
        //-----
        bool Base::IsToolServerRemote() const
        {
            // Changed: 27.11.2026 — Remote type selects RealSocket. Every other type selects VirSocket.
            return ToolServerType() == AL_Sim::Config::Item::ToolServer::EType::Remote;
        }

        //-----
        // Function: Base::Base()
        // Changed: 30.11.2026 — Store the tool server from project load. Do not read JSON here.
        //-----
        Base::Base(
            EWorkType eWorkType,
            const QString& srvAddr,
            int srvPortNum,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer) :
            _IsFinish(false)
            , _ThreadFinishedCount(0)
            , _RoundIndex(0)
            , _eWorkType(eWorkType)
            , _ServerAddr(srvAddr)
            , _ServerPortNum(srvPortNum)
            , _ToolServer(toolServer)
        {

        }

        int Base::GetParallelWorkerCount() const
        {
            return 1;
        }

        int Base::GetRoundCount() const
        {
            return 1;
        }

        EWorkType Base::eWorkType()
        {
            return _eWorkType;
        }

        const QString& Base::ServerAddr()
        {
            return _ServerAddr;
        }

        const int Base::ServerPortNum()
        {
            return _ServerPortNum;
        }

        
        bool Base::RunSync()
        {
            bool bRet = true;

            Q_ASSERT(_ThreadFinishedCount == 0);
            Q_ASSERT(_RoundIndex == 0);
            Q_ASSERT(_IsFinish == false);

            this->ServicePrepare();

            
            for (int repeatIdx = 0; repeatIdx < this->GetRoundCount(); repeatIdx++) {
                const int workersThisRound = this->GetParallelWorkerCountForRound(repeatIdx);
                for (int threadIdx = 0; threadIdx < workersThisRound; threadIdx++)
                {
                    if (this->ServiceStub(repeatIdx, threadIdx) != true) {
                        bRet = false;
                    }
                }
                this->ServiceAllThreadFinished(repeatIdx);
            }

            _IsFinish = true;
            

            return bRet;
        }

        bool Base::RunAsync()
        {
            Q_ASSERT(_ThreadFinishedCount == 0);
            Q_ASSERT(_RoundIndex == 0);
            Q_ASSERT(_IsFinish == false);
            Q_ASSERT(this->GetRoundCount() > 0);

            this->ServicePrepare();
            this->RunAsyncInternal(_RoundIndex);
            
            if (this->IsNeedMonitor())
            {
                QThread* thread = new QThread();
                QObject* context = new QObject();
                context->moveToThread(thread);
                connect(thread, &QThread::started, context, [this, thread]() {
                    this->MonitorStub();
                    thread->quit();
                    });
                connect(thread, &QThread::finished, context, &QObject::deleteLater);
                connect(thread, &QThread::finished, thread, &QObject::deleteLater);
                //connect(thread, &QThread::finished, this, &Base::slotThreadFinished);
                thread->start();
            }
            

            return true;
        }

        bool Base::RunAsyncInternal(int repeatIdx)
        {
            _ThreadFinishedCount = 0;

            const int workersThisRound = this->GetParallelWorkerCountForRound(repeatIdx);
            for (int threadIdx = 0; threadIdx < workersThisRound; threadIdx++ )
            {
                QThread* thread = new QThread();
                QObject* context = new QObject();
                context->moveToThread(thread);
                connect(thread, &QThread::started, context, [this, thread, repeatIdx, threadIdx]() {
                    this->ServiceStub(repeatIdx, threadIdx);
                    thread->quit();
                    });
                connect(thread, &QThread::finished, context, &QObject::deleteLater);
                connect(thread, &QThread::finished, thread, &QObject::deleteLater);
                connect(thread, &QThread::finished, this, &Base::slotThreadFinished);
                thread->start();
            }

            
            return true;
        }

        bool Base::IsFinish()
        {
            return _IsFinish;
        }

        bool Base::Break()
        {
            return true;
        }

        bool Base::ResulutStringList(QStringList& resultList)
        {
            return false;
        }
        
        bool Base::ServiceStub(int repeatIdx, int threadIndex)
        {
            bool bRet;
            QString host = _ServerAddr; // QStringLiteral(SOC_BUILD3_ADDR);
            quint16 port = _ServerPortNum; // SOC_BUILD3_PORT;

            // Changed: 30.11.2026 — Pass the stored tool server into the socket.
            // VirSocket keeps that type for the local shell. RealSocket ignores it.
            // Changed: 26.11.2026 — Use Base::IsToolServerRemote() (was Local::ToolServerRemote).
            // Changed: 23.11.2026 — Pass tool-server.remote so a true flag uses RealSocket
            // on Windows and on Linux.
            // Changed: 23.11.2026 — Pass remote-server.disabled so a true flag uses VirSocket
            // on Windows and on Linux.
            auto socket = AwmSocket::Base::CreateConnected(host, port, 5000, IsToolServerRemote(), _ToolServer);
            if (!socket) {
                emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,   QStringLiteral("SendCommand: connect failed   isRemote=%1").arg(IsToolServerRemote()) );
                return false;
            }

            QSharedPointer<Protocol::Wire> wire(new Protocol::Wire(socket, _eWorkType));
            wire->FlushReadBuffer();
            bRet = this->ServiceOneThread(wire, repeatIdx, threadIndex);
            Q_ASSERT(_IsThreadFinish.count() > repeatIdx);
            Q_ASSERT(_IsThreadFinish[repeatIdx].count() > threadIndex);
            _IsThreadFinish[repeatIdx][threadIndex] = true;

            socket->Disconnect();
            if (!socket->IsDisconnected())
                socket->WaitForDisconnected(1000);

            return bRet;
        }

        bool Base::MonitorStub()
        {
            return this->Monitor();
        }

        bool Base::Monitor()
        {
            return true;
        }

        bool Base::IsNeedMonitor()
        {
            return false;
        }

        void Base::slotThreadFinished()
        {
            _ThreadFinishedCount++;
            if (_ThreadFinishedCount >= this->GetParallelWorkerCountForRound(_RoundIndex)) {

                this->ServiceAllThreadFinished(_RoundIndex);
                _RoundIndex++;

                if (_RoundIndex >= this->GetRoundCount()) {
                    _IsFinish = true;
                    this->ServiceFinished();
                }
                else {
                    this->RunAsyncInternal(_RoundIndex);
                }
            }
        }

        void Base::ServicePrepare()
        {
            const int repeats = this->GetRoundCount();
            _IsThreadFinish.resize(repeats);
            for (int r = 0; r < repeats; ++r) {
                _IsThreadFinish[r].resize(this->GetParallelWorkerCountForRound(r));
                // QVector<bool> Default Value is 'false', need not to set 'false'
            }
        }

        void Base::ServiceFinished()
        {

        }

        void Base::ServiceAllThreadFinished(int repeatIdx)
        {

        }

        bool Base::IsServiceFinished(int repeatIdx, int threadIndex)
        {
            return _IsThreadFinish[repeatIdx][threadIndex];
        }

    } // end of 'namespace Client'

} // end of 'namespace AL_Behavior'

