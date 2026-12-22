#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>

namespace AL_Model
{
    namespace Enum
    {
        class AL_MODEL_EXPORT MainMenu : public QObject
        {
            Q_OBJECT

        public:
            explicit MainMenu(QObject* parent = nullptr);

            // File
            Q_PROPERTY(int File_Quit READ getFile_Quit CONSTANT)
            Q_PROPERTY(int File_Save_Current READ getFile_Save_Current CONSTANT)
            Q_PROPERTY(int File_Save_All READ getFile_Save_All CONSTANT)
            int getFile_Quit() const { return static_cast<int>(EMainMenu::File_Quit); }
            int getFile_Save_Current() const { return static_cast<int>(EMainMenu::File_Save_Current); }
            int getFile_Save_All() const { return static_cast<int>(EMainMenu::File_Save_All); }

            // GlobalLibrary
            Q_PROPERTY(int GlobalLibrary_Configure READ getGlobalLibrary_Configure CONSTANT)
            Q_PROPERTY(int GlobalLibrary_New_IO READ getGlobalLibrary_New_IO CONSTANT)
            Q_PROPERTY(int GlobalLibrary_New_IP READ getGlobalLibrary_New_IP CONSTANT)
            int getGlobalLibrary_Configure() const { return static_cast<int>(EMainMenu::GlobalLibrary_Configure); }
            int getGlobalLibrary_New_IO() const { return static_cast<int>(EMainMenu::GlobalLibrary_New_IO); }
            int getGlobalLibrary_New_IP() const { return static_cast<int>(EMainMenu::GlobalLibrary_New_IP); }

            // Project
            Q_PROPERTY(int Project_New_Project READ getProject_New_Project CONSTANT)
            Q_PROPERTY(int Project_New_IO READ getProject_New_IO CONSTANT)
            Q_PROPERTY(int Project_New_IP READ getProject_New_IP CONSTANT)
            Q_PROPERTY(int Project_New_Design READ getProject_New_Design CONSTANT)
            Q_PROPERTY(int Project_Open_Project READ getProject_Open_Project CONSTANT)
            Q_PROPERTY(int Project_Close_Project READ getProject_Close_Project CONSTANT)
            Q_PROPERTY(int Project_Import_Project READ getProject_Import_Project CONSTANT)
            Q_PROPERTY(int Project_Export_Project READ getProject_Export_Project CONSTANT)
            Q_PROPERTY(int Project_Configure READ getProject_Configure CONSTANT)
            Q_PROPERTY(int Project_Remove_Project READ getProject_Remove_Project CONSTANT)
            Q_PROPERTY(int Project_New_BusAbsDef READ getProject_New_BusAbsDef CONSTANT)
            Q_PROPERTY(int Project_New_Design_Wrapper READ getProject_New_Design_Wrapper CONSTANT)
            int getProject_New_Project() const { return static_cast<int>(EMainMenu::Project_New_Project); }
            int getProject_New_IO() const { return static_cast<int>(EMainMenu::Project_New_IO); }
            int getProject_New_IP() const { return static_cast<int>(EMainMenu::Project_New_IP); }
            int getProject_New_Design() const { return static_cast<int>(EMainMenu::Project_New_Design); }
            int getProject_Open_Project() const { return static_cast<int>(EMainMenu::Project_Open_Project); }
            int getProject_Close_Project() const { return static_cast<int>(EMainMenu::Project_Close_Project); }
            int getProject_Import_Project() const { return static_cast<int>(EMainMenu::Project_Import_Project); }
            int getProject_Export_Project() const { return static_cast<int>(EMainMenu::Project_Export_Project); }
            int getProject_Configure() const { return static_cast<int>(EMainMenu::Project_Configure); }
            int getProject_Remove_Project() const { return static_cast<int>(EMainMenu::Project_Remove_Project); }
            int getProject_New_BusAbsDef() const { return static_cast<int>(EMainMenu::Project_New_BusAbsDef); }
            int getProject_New_Design_Wrapper() const { return static_cast<int>(EMainMenu::Project_New_Design_Wrapper); }

