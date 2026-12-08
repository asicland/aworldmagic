#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>

#include <AL_Behavior/Client/Make/impl/Base_impl.h>


namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace impl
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
                {
                    Q_UNUSED(simulVlnv);

                    _WorkingPathName = AwmProperties::Inst()->RemoteProject_Default_impl()->Dir();
                    // Changed: 12.09.2026 — Design top for dc_main.tcl / SDC / regression.
                    _DesignTopName = QStringLiteral("ROA_TOP");

                    this->AddExportEnv(QStringLiteral("AWM_DESIGN_TOP"), _DesignTopName);
                }

            }; // end of 'namespace impl'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
