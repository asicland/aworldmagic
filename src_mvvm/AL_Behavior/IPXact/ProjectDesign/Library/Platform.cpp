#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/Platform.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXact/ProjectDesign/BehaviorComponentList.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            namespace Library
            {
                Platform::Platform(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                    QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler) :
                    _ProjectDesignHandler(projectDesignHandler)
                    , _ProjectLibraryHandler(projectLibraryHandler)
                {
                    Q_ASSERT(projectDesignHandler != nullptr);
                    Q_ASSERT(projectLibraryHandler != nullptr);


                    QList<VLNV> allVlnvs = _ProjectDesignHandler->getAllVLNVs();
                    for (const VLNV& vlnv : allVlnvs)
                    {
                        if (_ProjectDesignHandler->getDocumentType(vlnv) != VLNV::COMPONENT)
                            continue;

                        if (vlnv.IsLibrary_platform_component())
                        {
                            VLNV designPlatformVlnv = vlnv;

                            Q_ASSERT(designPlatformVlnv.isValid());

                            QSharedPointer<AL_IPXACTModels::Document const> platformDocument = _ProjectDesignHandler->getModelReadOnly(designPlatformVlnv);
                            Q_ASSERT(platformDocument != nullptr);

                            QSharedPointer<AL_IPXACTModels::Component const> platformComponent = platformDocument.dynamicCast<AL_IPXACTModels::Component const>();
                            Q_ASSERT(platformComponent != nullptr);

                            _DesignPlatformList.append(platformComponent);
                        }
                    }

                    Q_ASSERT(_DesignPlatformList.count() > 0);
                }

                VLNV Platform::GetVlnv() const
                {
                    Q_ASSERT(_DesignPlatformList.count() > 0);
                    return _DesignPlatformList[0]->getVlnv();
                }

                bool Platform::IsValid() const
                {
                    return _DesignPlatformList.count() > 0;
                }

                QList<QSharedPointer<AL_IPXACTModels::Design const>> Platform::GetAllDesignList() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllDesignList(_DesignPlatformList);
                }

                QList<QSharedPointer<AL_IPXACTModels::File const>>  Platform::GetAllFileList() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllFileList(_DesignPlatformList);
                }

                //-----
                // Function: Platform::GetAllVerilogPathFileList()
                // Changed: 12.10.2026 — Accept component VLNV and view name. Body is unchanged.
                //-----
                QStringList Platform::GetAllVerilogPathFileList(bool isRemote, VLNV const& /*componentVlnv*/, QString const& /*viewName*/) const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllVerilogPathFileList(_DesignPlatformList, isRemote);
                }

                bool Platform::GenerateVerilog() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GenerateVerilog(_DesignPlatformList);
                }

                //-----
                // Function: Platform::SimulationGenerateVerilogList()
                // Changed: 13.10.2026 — Return true. Platform does not write the simulation list.
                //-----
                bool Platform::SimulationGenerateVerilogList(
                    const QString& rtllistPathFileName,
                    bool isRemote,
                    VLNV const& componentVlnv,
                    QString const& viewName) const
                {
                    Q_UNUSED(rtllistPathFileName);
                    Q_UNUSED(isRemote);
                    Q_UNUSED(componentVlnv);
                    Q_UNUSED(viewName);
                    return true;
                }

                //-----
                // Function: Platform::SynthesisGenerateVerilogList()
                // Changed: 14.12.2026 — Accept resolveRepoMacros. This override still does not write a list.
                //-----
                void Platform::SynthesisGenerateVerilogList(
                    const QString& rtllistPathFileName,
                    bool isRemote,
                    bool resolveRepoMacros) const
                {
                    Q_UNUSED(rtllistPathFileName);
                    Q_UNUSED(isRemote);
                    Q_UNUSED(resolveRepoMacros);
                }
            }

        } // end of 'namespace Design'

    } // end of 'namespace IPXact'

}; // end of 'namespace AL_Behavior'