            // Simulation
            Q_PROPERTY(int Simulation_BuildAndRunAllTestCase READ getSimulation_BuildAndRunAllTestCase CONSTANT)
            Q_PROPERTY(int Simulation_Stop READ getSimulation_Stop CONSTANT)
            Q_PROPERTY(int Simulation_SyncRemoteProject READ getSimulation_SyncRemoteProject CONSTANT)
            Q_PROPERTY(int Simulation_Make_TestBench READ getSimulation_Make_TestBench CONSTANT)
            Q_PROPERTY(int Simulation_Build_All_TestCase READ getSimulation_Build_All_TestCase CONSTANT)
            Q_PROPERTY(int Simulation_Select_Build_TestCase READ getSimulation_Select_Build_TestCase CONSTANT)
            Q_PROPERTY(int Simulation_Build_Current_TestCase READ getSimulation_Build_Current_TestCase CONSTANT)
            Q_PROPERTY(int Simulation_Regression_All_TestCase READ getSimulation_Regression_All_TestCase CONSTANT)
            Q_PROPERTY(int Simulation_Regression_Select_TestCase READ getSimulation_Regression_Select_TestCase CONSTANT)
            Q_PROPERTY(int Simulation_Regression_Current_TestCase READ getSimulation_Regression_Current_TestCase CONSTANT)
            Q_PROPERTY(int Simulation_Generate_Verilog_List READ getSimulation_Generate_Verilog_List CONSTANT)
            Q_PROPERTY(int Simulation_Break_All READ getSimulation_Break_All CONSTANT)
            Q_PROPERTY(int Simulation_Verilog_List_Open_In_Awm READ getSimulation_Verilog_List_Open_In_Awm CONSTANT)
            Q_PROPERTY(int Simulation_Verilog_List_Open_Externally READ getSimulation_Verilog_List_Open_Externally CONSTANT)
            Q_PROPERTY(int Simulation_Make_TestBench_Option READ getSimulation_Make_TestBench_Option CONSTANT)
            Q_PROPERTY(int Simulation_FileSync_All READ getSimulation_FileSync_All CONSTANT)
            Q_PROPERTY(int Simulation_FileSync_Awm READ getSimulation_FileSync_Awm CONSTANT)
            Q_PROPERTY(int Simulation_FileSync_Design READ getSimulation_FileSync_Design CONSTANT)
            Q_PROPERTY(int Simulation_FileSync_Sim READ getSimulation_FileSync_Sim CONSTANT)
            Q_PROPERTY(int Simulation_FileSync_Tool READ getSimulation_FileSync_Tool CONSTANT)
            Q_PROPERTY(int Simulation_FileSyncForce_All READ getSimulation_FileSyncForce_All CONSTANT)
            Q_PROPERTY(int Simulation_FileSyncForce_Awm READ getSimulation_FileSyncForce_Awm CONSTANT)
            Q_PROPERTY(int Simulation_FileSyncForce_Design READ getSimulation_FileSyncForce_Design CONSTANT)
            Q_PROPERTY(int Simulation_FileSyncForce_Sim READ getSimulation_FileSyncForce_Sim CONSTANT)
            Q_PROPERTY(int Simulation_FileSyncForce_Tool READ getSimulation_FileSyncForce_Tool CONSTANT)
            Q_PROPERTY(int Simulation_Delete_TestBench READ getSimulation_Delete_TestBench CONSTANT)
            int getSimulation_BuildAndRunAllTestCase() const { return static_cast<int>(EMainMenu::Simulation_BuildAndRunAllTestCase); }
            int getSimulation_Stop() const { return static_cast<int>(EMainMenu::Simulation_Stop); }
            int getSimulation_SyncRemoteProject() const { return static_cast<int>(EMainMenu::Simulation_SyncRemoteProject); }
            int getSimulation_Make_TestBench() const { return static_cast<int>(EMainMenu::Simulation_Make_TestBench); }
            int getSimulation_Build_All_TestCase() const { return static_cast<int>(EMainMenu::Simulation_Build_All_TestCase); }
            int getSimulation_Select_Build_TestCase() const { return static_cast<int>(EMainMenu::Simulation_Select_Build_TestCase); }
            int getSimulation_Build_Current_TestCase() const { return static_cast<int>(EMainMenu::Simulation_Build_Current_TestCase); }
            int getSimulation_Regression_All_TestCase() const { return static_cast<int>(EMainMenu::Simulation_Regression_All_TestCase); }
            int getSimulation_Regression_Select_TestCase() const { return static_cast<int>(EMainMenu::Simulation_Regression_Select_TestCase); }
            int getSimulation_Regression_Current_TestCase() const { return static_cast<int>(EMainMenu::Simulation_Regression_Current_TestCase); }
            int getSimulation_Generate_Verilog_List() const { return static_cast<int>(EMainMenu::Simulation_Generate_Verilog_List); }
            int getSimulation_Break_All() const { return static_cast<int>(EMainMenu::Simulation_Break_All); }
            int getSimulation_Verilog_List_Open_In_Awm() const { return static_cast<int>(EMainMenu::Simulation_Verilog_List_Open_In_Awm); }
            int getSimulation_Verilog_List_Open_Externally() const { return static_cast<int>(EMainMenu::Simulation_Verilog_List_Open_Externally); }
            int getSimulation_Make_TestBench_Option() const { return static_cast<int>(EMainMenu::Simulation_Make_TestBench_Option); }
            int getSimulation_FileSync_All() const { return static_cast<int>(EMainMenu::Simulation_FileSync_All); }
            int getSimulation_FileSync_Awm() const { return static_cast<int>(EMainMenu::Simulation_FileSync_Awm); }
            int getSimulation_FileSync_Design() const { return static_cast<int>(EMainMenu::Simulation_FileSync_Design); }
            int getSimulation_FileSync_Sim() const { return static_cast<int>(EMainMenu::Simulation_FileSync_Sim); }
            int getSimulation_FileSync_Tool() const { return static_cast<int>(EMainMenu::Simulation_FileSync_Tool); }
            int getSimulation_FileSyncForce_All() const { return static_cast<int>(EMainMenu::Simulation_FileSyncForce_All); }
            int getSimulation_FileSyncForce_Awm() const { return static_cast<int>(EMainMenu::Simulation_FileSyncForce_Awm); }
            int getSimulation_FileSyncForce_Design() const { return static_cast<int>(EMainMenu::Simulation_FileSyncForce_Design); }
            int getSimulation_FileSyncForce_Sim() const { return static_cast<int>(EMainMenu::Simulation_FileSyncForce_Sim); }
            int getSimulation_FileSyncForce_Tool() const { return static_cast<int>(EMainMenu::Simulation_FileSyncForce_Tool); }
            int getSimulation_Delete_TestBench() const { return static_cast<int>(EMainMenu::Simulation_Delete_TestBench); }

