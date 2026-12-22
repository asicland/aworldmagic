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
			class Library : public QObject
			{
				Q_OBJECT

			private:
				QSharedPointer<ModelSet> _ModelSet;
				//! Concurrent watcher for G-Lib → Prj-Lib Component/Bus copy. Added: 11.09.2026
				QScopedPointer<QFutureWatcher<AL_Interface::CopyGLibToPrjLibResult>> _CopyFromGlobalWatcher;
				//! True while a Global→Project copy is running. Added: 11.09.2026
				bool _CopyFromGlobalInProgress;
				//! Progress controller for the active copy (GUI thread). Added: 11.09.2026
				MetroProgressController* _CopyFromGlobalProgress;
				//! Dialog title for the active copy result message. Added: 11.09.2026
				QString _CopyFromGlobalTitle;
				//! Watcher for bulk Component Excel export/import (Concurrent). Added: 22.10.2026
				QScopedPointer<QFutureWatcher<AL_Interface::ComponentExcelExportResult>> _ExportExcelWatcher;
				//! True while Export/Import Excel I/O is running (blocks re-entry). Added: 22.10.2026
				bool _ExportExcelInProgress;
				//! Progress controller for the active Excel I/O (GUI thread). Added: 22.10.2026
				MetroProgressController* _ExportExcelProgress;
				//! VLNV of the component being exported/imported (success message). Added: 22.10.2026
				VLNV _ExportExcelVlnv;
				//! True when the active Excel I/O is Import (success/error titles). Added: 22.10.2026
				bool _ExcelIOIsImport;
				//! Project Library Excel Behavior (handler-bound). Added: 22.10.2026
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryExcel> _BehaviorExcel;
				//! Concurrent watcher for Project Library VLNV rename. Added: 05.11.2026
				QScopedPointer<QFutureWatcher<bool>> _RenameVlnvWatcher;
				//! True while a Project Library VLNV rename worker is running. Added: 05.11.2026
				bool _RenameVlnvInProgress;
				//! Concurrent watcher for Project Library VLNV copy. Added: 05.11.2026
				QScopedPointer<QFutureWatcher<bool>> _CopyVlnvWatcher;
				//! True while a Project Library VLNV copy worker is running. Added: 05.11.2026
				bool _CopyVlnvInProgress;
				//! Destination VLNV of the running Project Library copy. Added: 18.12.2026
				VLNV _CopyVlnvDest;

			public:
				explicit Library(QSharedPointer<ModelSet> modelSet, QObject* parent);

			private:
				/*!
				 * Absolute path of the Project Library document or bus abstraction XML.
				 * Added: 08.10.2026
				 *
				 * xmlKind 0 is the handler path. xmlKind 1 is name.absDef.version.xml
				 * in that folder, or name_rtl.xml when the absDef file is missing and
				 * the AMBA file exists. When neither abstraction file exists, the
				 * absDef path is returned so the caller can report it missing.
				 *
				 * @param [in] vlnv VLNV present in the project library handler.
				 * @param [in] xmlKind 0 document, 1 bus abstraction.
				 * @return Absolute XML path, or empty when xmlKind is unknown.
				 */
				QString LibraryXmlPath(VLNV const& vlnv, int xmlKind) const;
				/*!
				 * Call TabDocument::refresh() on every open editor tab whose document VLNV matches.
				 * Added: 02.10.2026
				 *
				 * Mirrors Design::RefreshOpenDesignTabsForComponent so Component Wizard write
				 * updates an already-open ComponentEditorEx (e.g. Physical Ports).
				 *
				 * @param [in] componentVlnv Component VLNV written by the wizard.
				 */
				void RefreshOpenEditorsForVlnv(VLNV const& componentVlnv);
				/*!
				 * True while rename, Project Library copy, Global-to-Project copy, or Excel I/O is running.
				 * Added: 05.11.2026
				 * Changed: 05.11.2026 — Also true while a Project Library VLNV copy worker is running.
				 */
				bool IsLibraryWorkBusy() const;
				/*!
				 * Show the Busy card and run ProjectLibraryRename on a worker.
				 * Added: 05.11.2026
				 *
				 * Component always updates Project Library designs. The library-design
				 * flag is used for Bus Definition and Abstraction Definition only.
				 *
				 * @param [in] srcVlnv Current VLNV.
				 * @param [in] destVlnv New VLNV.
				 * @param [in] updateProjectDesign Scan Project Design when true.
				 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
				 */
				void StartRenameVlnv(
					VLNV const& srcVlnv,
					VLNV const& destVlnv,
					bool updateProjectDesign,
					bool updateProjectLibraryDesign);
				// Changed: 18.12.2026 — Store destVlnv so a successful copy can reveal and open it.
				/*!
				 * Show the Busy card and run ProjectLibraryCopyVlnv on a worker.
				 * Added: 05.11.2026
				 *
				 * Does not rewrite existing Design or library references.
				 *
				 * @param [in] srcVlnv Original VLNV.
				 * @param [in] destVlnv New VLNV.
				 */
				void StartCopyVlnv(VLNV const& srcVlnv, VLNV const& destVlnv);

			private slots:
				void slotRequestOpenVlnv(const VLNV& vlnv);
				/*!
				 * Open a Project Library XML in the internal editor or the OS default app.
				 * Added: 08.10.2026
				 *
				 * @param [in] vlnv VLNV from the project library tree.
				 * @param [in] xmlKind 0 document, 1 bus abstraction.
				 * @param [in] openExternally True opens with AL_Comm::Utils::OpenLocalFile.
				 */
				void slotRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally);
				void slotRequestOpenContainingFolder(const VLNV& vlnv);
				void slotRequestOpenFolder(const QString dirPath);
				void slotRequestCopyThisVlnvWithNewVersion(const VLNV& vlnv);
				/*!
				 * Copy a Project Library Component on a worker.
				 * Added: 05.11.2026
				 *
				 * @param [in] srcVlnv Original Component VLNV.
				 * @param [in] destVlnv New Component VLNV.
				 */
				void slotRequestCopyComponentVLNV(const VLNV& srcVlnv, const VLNV& destVlnv);
				/*!
				 * Copy a Project Library Bus Definition and its Abstraction Definitions on a worker.
				 * Added: 05.11.2026
				 *
				 * @param [in] srcVlnv Original Bus Definition VLNV.
				 * @param [in] destVlnv New Bus Definition VLNV.
				 */
				void slotRequestCopyBusDefinitionVLNV(const VLNV& srcVlnv, const VLNV& destVlnv);
				/*!
				 * Copy a Project Library Abstraction Definition on a worker.
				 * Added: 05.11.2026
				 *
				 * @param [in] srcVlnv Original Abstraction Definition VLNV.
				 * @param [in] destVlnv New Abstraction Definition VLNV.
				 */
				void slotRequestCopyAbstractionDefinitionVLNV(const VLNV& srcVlnv, const VLNV& destVlnv);
				// Changed: 18.12.2026 — On success, reveal and open the destination VLNV.
				// The tree is not reset; writeModelToFile already inserted the new rows.
				/*!
				 * Hide the Busy card after copy. On success, focus and open the destination VLNV.
				 * Added: 05.11.2026
				 */
				void slotCopyVlnvFinished();
				/*!
				 * Copy a Global Library Component into the Project Library.
				 * Added: 01.09.2026
				 * Changed: 11.09.2026 — copyInternalBuses; MetroProgress + Behavior worker.
				 * Changed: 14.09.2026 — copyInternalBuses also copies Bus extends parents.
				 *
				 * @param [in] srcVlnv Global Component VLNV.
				 * @param [in] destVlnv Project Library dest VLNV (may equal src).
				 * @param [in] copyInternalBuses Also copy BusDefs referenced by the Component
				 *             and each bus getExtends() ancestor (same VLNV).
				 */
				void slotRequestCopyComponentFromGlobalLibrary(
					const VLNV& srcVlnv, const VLNV& destVlnv, bool copyInternalBuses);
				/*!
				 * Copy a Global Library Bus (and absDefs) into the Project Library.
				 * Added: 01.09.2026
				 * Changed: 11.09.2026 — MetroProgress + Behavior worker.
				 * Changed: 14.09.2026 — Also copy Bus extends ancestors at original VLNV.
				 *
				 * @param [in] srcVlnv Global Bus VLNV.
				 * @param [in] destVlnv Project Library dest VLNV (may equal src).
				 */
				void slotRequestCopyBusFromGlobalLibrary(const VLNV& srcVlnv, const VLNV& destVlnv);
				void slotRequestDeleteLibrary(const VLNV& srcVlnv);

				/*!
				 * Create a new bus definition (and absDef) in the Project Library.
				 * Added: 25.08.2026
				 *
				 * Mirrors GlobalLibrary::slotGlobalLibraryNewBusAddRequest but writes only via
				 * ProjectLibraryHandler and opens the result with signalProjectLibraryRequestOpenVlnv.
				 *
				 * @param [in] busVlnv VLNV of the bus definition to create.
				 */
				void slotProjectLibraryNewBusAddRequest(VLNV const& busVlnv);

				/*!
				 * Create a new component in the Project Library.
				 * Added: 25.08.2026
				 * Changed: 26.08.2026 — After write, emit signalWindowDialogProjectLibraryWizardIP
				 * then signalProjectLibraryRequestOpenVlnv (mirrors Global New IP wizard flow).
				 * Changed: 14.09.2026 — Wizard emit removed; open VLNV editor only.
				 *
				 * @param [in] prodHier Product hierarchy attribute.
				 * @param [in] firmness Firmness attribute.
				 * @param [in] tags Component tags.
				 * @param [in] compVlnv VLNV of the component to create.
				 * @param [in] directory Absolute directory under the project library.
				 */
				void slotProjectLibraryNewComponentAddRequest(
					AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier,
					AL_IPXACTModels::KactusAttribute::Firmness firmness,
					QVector<AL_IPXACTModels::TagData> tags,
					VLNV const& compVlnv,
					QString const& directory);
				/*!
				 * Create an Abstraction Definition under its own Project Library VLNV path.
				 * Added: 18.10.2026
				 *
				 * Does not call slotProjectLibraryNewBusAddRequest. The Bus must already
				 * exist. The AbsDef folder is library_vlnv(absVlnv), not the Bus directory.
				 *
				 * @param [in] busVlnv Existing BUSDEFINITION.
				 * @param [in] absVlnv New ABSTRACTIONDEFINITION.
				 */
				void slotProjectLibraryNewBusAbsDefAddRequest(VLNV const& busVlnv, VLNV const& absVlnv);
				/*!
				 * Open Component Wizard for an existing Project Library component.
				 * Added: 01.10.2026
				 * Changed: 02.10.2026 — After write, refresh open TabDocuments for the VLNV.
				 *
				 * Loads the component from ProjectLibraryHandler and runs AL_UI::ComponentWizard
				 * with ProjectDesignHandler + ProjectLibraryHandler (current project context).
				 *
				 * @param [in] compVlnv Component VLNV that must exist in the Project Library.
				 */
				void slotProjectLibraryComponentWizardRequest(VLNV const& compVlnv);
				/*!
				 * Change a Project Library Component VLNV (identity, fileset, Design refs).
				 * Added: 31.08.2026
				 * Changed: 05.11.2026 — Renamed to slotRequestRenameComponentVLNV. Work runs
				 * on a worker behind the Busy card. Project Library designs are always updated.
				 *
				 * @param [in] srcVlnv Current Component VLNV.
				 * @param [in] destVlnv New Component VLNV.
				 * @param [in] updateProjectDesign When true, rewrite Project Design componentRef.
				 */
				void slotRequestRenameComponentVLNV(
					const VLNV& srcVlnv, const VLNV& destVlnv, bool updateProjectDesign);
				/*!
				 * Rename a Project Library Bus Definition on a worker.
				 * Added: 05.11.2026
				 *
				 * @param [in] srcVlnv Current Bus Definition VLNV.
				 * @param [in] destVlnv New Bus Definition VLNV.
				 * @param [in] updateProjectDesign Scan Project Design when true.
				 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
				 */
				void slotRequestRenameBusDefinitionVLNV(
					const VLNV& srcVlnv,
					const VLNV& destVlnv,
					bool updateProjectDesign,
					bool updateProjectLibraryDesign);
				/*!
				 * Rename a Project Library Abstraction Definition on a worker.
				 * Added: 05.11.2026
				 *
				 * @param [in] srcVlnv Current Abstraction Definition VLNV.
				 * @param [in] destVlnv New Abstraction Definition VLNV.
				 * @param [in] updateProjectDesign Scan Project Design when true.
				 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
				 */
				void slotRequestRenameAbstractionDefinitionVLNV(
					const VLNV& srcVlnv,
					const VLNV& destVlnv,
					bool updateProjectDesign,
					bool updateProjectLibraryDesign);
				/*!
				 * Hide the Busy card and refresh the Project Library after rename.
				 * Added: 05.11.2026
				 */
				void slotRenameVlnvFinished();

				/*!
				 * Close Progress and log/refresh after Concurrent G-Lib copy finishes.
				 * Added: 11.09.2026
				 */
				void slotCopyFromGlobalFinished();
				/*!
				 * Export the Project Library Component to {componentDir}/Export.xlsx.
				 * Added: 22.10.2026
				 *
				 * Shows Metro Progress on the GUI thread and runs Behavior export on a worker.
				 * Refuses to start while Excel I/O or a Global-to-Project copy is running.
				 *
				 * @param [in] vlnv Component VLNV in the Project Library.
				 */
				void slotProjectLibraryRequestExportComponentToExcel(const VLNV& vlnv);
				/*!
				 * Import a selected .xlsx into the Project Library Component.
				 * Added: 22.10.2026
				 *
				 * Metro Yes/No warning, then a file dialog, then Progress and a worker import.
				 * On success, open editors for the VLNV are refreshed.
				 *
				 * @param [in] vlnv Component VLNV in the Project Library.
				 */
				void slotProjectLibraryRequestImportComponentFromExcel(const VLNV& vlnv);
				/*!
				 * Close Progress and show the Export/Import result on the GUI thread.
				 * Added: 22.10.2026
				 *
				 * Import success refreshes open editors for _ExportExcelVlnv before the dialog.
				 */
				void slotExportExcelFinished();
			};
		}
	}
}
