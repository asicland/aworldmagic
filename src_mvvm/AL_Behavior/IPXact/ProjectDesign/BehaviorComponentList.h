#pragma once

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            class BehaviorComponentList
            {
            private:
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

            public:
                explicit BehaviorComponentList(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

            public:
                QList<QSharedPointer<AL_IPXACTModels::Design const>> GetAllDesignList(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList) const;
                QList<QSharedPointer<AL_IPXACTModels::File const>>  GetAllFileList(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList) const;
                // Changed: 14.12.2026 — Pass resolveRepoMacros through. False keeps stored names.
                QStringList GetAllVerilogPathFileList(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList, bool isRemote, bool resolveRepoMacros = true) const;
                bool GenerateVerilog(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList) const;
            };
            
        }
    }
};