            // Synthesis
            Q_PROPERTY(int Synthesis_Analyze READ getSynthesis_Analyze CONSTANT)
            Q_PROPERTY(int Synthesis_Elaborate READ getSynthesis_Elaborate CONSTANT)
            Q_PROPERTY(int Synthesis_Compile READ getSynthesis_Compile CONSTANT)
            Q_PROPERTY(int Synthesis_Break READ getSynthesis_Break CONSTANT)
            Q_PROPERTY(int Synthesis_Run_Synthesis READ getSynthesis_Run_Synthesis CONSTANT)
            Q_PROPERTY(int Synthesis_Generate_Verilog_List READ getSynthesis_Generate_Verilog_List CONSTANT)
            Q_PROPERTY(int Synthesis_Generate_SDC READ getSynthesis_Generate_SDC CONSTANT)
            Q_PROPERTY(int Synthesis_SDC_Generate_Top READ getSynthesis_SDC_Generate_Top CONSTANT)
            Q_PROPERTY(int Synthesis_FileSync_Flow READ getSynthesis_FileSync_Flow CONSTANT)
            Q_PROPERTY(int Synthesis_FileSyncForce_Flow READ getSynthesis_FileSyncForce_Flow CONSTANT)
            Q_PROPERTY(int Synthesis_FileSync_All READ getSynthesis_FileSync_All CONSTANT)
            Q_PROPERTY(int Synthesis_FileSync_Awm READ getSynthesis_FileSync_Awm CONSTANT)
            Q_PROPERTY(int Synthesis_FileSync_Design READ getSynthesis_FileSync_Design CONSTANT)
            Q_PROPERTY(int Synthesis_FileSync_Tool READ getSynthesis_FileSync_Tool CONSTANT)
            Q_PROPERTY(int Synthesis_FileSyncForce_All READ getSynthesis_FileSyncForce_All CONSTANT)
            Q_PROPERTY(int Synthesis_FileSyncForce_Awm READ getSynthesis_FileSyncForce_Awm CONSTANT)
            Q_PROPERTY(int Synthesis_FileSyncForce_Design READ getSynthesis_FileSyncForce_Design CONSTANT)
            Q_PROPERTY(int Synthesis_FileSyncForce_Tool READ getSynthesis_FileSyncForce_Tool CONSTANT)
            Q_PROPERTY(int Synthesis_Make_All READ getSynthesis_Make_All CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Sdc_Prep READ getSynthesis_Make_Sdc_Prep CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Sdc_Audit READ getSynthesis_Make_Sdc_Audit CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Sdc_Lift READ getSynthesis_Make_Sdc_Lift CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Sdc_All READ getSynthesis_Make_Sdc_All CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Vc_Sdc READ getSynthesis_Make_Vc_Sdc CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Sta READ getSynthesis_Make_Sta CONSTANT)
            Q_PROPERTY(int Synthesis_Make_Vc_Static READ getSynthesis_Make_Vc_Static CONSTANT)
            int getSynthesis_Analyze() const { return static_cast<int>(EMainMenu::Synthesis_Analyze); }
            int getSynthesis_Elaborate() const { return static_cast<int>(EMainMenu::Synthesis_Elaborate); }
            int getSynthesis_Compile() const { return static_cast<int>(EMainMenu::Synthesis_Compile); }
            int getSynthesis_Break() const { return static_cast<int>(EMainMenu::Synthesis_Break); }
            int getSynthesis_Run_Synthesis() const { return static_cast<int>(EMainMenu::Synthesis_Run_Synthesis); }
            int getSynthesis_Generate_Verilog_List() const { return static_cast<int>(EMainMenu::Synthesis_Generate_Verilog_List); }
            int getSynthesis_Generate_SDC() const { return static_cast<int>(EMainMenu::Synthesis_Generate_SDC); }
            //! Synthesis / SDC / Generate TOP SDC. Added: 10.12.2026
            int getSynthesis_SDC_Generate_Top() const { return static_cast<int>(EMainMenu::Synthesis_SDC_Generate_Top); }
            //! Synthesis / Sync Files / Synthesis files. Added: 23.11.2026
            int getSynthesis_FileSync_Impl() const { return static_cast<int>(EMainMenu::Synthesis_FileSync_Impl); }
            //! Synthesis / Force Sync Files / Synthesis files. Added: 23.11.2026
            int getSynthesis_FileSyncForce_Impl() const { return static_cast<int>(EMainMenu::Synthesis_FileSyncForce_Impl); }
            //! Synthesis / Sync Files / Flow Files. Added: 14.12.2026
            int getSynthesis_FileSync_Flow() const { return static_cast<int>(EMainMenu::Synthesis_FileSync_Flow); }
            //! Synthesis / Force Sync Files / Flow Files. Added: 14.12.2026
            int getSynthesis_FileSyncForce_Flow() const { return static_cast<int>(EMainMenu::Synthesis_FileSyncForce_Flow); }
            //! Synthesis / Sync Files / All repositories. Added: 14.12.2026
            int getSynthesis_FileSync_All() const { return static_cast<int>(EMainMenu::Synthesis_FileSync_All); }
            //! Synthesis / Sync Files / AWM files. Added: 14.12.2026
            int getSynthesis_FileSync_Awm() const { return static_cast<int>(EMainMenu::Synthesis_FileSync_Awm); }
            //! Synthesis / Sync Files / Design files. Added: 14.12.2026
            int getSynthesis_FileSync_Design() const { return static_cast<int>(EMainMenu::Synthesis_FileSync_Design); }
            //! Synthesis / Sync Files / Tool files. Added: 14.12.2026
            int getSynthesis_FileSync_Tool() const { return static_cast<int>(EMainMenu::Synthesis_FileSync_Tool); }
            //! Synthesis / Force Sync Files / All repositories. Added: 14.12.2026
            int getSynthesis_FileSyncForce_All() const { return static_cast<int>(EMainMenu::Synthesis_FileSyncForce_All); }
            //! Synthesis / Force Sync Files / AWM files. Added: 14.12.2026
            int getSynthesis_FileSyncForce_Awm() const { return static_cast<int>(EMainMenu::Synthesis_FileSyncForce_Awm); }
            //! Synthesis / Force Sync Files / Design files. Added: 14.12.2026
            int getSynthesis_FileSyncForce_Design() const { return static_cast<int>(EMainMenu::Synthesis_FileSyncForce_Design); }
            //! Synthesis / Force Sync Files / Tool files. Added: 14.12.2026
            int getSynthesis_FileSyncForce_Tool() const { return static_cast<int>(EMainMenu::Synthesis_FileSyncForce_Tool); }
            //! Synthesis / make all. Added: 15.12.2026
            int getSynthesis_Make_All() const { return static_cast<int>(EMainMenu::Synthesis_Make_All); }
            //! Synthesis / make only / make sdc_prep. Added: 15.12.2026
            int getSynthesis_Make_Sdc_Prep() const { return static_cast<int>(EMainMenu::Synthesis_Make_Sdc_Prep); }
            //! Synthesis / make only / make sdc_audit. Added: 15.12.2026
            int getSynthesis_Make_Sdc_Audit() const { return static_cast<int>(EMainMenu::Synthesis_Make_Sdc_Audit); }
            //! Synthesis / make only / make sdc_lift. Added: 15.12.2026
            int getSynthesis_Make_Sdc_Lift() const { return static_cast<int>(EMainMenu::Synthesis_Make_Sdc_Lift); }
            //! Synthesis / make only / make sdc_all. Added: 15.12.2026
            int getSynthesis_Make_Sdc_All() const { return static_cast<int>(EMainMenu::Synthesis_Make_Sdc_All); }
            //! Synthesis / make only / make vc_sdc. Added: 15.12.2026
            int getSynthesis_Make_Vc_Sdc() const { return static_cast<int>(EMainMenu::Synthesis_Make_Vc_Sdc); }
            //! Synthesis / make only / make sta. Added: 15.12.2026
            int getSynthesis_Make_Sta() const { return static_cast<int>(EMainMenu::Synthesis_Make_Sta); }
            //! Synthesis / make only / make vc_static. Added: 15.12.2026
            int getSynthesis_Make_Vc_Static() const { return static_cast<int>(EMainMenu::Synthesis_Make_Vc_Static); }

