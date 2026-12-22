#pragma once

enum class EMainMenu
{
	File_Quit = 0,
	File_Save_Current,
	File_Save_All,

	GlobalLibrary_Configure = 100,
	GlobalLibrary_New_IO,
	GlobalLibrary_New_IP,

	Project_New_Project = 200,
	Project_New_IO,
	Project_New_IP,
	Project_New_Design,
	// Changed: 22.09.2026 — Match UI "Open/Close/Import/Export/Remove Project".
	Project_Open_Project,
	Project_Close_Project,
	Project_Import_Project,
	Project_Export_Project,
	Project_Configure,
	Project_Remove_Project,
	// Added: 18.10.2026 — Project > New > BusAbsDef. Appended so earlier menu IDs stay stable.
	Project_New_BusAbsDef,
	// Added: 27.10.2026 — Project > New > Design Wrapper. Appended so earlier menu IDs stay stable.
	Project_New_Design_Wrapper,

	//Simulation
	Simulation_BuildAndRunAllTestCase = 300,
	Simulation_Stop,
	Simulation_SyncRemoteProject,
	// Changed: 22.09.2026 — Match Simulation menu labels.
	Simulation_Make_TestBench,
	
	Simulation_Build_All_TestCase,
	Simulation_Select_Build_TestCase,
	Simulation_Build_Current_TestCase,

	Simulation_Regression_All_TestCase,
	Simulation_Regression_Select_TestCase,
	Simulation_Regression_Current_TestCase,
	
	Simulation_Generate_Verilog_List,
	Simulation_Break_All,
	// Added: 14.10.2026 — Simulation Verilog List open actions. IDs stay below Synthesis_MenuBegin (330).
	Simulation_Verilog_List_Open_In_Awm,
	Simulation_Verilog_List_Open_Externally,
	// Added: 20.11.2026 — Simulation > Make Tb Option. Appended so earlier menu IDs stay stable.
	Simulation_Make_TestBench_Option,
	// Added: 20.11.2026 — Simulation > Sync Files and Force Sync Files. Appended so earlier menu IDs stay stable.
	Simulation_FileSync_All,
	Simulation_FileSync_Awm,
	Simulation_FileSync_Design,
	Simulation_FileSync_Sim,
	Simulation_FileSync_Tool,
	Simulation_FileSyncForce_All,
	Simulation_FileSyncForce_Awm,
	Simulation_FileSyncForce_Design,
	Simulation_FileSyncForce_Sim,
	Simulation_FileSyncForce_Tool,
	// Added: 20.11.2026 — Simulation > Make Tb Option > Delete TestBench. Appended so earlier menu IDs stay stable.
	Simulation_Delete_TestBench,
	// Added: 23.11.2026 — Synthesis > Sync Files and Force Sync Files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSync_Impl,
	Synthesis_FileSyncForce_Impl,

	//Synthesis
	Synthesis_MenuBegin = 330,

	Synthesis_Analyze,
	Synthesis_Elaborate,
	Synthesis_Compile,
	
	// Changed: 22.09.2026 — Match Synthesis menu labels.
	Synthesis_Run_Synthesis,
	Synthesis_Generate_Verilog_List,
	Synthesis_FileSync,

