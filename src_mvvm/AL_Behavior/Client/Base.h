#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>
#include <AL_Behavior/Client/Protocol/Wire.h>
#include <AL_Sim/Header.h>

namespace AL_Behavior
{
    namespace Client
    {
        class Base : public AL_Interface::BehaviorClient
        {
        private:
            bool _IsFinish;
            
            int _ThreadFinishedCount;
            int _RoundIndex;
            
            EWorkType _eWorkType;
            const QString _ServerAddr;
            const int _ServerPortNum;

            //! Tool server passed at construction. Null means Remote. Added: 30.11.2026
            const QSharedPointer<AL_Sim::Config::Item::ToolServer> _ToolServer;

            QVector<QVector<bool>> _IsThreadFinish;

        protected:
            // Changed: 30.11.2026 — Take the tool server stored at project load.
            // A null pointer means Remote and does not read awm.sim_cfg.json.
            /*!
             * Build a client bound to one already-loaded tool server.
             * Added: 30.11.2026
             *
             * @param [in] eWorkType Work type for logs from this client.
             * @param [in] srvAddr Tool-server address.
             * @param [in] srvPortNum Tool-server port.
             * @param [in] toolServer Item stored at project load. Null means Remote.
             */
            explicit Base(
                EWorkType eWorkType,
                const QString& srvAddr,
                int srvPortNum,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        public:
            bool RunSync() override;
            bool RunAsync() override;
            bool IsFinish() override;
            bool Break() override;
            bool ResulutStringList(QStringList& resultList) override;

            const QString& ServerAddr();
            const int ServerPortNum();

        protected:
            EWorkType eWorkType();
            bool MonitorStub();
            virtual bool Monitor();

            int GetParallelMaxWorkerCount() const { return 32; }

            virtual int GetParallelWorkerCount() const;
            virtual int GetRoundCount() const;
            virtual int GetParallelWorkerCountForRound(int roundIdx) const = 0;

            virtual bool IsNeedMonitor();

            virtual bool ServiceOneThread(QSharedPointer<Protocol::Wire> socket, int repeatIdx, int threadIndex) = 0;
            virtual void ServicePrepare();
            virtual void ServiceAllThreadFinished(int repeatIdx);
            virtual void ServiceFinished();

            bool IsServiceFinished(int repeatIdx, int threadIndex);

            // Changed: 30.11.2026 — Read _ToolServer. A null pointer returns Remote.
            // This no longer builds a config loader.
            /*!
             * Type of the tool server passed into the constructor.
             * Added: 27.11.2026
             *
             * A null pointer returns Remote. Otherwise returns GetType() of the
             * item stored at project load. Make uses this for the log-exists
             * shell and the WSL log path.
             *
             * @return Stored tool server type. Remote when no item was passed.
             */
            AL_Sim::Config::Item::ToolServer::EType ToolServerType() const;

            /*!
             * Tool server item passed into the constructor.
             * Added: 30.11.2026
             *
             * Break paths pass this same pointer into KillAllChildProcess.
             *
             * @return Stored item. Null when none was passed.
             */
            QSharedPointer<AL_Sim::Config::Item::ToolServer> LoadedToolServer() const;

            // Changed: 30.11.2026 — Instance method. True only when the stored type is Remote.
            // Changed: 27.11.2026 — True only when ToolServerType() is Remote.
            /*!
             * Whether the stored tool server selects RealSocket.
             * Added: 26.11.2026
             *
             * A null item returns true. Otherwise returns true only when the
             * stored type is Remote. ServiceStub and Make ServiceMonitor share
             * this so a local tool server skips the local log mirror.
             *
             * @return true when the tool server is remote.
             */
            bool IsToolServerRemote() const;
                        
        private:
            bool RunAsyncInternal(int repeatIdx);
            bool ServiceStub(int repeatIdx, int threadIndex);
            

        private slots:
            void slotThreadFinished();
        };
    }
};

