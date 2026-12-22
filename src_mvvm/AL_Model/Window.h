#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>
#include <UI/SplashScreen.h>
#include <UI/ProjectImporter.h>
#include <UI/ProjectExporter.h>

namespace AL_IPXACTModels
{
class ComponentInstance;
class Design;
}

namespace AL_Model
{
	class AL_MODEL_EXPORT Window : public AL_Interface::ModelWindow
	{
		Q_OBJECT

	private:
		QString _VersionStr;
		QMainWindow* _pMainWindow;
		AL_UI::DrawingBoard* _ActiveDesignTab;
		QSharedPointer<AL_Interface::ModelGlobalLibrary> _ModelGlobalLibrary;
		QSharedPointer<AL_Interface::ModelProject> _ModelProject;
		//! Reused so Concurrent Project Import can outlive the menu slot. Added: 14.09.2026
		QScopedPointer<AL_UI::ProjectImporter> _ProjectImporter;
		//! Reused so Concurrent Project Export can outlive the menu slot. Added: 14.09.2026
		QScopedPointer<AL_UI::ProjectExporter> _ProjectExporter;
		
	public:
		Window(QMainWindow* pMainWindow,
			AL_UI::DrawingBoard* designTab,
			QSharedPointer<AL_Interface::ModelGlobalLibrary> modelGlobalLibrary,
			QSharedPointer<AL_Interface::ModelProject> modelProject
			);

		virtual AL_UI::DrawingBoard* ActiveDesignTab() override;
		virtual void SetActiveDesignTab(AL_UI::DrawingBoard* designTab) override;

	private:
		QString GetWindowTitleString();
	
	private slots:
		void slotWindowDialogGlobalLibraryNewBus();
		// Changed: 31.08.2026 — MetroNewIPDialog::Exec with ELibraryTarget::Global.
		void slotWindowDialogGlobalLibraryNewIP();
		void slotWindowDialogGlobalLibrarySetting();
		
		void slotWindowDialogProjectNewProject();
		// Changed: 25.08.2026 — Opens NewIODialog with ELibraryTarget::Project.
		void slotWindowDialogProjectNewIO();
		// Changed: 31.08.2026 — MetroNewIPDialog::Exec with ELibraryTarget::Project.
		// Changed: 31.08.2026 — Opens MetroNewIPDialog (Project Library).
		// Changed: 25.08.2026 — Opens NewIPDialog with ELibraryTarget::Project.
		void slotWindowDialogProjectNewIP();
		/*!
		 * Open MetroNewBusAbsDefDialog when a project is open.
		 * Added: 18.10.2026
		 */
		void slotWindowDialogProjectNewBusAbsDef();
		// Changed: 17.09.2026 — MetroNewDesignDialog::Exec (New IP style Metro card).
		void slotWindowDialogProjectNewDesign(VLNV vlnv);
		/*!
		 * Open MetroNewDesignWrapperDialog.
		 * Added: 27.10.2026
		 * Changed: 27.10.2026 — Pass the Project Library Component VLNV into Exec.
		 * An empty VLNV leaves the left column editable.
		 *
		 * @param [in] sourceComponentVlnv Project Library Component to prefill, or empty.
		 */
		void slotWindowDialogProjectNewDesignWrapper(VLNV const& sourceComponentVlnv);
		void slotWindowDialogProjectRemove();
		void slotWindowDialogProjectOpen();
		void slotWindowDialogProjectClose();
		// Changed: 14.09.2026 — Keep importer alive for Concurrent ZIP unpack.
		// Changed: 15.09.2026 — Close-then-Open only after successful unpack.
		void slotWindowDialogProjectImport();
		// Changed: 14.09.2026 — Keep exporter alive for Concurrent ZIP pack.
		void slotWindowDialogProjectExport();
		/*!
		 * Close open documents, set imported project path, Busy, then Manual Reload.
		 * Added: 15.09.2026
		 */
		void slotProjectImportReadyToOpen(QString const& projectPath);
		void slotWindowDialogProjectSetting();
		void slotWindowDialogProjectFpga();
		void slotWindowDialogProjectSynthesis();