	Synthesis_Break,
	// Added: 13.09.2026 — Synthesis menu Generate SDC (append after Break to keep prior IDs).
	// Changed: 22.09.2026 — Match UI "Generate SDC".
	Synthesis_Generate_SDC,
	// Added: 10.12.2026 — Synthesis / SDC / Generate TOP SDC. Appended to keep prior IDs.
	Synthesis_SDC_Generate_Top,
	// Added: 14.12.2026 — Synthesis / Sync Files / Flow Files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSync_Flow,
	// Added: 14.12.2026 — Synthesis / Force Sync Files / Flow Files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSyncForce_Flow,
	// Added: 14.12.2026 — Synthesis / Sync Files / All repositories. Appended so earlier menu IDs stay stable.
	Synthesis_FileSync_All,
	// Added: 14.12.2026 — Synthesis / Sync Files / AWM files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSync_Awm,
	// Added: 14.12.2026 — Synthesis / Sync Files / Design files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSync_Design,
	// Added: 14.12.2026 — Synthesis / Sync Files / Tool files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSync_Tool,
	// Added: 14.12.2026 — Synthesis / Force Sync Files / All repositories. Appended so earlier menu IDs stay stable.
	Synthesis_FileSyncForce_All,
	// Added: 14.12.2026 — Synthesis / Force Sync Files / AWM files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSyncForce_Awm,
	// Added: 14.12.2026 — Synthesis / Force Sync Files / Design files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSyncForce_Design,
	// Added: 14.12.2026 — Synthesis / Force Sync Files / Tool files. Appended so earlier menu IDs stay stable.
	Synthesis_FileSyncForce_Tool,
	// Added: 15.12.2026 — Synthesis / make all. Appended so earlier menu IDs stay stable.
	Synthesis_Make_All,
	// Added: 15.12.2026 — Synthesis / make only children. Appended so earlier menu IDs stay stable.
	Synthesis_Make_Sdc_Prep,
	Synthesis_Make_Sdc_Audit,
	Synthesis_Make_Sdc_Lift,
	Synthesis_Make_Sdc_All,
	Synthesis_Make_Vc_Sdc,
	Synthesis_Make_Sta,
	Synthesis_Make_Vc_Static,

	Synthesis_MenuEnd,
		
	//System
	File_Manual_Reload = 400,
	View_Show_Console, 
	System_Edit_TextFile,
	System_Preference,
	System_Help,
	Help_About,
	//! Help / User Manual — open HTTP user-manual in default browser. Added: 22.09.2026
	Help_User_Manual,

	// View
	// Added: 18.09.2026 — View menu Show Welcome Screen (append after System to keep prior IDs).
	View_ShowWelcomeScreen = 450,
	// Added: 18.09.2026 — View menu Close All Tabs.
	View_CloseAllTabs,
	// Added: 07.11.2026 — View menu Designer Shell and Log Window (append to keep prior IDs).
	View_ShowDesignerShell,
	View_ShowLogWindow,

	//Design
	Design_Verilog_Generator = 500,   //Normal Button 
	
	Design_Tool_Select,                //Check Button
	Design_Interconnection_Tool,       //Check Button
	Design_Interface_Tool,             //Check Button 
	Design_Drafting_Tool,              //Check Button
	Design_Toggle_Off_Page_Tool,         //Check Button
	Design_Label,                     //Check Button 
	
	Design_Add_Column,                  //Normal Button
	Design_Zoom_In,                     //Normal Button
	Design_Zoom_Out,                    //Normal Button 
	Design_Zoom_Original,               //Normal Button
	Design_Fit_Document_to_View,          //Normal Button  

	Design_Context_Help,                 //Check Button 
	Design_Component_Instance_Detail,     //Check Button 
	Design_Adhoc_Port_Editor,             //Check Button 
	Design_Configuration_Detail,         //Check Button 
	Design_Interface_Editor,             //Check Button 
	Design_Connection_Editor,            //Check Button 

};
Q_DECLARE_METATYPE(EMainMenu)

// Added: 20.11.2026 — Repository chosen by Simulation > Sync Files.
enum class ESimulationFileSyncRepo
{
	All = 0,
	Awm,
	Design,
	Sim,
	Tool
};
Q_DECLARE_METATYPE(ESimulationFileSyncRepo)


enum class EDrawMode
{
	MODE_NONE = 0x00,
	MODE_SELECT = 0x01,
	MODE_CONNECT = 0x02,
	MODE_INTERFACE = 0x04,
	MODE_DRAFT = 0x08,
	MODE_TOGGLE_OFFPAGE = 0x10,
	MODE_LABEL = 0x20
};
Q_DECLARE_METATYPE(EDrawMode)


enum class ECpuType
{
	Unknown = 0,
	CM0,
	CM3,
	RISC_V,
	// Custom SoC: template_custom_v0 / template_custom_v1 (seed vendor token template_empty).
	// Added: 25.08.2026
	// Changed: 22.09.2026 — Ver0+Ver1 folders; was template_empty Ver1-only.
	Custom
};
Q_DECLARE_METATYPE(ECpuType)

