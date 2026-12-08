#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/Chip.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/VerilogListFileWriter.h>
#include <AL_Behavior/IPXact/ProjectDesign/BehaviorComponentList.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            namespace Library
            {
                Chip::Chip(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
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

                        if (vlnv.IsLibrary_chip_component())
                        {
                            VLNV designPlatformVlnv = vlnv;

                            Q_ASSERT(designPlatformVlnv.isValid());

                            QSharedPointer<AL_IPXACTModels::Document const> platformDocument = _ProjectDesignHandler->getModelReadOnly(designPlatformVlnv);
                            Q_ASSERT(platformDocument != nullptr);

                            QSharedPointer<AL_IPXACTModels::Component const> platformComponent = platformDocument.dynamicCast<AL_IPXACTModels::Component const>();
                            Q_ASSERT(platformComponent != nullptr);

                            _DesignChipComponentList.append(platformComponent);
                        }
                    }

                    Q_ASSERT(_DesignChipComponentList.count() > 0);
                }

                VLNV Chip::GetVlnv() const
                {
                    Q_ASSERT(_DesignChipComponentList.count() > 0);
                    return _DesignChipComponentList[0]->getVlnv();
                }

                bool Chip::IsValid() const
                {
                    return _DesignChipComponentList.count() > 0;
                }

                QList<QSharedPointer<AL_IPXACTModels::Design const>> Chip::GetAllDesignList() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllDesignList(_DesignChipComponentList);
                }

                QList<QSharedPointer<AL_IPXACTModels::File const>>  Chip::GetAllFileList() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllFileList(_DesignChipComponentList);
                }

                //-----
                // Function: Chip::GetAllVerilogPathFileList()
                // Changed: 12.10.2026 — Accept component VLNV and view name. Body is unchanged.
                //-----
                QStringList Chip::GetAllVerilogPathFileList(bool isRemote, VLNV const& /*componentVlnv*/, QString const& /*viewName*/) const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllVerilogPathFileList(_DesignChipComponentList, isRemote);
                }

                bool Chip::GenerateVerilog() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GenerateVerilog(_DesignChipComponentList);
                }

                //-----
                // Function: Chip::SimulationGenerateVerilogList()
                // Changed: 13.10.2026 — Return true. Chip does not write the simulation list.
                //-----
                bool Chip::SimulationGenerateVerilogList(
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

                void Chip::SynthesisGenerateVerilogList(
                    const QString& rtllistPathFileName,
                    bool isRemote) const
                {
                    WriteVerilogListFile(
                        GetAllVerilogPathFileList(isRemote),
                        rtllistPathFileName,
                        EVerilogListGenerationMode::Synthesis);
                }

            }

        } // end of 'namespace Design'

    } // end of 'namespace IPXact'

}; // end of 'namespace AL_Behavior'



