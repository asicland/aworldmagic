#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            class BehaviorComponent
            {
            private:
                QSharedPointer<AL_IPXACTModels::Component const> _IPXActComponent;
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

            public:
                explicit BehaviorComponent(
                    QSharedPointer<AL_IPXACTModels::Component const> ipxActComponent,
                    QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler
                );

            public:
                VLNV GetVlnv() const;
                bool IsValid() const;
                QList<QSharedPointer<AL_IPXACTModels::Design const>> GetAllDesignList() const;
                QList<QSharedPointer<AL_IPXACTModels::File const>> GetAllFileList() const;
                // Changed: 14.12.2026 — resolveRepoMacros false keeps stored file names and dependency text.
                QStringList GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros = true) const;
                bool GenerateVerilog() const;
            };

        } // end of 'namespace ProjectDesign'

    } // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'
