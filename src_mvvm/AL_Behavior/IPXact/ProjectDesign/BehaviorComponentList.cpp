#include <AL_Behavior/BuildOptions.h>
#include "BehaviorComponentList.h"
#include "BehaviorComponent.h"

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            
            BehaviorComponentList::BehaviorComponentList(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) :
                _ProjectDesignHandler(projectDesignHandler)
                , _ProjectLibraryHandler(projectLibraryHandler)
            {

            }

            QList<QSharedPointer<AL_IPXACTModels::Design const>> BehaviorComponentList::GetAllDesignList(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList) const
            {
                QList<QSharedPointer<AL_IPXACTModels::Design const>> designList;

                for (auto designSystemComponent : componentList)
                {
                    QScopedPointer<BehaviorComponent const> componentR(new BehaviorComponent(designSystemComponent, _ProjectDesignHandler, _ProjectLibraryHandler));
                    if (componentR)
                        designList.append(componentR->GetAllDesignList());
                }

                return designList;
            }

            QList<QSharedPointer<AL_IPXACTModels::File const>> BehaviorComponentList::GetAllFileList(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList) const
            {
                QList<QSharedPointer<AL_IPXACTModels::File const>> fileList;

                for (auto designSystemComponent : componentList)
                {
                    QScopedPointer<BehaviorComponent const> componentR(new BehaviorComponent(designSystemComponent, _ProjectDesignHandler, _ProjectLibraryHandler));
                    if (componentR)
                        fileList.append(componentR->GetAllFileList());
                }

                return fileList;
            }

            //-----
            // Function: BehaviorComponentList::GetAllVerilogPathFileList()
            // Changed: 14.12.2026 — Pass resolveRepoMacros through. False keeps stored names.
            //-----
            QStringList BehaviorComponentList::GetAllVerilogPathFileList(
                QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList,
                bool isRemote,
                bool resolveRepoMacros) const
            {
                QStringList result;
                for (auto designSystemComponent : componentList)
                {
                    QScopedPointer<BehaviorComponent const> componentR(new BehaviorComponent(designSystemComponent, _ProjectDesignHandler, _ProjectLibraryHandler));
                    if (componentR)
                        result.append(componentR->GetAllVerilogPathFileList(isRemote, resolveRepoMacros));
                }
                return result;
            }

            bool BehaviorComponentList::GenerateVerilog(QList<QSharedPointer<AL_IPXACTModels::Component const>> componentList) const
            {
                QStringList result;
                for (auto designSystemComponent : componentList)
                {
                    QScopedPointer<BehaviorComponent const> componentR(new BehaviorComponent(designSystemComponent, _ProjectDesignHandler, _ProjectLibraryHandler));
                    componentR->GenerateVerilog();
                }
                return true;
            }
            
        };
    };
};