		void slotWindowDialogSystemPreference();
		/*!
		 * Open the File Types settings dialog.
		 * Added: 05.10.2026
		 */
		void slotWindowDialogSettingsFileTypes();
		// Changed: 05.10.2026 — Dialog and applySettings live in this slot.
		/*!
		 * Open the full Settings dialog (settings all -gui).
		 * Added: 05.10.2026
		 *
		 * OK writes every settings page and applies them to the registered DrawingBoard.
		 */
		void slotWindowDialogSettingsAll();
		void slotWindowDialogSystemHelp();
		void slotWindowDialogHelpAbout();
		/*!
		 * Open HTTP user-manual in the default browser (Help / User Manual).
		 * Added: 22.09.2026
		 *
		 * No-op on Linux builds; menu is disabled there.
		 */
		void slotWindowDialogHelpUserManual();
		/*!
		 * Close all open design tabs, then show Busy and emit App Manual Reload.
		 * Added: 09.09.2026
		 *
		 * Dirty-document Cancel aborts without Busy or reload (same as Project Open).
		 */
		void slotWindowFileManualReload();
		// Changed: 14.10.2026 — Saves the active window's DrawingBoard, including a tear-off host.
		void slotWindowFileSaveCurrentDesign();
		// Changed: 14.10.2026 — Saves every open DrawingBoard, including tear-off hosts.
		void slotWindowFileSaveAll();
		// Changed: 14.10.2026 — Save As uses the active window's DrawingBoard.
		void slotWindowFileSaveAs();

		void slotAwmPropCurrentProjectChanged(const QString& prjPath);

		//message Box
		void slotWindowsMessageBoxPopUpInfo(const QString& title, const QString& message);
		void slotWindowsMessageBoxPopUpError(const QString& title, const QString& message);
		void slotWindowsMessageBoxPopUpWarning(const QString& title, const QString& message);

		//TextEditor
		void slotOpenTextEditor(QString filePath, int lineNo, int columnNo);
		void slotTextEditorGotoLine(int lineNum);

		/*!
		 * Open a Project Design component editor tab.
		 * Added: 12.10.2026
		 *
		 * SSOT for every project-design Open Component path (HW Design, design tree,
		 * ProjectDesignHandler::onEditItem). Activates an existing tab when the VLNV
		 * is already open. Creates ComponentEditorByProjectDesign otherwise.
		 *
		 * @param [in] vlnv Component VLNV owned by ProjectDesignHandler.
		 */
		void slotOpenComponent_ProjectDesign(const VLNV& vlnv);

		/*!
		 * Open a Project Library component editor tab.
		 * Added: 12.10.2026
		 *
		 * SSOT for every project-library Open Component path (HW Design, library tree,
		 * ProjectLibraryHandler::onEditItem, Port Map navigate). Activates an existing
		 * tab when the VLNV is already open. Creates ComponentEditorEx otherwise.
		 *
		 * @param [in] vlnv Component VLNV owned by ProjectLibraryHandler.
		 */
		void slotOpenComponent_ProjectLibrary(const VLNV& vlnv);

		/*!
		 * Open a Global Library component editor tab.
		 * Added: 12.10.2026
		 *
		 * SSOT for Global Library Open Component (tree, HW Design, Port Map).
		 * Activates an existing tab when the VLNV is already open. Creates
		 * ComponentEditor otherwise. Missing VLNVs return without a log.
		 *
		 * @param [in] vlnv Component VLNV owned by GlobalLibraryHandler.
		 */
		void slotOpenComponent_GlobalLibrary(const VLNV& vlnv);

		/*!
		 * Open a Global Library component and show a Bus Interface Port Map.
		 * Added: 12.10.2026
		 *
		 * Primary board first, then a detached host, then open the component and
		 * navigate on the next event-loop turn. An invalid VLNV scans open editors.
		 */
		void slotGlobalLibraryRequestNavigateComponentBusInterfacePortMap(
			const VLNV& componentVlnv,
			const QString& busInterfaceName,
			const QString& abstractionVlnv,
			const QString& logicalPortName);

