#pragma once

#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        class FileDownload : public Base
        {
        private:
            QString _RemotePathFileName;
            QString _LocalPathFileName;

        public:
            // Changed: 30.11.2026 — Take the loaded tool-server item.
            explicit FileDownload(
                EWorkType eWorkType,
                const QString& srvAddr,
                int srvPortNum,
                const QString& remotePathFileName,
                const QString& localPathFileName,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        protected:
            int GetParallelWorkerCountForRound(int roundIdx) const override final;
            bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
        };
    }
}
