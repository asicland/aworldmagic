#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/System.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/VerilogListFileWriter.h>
#include <AL_Behavior/IPXact/ProjectDesign/BehaviorComponentList.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewFileList.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            namespace Library
            {

                System::System(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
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

                        if (vlnv.IsLibrary_system_component())
                        {
                            VLNV designSystemVlnv = vlnv;

                            Q_ASSERT(designSystemVlnv.isValid());

                            QSharedPointer<AL_IPXACTModels::Document const> systemDocument = _ProjectDesignHandler->getModelReadOnly(designSystemVlnv);
                            Q_ASSERT(systemDocument != nullptr);

                            QSharedPointer<AL_IPXACTModels::Component const> systemComponent = systemDocument.dynamicCast<AL_IPXACTModels::Component const>();
                            Q_ASSERT(systemComponent != nullptr);

                            _DesignSystemList.append(systemComponent);
                        }
                    }

                    Q_ASSERT(_DesignSystemList.count() > 0);
                }

                VLNV System::GetVlnv() const
                {
                    Q_ASSERT(_DesignSystemList.count() > 0);
                    return _DesignSystemList[0]->getVlnv();
                }

                bool System::IsValid() const
                {
                    return _DesignSystemList.count() > 0;
                }

                QList<QSharedPointer<AL_IPXACTModels::Design const>> System::GetAllDesignList() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllDesignList(_DesignSystemList);
                }

                QList<QSharedPointer<AL_IPXACTModels::File const>>  System::GetAllFileList() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllFileList(_DesignSystemList);
                }

                //-----
                // Function: System::GetAllVerilogPathFileList()
                // Changed: 12.10.2026 — Accept component VLNV and view name. Body is unchanged.
                //-----
                QStringList System::GetAllVerilogPathFileList(bool isRemote, VLNV const& /*componentVlnv*/, QString const& /*viewName*/) const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GetAllVerilogPathFileList(_DesignSystemList, isRemote);
                }

                bool System::GenerateVerilog() const
                {
                    QScopedPointer<BehaviorComponentList> behaviorComponent(new BehaviorComponentList(_ProjectDesignHandler, _ProjectLibraryHandler));
                    return behaviorComponent->GenerateVerilog(_DesignSystemList);
                }

                //-----
                // Function: System::SimulationGenerateVerilogList()
                // Changed: 13.10.2026 — Return the WriteVerilogListFile result.
                //-----
                bool System::SimulationGenerateVerilogList(
                    const QString& rtllistPathFileName,
                    bool isRemote,
                    VLNV const& componentVlnv,
                    QString const& viewName
                ) const
                {
                    return WriteVerilogListFile(
                        GetAllVerilogPathFileList(isRemote),
                        rtllistPathFileName,
                        EVerilogListGenerationMode::Simulation);
                }

                //-----
                // Function: System::SimulationGenerateVerilogListFromView()
                // Changed: 16.12.2026 — Keep a stored ${REPO_*} path. $(REPO_*) is written as ${REPO_*}.
                // A resolved path under REPO_AWM is written as ${REPO_AWM}/remainder.
                // Changed: 28.11.2026 — Forward the caller's ToolServer into the view walk.
                // Changed: 18.11.2026 — Write rtlListPathFileName. Drop the
                // simulation_testbench__system_rtl_f() lookup.
                // Date: 13.10.2026
                // Write simulation system_rtl.f from the selected view tree.
                //-----
                bool System::SimulationGenerateVerilogListFromView(
                    VLNV const& componentVlnv,
                    QString const& viewName,
                    const QString& rtlListPathFileName,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> const& toolServer,
                    QString* error) const
                {
                    ViewFileList fileList(
                        _ProjectDesignHandler,
                        _ProjectLibraryHandler,
                        componentVlnv,
                        viewName);
                    // Changed: 16.12.2026 — Same keepStoredRepoMacro walk as the synthesis Verilog list.
                    ViewVerilogPathListResult const pathList = fileList.AllVerilogPathFileList(toolServer, true);
                    if (!pathList.Ok)
                    {
                        if (error != nullptr)
                        {
                            *error = pathList.Error;
                        }
                        return false;
                    }

                    // Changed: 18.11.2026 — Write the caller path instead of
                    // simulation_testbench__system_rtl_f().
                    if (!WriteVerilogListFile(
                            pathList.Lines,
                            rtlListPathFileName,
                            EVerilogListGenerationMode::Simulation))
                    {
                        if (error != nullptr)
                        {
                            *error = QStringLiteral("Could not write simulation Verilog list.\n%1").arg(rtlListPathFileName);
                        }
                        return false;
                    }

                    return true;
                }

                //-----
                // Function: System::SynthesisGenerateVerilogList()
                // Changed: 14.12.2026 — Accept resolveRepoMacros. This override still does not write a list.
                //-----
                void System::SynthesisGenerateVerilogList(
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

