#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/ModelSet.h>
#include <AL_Interface/Behavior.h>

class MetroProgressController;

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			class Design : public QObject
			{
				Q_OBJECT

			private:
				QSharedPointer<ModelSet> _ModelSet;
				QScopedPointer<QFutureWatcher<void>> _reloadWatcherDesign;
				//! Watcher for bulk Component Excel export/import (Concurrent). Added: 14.09.2026
				QScopedPointer<QFutureWatcher<AL_Interface::ComponentExcelExportResult>> _ExportExcelWatcher;
				//! True while Export/Import Excel I/O is running (blocks re-entry). Added: 14.09.2026
				bool _ExportExcelInProgress;
				//! Progress controller for the active Excel I/O (GUI thread). Added: 14.09.2026
				MetroProgressController* _ExportExcelProgress;
				//! VLNV of the component being exported/imported (success message). Added: 14.09.2026
				VLNV _ExportExcelVlnv;
				//! True when the active Excel I/O is Import (success/error titles). Added: 14.09.2026
				bool _ExcelIOIsImport;
				//! Project Design Excel Behavior (handler-bound). Added: 14.09.2026
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignExcel> _BehaviorExcel;
				//! Watcher for Copy to Design (Concurrent). Added: 15.09.2026
				QScopedPointer<QFutureWatcher<AL_Interface::CopyToDesignResult>> _CopyToDesignWatcher;
				//! True while Copy to Design is running (blocks re-entry). Added: 15.09.2026
				bool _CopyToDesignInProgress;
				//! Project Design Copy Behavior (handler-bound). Added: 15.09.2026
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignCopy> _BehaviorCopyToDesign;
				//! Watcher for New Design (Concurrent). Added: 17.09.2026
				QScopedPointer<QFutureWatcher<AL_Interface::NewDesignResult>> _NewDesignWatcher;
				//! True while New Design is running (blocks re-entry). Added: 17.09.2026
				bool _NewDesignInProgress;
				//! True when the active New Design run is Design Wrapper. Added: 27.10.2026
				bool _NewDesignIsWrapper;
				//! Project Design New Design Behavior (handler-bound). Added: 17.09.2026
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignNew> _BehaviorNewDesign;
				//! Watcher for Delete this Design (Concurrent). Added: 17.09.2026
				QScopedPointer<QFutureWatcher<AL_Interface::DeleteDesignResult>> _DeleteDesignWatcher;
				//! True while Delete this Design is running (blocks re-entry). Added: 17.09.2026
				bool _DeleteDesignInProgress;
				//! Project Design Delete Behavior (handler-bound). Added: 17.09.2026
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDelete> _BehaviorDeleteDesign;

			public:
				explicit Design(QSharedPointer<ModelSet> modelSet, QObject* parent);

			private:
				/*!
				 * Absolute path of the component, design, or design-configuration XML.
				 * Added: 08.10.2026
				 *
				 * xmlKind 0 is the component file from the handler. xmlKind 1 is
				 * name.design.version.xml in that folder. xmlKind 2 is
				 * name.designcfg.version.xml. Empty when xmlKind is not 0, 1, or 2.
				 *
				 * @param [in] vlnv Component VLNV present in the project design handler.
				 * @param [in] xmlKind 0 component, 1 design, 2 design configuration.
				 * @return Absolute XML path, or empty when xmlKind is unknown.
				 */
				QString ProjectDesignXmlPath(VLNV const& vlnv, int xmlKind) const;
				// Changed: 23.10.2026 — subplat0 and subplat1 use library_vlnvName.v.
				/*!
				 * Absolute path of the generated top-module Verilog for a design VLNV.
				 * Added: 14.10.2026
				 *
				 * Directory is Default_awm::designs_vlnv. The file name is the Verilog
				 * view's component-instantiation module name, or the VLNV name when
				 * that module name is empty, plus ".v". subplat0 and subplat1 use
				 * library_vlnvName instead. View choice matches
				 * ViewSelection with an empty last view name: the first Verilog-language
				 * instantiation in view-name order, otherwise the first view.
				 * Empty when the VLNV is not in the project design handler.
				 *
				 * @param [in] vlnv Component VLNV from the design tree.
				 * @return Absolute .v path, or empty when the VLNV is unknown.
				 */
				QString ProjectDesignVerilogPath(VLNV const& vlnv) const;

			private slots:
				/*!
				 * Open the Project Design XML in the internal editor or the OS default app.
				 * Added: 08.10.2026
				 *
				 * @param [in] vlnv Component VLNV from the design tree.
				 * @param [in] xmlKind 0 component, 1 design, 2 design configuration.
				 * @param [in] openExternally True opens with AL_Comm::Utils::OpenLocalFile.
				 */
				void slotProjectDesignRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally);
				/*!
				 * Open the generated Verilog in the internal editor or the OS default app.
				 * Added: 14.10.2026
				 *
				 * Missing files use signalWindowsMessageBoxPopUpError. openExternally
				 * false emits signalOpenTextEditor. True calls AL_Comm::Utils::OpenLocalFile.
				 *
				 * @param [in] vlnv Component VLNV from the design tree.
				 * @param [in] openExternally True opens with AL_Comm::Utils::OpenLocalFile.
				 */
				void slotProjectDesignRequestOpenVerilog(const VLNV& vlnv, bool openExternally);
				void slotProjectDesignRequestOpenContainingFolder(const VLNV& vlnv);
				void slotRequestOpenFolder(const QString dirPath);
				void slotProjectDesignVerilogGenerate(const VLNV& vlnv);
				// Changed: 08.12.2026 — generateVerilog writes each design component beside its XML.
				// succeeded is set only when the selected-view list is written.
				// Changed: 18.11.2026 — rtlListPathFileName is also the file both writers create.
				// Changed: 18.11.2026 — rtlListPathFileName is the Verilog list path used in the log lines.
				// Changed: 17.11.2026 — Selection is passed in. This slot no longer opens the card.
				/*!
				 * Write simulation system_rtl.f from the Select Design View result.
				 *
				 * @param [in] selectedVlnv System component chosen in Select Design View.
				 * @param [in] selectedView View name chosen in Select Design View.
				 * @param [in] generateVerilog True generates Verilog for design components under the view.
				 * @param [in] rtlListPathFileName Output Verilog list path. Also written into the log lines.
				 * @param [out] succeeded Set false on failure and true after the list is written. May be null.
				 */
				void slotProjectDesignSimulationGenerateVerilogList(
					const VLNV& selectedVlnv,
					const QString& selectedView,
					bool generateVerilog,
					const QString& rtlListPathFileName,
					bool* succeeded);
				/*!
				 * Open simulation/testbench/system_rtl.f in the editor or the OS app.
				 * Added: 14.10.2026
				 *
				 * Missing files use signalWindowsMessageBoxPopUpError. openExternally
				 * false emits signalOpenTextEditor. True calls AL_Comm::Utils::OpenLocalFile.
				 *
				 * @param [in] openExternally True opens with AL_Comm::Utils::OpenLocalFile.
				 */
				void slotProjectDesignSimulationRequestOpenVerilogList(bool openExternally);
				/*!
				 * Show Progress and run Project Design Component Excel export on Concurrent.
				 * Added: 14.09.2026
				 */
				void slotProjectDesignRequestExportComponentToExcel(const VLNV& vlnv);
				/*!
				 * Warn, pick .xlsx, then Progress + Concurrent Project Design Excel import.
				 * Added: 14.09.2026
				 */
				void slotProjectDesignRequestImportComponentFromExcel(const VLNV& vlnv);
				/*!
				 * Close Progress and show Export/Import result on the GUI thread.
				 * Added: 14.09.2026
				 */
				void slotExportExcelFinished();
				/*!
				 * Rebuild open HW-Design tabs whose document VLNV matches the imported component.
				 * Added: 18.09.2026
				 *
				 * @param [in] componentVlnv Component VLNV used for Excel Import.
				 */
				void RefreshOpenDesignTabsForComponent(VLNV const& componentVlnv);
				/*!
				 * Busy + Concurrent Copy to Design for src/dest Component VLNVs.
				 * Added: 15.09.2026
				 */
				void slotProjectDesignRequestCopyToDesign(const VLNV& srcVlnv, const VLNV& destVlnv);
				/*!
				 * Hide Busy and show Copy to Design result on the GUI thread.
				 * Added: 15.09.2026
				 */
				void slotCopyToDesignFinished();
				/*!
				 * Busy + Concurrent New Design for Component VLNV from MetroNewDesignDialog.
				 * Added: 17.09.2026
				 * Changed: 17.09.2026 — Dialog is MetroNewDesignDialog (was NewDesignExDialog).
				 */
				void slotProjectNewDesignRun(const VLNV& vlnv);
				/*!
				 * Busy + Concurrent Design Wrapper. Clones the Project Library Component
				 * on the GUI thread, then calls CreateWrapper.
				 * Added: 27.10.2026
				 *
				 * @param [in] designVlnv New Project Design Component VLNV.
				 * @param [in] sourceComponentVlnv Project Library Component to wrap.
				 */
				void slotProjectNewDesignWrapperRun(const VLNV& designVlnv, const VLNV& sourceComponentVlnv);
				/*!
				 * Hide Busy, show result, emit signalProjectNewDesignDone for tree reload.
				 * Added: 17.09.2026
				 */
				void slotNewDesignFinished();
				/*!
				 * Warning, close tabs, GUI removeObject, Busy + Concurrent folder wipe.
				 * Added: 17.09.2026
				 * Changed: 17.09.2026 — removeObject on GUI; Concurrent only removeRecursively.
				 */
				void slotProjectDesignRequestDeleteThisDesign(const VLNV& vlnv);
				/*!
				 * Hide Busy and show Delete this Design result on the GUI thread.
				 * Added: 17.09.2026
				 */
				void slotDeleteDesignFinished();
			
			};
		}
	}
}
