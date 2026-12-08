#pragma once

#include <AL_Behavior/Client/Base.h>
#include <AL_Behavior/Client/Protocol/Command.h>

namespace AL_Behavior
{
    namespace Client
    {
        // Changed: 08.12.2026 — Break kill follows tool_server.type. WSL and Local_Win
        // use host taskkill on the VirSocket QProcess PID. Remote and Local_Linux
        // send a Linux kill script through Wire.
        class KillAllChildProcess : public Base
        {
        private:
            qint32 _ParentPID;
            QScopedPointer<Protocol::Command> _Command;

        public:
            // Changed: 08.12.2026 — Kill path follows toolServer->GetType().
            // Changed: 30.11.2026 — Take the loaded tool-server item.
            explicit KillAllChildProcess(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType eWorkType,
                qint32 ParentPID,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

        protected:
            int GetParallelWorkerCountForRound(int roundIdx) const override final;
            // Changed: 08.12.2026 — Host taskkill for WSL/Local_Win; Wire kill otherwise.
            bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;

        public:
            //virtual void Run() override final;

        };
    }
};

