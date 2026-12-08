#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>

#include <AL_Behavior/Client/Make/sim/Base_sim.h>


namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace sim
            {
                //-----
                // Function: Base::Base()
                // Changed: 30.11.2026 — Forward the loaded tool-server item to Make::Base.
                //-----
                Base::Base(const QString& srvAddr, int srvPortNum,
                    const VLNV& simulVlnv,
                    EWorkType workType,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                    : Make::Base(srvAddr, srvPortNum, workType, toolServer)
                    , _SimulVlnv(simulVlnv)
                {
                    _WorkingPathName = AwmProperties::Inst()->RemoteProject_Default_sim()->sim();
                    _DesignTopName = simulVlnv.getName();

                    this->AddExportEnv(QStringLiteral("AWM_DESIGN_TOP"), _DesignTopName);
                    this->AddExportEnv(QStringLiteral("AWM_TEST_BENCH"), _DesignTopName);
                }

                const VLNV& Base::SimulVlnv() const
                {
                    return _SimulVlnv;
                }

                QString Base::TestBenchName() const
                {
                    return _DesignTopName;
                }

            }; // end of 'namespace sim'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
