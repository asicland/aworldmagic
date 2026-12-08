#pragma once

#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        class SyncProject : public Base
        {
        private:
            QString _PrjPath;
            QSharedPointer<QAbstractItemModel> _TcSourceModel;

        public:
            // Changed: 30.11.2026 — Take the loaded tool-server item.
            explicit SyncProject(
                const QString& srvAddr,
                int srvPortNum,
                const QString& prjPath,
                QSharedPointer<QAbstractItemModel> tcSourceModel,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        protected:
            int GetParallelWorkerCountForRound(int roundIdx) const override final;
            bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;

        public:
            //virtual void Run() override final;

        };
    }
};

