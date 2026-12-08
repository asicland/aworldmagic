#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>

namespace AL_Model
{
    namespace Enum
    {
        class AL_MODEL_EXPORT WorkType : public QObject
        {
            Q_OBJECT

        public:
            explicit WorkType(QObject* parent = nullptr);

            // Expose enum values as properties for easy access in QML
            Q_PROPERTY(int App READ getApp CONSTANT)
            Q_PROPERTY(int Python READ getPython CONSTANT)
            Q_PROPERTY(int Simulation_TestCaseBuild READ getSimulation_TestCaseBuild CONSTANT)
            Q_PROPERTY(int Simulation_MakeTestBench READ getSimulation_MakeTestBench CONSTANT)
            Q_PROPERTY(int Simulation_SyncRemoteProject READ getSimulation_SyncRemoteProject CONSTANT)
            Q_PROPERTY(int Simulation_TestCaseRegression READ getSimulation_TestCaseRegression CONSTANT)
            Q_PROPERTY(int Synthesis_Analyze READ getSynthesis_Analyze CONSTANT)
            Q_PROPERTY(int Synthesis_Elaborate READ getSynthesis_Elaborate CONSTANT)
            Q_PROPERTY(int Synthesis_Compile READ getSynthesis_Compile CONSTANT)
            Q_PROPERTY(int Synthesis_make_syn READ getSynthesis_make_syn CONSTANT)
            Q_PROPERTY(int Synthesis_generate_syn_list_f READ getSynthesis_generate_syn_list_f CONSTANT)
            Q_PROPERTY(int Synthesis_GenerateSdc READ getSynthesis_GenerateSdc CONSTANT)
            Q_PROPERTY(int GlobalLibrary_NewBus READ getGlobalLibrary_NewBus CONSTANT)
            Q_PROPERTY(int GlobalLibrary_NewComponent READ getGlobalLibrary_NewComponent CONSTANT)
            Q_PROPERTY(int ProjectLibrary_NewBus READ getProjectLibrary_NewBus CONSTANT)
            Q_PROPERTY(int ProjectLibrary_NewComponent READ getProjectLibrary_NewComponent CONSTANT)
            Q_PROPERTY(int Design_GlobalLibaray READ getDesign_GlobalLibaray CONSTANT)
            Q_PROPERTY(int Design_ProjectLibaray READ getDesign_ProjectLibaray CONSTANT)
            Q_PROPERTY(int Design_ProjectDesign READ getDesign_ProjectDesign CONSTANT)
            Q_PROPERTY(int Project_Create READ getProject_Create CONSTANT)
            Q_PROPERTY(int Validator_PortMap_GlobalLibrary READ getValidator_PortMap_GlobalLibrary CONSTANT)
            Q_PROPERTY(int Validator_PortMap_ProjectLibrary READ getValidator_PortMap_ProjectLibrary CONSTANT)
            Q_PROPERTY(int Validator_AbstractionType_GlobalLibrary READ getValidator_AbstractionType_GlobalLibrary CONSTANT)
            Q_PROPERTY(int Validator_AbstractionType_ProjectLibrary READ getValidator_AbstractionType_ProjectLibrary CONSTANT)
            Q_PROPERTY(int Validator_AbstractionDefinition_GlobalLibrary READ getValidator_AbstractionDefinition_GlobalLibrary CONSTANT)
            Q_PROPERTY(int Validator_AbstractionDefinition_ProjectLibrary READ getValidator_AbstractionDefinition_ProjectLibrary CONSTANT)
            // Added: 04.11.2026 — QML labels for Project Design Port Map, Abstraction Type, and Abstraction Definition logs.
            Q_PROPERTY(int Validator_PortMap_ProjectDesign READ getValidator_PortMap_ProjectDesign CONSTANT)
            Q_PROPERTY(int Validator_AbstractionType_ProjectDesign READ getValidator_AbstractionType_ProjectDesign CONSTANT)
            Q_PROPERTY(int Validator_AbstractionDefinition_ProjectDesign READ getValidator_AbstractionDefinition_ProjectDesign CONSTANT)

