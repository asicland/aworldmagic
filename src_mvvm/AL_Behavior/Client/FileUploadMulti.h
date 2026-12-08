#pragma once

#include <AL_Behavior/Client/Base.h>
#include <AL_Behavior/Client/Protocol/FileUploader.h>

namespace AL_Sim
{
    namespace FileSync
    {
        class Item;
    }
}

namespace AL_Behavior
{
    namespace Client
    {
        class FileUploadMulti : public Base
        {
        private:
            // Changed: 20.11.2026 — One print flag per file, aligned with _FileUploaderVector.
            QVector<bool> _IsPrintLog;
            //! True when that file must upload without reading the hash cache. Added: 20.11.2026
            QVector<bool> _SkipHashCache;
            //! Work type for each file's upload log. Added: 20.11.2026
            QVector<EWorkType> _WorkType;
            QVector<QSharedPointer<Protocol::FileUploader>> _FileUploaderVector;
            QVector<bool> _IsUpload;

            int _ParallelWorkerCount;
            int _RoundCount;

        public:
            // Changed: 30.11.2026 — Take the loaded tool-server item.
            // Changed: 20.11.2026 — Also copy each item's skip-hash-cache flag.
            // Changed: 20.11.2026 — Take the sync-item list. Paths, work type, and the print flag come from each item.
            explicit FileUploadMulti(
                const QString& srvAddr,
                int srvPortNum,
                const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        protected:
            int GetParallelWorkerCount() const override final;
            int GetRoundCount() const override final;
            int GetParallelWorkerCountForRound(int roundIdx) const override final;
            bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
            void ServicePrepare() override final;
            void ServiceFinished() override final;

        };
    }
}