		/*!
		 * Open the Metro TestCase Select card and emit the build signal.
		 * Added: 16.11.2026
		 *
		 * Moved from MainWindow. Checked names start a test-case build for vlnv.
		 *
		 * @param [in] vlnv Simulation design VLNV. Empty when the menu has no design.
		 */
		void slotWindowDialogCompileTestCaseSelect(const VLNV& vlnv);

		// Changed: 19.11.2026 — Open MetroSimRegressionSelectDialog and pass the
		// selected test-bench name on the regression signal.
		/*!
		 * Open the Metro Simulation Regression select card and emit the regression signal.
		 * Added: 16.11.2026
		 *
		 * Moved from MainWindow. The selected test bench and checked test-case names
		 * start a test-case regression for vlnv.
		 *
		 * @param [in] vlnv Simulation design VLNV. Empty when the menu has no design.
		 */
		void slotWindowDialogSimulationTestCaseRegressionSelect(const VLNV& vlnv);

		/*!
		 * Open Select Design View, then write system_rtl.f and optionally Make TestBench.
		 * Added: 17.11.2026
		 *
		 * Cancel, and the no-project error card inside SelectDesignViewSystem, emit
		 * nothing. isOnlyGenSystemF true writes the list only.
		 *
		 * @param [in] isOnlyGenSystemF True skips signalProjectDesignSimulationMakeTestBench.
		 */
		void slotWindowDialogSimulationMakeTestBenchSelectVlnvAndView(bool isOnlyGenSystemF);

		/*!
		 * Open the Make TestBench option card.
		 * Added: 20.11.2026
		 *
		 * OK stores the four Windows file-sync flags. Cancel leaves them unchanged.
		 */
		void slotWindowDialogSimulationMakeTestBenchOption();

		// Changed: 10.12.2026 — Take the diagram design. Do not search the handler.
		/*!
		 * Open the SDC port-map card for the clicked Interface Editor row.
		 * Added: 10.12.2026
		 *
		 * componentInstance is the design ipxact:componentInstance, or null.
		 * The card logs enabled fields on OK. This slot does not write XML.
		 *
		 * @param [in] componentInstance Design component instance, or null.
		 * @param [in] logicalPort Logical name cell text, including a range.
		 * @param [in] physicalPort Physical name cell text, including a range.
		 * @param [in] design Diagram design that owns the clicked endpoint.
		 */
		void slotWindowDialogSdcPortMap(
			AL_IPXACTModels::ComponentInstance* componentInstance,
			QString const& logicalPort,
			QString const& physicalPort,
			QSharedPointer<AL_IPXACTModels::Design> const& design);

		/*!
		 * Open the chip design-view card and write the top CLK_IN_INFO SDC.
		 * Added: 10.12.2026
		 *
		 * Cancel returns without writing. The design XML and the Design tab
		 * asterisk are left unchanged.
		 */
		void slotWindowDialogSdcGenerateTop();

		/*!
		 * Open Select Design View for Synthesis, then emit make syn.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeSyn();
		/*!
		 * Open Select Design View for Synthesis, then emit Generate Verilog List.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisGenerateVerilogList();
		/*!
		 * Open Select Design View for Synthesis, then emit make all.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeAll();
		/*!
		 * Open Select Design View for Synthesis, then emit make vc_sdc.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeVcSdc();
		/*!
		 * Open Select Design View for Synthesis, then emit make sta.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeSta();
		/*!
		 * Open Select Design View for Synthesis, then emit make vc_static.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeVcStatic();
		/*!
		 * Open Select Design View for SDC, then emit make sdc_prep.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeSdcPrep();
		/*!
		 * Open Select Design View for SDC, then emit make sdc_audit.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeSdcAudit();
		/*!
		 * Open Select Design View for SDC, then emit make sdc_lift.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeSdcLift();
		/*!
		 * Open Select Design View for SDC, then emit make sdc_all.
		 * Added: 15.12.2026
		 */
		void slotWindowDialogSynthesisMakeSdcAll();

		/*!
		 * Open the test-bench select card and emit the delete signal.
		 * Added: 20.11.2026
		 *
		 * The card title is "Select Delete TestBench". Cancel emits nothing.
		 * OK emits the checked names.
		 */
		void slotWindowDialogSimulationDeleteTestBench();
	};
}