            int getApp() const { return static_cast<int>(EWorkType::App); }
            int getPython() const { return static_cast<int>(EWorkType::Python); }
            int getSimulation_TestCaseBuild() const { return static_cast<int>(EWorkType::Simulation_TestCaseBuild); }
            int getSimulation_MakeTestBench() const { return static_cast<int>(EWorkType::Simulation_MakeTestBench); }
            int getSimulation_SyncRemoteProject() const { return static_cast<int>(EWorkType::Simulation_SyncRemoteProject); }
            int getSimulation_TestCaseRegression() const { return static_cast<int>(EWorkType::Simulation_TestCaseRegression); }
            int getSynthesis_Analyze() const { return static_cast<int>(EWorkType::Synthesis_Analyze); }
            int getSynthesis_Elaborate() const { return static_cast<int>(EWorkType::Synthesis_Elaborate); }
            int getSynthesis_Compile() const { return static_cast<int>(EWorkType::Synthesis_Compile); }
            int getSynthesis_make_syn() const { return static_cast<int>(EWorkType::Synthesis_make_syn); }
            int getSynthesis_generate_syn_list_f() const { return static_cast<int>(EWorkType::Synthesis_generate_syn_list_f); }
            int getSynthesis_GenerateSdc() const { return static_cast<int>(EWorkType::Synthesis_GenerateSdc); }
            int getGlobalLibrary_NewBus() const { return static_cast<int>(EWorkType::GlobalLibrary_NewBus); }
            int getGlobalLibrary_NewComponent() const { return static_cast<int>(EWorkType::GlobalLibrary_NewComponent); }
            int getProjectLibrary_NewBus() const { return static_cast<int>(EWorkType::ProjectLibrary_NewBus); }
            int getProjectLibrary_NewComponent() const { return static_cast<int>(EWorkType::ProjectLibrary_NewComponent); }
            int getDesign_GlobalLibaray() const { return static_cast<int>(EWorkType::Design_GlobalLibaray); }
            int getDesign_ProjectLibaray() const { return static_cast<int>(EWorkType::Design_ProjectLibaray); }
            int getDesign_ProjectDesign() const { return static_cast<int>(EWorkType::Design_ProjectDesign); }
            int getProject_Create() const { return static_cast<int>(EWorkType::Project_Create); }
            int getValidator_PortMap_GlobalLibrary() const { return static_cast<int>(EWorkType::Validator_PortMap_GlobalLibrary); }
            int getValidator_PortMap_ProjectLibrary() const { return static_cast<int>(EWorkType::Validator_PortMap_ProjectLibrary); }
            int getValidator_AbstractionType_GlobalLibrary() const { return static_cast<int>(EWorkType::Validator_AbstractionType_GlobalLibrary); }
            int getValidator_AbstractionType_ProjectLibrary() const { return static_cast<int>(EWorkType::Validator_AbstractionType_ProjectLibrary); }
            int getValidator_AbstractionDefinition_GlobalLibrary() const { return static_cast<int>(EWorkType::Validator_AbstractionDefinition_GlobalLibrary); }
            int getValidator_AbstractionDefinition_ProjectLibrary() const { return static_cast<int>(EWorkType::Validator_AbstractionDefinition_ProjectLibrary); }
            // Added: 04.11.2026 — Integer values for the Project Design validator QML labels above.
            int getValidator_PortMap_ProjectDesign() const { return static_cast<int>(EWorkType::Validator_PortMap_ProjectDesign); }
            int getValidator_AbstractionType_ProjectDesign() const { return static_cast<int>(EWorkType::Validator_AbstractionType_ProjectDesign); }
            int getValidator_AbstractionDefinition_ProjectDesign() const { return static_cast<int>(EWorkType::Validator_AbstractionDefinition_ProjectDesign); }
        };
    }
}
