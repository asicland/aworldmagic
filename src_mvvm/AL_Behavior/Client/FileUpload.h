#pragma once

#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        class FileUpload : public Base
        {
        private:
            QString _LocalPathFileName;
            QString _RemotePathFileName;
            bool _IsPrintLog;

        public:
            // Changed: 30.11.2026 — Take the loaded tool-server item.
            explicit FileUpload(
                EWorkType eWorkType,
                const QString& srvAddr,
                int srvPortNum,
                const QString& localPathFileName,
                const QString& remotePathFileName,
                bool isPrintLog,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        protected:
            int GetParallelWorkerCountForRound(int roundIdx) const override final;
            bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
        };
    }
}