            // System
            Q_PROPERTY(int File_Manual_Reload READ getFile_Manual_Reload CONSTANT)
            Q_PROPERTY(int System_Edit_TextFile READ getSystem_Edit_TextFile CONSTANT)
            Q_PROPERTY(int System_Preference READ getSystem_Preference CONSTANT)
            Q_PROPERTY(int System_Help READ getSystem_Help CONSTANT)
            Q_PROPERTY(int Help_About READ getHelp_About CONSTANT)
            Q_PROPERTY(int Help_User_Manual READ getHelp_User_Manual CONSTANT)
            int getFile_Manual_Reload() const { return static_cast<int>(EMainMenu::File_Manual_Reload); }
            int getSystem_Edit_TextFile() const { return static_cast<int>(EMainMenu::System_Edit_TextFile); }
            int getSystem_Preference() const { return static_cast<int>(EMainMenu::System_Preference); }
            int getSystem_Help() const { return static_cast<int>(EMainMenu::System_Help); }
            int getHelp_About() const { return static_cast<int>(EMainMenu::Help_About); }
            int getHelp_User_Manual() const { return static_cast<int>(EMainMenu::Help_User_Manual); }

            // View
            Q_PROPERTY(int View_Show_Console READ getView_Show_Console CONSTANT)
            Q_PROPERTY(int View_ShowWelcomeScreen READ getView_ShowWelcomeScreen CONSTANT)
            Q_PROPERTY(int View_CloseAllTabs READ getView_CloseAllTabs CONSTANT)
            Q_PROPERTY(int View_ShowDesignerShell READ getView_ShowDesignerShell CONSTANT)
            Q_PROPERTY(int View_ShowLogWindow READ getView_ShowLogWindow CONSTANT)
            int getView_Show_Console() const { return static_cast<int>(EMainMenu::View_Show_Console); }
            int getView_ShowWelcomeScreen() const { return static_cast<int>(EMainMenu::View_ShowWelcomeScreen); }
            int getView_CloseAllTabs() const { return static_cast<int>(EMainMenu::View_CloseAllTabs); }
            //! View / Designer Shell. Added: 07.11.2026
            int getView_ShowDesignerShell() const { return static_cast<int>(EMainMenu::View_ShowDesignerShell); }
            //! View / Log Window. Added: 07.11.2026
            int getView_ShowLogWindow() const { return static_cast<int>(EMainMenu::View_ShowLogWindow); }

