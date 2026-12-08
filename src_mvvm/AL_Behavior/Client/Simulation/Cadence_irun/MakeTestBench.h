#pragma once

#include <AL_Behavior/Client/Simulation/Cadence_irun/Base_simul_irun.h>
#include <AL_Comm/VLNV.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {

                class MakeTestBench : public Base
                {
                private:
                    QString _tbName;
                    bool _covEnable;
                    VLNV _designVlnv;
                    QString _platformName;
                    int _ErrorCount = 0;

                public:
                    // Changed: 30.11.2026 — Take the loaded tool-server item.
                    explicit MakeTestBench(
                        const QString& srvAddr,
                        int srvPortNum,
                        const VLNV& designVlnv,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
                    // Changed: 30.11.2026 — Take the loaded tool-server item.
                    explicit MakeTestBench(
                        const QString& srvAddr,
                        int srvPortNum,
                        const QString& tbName,
                        bool covEnable,
                        const VLNV& designVlnv,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                protected:
                    bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
                    void ServiceAllThreadFinished(int repeatIdx) override final;
                    void ServicePrepare() override final;
                };
    
            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
