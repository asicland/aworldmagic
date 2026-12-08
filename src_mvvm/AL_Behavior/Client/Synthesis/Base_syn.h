#pragma once

#include <AL_Behavior/Client/Base.h>
#include <AL_Comm/VLNV.h>

#include <AL_Behavior/Client/Protocol/Command.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Synthesis
        {
            class Base : public Client::Base
            {
            private:
                int _ErrorCount = 0;
                QString _LocalLogPathFileName;
                QString _RemoteLogPathFileName;

                QScopedPointer<Protocol::Command> _Command;
                QScopedPointer<Protocol::FileDownloader> _ResultLogFileDownloader;

            public:
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
                explicit Base(const QString& srvAddr, int srvPortNum, 
                    EWorkType workType,
                    const QString& configPathFileName,
                    const QString& tclPathFileName,
                    const QString& localLogPathFileName,
                    const QString& remoteLogPathFileName,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer
                );

            protected:
                int GetParallelWorkerCount() const override final;
                int GetParallelWorkerCountForRound(int roundIdx) const override final;
                bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
                void ServiceAllThreadFinished(int repeatIdx) override final;
                void ServicePrepare() override final;
                bool Break() override final;

            private:
                bool ServiceCommand(QSharedPointer<Protocol::Wire> wire);
                bool ServiceMonitor(QSharedPointer<Protocol::Wire> wire);
            };
        }
    }
};

