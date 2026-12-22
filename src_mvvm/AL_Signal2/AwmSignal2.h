#pragma once

#include <AL_Signal2/BuildOptionsH.h>
#include <AL_Comm/AwmSignal.h>

namespace AL_IPXACTModels
{
class ComponentInstance;
class Design;
}

class AL_SIGNAL2_EXPORT AwmSignal2 : public QObject {

	Q_OBJECT

public:
	static void CreateInst(QApplication* app);
	static AwmSignal2* GetInst();

public:
	AwmSignal2(QApplication* app);

signals:
	/////////////////////////////////////////////////////////////////////////////////////////
	//GlobalLibrary
	/////////////////////////////////////////////////////////////////////////////////////////
	void signalGlobalLibraryManualReloadRun();
	void signalGlobalLibraryManualReloadDone(bool);
	// Added: 08.10.2026 — Replaces Open XML and Open AbsDef. xmlKind 0 is the
	// handler document. xmlKind 1 is name.absDef.version.xml, or name_rtl.xml
	// when that file exists. openExternally false uses the internal editor.
	void signalGlobalLibraryRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally);
	void signalGlobalLibraryRequestOpenVlnv(const VLNV& vlnv);
	void signalGlobalLibraryRequestDeleteVlnv(const QList<VLNV>& vlnvList);
	void signalGlobalLibraryRequestOpenContainingFolder(const VLNV& vlnv);
	
	void signalGlobalLibraryNewBusAddRequest(const VLNV& vlnv);
	void signalGlobalLibraryNewBusAddDone(const VLNV& vlnv);
	
	void signalGlobalLibraryNewComponentAddRequest(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier,
		AL_IPXACTModels::KactusAttribute::Firmness firmness,
		QVector<AL_IPXACTModels::TagData> tags,
		VLNV const& vlnv,
		QString const& directory);
	void signalGlobalLibraryNewComponentAddDone(const VLNV& vlnv);
	//! Expand and select a VLNV in the G-Lib tree after create. Added: 14.09.2026
	void signalGlobalLibraryRequestRevealVlnv(const VLNV& vlnv);
	void signalGlobalLibraryComponentWizardRequest(const VLNV& vlnv);
	// Added: 09.09.2026 — G-Lib Component bulk Export.xlsx request.
	void signalGlobalLibraryRequestExportComponentToExcel(const VLNV& vlnv);
	// Added: 09.09.2026 — G-Lib Component bulk Import from Export.xlsx request.
	void signalGlobalLibraryRequestImportComponentFromExcel(const VLNV& vlnv);
	// Added: 13.09.2026 — G-Lib Component Export to ZIP (Component + used Bus/AbsDef folders).
	void signalGlobalLibraryRequestExportComponentToZip(const VLNV& vlnv);
	// Added: 13.09.2026 — G-Lib empty-space Import from ZIP.
	void signalGlobalLibraryRequestImportFromZip();
	// Added: 13.09.2026 — Copy G-Lib Component into G-Lib (dest VLNV from confirm card).
	void signalGlobalLibraryRequestCopyComponentToGlobalLibrary(const VLNV& srcVlnv);
	// Added: 13.09.2026 — Copy G-Lib Bus into G-Lib (dest VLNV from confirm card).
	void signalGlobalLibraryRequestCopyBusToGlobalLibrary(const VLNV& srcVlnv);
	// Added: 14.09.2026 — Copy all Components/Buses under a G-Lib vendor into Project Library.
	void signalGlobalLibraryRequestCopyVendorToProjectLibrary(const QString& vendor);
	void signalGlobalLibraryRequestNavigateComponentBusInterfacePortMap(
		const VLNV& componentVlnv,
		const QString& busInterfaceName,
		const QString& abstractionVlnv,
		const QString& logicalPortName);
	void signalGlobalLibraryRequestNavigateBusDefinitionAbstraction(
		const VLNV& busDefVlnv,
		const VLNV& absDefVlnv,
		const QString& logicalPortName);

	/////////////////////////////////////////////////////////////////////////////////////////
	//Project
	/////////////////////////////////////////////////////////////////////////////////////////
	// Changed: 04.09.2026 — parentDir: empty uses AMagic/project; otherwise create under parentDir/prjName.
	void signalProjectCreateRun(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, EProjectVersionType eProjectVersionType, const QString& socName, const QString& parentDir);
	// Changed: 04.09.2026 — prjPath is the absolute created project directory for DefaultLocation.
	// Changed: 11.09.2026 — socName for awm.project.json provenance (empty for Ver0 / Python create).
	void signalProjectCreateDone(bool flag, const QString& prjName, const QString& vendor, const QString& version, EProjectVersionType eProjectVersionType, ECpuType cpuType, const QString& prjPath, const QString& socName);
	void signalProjectNewDesignRun(const VLNV& vlnv);
	// Added: 27.10.2026 — Design Wrapper: new Project Design VLNV plus the
	// Project Library Component VLNV to instantiate inside it.
	void signalProjectNewDesignWrapperRun(const VLNV& designVlnv, const VLNV& sourceComponentVlnv);
	void signalProjectNewDesignDone(bool flag, const VLNV& vlnv);
	void signalProjectManualReloadRun();
	void signalProjectManualReloadDone();
	
	// Added: 08.10.2026 — Replaces the three Open XML signals. xmlKind 0 is the
	// component .xml, 1 is name.design.version.xml, 2 is name.designcfg.version.xml.
	// openExternally false opens the internal text editor; true uses the OS default app.
	void signalProjectDesignRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally);
	void signalProjectDesignRequestOpenContainingFolder(const VLNV& vlnv);
	void signalProjectDesignRequestOpenFolder(const QString dirPath);
	// Added: 14.09.2026 — Project Design bulk Export.xlsx (same sheets as G-Lib).
	void signalProjectDesignRequestExportComponentToExcel(const VLNV& vlnv);
	// Added: 14.09.2026 — Project Design bulk Import from Excel (same sheets as G-Lib).
	void signalProjectDesignRequestImportComponentFromExcel(const VLNV& vlnv);
	// Added: 15.09.2026 — Copy Project Design Component (+ Design/DesignCfg) to dest VLNV.
	void signalProjectDesignRequestCopyToDesign(const VLNV& srcVlnv, const VLNV& destVlnv);
	// Added: 17.09.2026 — Delete Project Design Component (+ Design/DesignCfg + folder).
	void signalProjectDesignRequestDeleteThisDesign(const VLNV& vlnv);
	void signalProjectRemove(const QString prjPath);
	
	void signalProjectDesignSimulationBuildAndRunAllTestCase(const VLNV& systemVlnv = VLNV());
	void signalProjectDesignSimulationStop();
	void signalProjectDesignSimulationSyncRemoteProject(const VLNV& systemVlnv = VLNV());
	// Changed: 08.12.2026 — generateVerilog replaces the Legacy flag.
	// Changed: 18.11.2026 — Also carry the selected view, Legacy flag, and request timestamp.
	void signalProjectDesignSimulationMakeTestBench(
		const VLNV& systemVlnv,
		const QString& selectedView,
		bool generateVerilog,
		const QDateTime& dateTime);
	//! Delete the named remote test-bench directories. Added: 20.11.2026
	void signalProjectDesignSimulationDeleteTestBench(const QStringList& testBenchNames);
	
	void signalProjectDesignSimulationTestCaseBuild(const QStringList& testCaseNameList, const VLNV& systemVlnv=VLNV());
	void signalProjectDesignSimulationTestCaseBuildAll(const VLNV& systemVlnv=VLNV());
	void signalProjectDesignSimulationTestCaseBuildCurrent();

	void signalProjectDesignSimulationTestCaseBuildUserEditThisFile(const QString& tcName, const QString& fileName, int lineNo, int columnNo);
	void signalProjectDesignSimulationMakeTestBenchUserEditThisFile(const QString& pathFileName, int lineNo, int columnNo);

	// Changed: 19.11.2026 — Carry the test-bench name chosen in MetroSimRegressionSelectDialog.
	void signalProjectDesignSimulationTestCaseRegression(
		const QStringList& testCaseNameList,
		const QString& testBenchName,
		const VLNV& systemVlnv = VLNV());
	// Changed: 19.11.2026 — Regression All and Regression Current are hidden. Signals stay in source.
	//void signalProjectDesignSimulationTestCaseRegressionAll(const VLNV& systemVlnv=VLNV());
	//void signalProjectDesignSimulationTestCaseRegressionCurrent();
	void signalProjectDesignSimulationBreak();
	// Changed: 08.12.2026 — generateVerilog asks Design to write Verilog beside each
	// component XML before the selected-view list. succeeded is set when the caller
	// passes it; a null pointer only logs.
	// Changed: 18.11.2026 — rtlListPathFileName is the Verilog list file Design writes and logs.
	// Changed: 17.11.2026 — Selected system VLNV, view, and Legacy flag come from
	// Select Design View. This signal no longer opens that card.
	void signalProjectDesignSimulationGenerateVerilogList(
		const VLNV& selectedVlnv,
		const QString& selectedView,
		bool generateVerilog,
		const QString& rtlListPathFileName,
		bool* succeeded);
	// Added: 14.10.2026 — Open simulation/testbench/system_rtl.f.
	// openExternally false opens the internal text editor; true uses OpenLocalFile.
	void signalProjectDesignSimulationRequestOpenVerilogList(bool openExternally);

	void signalProjectDesignVerilogGenerate(const VLNV& vlnv);
	// Added: 14.10.2026 — Open the generated Verilog for a Project Design VLNV.
	// openExternally false opens the internal text editor; true uses OpenLocalFile.
	void signalProjectDesignRequestOpenVerilog(const VLNV& vlnv, bool openExternally);

	//Synthesis
	void signalProjectDesignSynthesisAnalyze();
	void signalProjectDesignSynthesisElaborate();
	void signalProjectDesignSynthesisCompile();
	void signalProjectDesignSynthesisBreak();
	// Changed: 15.12.2026 — Renamed from signalProjectDesignSynthesis_make_syn; chip VLNV and view after Select Design View.
	void signalProjectDesignSynthesisMakeSyn(VLNV const& chipVlnv, QString const& selectedView);
	// Changed: 15.12.2026 — Renamed from signalProjectDesignSynthesis_generate_syn_list_f; chip VLNV and view after Select Design View.
	void signalProjectDesignSynthesisGenerateVerilogList(VLNV const& chipVlnv, QString const& selectedView);
	void signalProjectDesignSynthesisFileSync();
	// Added: 13.09.2026 — Synthesis menu Generate SDC.
	void signalProjectDesignSynthesis_GenerateSdc();
	// Changed: 15.12.2026 — Pass chip VLNV and view chosen in Select Design View for Synthesis / SDC.
	//! Synthesis / make all. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeAll(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make sdc_prep. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeSdcPrep(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make sdc_audit. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeSdcAudit(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make sdc_lift. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeSdcLift(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make sdc_all. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeSdcAll(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make vc_sdc. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeVcSdc(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make sta. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeSta(VLNV const& chipVlnv, QString const& selectedView);
	//! Synthesis / make only / make vc_static. Added: 15.12.2026
	void signalProjectDesignSynthesisMakeVcStatic(VLNV const& chipVlnv, QString const& selectedView);

	void signalProjectLibraryRequestOpenVlnv(const VLNV& vlnv);
	/*!
	 * Expand and select a Project Library VLNV after a successful copy.
	 * Added: 18.12.2026
	 *
	 * Already expanded branches stay expanded. The version leaf becomes the
	 * current row.
	 *
	 * @param [in] vlnv Destination VLNV written by Copy this VLNV.
	 */
	void signalProjectLibraryRequestRevealVlnv(const VLNV& vlnv);
	// Added: 08.10.2026 — Replaces Open XML and Open AbsDef. xmlKind 0 is the
	// handler document. xmlKind 1 is name.absDef.version.xml, or name_rtl.xml
	// when that file exists. openExternally false uses the internal editor.
	void signalProjectLibraryRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally);
	void signalProjectLibraryRequestOpenContainingFolder(const VLNV& vlnv);
	void signalProjectLibraryRequestOpenFolder(const QString dirPath);
	// Changed: 05.11.2026 — Replaced by the three typed Project Library copy signals.
	/*!
	 * Copy a Project Library Component to a new VLNV.
	 * Added: 05.11.2026
	 *
	 * The source stays. Existing Design and library references are not rewritten.
	 *
	 * @param [in] srcVlnv Original Component VLNV.
	 * @param [in] destVlnv New Component VLNV.
	 */
	void signalProjectLibraryRequestCopyComponentVLNV(const VLNV& srcVlnv, const VLNV& destVlnv);
	/*!
	 * Copy a Project Library Bus Definition and its Abstraction Definitions.
	 * Added: 05.11.2026
	 *
	 * @param [in] srcVlnv Original Bus Definition VLNV.
	 * @param [in] destVlnv New Bus Definition VLNV.
	 */
	void signalProjectLibraryRequestCopyBusDefinitionVLNV(const VLNV& srcVlnv, const VLNV& destVlnv);
	/*!
	 * Copy a Project Library Abstraction Definition. busType stays the original Bus.
	 * Added: 05.11.2026
	 *
	 * @param [in] srcVlnv Original Abstraction Definition VLNV.
	 * @param [in] destVlnv New Abstraction Definition VLNV.
	 */
	void signalProjectLibraryRequestCopyAbstractionDefinitionVLNV(const VLNV& srcVlnv, const VLNV& destVlnv);
	void signalProjectLibraryRequestDeleteLibrary(const VLNV& srcVlnv);
	// Added: 31.08.2026 — Project Library VLNV rename request (Bus handler later).
	// Changed: 05.11.2026 — Removed unused signalProjectLibraryRequestChangeVLNV.
	// Added: 31.08.2026 — Project Library Component VLNV change only (not Bus).
	// Changed: 05.11.2026 — Renamed to signalProjectLibraryRequestRenameComponentVLNV.
	//          updateProjectDesign rewrites Project Design componentRef. Project Library designs stay on.
	void signalProjectLibraryRequestRenameComponentVLNV(
		const VLNV& srcVlnv, const VLNV& destVlnv, bool updateProjectDesign);
	/*!
	 * Rename a Project Library Bus Definition.
	 * Added: 05.11.2026
	 *
	 * Design flags only gate Design scans. extends, busType, and Component busType
	 * are always updated by the Behavior.
	 *
	 * @param [in] srcVlnv Current Bus Definition VLNV.
	 * @param [in] destVlnv New Bus Definition VLNV.
	 * @param [in] updateProjectDesign Scan Project Design when true.
	 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
	 */
	void signalProjectLibraryRequestRenameBusDefinitionVLNV(
		const VLNV& srcVlnv,
		const VLNV& destVlnv,
		bool updateProjectDesign,
		bool updateProjectLibraryDesign);
	/*!
	 * Rename a Project Library Abstraction Definition.
	 * Added: 05.11.2026
	 *
	 * @param [in] srcVlnv Current Abstraction Definition VLNV.
	 * @param [in] destVlnv New Abstraction Definition VLNV.
	 * @param [in] updateProjectDesign Scan Project Design when true.
	 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
	 */
	void signalProjectLibraryRequestRenameAbstractionDefinitionVLNV(
		const VLNV& srcVlnv,
		const VLNV& destVlnv,
		bool updateProjectDesign,
		bool updateProjectLibraryDesign);
	// Added: 01.09.2026 — Copy Global Component into Project Library (src + dest VLNV).
	// Changed: 11.09.2026 — copyInternalBuses copies Component-referenced BusDefs+AbsDefs.
	void signalProjectLibraryRequestCopyComponentFromGlobalLibrary(
		const VLNV& srcVlnv, const VLNV& destVlnv, bool copyInternalBuses);
	// Added: 01.09.2026 — Copy Global Bus into Project Library (src + dest VLNV).
	void signalProjectLibraryRequestCopyBusFromGlobalLibrary(const VLNV& srcVlnv, const VLNV& destVlnv);
	// Added: 24.08.2026 — Log double-click navigate to PrjLib Component PortMap (mirrors Global).
	void signalProjectLibraryRequestNavigateComponentBusInterfacePortMap(
		const VLNV& componentVlnv,
		const QString& busInterfaceName,
		const QString& abstractionVlnv,
		const QString& logicalPortName);
	/*!
	 * Open a Project Design component bus-interface port map from a validator log.
	 * Added: 04.11.2026
	 *
	 * Double-click on Port Map and Abstraction Type logs tagged Project Design
	 * uses this path. The editor is ComponentEditorByProjectDesign.
	 *
	 * @param [in] componentVlnv Component VLNV from the log, or invalid when unknown.
	 * @param [in] busInterfaceName Bus interface name.
	 * @param [in] abstractionVlnv Abstraction definition text from the log.
	 * @param [in] logicalPortName Logical port row to focus.
	 */
	void signalProjectDesignRequestNavigateComponentBusInterfacePortMap(
		const VLNV& componentVlnv,
		const QString& busInterfaceName,
		const QString& abstractionVlnv,
		const QString& logicalPortName);
	// Added: 22.10.2026 — Project Library Component bulk Export.xlsx request.
	void signalProjectLibraryRequestExportComponentToExcel(const VLNV& vlnv);
	// Added: 22.10.2026 — Project Library Component bulk Import from a selected .xlsx.
	void signalProjectLibraryRequestImportComponentFromExcel(const VLNV& vlnv);

	// Added: 25.08.2026 — Project > New IO/IP create requests (Project Library only).
	void signalProjectLibraryNewBusAddRequest(const VLNV& vlnv);
	/*!
	 * Create a Project Library Abstraction Definition for an existing Bus.
	 * Added: 18.10.2026
	 *
	 * The AbsDef is stored under its own VLNV path, not in the Bus folder.
	 *
	 * @param [in] busVlnv Existing BUSDEFINITION in the Project Library.
	 * @param [in] absVlnv New ABSTRACTIONDEFINITION VLNV.
	 */
	void signalProjectLibraryNewBusAbsDefAddRequest(const VLNV& busVlnv, const VLNV& absVlnv);
	void signalProjectLibraryNewComponentAddRequest(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier,
		AL_IPXACTModels::KactusAttribute::Firmness firmness,
		QVector<AL_IPXACTModels::TagData> tags,
		VLNV const& vlnv,
		QString const& directory);
	/*!
	 * Open Component Wizard for an existing Project Library component.
	 * Added: 01.10.2026
	 *
	 * @param [in] vlnv Component VLNV that must exist in the Project Library.
	 */
	void signalProjectLibraryComponentWizardRequest(const VLNV& vlnv);

	void signalProjectFileRequestRevealTestCase(const QString& tcName);
	// Added: 13.09.2026 — Reveal an absolute path under the project in Prj-File tree.
	void signalProjectFileRequestRevealPath(const QString& absolutePathUnderProject);

	/////////////////////////////////////////////////////////////////////////////////////////
	//Windows
	/////////////////////////////////////////////////////////////////////////////////////////
	void signalWindowActivateProjectDesignTab();
	void signalWindowActivateProjectLibraryTab();
	void signalWindowActivateProjectFileTab();
	void signalWindowActivateGlobalLibraryTab();
	
	//Global Library
	void signalWindowDialogGlobalLibraryNewIO();
	void signalWindowDialogGlobalLibraryNewIP();
	void signalWindowDialogGlobalLibrarySetting();
	
	
	//Project
	void signalWindowDialogProjectNewProject();
	void signalWindowDialogProjectNewIO();
	void signalWindowDialogProjectNewIP();
	void signalWindowDialogProjectNewDesign(VLNV vlnv);
	// Changed: 27.10.2026 — Carry the Project Library Component VLNV. An empty
	// VLNV leaves the left column blank and editable (main menu).
	// Added: 27.10.2026 — Project > New > Design Wrapper Metro dialog.
	void signalWindowDialogProjectNewDesignWrapper(const VLNV& sourceComponentVlnv);
	// Added: 18.10.2026 — Project > New > BusAbsDef Metro dialog.
	void signalWindowDialogProjectNewBusAbsDef();
	void signalWindowDialogProjectOpen();
	void signalWindowDialogProjectClose();
	void signalWindowDialogProjectImport();
	void signalWindowDialogProjectExport();
	void signalWindowDialogProjectSetting();
	void signalWindowDialogProjectRemove();
	void signalWindowDialogProjectFpga();
	void signalWindowDialogProjectSynthesis();
	void signalWindowDialogProjectLibraryCopy(const VLNV& vlnv);
	void signalWindowDialogProjectLibraryDelete(const VLNV& vlnv);
	// Added: 31.08.2026 — Open Metro Change VLNV dialog (Project Design / Library / Global).
	// Changed: 31.08.2026 — Drop candidate lists; dialog reads the source handler.
	void signalWindowDialogChangeVLNV(const VLNV& currentVlnv, EVlnvTreeSource source);
	// Added: 01.09.2026 — Confirm copy Global Component to Project Library.
	void signalWindowDialogCopyGLibComponentToPrjLib(const VLNV& srcVlnv);
	// Added: 01.09.2026 — Confirm copy Global Bus to Project Library.
	void signalWindowDialogCopyGLibBusToPrjLib(const VLNV& srcVlnv);
	// Added: 15.09.2026 — Host MetroCopyPrjDesignDialog for Project Design Copy to Design.
	void signalWindowDialogCopyToDesign(const VLNV& srcVlnv);
	
	//System
	void signalWindowDialogSystemPreference();
	//! Open the File Types settings dialog (settings file_types -gui). Added: 05.10.2026
	void signalWindowDialogSettingsFileTypes();
	//! Open the full Settings dialog (settings all -gui). Added: 05.10.2026
	void signalWindowDialogSettingsAll();
	void signalWindowDialogSystemHelp();
	void signalWindowDialogHelpAbout();
	//! Help / User Manual — open HTTP user-manual in default browser. Added: 22.09.2026
	void signalWindowDialogHelpUserManual();
	//! Close open tabs then run App Manual Reload (Busy until Project ManualReloadDone). Added: 09.09.2026
	void signalWindowFileManualReload();
	void signalWindowFileSaveCurrent();
	void signalWindowFileSaveAll();
	void signalWindowFileSaveAs();
	void signalWindowTextEditorGotoLine(int lineNum);
	//! Open or activate the Welcome tab. Added: 18.09.2026
	void signalWindowViewShowWelcomeScreen();
	//! Close every design tab including Welcome. Added: 18.09.2026
	void signalWindowViewCloseAllTabs();
	//! Create the bottom Designer Shell dock when it is not already open. Added: 07.11.2026
	void signalWindowViewShowDesignerShell();
	//! Create the bottom Log Window dock when it is not already open. Added: 07.11.2026
	void signalWindowViewShowLogWindow();

	//Simulation
	void signalWindowDialogSimulationTestCaseBuildSelect(const VLNV& vlnv=VLNV());
	void signalWindowDialogSimulationTestCaseRegressionSelect(const VLNV& vlnv = VLNV());
	//! Open Select Design View, then write system_rtl.f. Added: 17.11.2026
	//! isOnlyGenSystemF true writes the list only. False also starts Make TestBench.
	//! Cancel emits neither follow-up signal.
	void signalWindowDialogSimulationMakeTestBenchSelectVlnvAndView(bool isOnlyGenSystemF);
	//! Open the Make TestBench option card. Added: 20.11.2026
	void signalWindowDialogSimulationMakeTestBenchOption();
	//! Open the SDC port-map card for one Interface Editor row. Added: 10.12.2026
	//! componentInstance is the design ipxact:componentInstance, or null for a hierarchical endpoint.
	//! logicalPort and physicalPort are the Port maps cell strings, including [left..right].
	//! Changed: 10.12.2026 — design is the diagram design that owns the clicked endpoint.
	void signalWindowDialogSdcPortMap(
		AL_IPXACTModels::ComponentInstance* componentInstance,
		QString const& logicalPort,
		QString const& physicalPort,
		QSharedPointer<AL_IPXACTModels::Design> const& design);
	//! Open the chip design-view card and write the top CLK_IN_INFO SDC. Added: 10.12.2026
	void signalWindowDialogSdcGenerateTop();
	// Added: 15.12.2026 — Open Select Design View for Synthesis, then emit the matching make signal.
	void signalWindowDialogSynthesisMakeSyn();
	void signalWindowDialogSynthesisMakeAll();
	void signalWindowDialogSynthesisMakeVcSdc();
	void signalWindowDialogSynthesisMakeSta();
	void signalWindowDialogSynthesisMakeVcStatic();
	//! Open Select Design View for Synthesis, then generate the Verilog list. Added: 15.12.2026
	void signalWindowDialogSynthesisGenerateVerilogList();
	// Added: 15.12.2026 — Open Select Design View for SDC, then emit the matching make signal.
	void signalWindowDialogSynthesisMakeSdcPrep();
	void signalWindowDialogSynthesisMakeSdcAudit();
	void signalWindowDialogSynthesisMakeSdcLift();
	void signalWindowDialogSynthesisMakeSdcAll();
	//! Open the test-bench select card to delete remote benches. Added: 20.11.2026
	void signalWindowDialogSimulationDeleteTestBench();
	//! Queue changed files in one simulation repository. Added: 20.11.2026
	void signalSimulationFileSync(ESimulationFileSyncRepo repo);
	//! Mark every inventoried file in one repository, then queue them. Added: 20.11.2026
	void signalSimulationFileSyncForce(ESimulationFileSyncRepo repo);
	//! Queue implementation files that already need sync. Added: 23.11.2026
	void signalSynthesisFileSync();
	//! Mark every inventoried implementation file, then queue them. Added: 23.11.2026
	void signalSynthesisFileSyncForce();
	//! Queue flow files that already need sync. Added: 14.12.2026
	void signalSynthesisFileSyncFlow();
	//! Mark every inventoried flow file, then queue them. Added: 14.12.2026
	void signalSynthesisFileSyncForceFlow();
	

	//Message Box
	void signalWindowsMessageBoxPopUpInfo(const QString& title, const QString& message);
	void signalWindowsMessageBoxPopUpError(const QString& title, const QString& message);
	void signalWindowsMessageBoxPopUpWarning(const QString& title, const QString& message);

	// Added: 04.09.2026 — MainWindow hosts a single MetroBusyDialog; any caller may Show/Hide.
	void signalWindowBusyDialogShow(const QString& title, const QString& message);
	void signalWindowBusyDialogHide();

	//DesignTab/DrawingBoard
	void signalWindowsDesignTabDragAndDropFinished(QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos);
	void signalWindowsDesignTabMoveCompleted(QTabWidget* sourceTabWidget, int tabIndex, QTabWidget* destTabWidget);
	// Changed: 15.10.2026 — isSenderMainWindow is true when the main DrawingBoard changed the tab.
	// Tear-off hosts pass false so inactive main-window docks can repaint immediately.
	void signalWindowsDesignTabDocumentChanged(QWidget* doc, bool isSenderMainWindow);
	//! A tab document was saved. Every DrawingBoard refreshes its related tabs. Added: 15.10.2026
	void signalWindowsTabDocumentSaved(QWidget* document);
	//! Close TabDocuments whose identifying VLNV is in the list (primary + detached). Added: 10.09.2026
	void signalWindowsCloseDesignTabsByVlnv(const QList<VLNV>& vlnvList);

	//////////////////////////////////////////////////////
	//UI

	//ComponentEditor/Port/WirePort
	void signalComponentEditorPortWireFilterStringSent(QString filterString);
	void signalComponentEditorPortWireModelUpdate();
	void signalComponentEditorPortWireModelCopyAndPasteThesePorts(const QStringList& portNames);

	//ComponentEditor/BusInterfaces
	void signalComponentEditorBusInterfacesFilterStringSent(QString filterString);
	void signalComponentEditorBusInterfacesModelUpdate();
	void signalComponentEditorBusInterfacesModelCopyAndPasteTheseBuses(const QStringList& bustNames);

};