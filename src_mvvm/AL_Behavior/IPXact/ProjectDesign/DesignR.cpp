#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/DesignR.h>
#include <AL_Behavior/Factory.h>

#include "BehaviorComponent.h"

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            DesignR::DesignR(
                QSharedPointer<AL_IPXACTModels::Design const> ipxActDesign,
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) :
                _IPXActDesign(ipxActDesign)
                , _ProjectDesignHandler(projectDesignHandler)
                , _ProjectLibraryHandler(projectLibraryHandler)
            {
                Q_ASSERT(ipxActDesign != nullptr);
                Q_ASSERT(projectDesignHandler != nullptr);
                Q_ASSERT(projectLibraryHandler != nullptr);
            }

            QList<QSharedPointer<AL_IPXACTModels::Component const>> DesignR::GetAllProjectDesignComponentList()
            {
                QList<QSharedPointer<AL_IPXACTModels::Component const>> result;
                if (!_IPXActDesign || !_ProjectDesignHandler)
                    return result;

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> instances = _IPXActDesign->getComponentInstances();
                if (!instances)
                    return result;

                QList<VLNV> addedVlnvs;
                for (QSharedPointer<AL_IPXACTModels::ComponentInstance> inst : *instances)
                {
                    QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> compRef = inst->getComponentRef();
                    if (!compRef || !compRef->isValid())
                        continue;

                    VLNV compVlnv = *compRef;
                    // Changed: 04.09.2026 — Use Design cache only; contains() also matches library/
                    // VLNVs and would make BehaviorComponent resolve paths via empty Design getPath
                    // (exe CWD / rtl/*.v). Library comps stay in GetAllProjectLibraryComponentList.
                    if (!_ProjectDesignHandler->containsInDesignCache(compVlnv))
                        continue;
                    if (_ProjectDesignHandler->getDocumentType(compVlnv) != VLNV::COMPONENT)
                        continue;
                    if (addedVlnvs.contains(compVlnv))
                        continue;

                    QSharedPointer<AL_IPXACTModels::Document> doc = _ProjectDesignHandler->getModel(compVlnv);
                    if (!doc)
                        continue;
                    QSharedPointer<AL_IPXACTModels::Component> comp = doc.dynamicCast<AL_IPXACTModels::Component>();
                    if (comp)
                    {
                        addedVlnvs.append(compVlnv);
                        result.append(comp);
                    }
                }
                return result;
            }

            QList<QSharedPointer<AL_IPXACTModels::Component const>> DesignR::GetAllProjectLibraryComponentList()
            {
                QList<QSharedPointer<AL_IPXACTModels::Component const>> result;
                if (!_IPXActDesign || !_ProjectLibraryHandler)
                    return result;

                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> instances = _IPXActDesign->getComponentInstances();
                if (!instances)
                    return result;

                QList<VLNV> addedVlnvs;
                for (QSharedPointer<AL_IPXACTModels::ComponentInstance> inst : *instances)
                {
                    QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> compRef = inst->getComponentRef();
                    if (!compRef || !compRef->isValid())
                        continue;

                    VLNV compVlnv = *compRef;
                    if (!_ProjectLibraryHandler->contains(compVlnv))
                        continue;
                    if (_ProjectLibraryHandler->getDocumentType(compVlnv) != VLNV::COMPONENT)
                        continue;
                    if (addedVlnvs.contains(compVlnv))
                        continue;

                    QSharedPointer<AL_IPXACTModels::Document const> doc = _ProjectLibraryHandler->getModelReadOnly(compVlnv);
                    if (!doc)
                        continue;
                    QSharedPointer<AL_IPXACTModels::Component const> comp = doc.dynamicCast<AL_IPXACTModels::Component const>();
                    if (comp)
                    {
                        addedVlnvs.append(compVlnv);
                        result.append(comp);
                    }
                }
                return result;
            }

            QList<QSharedPointer<AL_IPXACTModels::Component>> DesignR::GetAllComponentList()
            {
#if 0
                auto instances = _IPXActDesign->getComponentInstances();
                if (instances)
                {
                    for (QSharedPointer<AL_IPXACTModels::ComponentInstance> inst : *instances)
                    {
                        auto compRef = inst->getComponentRef();
                        if (!compRef || !compRef->isValid())
                            continue;

                        // VLNV of the Component referenced in this Design
                        VLNV compVlnv = *compRef;
                        QSharedPointer<AL_IPXACTModels::Component> instComp;

                        designConfig = behaviorDesignComp->GetFirstDesignConfiguration(_ProjectDesignHandler, compVlnv);
                        if (designConfig == nullptr) {

                            //instComp = behaviorDesignComp->GetComponent(
                           //     _ModelMain->GetModelProject()->GetProjectLibraryHandler(),
                           //     compVlnv);
                        }
                        else {
                            // Load the Component from VLNV
                            instComp = behaviorDesignComp->GetComponent(
                                _ModelMain->GetModelProject()->GetProjectDesignHandler(),
                                compVlnv);
                        }
                        Q_ASSERT(instComp);

                        // instComp is one of the Components in this design (e.g. for name/file list output).
                        resultText += QString("  - %1\n").arg(compVlnv.toDisplayString());

                    }
                }
#endif                
                return QList<QSharedPointer<AL_IPXACTModels::Component>>();
            }

            QList<QSharedPointer<AL_IPXACTModels::File const>>  DesignR::GetAllFileList()
            {
                QList<QSharedPointer<AL_IPXACTModels::File const>> fileList;

                // ProjectLibrary에 포함된 Component → BehaviorIPXact_ProjectLibraryComponentR로 FileList 수집
                QList<QSharedPointer<AL_IPXACTModels::Component const>> projectLibraryCompList = GetAllProjectLibraryComponentList();
                for (auto comp : projectLibraryCompList)
                {
                    QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryComponentR> componentR =
                        IPXact::Factory::ComponentR(comp, _ProjectLibraryHandler);
                    if (componentR)
                        fileList.append(componentR->GetAllFileList());
                }

                // ProjectDesign에 포함된 Component → BehaviorIPXact_ProjectDesignComponent로 FileList 수집
                QList<QSharedPointer<AL_IPXACTModels::Component const>> projectDesignCompList = GetAllProjectDesignComponentList();
                for (auto comp : projectDesignCompList)
                {
                    QScopedPointer<BehaviorComponent> componentR(new BehaviorComponent(comp, _ProjectDesignHandler, _ProjectLibraryHandler));
                    if (componentR)
                        fileList.append(componentR->GetAllFileList());
                }

                return fileList;
            }

            //-----
            // Function: DesignR::GetAllVerilogPathFileList()
            // Changed: 14.12.2026 — Pass resolveRepoMacros to component walks. False keeps stored names.
            //-----
            QStringList DesignR::GetAllVerilogPathFileList(bool isRemote, bool resolveRepoMacros)
            {
                QStringList result;

                QList<QSharedPointer<AL_IPXACTModels::Component const>> projectDesignCompList = GetAllProjectDesignComponentList();
                for (auto comp : projectDesignCompList)
                {
                    QScopedPointer<BehaviorComponent> componentR(new BehaviorComponent(comp, _ProjectDesignHandler, _ProjectLibraryHandler));
                    if (componentR)
                        result.append(componentR->GetAllVerilogPathFileList(isRemote, resolveRepoMacros));
                }

                QList<QSharedPointer<AL_IPXACTModels::Component const>> projectLibraryCompList = GetAllProjectLibraryComponentList();
                for (auto comp : projectLibraryCompList)
                {
                    QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryComponentR> componentR =
                        IPXact::Factory::ComponentR(comp, _ProjectLibraryHandler);
                    if (componentR)
                        result.append(componentR->GetAllVerilogPathFileList(isRemote, resolveRepoMacros));
                }

                return result;
            }

        } // end of 'namespace Design'

    } // end of 'namespace IPXact'

}; // end of 'namespace AL_Behavior'
