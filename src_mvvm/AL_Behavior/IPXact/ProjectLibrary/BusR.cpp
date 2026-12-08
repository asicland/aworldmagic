#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectLibrary/BusR.h>



namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectLibrary
        {
            BusR::BusR(
                QSharedPointer<AL_IPXACTModels::BusDefinition const> ipxActBusDefinition,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) :
                _IPXActBusDefinition(ipxActBusDefinition)
                , _ProjectLibraryHandler(projectLibraryHandler)
            {
                Q_ASSERT(ipxActBusDefinition != nullptr);
                Q_ASSERT(projectLibraryHandler != nullptr);
            }

            QList<QSharedPointer<AL_IPXACTModels::File const>> BusR::GetAllFileList()
            {
                QList<QSharedPointer<AL_IPXACTModels::File const>> result;

                // BusDefinition has no file sets in IP-XACT (single document); return empty list.
                Q_UNUSED(_IPXActBusDefinition)
                Q_UNUSED(_ProjectLibraryHandler)

                return result;
            }

        } // end of 'namespace ProjectLibrary'

    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
