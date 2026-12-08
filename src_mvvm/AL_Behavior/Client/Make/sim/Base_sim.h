#pragma once

#include <AL_Behavior/Client/Make/Base_make.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace sim
            {
                class Base : public Make::Base
                {
                private:
                    VLNV _SimulVlnv;

                protected:
                    // Changed: 30.11.2026 — Forward the loaded tool-server item to Make::Base.
                    explicit Base(const QString& srvAddr, int srvPortNum,
                        const VLNV& simulVlnv,
                        EWorkType workType,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                    const VLNV& SimulVlnv() const;
                    QString TestBenchName() const;
                };

            }; // end of 'namespace sim'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
