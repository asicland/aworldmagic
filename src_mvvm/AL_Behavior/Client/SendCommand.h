#pragma once

#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        class SendCommand : public Base
        {
        private:
            QString _CmdString;
            EWorkType _WorkType;
            ELogType _LogType;
            QStringList _ResultList;

        public:
            // Changed: 30.11.2026 — Take the loaded tool-server item.
            explicit SendCommand(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType workType,
                const QString& cmd,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        protected:
            int GetParallelWorkerCountForRound(int roundIdx) const override final;
            bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;

        public:
            bool ResulutStringList(QStringList& resultList) override final;

        };
    }
};

