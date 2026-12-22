#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            class DesignR : public AL_Interface::BehaviorIPXact_ProjectDesignDesignR
            {
            private:
                QSharedPointer<AL_IPXACTModels::Design const> _IPXActDesign;
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

            public:
                explicit DesignR(
                    QSharedPointer<AL_IPXACTModels::Design const> ipxActDesign,
                    QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler
                    );


                // Changed: 04.09.2026 — Membership via containsInDesignCache (not contains) so
                // library-only VLNVs are not collected with empty Design paths.
                QList<QSharedPointer<AL_IPXACTModels::Component const>> GetAllProjectDesignComponentList() override final;
                QList<QSharedPointer<AL_IPXACTModels::Component const>> GetAllProjectLibraryComponentList() override final;

                QList<QSharedPointer<AL_IPXACTModels::Component>> GetAllComponentList() override final;
                QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList() override final;
                // Changed: 14.12.2026 — Pass resolveRepoMacros through. False keeps stored names.
                QStringList GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros = true) override final;
            };

        } // end of 'namespace Design'

    } // end of 'namespace IPXact'

}; // end of 'namespace AL_Behavior'


