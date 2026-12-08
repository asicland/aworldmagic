#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>
#include <AL_Interface/Behavior.h>


class MetroProgressController;

namespace AL_Model
{
	class AL_MODEL_EXPORT GlobalLibrary : public AL_Interface::ModelGlobalLibrary
	{
		Q_OBJECT

	private:
		QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalLibraryHandler;
		QScopedPointer<QFutureWatcher<void>> _reloadWatcher;
		//! Watcher for bulk Component Excel export/import (Concurrent). Added: 09.09.2026
		//! Changed: 09.09.2026 — Shared by Import; result type still ExportResult fields.
		QScopedPointer<QFutureWatcher<AL_Interface::ComponentExcelExportResult>> _ExportExcelWatcher;
		//! True while Export/Import Excel I/O is running (blocks re-entry). Added: 09.09.2026
		// Changed: 09.09.2026 — Also guards Import All Data from Excel.
		bool _ExportExcelInProgress;
		//! Progress controller for the active Excel I/O (GUI thread). Added: 09.09.2026
		MetroProgressController* _ExportExcelProgress;
		//! VLNV of the component being exported/imported (success message). Added: 09.09.2026
		VLNV _ExportExcelVlnv;
		//! True when the active Excel I/O is Import (success/error titles). Added: 09.09.2026
		bool _ExcelIOIsImport;
		//! Result of Component ZIP export (Concurrent worker). Added: 13.09.2026
		struct ComponentZipExportResult
		{
			bool success = false;
			QString errorMessage;
			QString outputPath;
			int fileCount = 0;
		};
		//! Watcher for Component ZIP export. Added: 13.09.2026
		QScopedPointer<QFutureWatcher<ComponentZipExportResult>> _ExportZipWatcher;
		//! True while ZIP export I/O is running (blocks re-entry). Added: 13.09.2026
		bool _ExportZipInProgress;
		//! VLNV of the component being zipped (success log). Added: 13.09.2026
		VLNV _ExportZipVlnv;
		//! Result of ZIP import (Concurrent worker). Added: 13.09.2026
		struct ZipImportResult
		{
			bool success = false;
			QString errorMessage;
			QString zipPath;
			int fileCount = 0;
			int importedFolderCount = 0;
			int skippedFolderCount = 0;
			QList<VLNV> importedFolders;
		};
		//! Watcher for ZIP import. Added: 13.09.2026
		QScopedPointer<QFutureWatcher<ZipImportResult>> _ImportZipWatcher;
		//! True while ZIP import I/O is running (blocks re-entry). Added: 13.09.2026
		bool _ImportZipInProgress;
		//! Watcher for Copy to Global Library. Added: 13.09.2026
		QScopedPointer<QFutureWatcher<AL_Interface::CopyGLibToGLibResult>> _CopyToGLibWatcher;
		//! True while Copy to Global Library is running. Added: 13.09.2026
		bool _CopyToGLibInProgress;
		//! Progress controller for Copy to Global Library. Added: 13.09.2026
		MetroProgressController* _CopyToGLibProgress;
		//! Dialog title for Copy to Global Library result. Added: 13.09.2026
		QString _CopyToGLibTitle;
		//! Dest VLNV of the in-flight copy (success log). Added: 13.09.2026
		VLNV _CopyToGLibDestVlnv;
		//! Result of vendor Copy to Project Library (Concurrent worker). Added: 14.09.2026
		struct VendorCopyToPrjLibResult
		{
			int copied = 0;
			int skipped = 0;
			int failed = 0;
			QString vendor;
		};
		//! Watcher for vendor Copy to Project Library. Added: 14.09.2026
		QScopedPointer<QFutureWatcher<VendorCopyToPrjLibResult>> _CopyVendorToPrjLibWatcher;
		//! True while vendor Copy to Project Library is running. Added: 14.09.2026
		bool _CopyVendorToPrjLibInProgress;
		//! Project Library handler for vendor Copy to Project Library. Added: 14.09.2026
		QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

		QMainWindow* _pMainWindow;
		AL_UI::DrawingBoard* _pDesignTab;

		QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibrary> _Behavior;

	public:
		GlobalLibrary(QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler);

	public:
		virtual QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> GetGlobalLibraryHandler();
	