enum class EProjectMainDirectory
{
	AWM = 0,
	Design,
	Impl,
	Sim,
	Tool
};
Q_DECLARE_METATYPE(EProjectMainDirectory)


enum class EProjectVersionType
{
	Ver_0 = 0,
	Ver_1
};
Q_DECLARE_METATYPE(EProjectVersionType)

enum class EWorkType
{
	App = 0,
	Python,
	
	Simulation_TestCaseBuild,
	Simulation_MakeTestBench,
	Simulation_SyncRemoteProject,
	Simulation_TestCaseRegression,

	Synthesis_Analyze,
	Synthesis_Elaborate,
	Synthesis_Compile,
	Synthesis_make_syn,
	Synthesis_generate_syn_list_f,
	// Added: 13.09.2026 — Generate SDC menu stub work type.
	Synthesis_GenerateSdc,
	
	GlobalLibrary_NewBus,
	GlobalLibrary_NewComponent,

	Design_GlobalLibaray,
	Design_ProjectLibaray,
	Design_ProjectDesign,

	Project_Create,

	Validator_PortMap_GlobalLibrary,
	Validator_PortMap_ProjectLibrary,

	Validator_AbstractionType_GlobalLibrary,
	Validator_AbstractionType_ProjectLibrary,

	Validator_AbstractionDefinition_GlobalLibrary,
	Validator_AbstractionDefinition_ProjectLibrary,

	// Added: 25.08.2026 — Work log types for Project Library New IO (bus) / New IP (component).
	ProjectLibrary_NewBus,
	ProjectLibrary_NewComponent,
	
	
	
	// ===== DesignDiagram =====
	DesignDiagram_General,					// Target type for general log of Design Diagram.
	DesignDiagram_Preference,
	DesignDiagram_AutoConnector,			// Target type for log of Auto Connector on Design Diagram.
	DesignDiagram_VerilogGenerator,			// Target type for log of Verilog Generator on Design Diagram.
	DesignDiagram_SideToolTab,				// Target type for log of Side Tool Tab on Design Diagram.

	// Added: 04.11.2026 — Project Design validator logs. Appended so existing values keep their integers.
	Validator_PortMap_ProjectDesign,
	Validator_AbstractionType_ProjectDesign,
	Validator_AbstractionDefinition_ProjectDesign,
};
Q_DECLARE_METATYPE(EWorkType)


//! Target library for New IO / New IP dialogs. Added: 25.08.2026
enum class ELibraryTarget
{
	Global = 0,
	Project
};
Q_DECLARE_METATYPE(ELibraryTarget)

//! Tree that requested a VLNV change dialog. Added: 31.08.2026
enum class EVlnvTreeSource
{
	ProjectDesign = 0,
	ProjectLibrary,
	GlobalLibrary
};
Q_DECLARE_METATYPE(EVlnvTreeSource)

//! Light/Dark base scheme for Metro Theme/Accent (MahApps-style). Added: 27.08.2026
enum class EBaseTheme
{
	Light = 0,
	Dark
};
Q_DECLARE_METATYPE(EBaseTheme)


enum class ELogType
{
	Info = 0,
	Error,
	Warning,
	Exception,
	Undefined,
	Seperator
};
Q_DECLARE_METATYPE(ELogType)


enum class EFileType
{
	C_Source = 0,      // *.c 
	C_Header,          // *.h
	C_Makefile,        // Makefile
	C_MakeRule,        // Make.rules
	ShellScript,       // *.sh
	ASM_Source,        // *.s
	Verilog_Source,
	Verilog_Header,
	File_List,
	IPXact_Xml,
	Text
};
Q_DECLARE_METATYPE(EFileType)


enum class ESimulationTool
{
	Synopsys_vcs,
	Cadence_irun,
};
Q_DECLARE_METATYPE(ESimulationTool)

//! OS of a tool server, or of this application when the tool server is local. Added: 23.11.2026
enum class EOS
{
	Windows = 0,
	Linux
};
Q_DECLARE_METATYPE(EOS)


