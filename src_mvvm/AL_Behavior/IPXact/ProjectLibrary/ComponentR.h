#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectLibrary
        {
            class ComponentR : public AL_Interface::BehaviorIPXact_ProjectLibraryComponentR
            {
            private:
                QSharedPointer<AL_IPXACTModels::Component const> _IPXActComponent;
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

            public:
                explicit ComponentR(
                    QSharedPointer<AL_IPXACTModels::Component const> ipxActComponent,
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler
                );

            public:
                QList<QSharedPointer<AL_IPXACTModels::File const>> GetAllFileList() override final;
                // Changed: 14.12.2026 — resolveRepoMacros false keeps file->name() and dependency text.
                QStringList GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros = true) override final;
            };

        } // end of 'namespace ProjectLibrary'

    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
