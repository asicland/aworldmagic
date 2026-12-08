#pragma once

#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {

                class TestCaseBuild : public Base
                {
                private:
                    QStringList _TcNameList;
                    QVector<int> _ErrorCount;

                    int _ParallelWorkerCount;
                    int _RoundCount;

                public:
                    // Changed: 30.11.2026 — Take the loaded tool-server item.
                    explicit TestCaseBuild(
                        const QString& srvAddr,
                        int srvPortNum,
                        const QStringList& tcNameList,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
                    virtual ~TestCaseBuild();
        
                protected:
                    int GetParallelWorkerCount() const override final;
                    int GetRoundCount() const override final;
                    int GetParallelWorkerCountForRound(int roundIdx) const override final;

                    bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
                    void ServicePrepare() override final;
                    void ServiceFinished() override final;
                };
    
            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'