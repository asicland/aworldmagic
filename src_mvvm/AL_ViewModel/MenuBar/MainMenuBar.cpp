#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/MenuBar/MainMenuBar.h>

namespace AL_ViewModel
{
	MainMenuBar::MainMenuBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
		: Base(modelMain, parent)
	{
		// Register enum type with Qt's meta-object system
		qRegisterMetaType<EMainMenu>("EMainMenu");
	}

	const QAbstractItemModel* MainMenuBar::GetModelData()
	{
		return nullptr;
	}

	void MainMenuBar::SetupSignal(QObject* qmlObject)
	{
		// Cast QObject* to QAction*
		QAction* action = qobject_cast<QAction*>(qmlObject);
		if (!action) {
			return;  // Not a QAction, ignore
		}

		// Extract EMainMenu enum from action's data
		QVariant data = action->data();
		if (!data.isValid() || !data.canConvert<EMainMenu>()) {
			return;  // No valid enum data
		}

		EMainMenu menuId = data.value<EMainMenu>();

		// Connect action to appropriate slot based on menu ID
		switch (menuId) {

			case EMainMenu::File_Save_Current:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotFileSaveCurrent);
				break;

			case EMainMenu::File_Save_All:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotFileSaveAll);
				break;

			case EMainMenu::GlobalLibrary_New_IO:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotGlobalLibraryNewIO);
				break;

			case EMainMenu::GlobalLibrary_New_IP:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotGlobalLibraryNewComponentAddRequest);
				break;

			case EMainMenu::GlobalLibrary_Configure:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotGlobalLibraryConfigure);
				break;

			case EMainMenu::Project_New_Project:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectNewProject);
				break;

			case EMainMenu::Project_New_IO:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectNewIO);
				break;

			case EMainMenu::Project_New_IP:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectNewIP);
				break;

			case EMainMenu::Project_New_Design:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectNewDesign);
				break;

			case EMainMenu::Project_New_Design_Wrapper:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectNewDesignWrapper);
				break;

			case EMainMenu::Project_New_BusAbsDef:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectNewBusAbsDef);
				break;

			case EMainMenu::Project_Open_Project:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectOpen);
				break;

			case EMainMenu::Project_Close_Project:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectClose);
				break;

			case EMainMenu::Project_Import_Project:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectImport);
				break;

			case EMainMenu::Project_Export_Project:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectExport);
				break;

			case EMainMenu::Project_Configure:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectConfigure);
				break;

			case EMainMenu::Project_Remove_Project:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotProjectRemove);
				break;

			case EMainMenu::Simulation_BuildAndRunAllTestCase:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationStart);
				break;
			case EMainMenu::Simulation_Stop:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationStop);
				break;
			case EMainMenu::Simulation_SyncRemoteProject:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationSyncRemoteProject);
				break;
			case EMainMenu::Simulation_Make_TestBench:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationMakeTestBench);
				break;
			case EMainMenu::Simulation_Make_TestBench_Option:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationMakeTestBenchOption);
				break;
			case EMainMenu::Simulation_Delete_TestBench:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationDeleteTestBench);
				break;
			case EMainMenu::Simulation_FileSync_All:
			case EMainMenu::Simulation_FileSync_Awm:
			case EMainMenu::Simulation_FileSync_Design:
			case EMainMenu::Simulation_FileSync_Sim:
			case EMainMenu::Simulation_FileSync_Tool:
			case EMainMenu::Simulation_FileSyncForce_All:
			case EMainMenu::Simulation_FileSyncForce_Awm:
			case EMainMenu::Simulation_FileSyncForce_Design:
			case EMainMenu::Simulation_FileSyncForce_Sim:
			case EMainMenu::Simulation_FileSyncForce_Tool:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationFileSyncMenu);
				break;
			case EMainMenu::Simulation_Build_All_TestCase:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationTestCaseBuildAll);
				break;
			case EMainMenu::Simulation_Select_Build_TestCase:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationTestCaseBuild);
				break;
			case EMainMenu::Simulation_Build_Current_TestCase:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationTestCaseBuildCurrent);
				break;
			
			// Changed: 19.11.2026 — Regression All TestCase is hidden. Do not connect F9.
			//case EMainMenu::Simulation_Regression_All_TestCase:
			//	QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationTestCaseRegressionAll);
			//	break;
			case EMainMenu::Simulation_Regression_Select_TestCase:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationTestCaseRegression);
				break;
			// Changed: 19.11.2026 — Regression Current TestCase is hidden. Do not connect Ctrl+F9.
			//case EMainMenu::Simulation_Regression_Current_TestCase:
			//	QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationTestCaseRegressionCurrent);
			//	break;
			case EMainMenu::Simulation_Generate_Verilog_List:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationGenerateVerilogList);
				break;
			// Changed: 14.10.2026 — Verilog List submenu open actions.
			case EMainMenu::Simulation_Verilog_List_Open_In_Awm:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationOpenVerilogListInAwm);
				break;
			case EMainMenu::Simulation_Verilog_List_Open_Externally:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationOpenVerilogListExternally);
				break;
			case EMainMenu::Simulation_Break_All:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSimulationBreak);
				break;

			//Synthesis
			case EMainMenu::Synthesis_Analyze:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisAnalyze);
				break;
			case EMainMenu::Synthesis_Elaborate:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisElaborate);
				break;
			case EMainMenu::Synthesis_Compile:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisCompile);
				break;
			case EMainMenu::Synthesis_Break:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisBreak);
				break;

			case EMainMenu::Synthesis_Run_Synthesis:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesis_make_syn);
				break;
			case EMainMenu::Synthesis_Generate_Verilog_List:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesis_generate_syn_list_f);
				break;
			case EMainMenu::Synthesis_Generate_SDC:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesis_GenerateSdc);
				break;
			case EMainMenu::Synthesis_SDC_Generate_Top:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesis_GenerateTopSdc);
				break;
			case EMainMenu::Synthesis_Make_All:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeAll);
				break;
			case EMainMenu::Synthesis_Make_Sdc_Prep:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeSdcPrep);
				break;
			case EMainMenu::Synthesis_Make_Sdc_Audit:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeSdcAudit);
				break;
			case EMainMenu::Synthesis_Make_Sdc_Lift:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeSdcLift);
				break;
			case EMainMenu::Synthesis_Make_Sdc_All:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeSdcAll);
				break;
			case EMainMenu::Synthesis_Make_Vc_Sdc:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeVcSdc);
				break;
			case EMainMenu::Synthesis_Make_Sta:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeSta);
				break;
			case EMainMenu::Synthesis_Make_Vc_Static:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisMakeVcStatic);
				break;
			case EMainMenu::Synthesis_FileSync_Impl:
			case EMainMenu::Synthesis_FileSyncForce_Impl:
			case EMainMenu::Synthesis_FileSync_Flow:
			case EMainMenu::Synthesis_FileSyncForce_Flow:
			case EMainMenu::Synthesis_FileSync_All:
			case EMainMenu::Synthesis_FileSync_Awm:
			case EMainMenu::Synthesis_FileSync_Design:
			case EMainMenu::Synthesis_FileSync_Tool:
			case EMainMenu::Synthesis_FileSyncForce_All:
			case EMainMenu::Synthesis_FileSyncForce_Awm:
			case EMainMenu::Synthesis_FileSyncForce_Design:
			case EMainMenu::Synthesis_FileSyncForce_Tool:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisFileSyncMenu);
				break;
			case EMainMenu::Synthesis_FileSync:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSynthesisFileSync);
				break;


			//System 

			case EMainMenu::File_Manual_Reload:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotFileManualReload);
				break;

			case EMainMenu::System_Edit_TextFile:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSystemEditTextFile);
				break;

			case EMainMenu::System_Preference:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSystemPreference);
				break;

			case EMainMenu::System_Help:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotSystemHelp);
				break;

			case EMainMenu::Help_About:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotHelpAbout);
				break;

			case EMainMenu::Help_User_Manual:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotHelpUserManual);
				break;

			case EMainMenu::View_Show_Console:
				QObject::connect(action, &QAction::toggled, this, &MainMenuBar::slotViewShowConsole);
				break;

			case EMainMenu::View_ShowWelcomeScreen:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotViewShowWelcomeScreen);
				break;

			case EMainMenu::View_CloseAllTabs:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotViewCloseAllTabs);
				break;

			case EMainMenu::View_ShowDesignerShell:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotViewShowDesignerShell);
				break;

			case EMainMenu::View_ShowLogWindow:
				QObject::connect(action, &QAction::triggered, this, &MainMenuBar::slotViewShowLogWindow);
				break;

			default:
				ALOGD("Unknown menu ID: " << static_cast<int>(menuId));
				break;
		}
	}

	//-----------------------------------------------------------------------------
	// Slot implementations
	//-----------------------------------------------------------------------------
	void MainMenuBar::slotFileSaveCurrent()
	{
		ALOGD("File Save menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectSaveCurrentDesign();
		emit AwmSignal2::GetInst()->signalWindowFileSaveCurrent();
	}

	void MainMenuBar::slotFileSaveAll()
	{
		ALOGD("File Save menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectSaveAll();
		emit AwmSignal2::GetInst()->signalWindowFileSaveAll();
	}


	void MainMenuBar::slotGlobalLibraryNewIO()
	{
		ALOGD("Global Library New IO menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_GlobalLibraryNewIO();
		emit AwmSignal2::GetInst()->signalWindowDialogGlobalLibraryNewIO();
	}

	void MainMenuBar::slotGlobalLibraryNewComponentAddRequest()
	{
		ALOGD("Global Library New IO menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_GlobalLibraryNewIP();
		emit AwmSignal2::GetInst()->signalWindowDialogGlobalLibraryNewIP();
	}

	void MainMenuBar::slotGlobalLibraryConfigure()
	{
		ALOGD("Global Library Configure menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_GlobalLibrarySetting();
		emit AwmSignal2::GetInst()->signalWindowDialogGlobalLibrarySetting();
	}

	void MainMenuBar::slotProjectNewProject()
	{
		ALOGD("Project New Project menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectNewProject();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectNewProject();
	}

	void MainMenuBar::slotProjectNewIO()
	{
		ALOGD("Project New I/O Magic menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectNewIO();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectNewIO();
	}

	void MainMenuBar::slotProjectNewIP()
	{
		ALOGD("Project New IP menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectNewIP();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectNewIP();
	}

	void MainMenuBar::slotProjectNewDesign()
	{
		ALOGD("Project New Design menu clicked");
		// Changed: 17.09.2026 — Empty seed so Metro New Design leaves VLNV fields blank
		// (was COMPONENT with library=platform).
		emit AwmSignal2::GetInst()->signalWindowDialogProjectNewDesign(VLNV());
	}

	//-----
	// Function: MainMenuBar::slotProjectNewDesignWrapper()
	// Changed: 27.10.2026 — Pass an empty VLNV so the Project Library column stays editable.
	// Date: 27.10.2026
	// Open the Design Wrapper dialog. Does not seed a VLNV.
	//-----
	void MainMenuBar::slotProjectNewDesignWrapper()
	{
		ALOGD("Project New Design Wrapper menu clicked");
		emit AwmSignal2::GetInst()->signalWindowDialogProjectNewDesignWrapper(VLNV());
	}

	//-----
	// Function: MainMenuBar::slotProjectNewBusAbsDef()
	// Date: 18.10.2026
	// Open the New BusAbsDef dialog. Does not use the New IO / New Bus path.
	//-----
	void MainMenuBar::slotProjectNewBusAbsDef()
	{
		ALOGD("Project New BusAbsDef menu clicked");
		emit AwmSignal2::GetInst()->signalWindowDialogProjectNewBusAbsDef();
	}

	void MainMenuBar::slotProjectOpen()
	{
		ALOGD("Project Open menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectOpen();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectOpen();
	}

	void MainMenuBar::slotProjectClose()
	{
		ALOGD("Project Close menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectClose();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectClose();
	}

	void MainMenuBar::slotProjectImport()
	{
		ALOGD("Project Import menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectImport();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectImport();
	}

	void MainMenuBar::slotProjectExport()
	{
		ALOGD("Project Export menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectExport();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectExport();
	}

	
	void MainMenuBar::slotProjectConfigure()
	{
		ALOGD("Project Configure menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_ProjectSetting();
		emit AwmSignal2::GetInst()->signalWindowDialogProjectSetting();
	}

	void MainMenuBar::slotProjectRemove()
	{
		ALOGD("Project Remove menu clicked");
		emit AwmSignal2::GetInst()->signalWindowDialogProjectRemove();
	}

	void MainMenuBar::slotSimulationStart()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationBuildAndRunAllTestCase();
	}

	void MainMenuBar::slotSimulationStop()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationStop();
	}

	void MainMenuBar::slotSimulationSyncRemoteProject()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationSyncRemoteProject();
	}

	//-----
	// Function: MainMenuBar::slotSimulationMakeTestBench()
	// Changed: 17.11.2026 — Open Select Design View before Make TestBench.
	// Cancel returns from the Window slot and does not start make_tb.
	//-----
	void MainMenuBar::slotSimulationMakeTestBench()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSimulationMakeTestBenchSelectVlnvAndView(false);
	}

	//-----
	// Function: MainMenuBar::slotSimulationMakeTestBenchOption()
	// Date: 20.11.2026
	// Opens the Make TestBench option card. OK stores the four file-sync flags.
	//-----
	void MainMenuBar::slotSimulationMakeTestBenchOption()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSimulationMakeTestBenchOption();
	}

	//-----
	// Function: MainMenuBar::slotSimulationDeleteTestBench()
	// Date: 20.11.2026
	// Opens the test-bench select card. OK deletes the checked names.
	//-----
	void MainMenuBar::slotSimulationDeleteTestBench()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSimulationDeleteTestBench();
	}

	//-----
	// Function: MainMenuBar::slotSimulationFileSyncMenu()
	// Date: 20.11.2026
	// Maps a Sync Files or Force Sync Files item onto the matching signal.
	//-----
	void MainMenuBar::slotSimulationFileSyncMenu()
	{
		// Menu item that emitted this slot. Added: 20.11.2026
		QAction* action = qobject_cast<QAction*>(sender());
		if (action == nullptr)
		{
			return;
		}

		// Sync Files or Force Sync Files id stored on the action. Added: 20.11.2026
		const EMainMenu menuId = action->data().value<EMainMenu>();
		// Repository named by that menu item. Added: 20.11.2026
		ESimulationFileSyncRepo repo = ESimulationFileSyncRepo::All;
		// True when the item is under Force Sync Files. Added: 20.11.2026
		bool force = false;
		switch (menuId)
		{
		case EMainMenu::Simulation_FileSync_All:
			repo = ESimulationFileSyncRepo::All;
			break;
		case EMainMenu::Simulation_FileSync_Awm:
			repo = ESimulationFileSyncRepo::Awm;
			break;
		case EMainMenu::Simulation_FileSync_Design:
			repo = ESimulationFileSyncRepo::Design;
			break;
		case EMainMenu::Simulation_FileSync_Sim:
			repo = ESimulationFileSyncRepo::Sim;
			break;
		case EMainMenu::Simulation_FileSync_Tool:
			repo = ESimulationFileSyncRepo::Tool;
			break;
		case EMainMenu::Simulation_FileSyncForce_All:
			repo = ESimulationFileSyncRepo::All;
			force = true;
			break;
		case EMainMenu::Simulation_FileSyncForce_Awm:
			repo = ESimulationFileSyncRepo::Awm;
			force = true;
			break;
		case EMainMenu::Simulation_FileSyncForce_Design:
			repo = ESimulationFileSyncRepo::Design;
			force = true;
			break;
		case EMainMenu::Simulation_FileSyncForce_Sim:
			repo = ESimulationFileSyncRepo::Sim;
			force = true;
			break;
		case EMainMenu::Simulation_FileSyncForce_Tool:
			repo = ESimulationFileSyncRepo::Tool;
			force = true;
			break;
		default:
			return;
		}

		if (force)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSyncForce(repo);
		}
		else
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSync(repo);
		}
	}

	void MainMenuBar::slotSimulationTestCaseBuildAll()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseBuildAll();
	}

	void MainMenuBar::slotSimulationTestCaseBuild()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSimulationTestCaseBuildSelect();
	}
	
	void MainMenuBar::slotSimulationTestCaseBuildCurrent()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseBuildCurrent();
	}

	// Changed: 19.11.2026 — Regression All TestCase is hidden. The slot stays in source.
	//void MainMenuBar::slotSimulationTestCaseRegressionAll()
	//{
	//	emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseRegressionAll();
	//}

	void MainMenuBar::slotSimulationTestCaseRegression()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSimulationTestCaseRegressionSelect();
	}
	// Changed: 19.11.2026 — Regression Current TestCase is hidden. The slot stays in source.
	//void MainMenuBar::slotSimulationTestCaseRegressionCurrent()
	//{
	//	emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseRegressionCurrent();
	//}

	//-----
	// Function: MainMenuBar::slotSimulationGenerateVerilogList()
	// Changed: 17.11.2026 — Open Select Design View here. isOnlyGenSystemF writes
	// system_rtl.f and does not start Make TestBench.
	//-----
	void MainMenuBar::slotSimulationGenerateVerilogList()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSimulationMakeTestBenchSelectVlnvAndView(true);
	}

	//-----
	// Function: MainMenuBar::slotSimulationOpenVerilogListInAwm()
	// Date: 14.10.2026
	// Asks the Model to open system_rtl.f in the internal editor.
	//-----
	void MainMenuBar::slotSimulationOpenVerilogListInAwm()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationRequestOpenVerilogList(false);
	}

	//-----
	// Function: MainMenuBar::slotSimulationOpenVerilogListExternally()
	// Date: 14.10.2026
	// Asks the Model to open system_rtl.f with the OS default application.
	//-----
	void MainMenuBar::slotSimulationOpenVerilogListExternally()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationRequestOpenVerilogList(true);
	}

	void MainMenuBar::slotSimulationBreak()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSimulationBreak();
	}

	void MainMenuBar::slotSynthesisAnalyze()
	{
		ALOGD("Synthesis Analyze menu clicked");
		emit AwmSignal2::GetInst()->signalProjectDesignSynthesisAnalyze();
	}

	void MainMenuBar::slotSynthesisElaborate()
	{
		ALOGD("Synthesis Elaborate menu clicked");
		emit AwmSignal2::GetInst()->signalProjectDesignSynthesisElaborate();
	}

	void MainMenuBar::slotSynthesisCompile()
	{
		ALOGD("Synthesis Compile menu clicked");
		emit AwmSignal2::GetInst()->signalProjectDesignSynthesisCompile();
	}

	void MainMenuBar::slotSynthesisBreak()
	{
		ALOGD("Synthesis Break menu clicked");
		emit AwmSignal2::GetInst()->signalProjectDesignSynthesisBreak();
	}

	void MainMenuBar::slotSynthesis_make_syn()
	{
		// Changed: 15.12.2026 — Open Select Design View for Synthesis before make syn.
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeSyn();
	}

	void MainMenuBar::slotSynthesis_generate_syn_list_f()
	{
		// Changed: 15.12.2026 — Open Select Design View for Synthesis before Generate Verilog List.
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisGenerateVerilogList();
	}

	//-----
	// Function: MainMenuBar::slotSynthesis_GenerateSdc()
	// Date: 13.09.2026
	// Emit Generate SDC request (Provider stub until Python pipeline is wired).
	//-----
	void MainMenuBar::slotSynthesis_GenerateSdc()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSynthesis_GenerateSdc();
	}

	//-----
	// Function: MainMenuBar::slotSynthesis_GenerateTopSdc()
	// Date: 10.12.2026
	// Ask Window to open the chip design-view card and write the top SDC.
	//-----
	void MainMenuBar::slotSynthesis_GenerateTopSdc()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSdcGenerateTop();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeAll()
	// Date: 15.12.2026
	// Emit Synthesis / make all.
	//-----
	void MainMenuBar::slotSynthesisMakeAll()
	{
		// Changed: 15.12.2026 — Open Select Design View for Synthesis before make all.
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeAll();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeSdcPrep()
	// Changed: 15.12.2026 — Open Select Design View for SDC before make sdc_prep.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make sdc_prep.
	//-----
	void MainMenuBar::slotSynthesisMakeSdcPrep()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeSdcPrep();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeSdcAudit()
	// Changed: 15.12.2026 — Open Select Design View for SDC before make sdc_audit.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make sdc_audit.
	//-----
	void MainMenuBar::slotSynthesisMakeSdcAudit()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeSdcAudit();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeSdcLift()
	// Changed: 15.12.2026 — Open Select Design View for SDC before make sdc_lift.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make sdc_lift.
	//-----
	void MainMenuBar::slotSynthesisMakeSdcLift()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeSdcLift();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeSdcAll()
	// Changed: 15.12.2026 — Open Select Design View for SDC before make sdc_all.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make sdc_all.
	//-----
	void MainMenuBar::slotSynthesisMakeSdcAll()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeSdcAll();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeVcSdc()
	// Changed: 15.12.2026 — Open Select Design View for Synthesis before make vc_sdc.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make vc_sdc.
	//-----
	void MainMenuBar::slotSynthesisMakeVcSdc()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeVcSdc();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeSta()
	// Changed: 15.12.2026 — Open Select Design View for Synthesis before make sta.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make sta.
	//-----
	void MainMenuBar::slotSynthesisMakeSta()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeSta();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisMakeVcStatic()
	// Changed: 15.12.2026 — Open Select Design View for Synthesis before make vc_static.
	// Date: 15.12.2026
	// Emit Synthesis / make only / make vc_static.
	//-----
	void MainMenuBar::slotSynthesisMakeVcStatic()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogSynthesisMakeVcStatic();
	}

	//-----
	// Function: MainMenuBar::slotSynthesisFileSyncMenu()
	// Changed: 14.12.2026 — All repositories, AWM files, Design files, and Tool files
	// emit the same Simulation file-sync signals.
	// Changed: 14.12.2026 — Flow Files emits signalSynthesisFileSyncFlow or
	// signalSynthesisFileSyncForceFlow. Synthesis files still emit the impl signals.
	// Date: 23.11.2026
	// Maps Synthesis files under Sync Files or Force Sync Files onto the matching signal.
	//-----
	void MainMenuBar::slotSynthesisFileSyncMenu()
	{
		// Menu item that emitted this slot. Added: 23.11.2026
		QAction* action = qobject_cast<QAction*>(sender());
		if (action == nullptr)
		{
			return;
		}

		// Sync Files or Force Sync Files id stored on the action. Added: 23.11.2026
		const EMainMenu menuId = action->data().value<EMainMenu>();
		if (menuId == EMainMenu::Synthesis_FileSync_Impl)
		{
			emit AwmSignal2::GetInst()->signalSynthesisFileSync();
		}
		else if (menuId == EMainMenu::Synthesis_FileSyncForce_Impl)
		{
			emit AwmSignal2::GetInst()->signalSynthesisFileSyncForce();
		}
		// Changed: 14.12.2026 — Flow Files uses its own signals so impl files stay untouched.
		else if (menuId == EMainMenu::Synthesis_FileSync_Flow)
		{
			emit AwmSignal2::GetInst()->signalSynthesisFileSyncFlow();
		}
		else if (menuId == EMainMenu::Synthesis_FileSyncForce_Flow)
		{
			emit AwmSignal2::GetInst()->signalSynthesisFileSyncForceFlow();
		}
		// Changed: 14.12.2026 — Shared repository items use the Simulation signals.
		else if (menuId == EMainMenu::Synthesis_FileSync_All)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSync(ESimulationFileSyncRepo::All);
		}
		else if (menuId == EMainMenu::Synthesis_FileSync_Awm)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSync(ESimulationFileSyncRepo::Awm);
		}
		else if (menuId == EMainMenu::Synthesis_FileSync_Design)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSync(ESimulationFileSyncRepo::Design);
		}
		else if (menuId == EMainMenu::Synthesis_FileSync_Tool)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSync(ESimulationFileSyncRepo::Tool);
		}
		else if (menuId == EMainMenu::Synthesis_FileSyncForce_All)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSyncForce(ESimulationFileSyncRepo::All);
		}
		else if (menuId == EMainMenu::Synthesis_FileSyncForce_Awm)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSyncForce(ESimulationFileSyncRepo::Awm);
		}
		else if (menuId == EMainMenu::Synthesis_FileSyncForce_Design)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSyncForce(ESimulationFileSyncRepo::Design);
		}
		else if (menuId == EMainMenu::Synthesis_FileSyncForce_Tool)
		{
			emit AwmSignal2::GetInst()->signalSimulationFileSyncForce(ESimulationFileSyncRepo::Tool);
		}
	}

	void MainMenuBar::slotSynthesisFileSync()
	{
		emit AwmSignal2::GetInst()->signalProjectDesignSynthesisFileSync();
	}

	//-----
	// Function: MainMenuBar::slotFileManualReload()
	// Changed: 09.09.2026 — Delegate to Window (close all tabs, then Busy + App Manual Reload).
	// Changed: 05.09.2026 — Show the MainWindow Busy card until Project ManualReloadDone.
	//-----
	void MainMenuBar::slotFileManualReload()
	{
		ALOGD("System Manual Reload menu clicked");
		emit AwmSignal2::GetInst()->signalWindowFileManualReload();
	}

	void MainMenuBar::slotSystemEditTextFile()
	{
		ALOGD("System Edit TextFile menu clicked");
		// TODO: Add your implementation here
	}

	void MainMenuBar::slotSystemPreference()
	{
		ALOGD("System Preference menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_Preference();
		emit AwmSignal2::GetInst()->signalWindowDialogSystemPreference();
	}

	void MainMenuBar::slotSystemHelp()
	{
		ALOGD("System Help menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_Help();
		emit AwmSignal2::GetInst()->signalWindowDialogSystemHelp();
	}

	void MainMenuBar::slotHelpAbout()
	{
		ALOGD("System About menu clicked");
		// TODO: Add your implementation here
		//this->GetModelMain()->GetModelWindow()->DLG_About();
		emit AwmSignal2::GetInst()->signalWindowDialogHelpAbout();
	}

	//-----
	// Function: MainMenuBar::slotHelpUserManual()
	// Date: 22.09.2026
	// Help / User Manual — delegate to Window (HTTP user-manual in browser).
	//-----
	void MainMenuBar::slotHelpUserManual()
	{
		emit AwmSignal2::GetInst()->signalWindowDialogHelpUserManual();
	}

	void MainMenuBar::slotViewShowConsole(bool bShow)
	{
		if(bShow)
			AwmConsole::GetInst()->Show();
		else 
			AwmConsole::GetInst()->Hide();
	}

	//-----
	// Function: MainMenuBar::slotViewShowWelcomeScreen()
	// Date: 18.09.2026
	// Request MainWindow to show Welcome (activate existing tab if open).
	//-----
	void MainMenuBar::slotViewShowWelcomeScreen()
	{
		emit AwmSignal2::GetInst()->signalWindowViewShowWelcomeScreen();
	}

	//-----
	// Function: MainMenuBar::slotViewCloseAllTabs()
	// Date: 18.09.2026
	// Request MainWindow to close every design tab including Welcome.
	//-----
	void MainMenuBar::slotViewCloseAllTabs()
	{
		emit AwmSignal2::GetInst()->signalWindowViewCloseAllTabs();
	}

	//-----
	// Function: MainMenuBar::slotViewShowDesignerShell()
	// Date: 07.11.2026
	// Ask the dock handler to create Designer Shell when it is not open.
	//-----
	void MainMenuBar::slotViewShowDesignerShell()
	{
		emit AwmSignal2::GetInst()->signalWindowViewShowDesignerShell();
	}

	//-----
	// Function: MainMenuBar::slotViewShowLogWindow()
	// Date: 07.11.2026
	// Ask the dock handler to create Log Window when it is not open.
	//-----
	void MainMenuBar::slotViewShowLogWindow()
	{
		emit AwmSignal2::GetInst()->signalWindowViewShowLogWindow();
	}

}; // end of 'namespace AL_ViewModel'