            // Design
            Q_PROPERTY(int Design_Verilog_Generator READ getDesign_Verilog_Generator CONSTANT)
            Q_PROPERTY(int Design_Tool_Select READ getDesign_Tool_Select CONSTANT)
            Q_PROPERTY(int Design_Interconnection_Tool READ getDesign_Interconnection_Tool CONSTANT)
            Q_PROPERTY(int Design_Interface_Tool READ getDesign_Interface_Tool CONSTANT)
            Q_PROPERTY(int Design_Drafting_Tool READ getDesign_Drafting_Tool CONSTANT)
            Q_PROPERTY(int Design_Toggle_Off_Page_Tool READ getDesign_Toggle_Off_Page_Tool CONSTANT)
            Q_PROPERTY(int Design_Label READ getDesign_Label CONSTANT)
            Q_PROPERTY(int Design_Add_Column READ getDesign_Add_Column CONSTANT)
            Q_PROPERTY(int Design_Zoom_In READ getDesign_Zoom_In CONSTANT)
            Q_PROPERTY(int Design_Zoom_Out READ getDesign_Zoom_Out CONSTANT)
            Q_PROPERTY(int Design_Zoom_Original READ getDesign_Zoom_Original CONSTANT)
            Q_PROPERTY(int Design_Fit_Document_to_View READ getDesign_Fit_Document_to_View CONSTANT)
            Q_PROPERTY(int Design_Context_Help READ getDesign_Context_Help CONSTANT)
            Q_PROPERTY(int Design_Component_Instance_Detail READ getDesign_Component_Instance_Detail CONSTANT)
            Q_PROPERTY(int Design_Adhoc_Port_Editor READ getDesign_Adhoc_Port_Editor CONSTANT)
            Q_PROPERTY(int Design_Configuration_Detail READ getDesign_Configuration_Detail CONSTANT)
            Q_PROPERTY(int Design_Interface_Editor READ getDesign_Interface_Editor CONSTANT)
            Q_PROPERTY(int Design_Connection_Editor READ getDesign_Connection_Editor CONSTANT)
            int getDesign_Verilog_Generator() const { return static_cast<int>(EMainMenu::Design_Verilog_Generator); }
            int getDesign_Tool_Select() const { return static_cast<int>(EMainMenu::Design_Tool_Select); }
            int getDesign_Interconnection_Tool() const { return static_cast<int>(EMainMenu::Design_Interconnection_Tool); }
            int getDesign_Interface_Tool() const { return static_cast<int>(EMainMenu::Design_Interface_Tool); }
            int getDesign_Drafting_Tool() const { return static_cast<int>(EMainMenu::Design_Drafting_Tool); }
            int getDesign_Toggle_Off_Page_Tool() const { return static_cast<int>(EMainMenu::Design_Toggle_Off_Page_Tool); }
            int getDesign_Label() const { return static_cast<int>(EMainMenu::Design_Label); }
            int getDesign_Add_Column() const { return static_cast<int>(EMainMenu::Design_Add_Column); }
            int getDesign_Zoom_In() const { return static_cast<int>(EMainMenu::Design_Zoom_In); }
            int getDesign_Zoom_Out() const { return static_cast<int>(EMainMenu::Design_Zoom_Out); }
            int getDesign_Zoom_Original() const { return static_cast<int>(EMainMenu::Design_Zoom_Original); }
            int getDesign_Fit_Document_to_View() const { return static_cast<int>(EMainMenu::Design_Fit_Document_to_View); }
            int getDesign_Context_Help() const { return static_cast<int>(EMainMenu::Design_Context_Help); }
            int getDesign_Component_Instance_Detail() const { return static_cast<int>(EMainMenu::Design_Component_Instance_Detail); }
            int getDesign_Adhoc_Port_Editor() const { return static_cast<int>(EMainMenu::Design_Adhoc_Port_Editor); }
            int getDesign_Configuration_Detail() const { return static_cast<int>(EMainMenu::Design_Configuration_Detail); }
            int getDesign_Interface_Editor() const { return static_cast<int>(EMainMenu::Design_Interface_Editor); }
            int getDesign_Connection_Editor() const { return static_cast<int>(EMainMenu::Design_Connection_Editor); }
        };
    }
}