	public:
		virtual void RegisterMainWindow(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab) override;
		/*!
		 * Store the Project Library handler used by vendor Copy to Project Library.
		 * Added: 14.09.2026
		 *
		 * Called from Main::RegisterMainWindow without changing that 2-arg signature.
		 *
		 * @param [in] projectLibraryHandler Project Library handler (may be null until a project exists).
		 */
		void SetProjectLibraryHandler(
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

	private:
		static void pythonOutputReaderCb(void* obj, QProcess* process);
		void pythonOutputReader(QProcess* process);
		bool DLG_ComponentWizardLibrary(QSharedPointer<AL_IPXACTModels::Component> component, QString const& directory);
		/*!
		 * MetroProgress + Concurrent Copy to Global Library after the confirm card.
		 * Added: 13.09.2026
		 * Changed: 13.09.2026 — Drop copyInternalBuses; Component copy does not copy buses.
		 */
		void RunCopyToGlobalLibrary(
			VLNV const& srcVlnv,
			VLNV const& destVlnv,
			bool isComponent);
		/*!
		 * Call TabDocument::refresh() on open primary DrawingBoard tabs for the VLNV.
		 * Added: 02.10.2026
		 *
		 * After Component Wizard write so an open Global Component Editor picks up ports.
		 *
		 * @param [in] componentVlnv Component VLNV written by the wizard.
		 */
		void RefreshOpenEditorsForVlnv(VLNV const& componentVlnv);
		
		/*!
		 * Absolute path of the Global Library document or bus abstraction XML.
		 * Added: 08.10.2026
		 *
		 * xmlKind 0 is the handler path. xmlKind 1 is name.absDef.version.xml
		 * in that folder, or name_rtl.xml when the absDef file is missing and
		 * the AMBA file exists. When neither abstraction file exists, the
		 * absDef path is returned so the caller can report it missing.
		 *
		 * @param [in] vlnv VLNV present in the global library handler.
		 * @param [in] xmlKind 0 document, 1 bus abstraction.
		 * @return Absolute XML path, or empty when xmlKind is unknown.
		 */
		QString LibraryXmlPath(VLNV const& vlnv, int xmlKind) const;

	private slots:
		void slotAppAboutToQuit();
		void slotAwmPropGlobalLibraryDefaultChanged(const QString& glibPath);
		void slotGlobalLibraryManualReloadRun();
		void slotGlobalLibraryManualReloadDone(bool);
		/*!
		 * Open a Global Library XML in the internal editor or the OS default app.
		 * Added: 08.10.2026
		 *
		 * @param [in] vlnv VLNV from the global library tree.
		 * @param [in] xmlKind 0 document, 1 bus abstraction.
		 * @param [in] openExternally True opens with AL_Comm::Utils::OpenLocalFile.
		 */
		void slotGlobalLibraryRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally);
        void slotGlobalLibraryRequestOpenVlnv(const VLNV& vlnv);
		// Changed: 10.09.2026 — Metro Warning then close matching tabs before removeObjects.
		void slotGlobalLibraryRequestDeleteVlnv(const QList<VLNV>& vlnvList);

		
		void slotGlobalLibraryRequestOpenContainingFolder(const VLNV& vlnv);

		void slotGlobalLibraryNewBusAddRequest(VLNV const& vlnv);
		void slotGlobalLibraryNewBusAddDone(const VLNV& vlnv);

		// Changed: 14.09.2026 — After write, reset tree and reveal VLNV in G-Lib QML.
		// Changed: 14.09.2026 — Do not auto-run Component Wizard after New IP; open editor only.
		void slotGlobalLibraryNewComponentAddRequest(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier,
			AL_IPXACTModels::KactusAttribute::Firmness firmness,
			QVector<AL_IPXACTModels::TagData> tags,
			VLNV const& vlnv,
			QString const& directory);
		void slotGlobalLibraryNewComponentAddDone(const VLNV& vlnv);

		// Changed: 02.10.2026 — Open AL_UI::ComponentWizard (Project-parity SSOT); was MetroImportFromRtl.
		void slotGlobalLibraryComponentWizardRequest(const VLNV& vlnv);

		/*!
		 * Run Component bulk Export.xlsx with Progress dialog and success/error Msg.
		 * Added: 09.09.2026
		 */
		void slotGlobalLibraryRequestExportComponentToExcel(const VLNV& vlnv);

		/*!
		 * Warn, then run Component bulk Import from Export.xlsx with Progress/Msg.
		 * Added: 09.09.2026
		 */
		void slotGlobalLibraryRequestImportComponentFromExcel(const VLNV& vlnv);

		/*!
		 * File Dialog for zip name, Metro password card, then Busy + Concurrent ZIP.
		 * Added: 13.09.2026
		 * Changed: 13.09.2026 — Optional ZipCrypto password (Skip = plain ZIP).
		 * Changed: 14.09.2026 — Archive is stem.tar + G-Lib JSON inside the ZIP.
		 */
		void slotGlobalLibraryRequestExportComponentToZip(const VLNV& vlnv);

		/*!
		 * File Dialog for zip, then Busy + Concurrent extract of VLNV folders; skip existing VLNVs.
		 * Added: 13.09.2026
		 * Changed: 14.09.2026 — Unpack via TarZip; reject missing JSON and Project archives.
		 */
		void slotGlobalLibraryRequestImportFromZip();

		/*!
		 * Confirm card, then Progress + Concurrent copy of Component into G-Lib.
		 * Added: 13.09.2026
		 * Changed: 13.09.2026 — Dest Component only; related buses are not copied.
		 */
		void slotGlobalLibraryRequestCopyComponentToGlobalLibrary(const VLNV& srcVlnv);

		/*!
		 * Confirm card, then Progress + Concurrent copy of Bus into G-Lib.
		 * Added: 13.09.2026
		 */
		void slotGlobalLibraryRequestCopyBusToGlobalLibrary(const VLNV& srcVlnv);

		/*!
		 * Busy + Concurrent copy of all vendor Components/Buses into Project Library.
		 * Added: 14.09.2026
		 *
		 * dest VLNV equals src. Existing Project Library VLNVs are skipped.
		 * Shows the same Metro Error as leaf Copy when no project is loaded.
		 */
		void slotGlobalLibraryRequestCopyVendorToProjectLibrary(const QString& vendor);
	};
}

