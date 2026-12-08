#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectLibrary
        {
            class BusR : public AL_Interface::BehaviorIPXact_ProjectLibraryBusR
            {
            private:
                QSharedPointer<AL_IPXACTModels::BusDefinition const> _IPXActBusDefinition;
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

            public:
                explicit BusR(
                    QSharedPointer<AL_IPXACTModels::BusDefinition const> ipxActBusDefinition,
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler
                );

            public:
                QList<QSharedPointer<AL_IPXACTModels::File const>> GetAllFileList() override final;
            };

        } // end of 'namespace ProjectLibrary'

    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
