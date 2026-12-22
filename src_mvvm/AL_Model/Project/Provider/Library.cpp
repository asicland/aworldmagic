#include <AL_Model/BuildOptions.h>

#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXact/ProjectLibrary/RenameVlnv.h>
#include <AL_Behavior/IPXact/ProjectLibrary/CopyVlnv.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroProgressDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <UI/Common/AwmFileDialog.h>

#include <UI/wizards/ComponentWizard/ComponentWizard.h>
#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Widgets/TabDocument/TabDocument.h>

#include <AL_Model/Project/Provider/Library.h>
#include <AL_Comm/Utils/OpenContainingFolder.h>
#include <AL_Comm/Utils/OpenLocalFile.h>




namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			//-----
			// Function: Library::Library()
			// Changed: 22.10.2026 — Create the Component Excel watcher and Project Library Excel Behavior.
			// Changed: 05.11.2026 — Watch Project Library VLNV rename and connect the three rename signals.
			// Changed: 05.11.2026 — Replace the single copy signal with three typed copy signals.
			// Changed: 18.12.2026 — Initialize _CopyVlnvDest for the copy-success reveal.
			//-----
			Library::Library(QSharedPointer<ModelSet> modelSet, QObject* parent)
				: QObject(parent)
				, _ModelSet(modelSet)
				, _CopyFromGlobalWatcher(new QFutureWatcher<AL_Interface::CopyGLibToPrjLibResult>(this))
				, _CopyFromGlobalInProgress(false)
				, _CopyFromGlobalProgress(nullptr)
				, _ExportExcelWatcher(new QFutureWatcher<AL_Interface::ComponentExcelExportResult>(this))
				, _ExportExcelInProgress(false)
				, _ExportExcelProgress(nullptr)
				, _ExportExcelVlnv()
				, _ExcelIOIsImport(false)
				, _BehaviorExcel(AL_Behavior::IPXact::Factory::ProjectLibraryExcel(modelSet->ProjectLibraryHandler()))
				, _RenameVlnvWatcher(new QFutureWatcher<bool>(this))
				, _RenameVlnvInProgress(false)
				, _CopyVlnvWatcher(new QFutureWatcher<bool>(this))
				, _CopyVlnvInProgress(false)
				, _CopyVlnvDest()
			{
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestOpenVlnv, this, &Library::slotRequestOpenVlnv);
				// Changed: 08.10.2026 — One Open XML signal for the document and bus abstraction.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestOpenXml, this, &Library::slotRequestOpenXml);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestOpenContainingFolder, this, &Library::slotRequestOpenContainingFolder);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestOpenFolder, this, &Library::slotRequestOpenFolder);
				//connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestCopyThisVlnvWithNewVersion, this, &Library::slotRequestCopyThisVlnvWithNewVersion);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestCopyComponentVLNV,
					this, &Library::slotRequestCopyComponentVLNV, Qt::UniqueConnection);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestCopyBusDefinitionVLNV,
					this, &Library::slotRequestCopyBusDefinitionVLNV, Qt::UniqueConnection);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestCopyAbstractionDefinitionVLNV,
					this, &Library::slotRequestCopyAbstractionDefinitionVLNV, Qt::UniqueConnection);
				connect(_CopyVlnvWatcher.get(), &QFutureWatcher<bool>::finished,
					this, &Library::slotCopyVlnvFinished);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestCopyComponentFromGlobalLibrary, this, &Library::slotRequestCopyComponentFromGlobalLibrary);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestCopyBusFromGlobalLibrary, this, &Library::slotRequestCopyBusFromGlobalLibrary);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestDeleteLibrary, this, &Library::slotRequestDeleteLibrary);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestRenameComponentVLNV,
					this, &Library::slotRequestRenameComponentVLNV, Qt::UniqueConnection);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestRenameBusDefinitionVLNV,
					this, &Library::slotRequestRenameBusDefinitionVLNV, Qt::UniqueConnection);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestRenameAbstractionDefinitionVLNV,
					this, &Library::slotRequestRenameAbstractionDefinitionVLNV, Qt::UniqueConnection);
				connect(_RenameVlnvWatcher.get(), &QFutureWatcher<bool>::finished,
					this, &Library::slotRenameVlnvFinished);
				// Added: 25.08.2026 — Project > New IO/IP create (Project Library only).
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryNewBusAddRequest, this, &Library::slotProjectLibraryNewBusAddRequest);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryNewComponentAddRequest, this, &Library::slotProjectLibraryNewComponentAddRequest);
				// Added: 18.10.2026 — Project > New BusAbsDef. Separate from New Bus.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryNewBusAbsDefAddRequest, this, &Library::slotProjectLibraryNewBusAbsDefAddRequest);
				// Added: 01.10.2026 — Open Component Wizard for Project Library component.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryComponentWizardRequest,
					this, &Library::slotProjectLibraryComponentWizardRequest);
				// Changed: 11.09.2026 — Close Progress after Concurrent G-Lib → Prj-Lib copy.
				connect(_CopyFromGlobalWatcher.get(),
					&QFutureWatcher<AL_Interface::CopyGLibToPrjLibResult>::finished,
					this,
					&Library::slotCopyFromGlobalFinished);
				// Added: 22.10.2026 — Project Library Component Excel export/import (Busy + Concurrent).
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestExportComponentToExcel,
					this, &Library::slotProjectLibraryRequestExportComponentToExcel);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestImportComponentFromExcel,
					this, &Library::slotProjectLibraryRequestImportComponentFromExcel);
				connect(_ExportExcelWatcher.get(),
					&QFutureWatcher<AL_Interface::ComponentExcelExportResult>::finished,
					this,
					&Library::slotExportExcelFinished);
			}

			void Library::slotRequestOpenVlnv(const VLNV& vlnv)
			{
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (handler->contains(vlnv))
				{
					handler->onEditItem(vlnv);
				}
			}

			//-----
			// Function: Library::LibraryXmlPath()
			// Date: 08.10.2026
			// Builds the Project Library document or bus abstraction XML path (see header).
			//-----
			QString Library::LibraryXmlPath(VLNV const& vlnv, int xmlKind) const
			{
				// xmlKind values shared with LibraryTree.qml. Added: 08.10.2026
				constexpr int xmlKindDocument = 0;
				constexpr int xmlKindAbsDef = 1;

				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				// Handler document path; abstraction files share its folder. Added: 08.10.2026
				QString const documentXmlPath = handler->getPath(vlnv);
				if (xmlKind == xmlKindDocument)
				{
					return documentXmlPath;
				}
				if (xmlKind != xmlKindAbsDef)
				{
					return QString();
				}

				// Bus abstraction candidates in the document folder. Added: 08.10.2026
				QString const folder = QFileInfo(documentXmlPath).absolutePath();
				QString const absDefXmlPath = folder + QStringLiteral("/")
					+ vlnv.getName() + QStringLiteral(".absDef.") + vlnv.getVersion() + QStringLiteral(".xml");
				QString const ambaXmlPath = folder + QStringLiteral("/")
					+ vlnv.getName() + QStringLiteral("_rtl.xml");
				if (QFileInfo(absDefXmlPath).isFile())
				{
					return absDefXmlPath;
				}
				if (QFileInfo(ambaXmlPath).isFile())
				{
					return ambaXmlPath;
				}
				return absDefXmlPath;
			}

			//-----
			// Function: Library::slotRequestOpenXml()
			// Date: 08.10.2026
			// Opens the resolved XML in the internal editor or via OpenLocalFile.
			//-----
			void Library::slotRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally)
			{
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (!handler->contains(vlnv))
				{
					return;
				}

				// Resolved XML path for xmlKind. Added: 08.10.2026
				QString const xmlPath = LibraryXmlPath(vlnv, xmlKind);
				if (xmlPath.isEmpty() || !QFileInfo(xmlPath).isFile())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Open XML"),
						QStringLiteral("File does not exist.\n%1").arg(xmlPath));
					return;
				}

				if (openExternally)
				{
					// Added: 08.10.2026 — OS default app is AL_Comm::Utils::OpenLocalFile.
					if (!AL_Comm::Utils::OpenLocalFile(xmlPath))
					{
						emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
							QStringLiteral("Open XML"),
							QStringLiteral("Could not open the file in an external application.\n%1").arg(xmlPath));
					}
					return;
				}

				emit AwmSignal::GetInst()->signalOpenTextEditor(xmlPath, 0, 0);
			}

			//-----
			// Function: Library::slotRequestOpenContainingFolder()
			// Changed: 05.10.2026 — Open the VLNV XML parent folder through OpenContainingFolder.
			//-----
			void Library::slotRequestOpenContainingFolder(const VLNV& vlnv)
			{
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (handler->contains(vlnv))
				{
					AL_Comm::Utils::OpenContainingFolder(handler->getPath(vlnv));
				}
			}

			//-----
			// Function: Library::slotRequestOpenFolder()
			// Changed: 05.10.2026 — Open the parent of dirPath through OpenContainingFolder.
			//-----
			void Library::slotRequestOpenFolder(const QString dirPath)
			{
				AL_Comm::Utils::OpenContainingFolder(dirPath);
			}

			void Library::slotRequestCopyThisVlnvWithNewVersion(const VLNV& vlnv)
			{
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (!handler->contains(vlnv))
					return;

				QString xmlDesignPathFileName = handler->getPath(vlnv);
				QFileInfo xmlDesigPathFileInfo(xmlDesignPathFileName);
				QString xmlDesignPath = xmlDesigPathFileInfo.absolutePath();
				QDir xmlDesignDir(xmlDesignPath);
				xmlDesignDir.cdUp();

				QString newVersion = "115.1341";
				QString copyVlnvRootPath = xmlDesignDir.absolutePath() + "/" + newVersion;

				QSharedPointer<AL_IPXACTModels::Document const> document = handler->getModelReadOnly(vlnv);
				QStringList depFiles = document->AL_GetDependentFiles();

				VLNV vlnv1(vlnv);
				vlnv1.setVersion(newVersion);
				QSharedPointer<AL_IPXACTModels::Document> document1 = document->clone();
				document1->setVlnv(vlnv1);

				handler->writeModelToFile(copyVlnvRootPath, document1);
				for (QString file : depFiles)
				{
					QString srcfile = xmlDesignPath + "/" + file;
					QFileInfo fileInfo(srcfile);
					if (!fileInfo.exists() || !fileInfo.isFile())
						continue;
					QString destFile = copyVlnvRootPath + "/" + file;
					if (QFile::exists(destFile))
						QFile::remove(destFile);
					QFileInfo destFileInfo(destFile);
					QDir destDir = destFileInfo.absoluteDir();
					if (!destDir.exists())
						destDir.mkpath(".");
					QFile::copy(srcfile, destFile);
				}
			}

			//-----
			// Function: Library::slotRequestCopyComponentFromGlobalLibrary()
			// Changed: 22.10.2026 — Also block while Component Excel export/import is running.
			// Date: 01.09.2026
			// Copy Global Component XML/fileset to Project Library dest VLNV.
			// Changed: 11.09.2026 — Progress dialog + Behavior on Concurrent worker; optional buses.
			// Changed: 14.09.2026 — Log text notes extended parent buses are included.
			//-----
			void Library::slotRequestCopyComponentFromGlobalLibrary(
				const VLNV& srcVlnv, const VLNV& destVlnv, bool copyInternalBuses)
			{
				if (srcVlnv.getType() != VLNV::COMPONENT)
				{
					return;
				}
				// Changed: 22.10.2026 — Refuse copy while Excel export/import is in progress.
				if (_CopyFromGlobalInProgress || _CopyFromGlobalWatcher->isRunning()
					|| _ExportExcelInProgress || _ExportExcelWatcher->isRunning())
				{
					return;
				}

				QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler = _ModelSet->GlobalLibraryHandler();
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				QMainWindow* mainWindow = _ModelSet->MainWindow();

				if (!globalHandler->contains(srcVlnv))
				{
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot Copy Component from Global Library");
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot find VLNV in global library: " + srcVlnv.toDisplayString());
					return;
				}
				if (handler->contains(destVlnv))
				{
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot Copy Component from Global Library");
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "VLNV already exists in project library: " + destVlnv.toDisplayString());
					return;
				}
				if (!mainWindow)
				{
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::Design_ProjectLibaray,
						ELogType::Error,
						"Cannot Copy Component from Global Library: Main window is not ready.");
					return;
				}

				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "Start Copy Component from Global Library...");
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "  src : " + srcVlnv.toDisplayString());
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "  dest : " + destVlnv.toDisplayString());
				if (copyInternalBuses)
				{
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::Design_ProjectLibaray,
						ELogType::Info,
						"  Also copy buses used by this component (including extended parents)");
				}

				_CopyFromGlobalInProgress = true;
				_CopyFromGlobalTitle = QStringLiteral("Copy Component to Project Library");

				MetroDialogSettings progressSettings;
				progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
				progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
				progressSettings.AnimateShow = false;
				progressSettings.AnimateHide = false;
				progressSettings.ContentSideMarginPx = 10;

				_CopyFromGlobalProgress = MetroProgressDialog::Show(
					mainWindow,
					_CopyFromGlobalTitle,
					QStringLiteral("Preparing copy..."),
					progressSettings);
				if (_CopyFromGlobalProgress)
				{
					_CopyFromGlobalProgress->SetCancelable(false);
					_CopyFromGlobalProgress->SetProgress(0.0);
				}

				QPointer<MetroProgressController> progressController = _CopyFromGlobalProgress;
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibrary> behavior =
					AL_Behavior::IPXact::Factory::ProjectLibraryCopy(globalHandler, handler);

				QFuture<AL_Interface::CopyGLibToPrjLibResult> future = QtConcurrent::run(
					[behavior, srcVlnv, destVlnv, copyInternalBuses, progressController]() {
						return behavior->CopyComponentFromGlobalLibrary(
							srcVlnv,
							destVlnv,
							copyInternalBuses,
							[progressController](int done, int total, QString const& status) {
								if (!progressController)
								{
									return;
								}
								QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
									if (!progressController || !progressController->IsOpen())
									{
										return;
									}
									if (total > 0)
									{
										progressController->SetProgress(static_cast<double>(done) / static_cast<double>(total));
									}
									progressController->SetMessage(status);
								}, Qt::QueuedConnection);
							});
					});

				_CopyFromGlobalWatcher->setFuture(future);
			}

			//-----
			// Function: Library::slotRequestCopyBusFromGlobalLibrary()
			// Changed: 22.10.2026 — Also block while Component Excel export/import is running.
			// Changed: 01.09.2026 — Pass destVlnv so absDefs remap VLNV/busType with dest Bus.
			// Date: 01.09.2026
			// Copy Global Bus XML/fileset and absDefs to Project Library dest VLNV.
			// Changed: 11.09.2026 — Progress dialog + Behavior on Concurrent worker.
			//-----
			void Library::slotRequestCopyBusFromGlobalLibrary(const VLNV& srcVlnv, const VLNV& destVlnv)
			{
				if (srcVlnv.getType() != VLNV::BUSDEFINITION)
				{
					return;
				}
				// Changed: 22.10.2026 — Refuse copy while Excel export/import is in progress.
				if (_CopyFromGlobalInProgress || _CopyFromGlobalWatcher->isRunning()
					|| _ExportExcelInProgress || _ExportExcelWatcher->isRunning())
				{
					return;
				}

				QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler = _ModelSet->GlobalLibraryHandler();
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				QMainWindow* mainWindow = _ModelSet->MainWindow();

				if (!globalHandler->contains(srcVlnv))
				{
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot Copy Bus from Global Library");
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot find VLNV in global library: " + srcVlnv.toDisplayString());
					return;
				}
				if (handler->contains(destVlnv))
				{
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot Copy Bus from Global Library");
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "VLNV already exists in project library: " + destVlnv.toDisplayString());
					return;
				}
				if (!mainWindow)
				{
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::Design_ProjectLibaray,
						ELogType::Error,
						"Cannot Copy Bus from Global Library: Main window is not ready.");
					return;
				}

				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "Start Copy Bus from Global Library...");
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "  src : " + srcVlnv.toDisplayString());
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "  dest : " + destVlnv.toDisplayString());

				_CopyFromGlobalInProgress = true;
				_CopyFromGlobalTitle = QStringLiteral("Copy Bus to Project Library");

				MetroDialogSettings progressSettings;
				progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
				progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
				progressSettings.AnimateShow = false;
				progressSettings.AnimateHide = false;
				progressSettings.ContentSideMarginPx = 10;

				_CopyFromGlobalProgress = MetroProgressDialog::Show(
					mainWindow,
					_CopyFromGlobalTitle,
					QStringLiteral("Preparing copy..."),
					progressSettings);
				if (_CopyFromGlobalProgress)
				{
					_CopyFromGlobalProgress->SetCancelable(false);
					_CopyFromGlobalProgress->SetProgress(0.0);
				}

				QPointer<MetroProgressController> progressController = _CopyFromGlobalProgress;
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibrary> behavior =
					AL_Behavior::IPXact::Factory::ProjectLibraryCopy(globalHandler, handler);

				QFuture<AL_Interface::CopyGLibToPrjLibResult> future = QtConcurrent::run(
					[behavior, srcVlnv, destVlnv, progressController]() {
						return behavior->CopyBusFromGlobalLibrary(
							srcVlnv,
							destVlnv,
							[progressController](int done, int total, QString const& status) {
								if (!progressController)
								{
									return;
								}
								QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
									if (!progressController || !progressController->IsOpen())
									{
										return;
									}
									if (total > 0)
									{
										progressController->SetProgress(static_cast<double>(done) / static_cast<double>(total));
									}
									progressController->SetMessage(status);
								}, Qt::QueuedConnection);
							});
					});

				_CopyFromGlobalWatcher->setFuture(future);
			}

			//-----
			// Function: Library::slotCopyFromGlobalFinished()
			// Date: 11.09.2026
			// Close Progress, refresh Prj-Lib on success, log or show error.
			//-----
			void Library::slotCopyFromGlobalFinished()
			{
				AL_Interface::CopyGLibToPrjLibResult const result = _CopyFromGlobalWatcher->result();

				if (_CopyFromGlobalProgress)
				{
					_CopyFromGlobalProgress->Close();
					_CopyFromGlobalProgress = nullptr;
				}
				_CopyFromGlobalInProgress = false;

				if (!result.success)
				{
					QString const errorMessage = result.errorMessage.isEmpty()
						? QStringLiteral("Copy from Global Library failed.")
						: result.errorMessage;
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::Design_ProjectLibaray, ELogType::Error, errorMessage);
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						_CopyFromGlobalTitle, errorMessage);
					return;
				}

				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (handler)
				{
					handler->refreshLibraryModels();
				}

				emit AwmSignal::GetInst()->signalLogWork(
					EWorkType::Design_ProjectLibaray,
					ELogType::Info,
					_CopyFromGlobalTitle + QStringLiteral(" was successful"));
			}

			void Library::slotRequestDeleteLibrary(const VLNV& srcVlnv)
			{
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (!handler->contains(srcVlnv))
				{
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot Delete Project-Library");
					emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Error, "Cannot find Source VLNV : " + srcVlnv.toDisplayString());
					return;
				}

				QString vlnvDisplay = srcVlnv.toDisplayString();
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "Delete Project-Library...");
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, "  vlnv : " + vlnvDisplay);

				handler->removeObject(srcVlnv);

				QString successMsg = QString("Deleted '%1' successfully.").arg(vlnvDisplay);
				emit AwmSignal::GetInst()->signalLogWork(EWorkType::Design_ProjectLibaray, ELogType::Info, successMsg);
			}

						//-----
			// Function: Library::IsLibraryWorkBusy()
			// Date: 05.11.2026
			// Rename, copy, and Excel share one library worker at a time.
			//-----
			bool Library::IsLibraryWorkBusy() const
			{
				if (_RenameVlnvInProgress || (_RenameVlnvWatcher && _RenameVlnvWatcher->isRunning()))
				{
					return true;
				}
				if (_CopyVlnvInProgress || (_CopyVlnvWatcher && _CopyVlnvWatcher->isRunning()))
				{
					return true;
				}
				if (_CopyFromGlobalInProgress || (_CopyFromGlobalWatcher && _CopyFromGlobalWatcher->isRunning()))
				{
					return true;
				}
				if (_ExportExcelInProgress || (_ExportExcelWatcher && _ExportExcelWatcher->isRunning()))
				{
					return true;
				}
				return false;
			}

			//-----
			// Function: Library::StartRenameVlnv()
			// Date: 05.11.2026
			// Busy card on the GUI thread. XML writes run in QtConcurrent and must not touch widgets.
			//-----
			void Library::StartRenameVlnv(
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				bool updateProjectDesign,
				bool updateProjectLibraryDesign)
			{
				QString title = QStringLiteral("Rename VLNV in Project Library");
				if (srcVlnv.getType() == VLNV::COMPONENT)
				{
					title = QStringLiteral("Rename Component in Project Library");
				}
				else if (srcVlnv.getType() == VLNV::BUSDEFINITION)
				{
					title = QStringLiteral("Rename Bus Definition in Project Library");
				}
				else if (srcVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
				{
					title = QStringLiteral("Rename Abstraction Definition in Project Library");
				}

				if (IsLibraryWorkBusy())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						title,
						QStringLiteral("Another Project Library operation is already running."));
					return;
				}

				_RenameVlnvInProgress = true;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(title, QStringLiteral("Renaming..."));

				VLNV const srcCopy = srcVlnv;
				VLNV const destCopy = destVlnv;
				_RenameVlnvWatcher->setFuture(QtConcurrent::run([srcCopy, destCopy, updateProjectDesign, updateProjectLibraryDesign]() {
					if (srcCopy.getType() == VLNV::BUSDEFINITION)
					{
						return AL_Behavior::IPXact::ProjectLibraryRename::RenameBusDefinition(
							srcCopy, destCopy, updateProjectDesign, updateProjectLibraryDesign);
					}
					if (srcCopy.getType() == VLNV::ABSTRACTIONDEFINITION)
					{
						return AL_Behavior::IPXact::ProjectLibraryRename::RenameAbstractionDefinition(
							srcCopy, destCopy, updateProjectDesign, updateProjectLibraryDesign);
					}
					return AL_Behavior::IPXact::ProjectLibraryRename::RenameComponent(
						srcCopy, destCopy, updateProjectDesign);
				}));
			}

			//-----
			// Function: Library::slotRequestRenameComponentVLNV()
			// Date: 05.11.2026
			// Project Library Design componentRef is always updated inside RenameComponent.
			//-----
			void Library::slotRequestRenameComponentVLNV(
				const VLNV& srcVlnv, const VLNV& destVlnv, bool updateProjectDesign)
			{
				StartRenameVlnv(srcVlnv, destVlnv, updateProjectDesign, true);
			}

			//-----
			// Function: Library::slotRequestRenameBusDefinitionVLNV()
			// Date: 05.11.2026
			// Forward both Design flags. Behavior updates non-Design references itself.
			//-----
			void Library::slotRequestRenameBusDefinitionVLNV(
				const VLNV& srcVlnv,
				const VLNV& destVlnv,
				bool updateProjectDesign,
				bool updateProjectLibraryDesign)
			{
				StartRenameVlnv(srcVlnv, destVlnv, updateProjectDesign, updateProjectLibraryDesign);
			}

			//-----
			// Function: Library::slotRequestRenameAbstractionDefinitionVLNV()
			// Date: 05.11.2026
			// Forward both Design flags. Behavior keeps busType on the renamed document.
			//-----
			void Library::slotRequestRenameAbstractionDefinitionVLNV(
				const VLNV& srcVlnv,
				const VLNV& destVlnv,
				bool updateProjectDesign,
				bool updateProjectLibraryDesign)
			{
				StartRenameVlnv(srcVlnv, destVlnv, updateProjectDesign, updateProjectLibraryDesign);
			}

			//-----
			// Function: Library::slotRenameVlnvFinished()
			// Date: 05.11.2026
			// Hide Busy on the GUI thread and refresh library models only after a successful rename.
			//-----
			void Library::slotRenameVlnvFinished()
			{
				_RenameVlnvInProgress = false;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
				if (_RenameVlnvWatcher.isNull() || !_RenameVlnvWatcher->isFinished())
				{
					return;
				}
				if (!_RenameVlnvWatcher->result())
				{
					return;
				}
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (!handler.isNull())
				{
					handler->refreshLibraryModels();
				}
			}

			//-----
			// Function: Library::StartCopyVlnv()
			// Date: 05.11.2026
			// Busy card on the GUI thread. XML writes run in QtConcurrent and must not touch widgets.
			// Changed: 18.12.2026 — Remember destVlnv so success can focus that leaf and open its editor.
			//-----
			void Library::StartCopyVlnv(VLNV const& srcVlnv, VLNV const& destVlnv)
			{
				QString title = QStringLiteral("Copy VLNV in Project Library");
				if (srcVlnv.getType() == VLNV::COMPONENT)
				{
					title = QStringLiteral("Copy Component in Project Library");
				}
				else if (srcVlnv.getType() == VLNV::BUSDEFINITION)
				{
					title = QStringLiteral("Copy Bus Definition in Project Library");
				}
				else if (srcVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
				{
					title = QStringLiteral("Copy Abstraction Definition in Project Library");
				}

				if (IsLibraryWorkBusy())
				{
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::Design_ProjectLibaray,
						ELogType::Error,
						QStringLiteral("Another Project Library operation is already running."));
					return;
				}

				_CopyVlnvInProgress = true;
				// Changed: 18.12.2026 — Keep the typed destination for reveal and open after the worker.
				_CopyVlnvDest = destVlnv;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(title, QStringLiteral("Copying..."));

				VLNV const srcCopy = srcVlnv;
				VLNV const destCopy = destVlnv;
				_CopyVlnvWatcher->setFuture(QtConcurrent::run([srcCopy, destCopy]() {
					if (srcCopy.getType() == VLNV::BUSDEFINITION)
					{
						return AL_Behavior::IPXact::ProjectLibraryCopyVlnv::CopyBusDefinition(srcCopy, destCopy);
					}
					if (srcCopy.getType() == VLNV::ABSTRACTIONDEFINITION)
					{
						return AL_Behavior::IPXact::ProjectLibraryCopyVlnv::CopyAbstractionDefinition(srcCopy, destCopy);
					}
					return AL_Behavior::IPXact::ProjectLibraryCopyVlnv::CopyComponent(srcCopy, destCopy);
				}));
			}

			//-----
			// Function: Library::slotRequestCopyComponentVLNV()
			// Date: 05.11.2026
			// Component copy does not rewrite Design or bus references.
			//-----
			void Library::slotRequestCopyComponentVLNV(const VLNV& srcVlnv, const VLNV& destVlnv)
			{
				StartCopyVlnv(srcVlnv, destVlnv);
			}

			//-----
			// Function: Library::slotRequestCopyBusDefinitionVLNV()
			// Date: 05.11.2026
			// Bus copy also copies child Abstraction Definitions inside the Behavior.
			//-----
			void Library::slotRequestCopyBusDefinitionVLNV(const VLNV& srcVlnv, const VLNV& destVlnv)
			{
				StartCopyVlnv(srcVlnv, destVlnv);
			}

			//-----
			// Function: Library::slotRequestCopyAbstractionDefinitionVLNV()
			// Date: 05.11.2026
			// AbsDef copy keeps the original busType.
			//-----
			void Library::slotRequestCopyAbstractionDefinitionVLNV(const VLNV& srcVlnv, const VLNV& destVlnv)
			{
				StartCopyVlnv(srcVlnv, destVlnv);
			}

			//-----
			// Function: Library::slotCopyVlnvFinished()
			// Date: 05.11.2026
			// Hide Busy on the GUI thread and refresh library models only after a successful copy.
			// Changed: 18.12.2026 — Do not reset the tree. slotAddVLNV already inserted the copy.
			// Reveal that VLNV, then open Component, Bus, or AbsDef editor.
			//-----
			void Library::slotCopyVlnvFinished()
			{
				_CopyVlnvInProgress = false;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
				// Destination is only valid for this finished copy. Added: 18.12.2026
				VLNV const destVlnv = _CopyVlnvDest;
				_CopyVlnvDest = VLNV();
				if (_CopyVlnvWatcher.isNull() || !_CopyVlnvWatcher->isFinished())
				{
					return;
				}
				if (!_CopyVlnvWatcher->result() || !destVlnv.isValid())
				{
					return;
				}
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (handler.isNull() || !handler->contains(destVlnv))
				{
					return;
				}
				// Changed: 18.12.2026 — Queued reveal runs after the editor tab is created.
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestRevealVlnv(destVlnv);
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenVlnv(destVlnv);
			}

			//-----
			// Function: Library::slotProjectLibraryNewBusAddRequest()
			// Date: 25.08.2026
			// Create busDef + absDef under project library path; open resulting VLNV.
			//-----
			void Library::slotProjectLibraryNewBusAddRequest(VLNV const& busVlnv)
			{
				QString msg;

				Q_ASSERT(busVlnv.isValid());
				Q_ASSERT(busVlnv.getType() == VLNV::BUSDEFINITION);

				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (handler->contains(busVlnv))
				{
					msg = QString("Duplicate bus definition. The Project Library already contains:\n%1").arg(busVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Bus", msg);
					return;
				}

				QString dirVlnv = AwmProperties::Inst()->Project_Default_awm()->library_vlnv(busVlnv);

				QSharedPointer<AL_IPXACTModels::BusDefinition> busDef =
					QSharedPointer<AL_IPXACTModels::BusDefinition>(new AL_IPXACTModels::BusDefinition(busVlnv));
				if (!handler->writeModelToFile(dirVlnv, busDef))
				{
					msg = QString("Fail to save busdefinition\n%1").arg(busVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Bus", msg);
					return;
				}
				else
				{
					QStringList msgList;
					msgList.append(QString("BusDefinition Xml Created\nPATH=%1").arg(busVlnv.toString()));
					msgList.append(QString("\tVLNV=%1").arg(busVlnv.toString()));
					msgList.append(QString("\tPath=%1").arg(dirVlnv));
					emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Design_ProjectLibaray, ELogType::Info, msgList);
				}

				VLNV absVlnv = busVlnv;
				QString absDefName = busVlnv.getName();
				absDefName = absDefName.remove(".busDef", Qt::CaseInsensitive);
				absVlnv.setName(absDefName + ".absDef");
				absVlnv.setType(VLNV::ABSTRACTIONDEFINITION);
				if (!handler->contains(absVlnv))
				{
					QSharedPointer<AL_IPXACTModels::Kactus2Value> vendorExtension(
						new AL_IPXACTModels::Kactus2Value("AWM:version", "v.1.0"));

					QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef =
						QSharedPointer<AL_IPXACTModels::AbstractionDefinition>(
							new AL_IPXACTModels::AbstractionDefinition(absVlnv, vendorExtension));
					absDef->setBusType(busVlnv);
					if (!handler->writeModelToFile(dirVlnv, absDef))
					{
						msg = QString("Fail to save abstract\n%1").arg(busVlnv.toString());
						emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Bus", msg);
						return;
					}
					else
					{
						QStringList msgList;
						msgList.append(QString("AbstractionDefinition Xml Created\nPATH=%1").arg(busVlnv.toString()));
						msgList.append(QString("\tVLNV=%1").arg(absVlnv.toString()));
						msgList.append(QString("\tPath=%1").arg(dirVlnv));
						emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Design_ProjectLibaray, ELogType::Info, msgList);
					}
				}

				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenVlnv(busVlnv);
			}

			//-----
			// Function: Library::slotProjectLibraryNewComponentAddRequest()
			// Date: 25.08.2026
			// Changed: 26.08.2026 — Emit Project Library Component Wizard before open VLNV.
			// Write component to project library directory; run wizard then open VLNV.
			// Changed: 14.09.2026 — Do not auto-run Component Wizard after New IP; open editor only.
			//-----
			void Library::slotProjectLibraryNewComponentAddRequest(
				AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier,
				AL_IPXACTModels::KactusAttribute::Firmness firmness,
				QVector<AL_IPXACTModels::TagData> tags,
				VLNV const& compVlnv,
				QString const& directory)
			{
				QString msg;

				Q_ASSERT(compVlnv.isValid());

				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (handler->contains(compVlnv))
				{
					msg = QString("Duplicate Component definition. The Project Library already contains:\n%1").arg(compVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Component", msg);
					return;
				}

				QSharedPointer<AL_IPXACTModels::Component> component =
					QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(compVlnv));

				component->setHierarchy(prodHier);
				component->setFirmness(firmness);
				component->setTags(tags);
				component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);
				component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

				if (!handler->writeModelToFile(directory, component))
				{
					msg = QString("Error saving file to disk.\n%1").arg(compVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(/*title*/"New Component", msg);
					return;
				}

				QStringList msgList;
				msgList.append(QString("Component Xml Created\nPATH=%1").arg(compVlnv.toString()));
				msgList.append(QString("\tVLNV=%1").arg(compVlnv.toString()));
				msgList.append(QString("\tPath=%1").arg(directory));
				emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Design_ProjectLibaray, ELogType::Info, msgList);

				// Changed: 14.09.2026 — Do not auto-run Component Wizard after New IP; open editor only.
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenVlnv(compVlnv);
			}

			//-----
			// Function: Library::slotProjectLibraryNewBusAbsDefAddRequest()
			// Date: 18.10.2026
			// Write only an Abstraction Definition under library_vlnv(absVlnv).
			// Does not call or modify New Bus.
			//-----
			void Library::slotProjectLibraryNewBusAbsDefAddRequest(VLNV const& busVlnv, VLNV const& absVlnv)
			{
				QString msg;
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler = _ModelSet->ProjectLibraryHandler();
				if (!handler)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("New BusAbsDef"),
						QStringLiteral("Project Library is not available."));
					return;
				}

				// Added: 18.10.2026 — Equality ignores type, so require a BUSDEFINITION item.
				bool busFound = false;
				if (busVlnv.isValid() && busVlnv.getType() == VLNV::BUSDEFINITION)
				{
					for (VLNV const& item : handler->getAllVLNVs())
					{
						if (item.getType() == VLNV::BUSDEFINITION && item == busVlnv)
						{
							busFound = true;
							break;
						}
					}
				}
				if (!busFound)
				{
					msg = QString("The Project Library does not contain this Bus.\n%1").arg(busVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(QStringLiteral("New BusAbsDef"), msg);
					return;
				}

				if (!absVlnv.isValid() || absVlnv.getType() != VLNV::ABSTRACTIONDEFINITION)
				{
					msg = QString("Invalid BusAbsDef VLNV.\n%1").arg(absVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(QStringLiteral("New BusAbsDef"), msg);
					return;
				}

				if (handler->contains(absVlnv))
				{
					msg = QString("Duplicate BusAbsDef. The Project Library already contains:\n%1").arg(absVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(QStringLiteral("New BusAbsDef"), msg);
					return;
				}

				QString const dirVlnv = AwmProperties::Inst()->Project_Default_awm()->library_vlnv(absVlnv);
				QSharedPointer<AL_IPXACTModels::Kactus2Value> vendorExtension(
					new AL_IPXACTModels::Kactus2Value("AWM:version", "v.1.0"));
				QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef =
					QSharedPointer<AL_IPXACTModels::AbstractionDefinition>(
						new AL_IPXACTModels::AbstractionDefinition(absVlnv, vendorExtension));
				absDef->setBusType(busVlnv);
				if (!handler->writeModelToFile(dirVlnv, absDef))
				{
					msg = QString("Fail to save BusAbsDef\n%1").arg(absVlnv.toString());
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(QStringLiteral("New BusAbsDef"), msg);
					return;
				}

				QStringList msgList;
				msgList.append(QString("AbstractionDefinition Xml Created\nPATH=%1").arg(absVlnv.toString()));
				msgList.append(QString("\tVLNV=%1").arg(absVlnv.toString()));
				msgList.append(QString("\tBus=%1").arg(busVlnv.toString()));
				msgList.append(QString("\tPath=%1").arg(dirVlnv));
				emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Design_ProjectLibaray, ELogType::Info, msgList);

				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenVlnv(absVlnv);
			}

			//-----
			// Function: Library::slotProjectLibraryComponentWizardRequest()
			// Date: 01.10.2026
			// Changed: 02.10.2026 — After successful write, refresh open editors for the VLNV
			// so Physical Ports / ComponentEditorEx pick up wizard-imported ports.
			// Open Component Wizard with current Project Design/Library handlers for an existing VLNV.
			//-----
			void Library::slotProjectLibraryComponentWizardRequest(VLNV const& compVlnv)
			{
				if (!compVlnv.isValid() || compVlnv.getType() != VLNV::COMPONENT)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Component Wizard"),
						QStringLiteral("Invalid component VLNV: %1").arg(compVlnv.toString()));
					return;
				}

				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler = _ModelSet->ProjectLibraryHandler();
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler = _ModelSet->ProjectDesignHandler();
				if (libraryHandler.isNull() || designHandler.isNull())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Component Wizard"),
						QStringLiteral("Project library or design handler is not available."));
					return;
				}

				// Changed: 01.10.2026 — Defensive guard; DesignerCommand already rejects missing VLNV.
				if (!libraryHandler->contains(compVlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Component Wizard"),
						QStringLiteral("Component not found in Project Library.\n%1").arg(compVlnv.toString()));
					return;
				}

				QSharedPointer<AL_IPXACTModels::Document> document = libraryHandler->getModel(compVlnv);
				QSharedPointer<AL_IPXACTModels::Component> srcComponent =
					document.dynamicCast<AL_IPXACTModels::Component>();
				if (srcComponent.isNull())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Component Wizard"),
						QStringLiteral("Failed to load component: %1").arg(compVlnv.toString()));
					return;
				}

				QSharedPointer<AL_IPXACTModels::Component> editComponent(
					new AL_IPXACTModels::Component(*srcComponent));

				QString directory = libraryHandler->getDirectoryPath(compVlnv);
				if (directory.isEmpty() || !QDir(directory).exists())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Component Wizard"),
						QStringLiteral("Component directory is missing:\n%1").arg(directory));
					return;
				}

				QMainWindow* mainWindow = _ModelSet->MainWindow();
				AL_UI::ComponentWizard wizard(
					editComponent,
					directory,
					designHandler.get(),
					libraryHandler.get(),
					mainWindow);

				QString styleSheet(QStringLiteral("*[mandatoryField=\"true\"] { background-color: LemonChiffon; }"));
				wizard.setStyleSheet(styleSheet);

				if (wizard.exec() == QDialog::Accepted)
				{
					if (!libraryHandler->writeModelToFile(wizard.getComponent()))
					{
						emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
							QStringLiteral("Component Wizard"),
							QStringLiteral("Error saving file to disk.\n%1").arg(compVlnv.toString()));
					}
					else
					{
						// Changed: 02.10.2026 — Reload open ComponentEditorEx from Project Library cache.
						RefreshOpenEditorsForVlnv(compVlnv);
					}
				}
			}

			//-----
			// Function: Library::RefreshOpenEditorsForVlnv()
			// Date: 02.10.2026
			// Call TabDocument::refresh() on every open tab whose document VLNV matches
			// (primary + detached DrawingBoards), after Component Wizard write.
			//-----
			void Library::RefreshOpenEditorsForVlnv(VLNV const& componentVlnv)
			{
				if (!componentVlnv.isValid() || !_ModelSet)
				{
					return;
				}

				for (AL_UI::DrawingBoard* board : _ModelSet->AllDesignTabs())
				{
					if (!board)
					{
						continue;
					}

					for (int i = 0; i < board->count(); ++i)
					{
						AL_UI::TabDocument* doc =
							dynamic_cast<AL_UI::TabDocument*>(board->widget(i));
						if (!doc)
						{
							continue;
						}
						if (doc->getDocumentVLNV() != componentVlnv)
						{
							continue;
						}
						doc->refresh();
					}
				}
			}

			//-----
			// Function: Library::slotProjectLibraryRequestExportComponentToExcel()
			// Date: 22.10.2026
			// Show Metro Progress on the GUI thread; run Behavior Export on a Concurrent worker.
			//-----
			void Library::slotProjectLibraryRequestExportComponentToExcel(const VLNV& vlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyFromGlobalInProgress || _CopyFromGlobalWatcher->isRunning())
				{
					return;
				}

				QMainWindow* mainWindow = _ModelSet ? _ModelSet->MainWindow() : nullptr;
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler =
					_ModelSet ? _ModelSet->ProjectLibraryHandler() : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
				if (!mainWindow || !_BehaviorExcel)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Export to Excel"),
						QStringLiteral("Main window or Behavior is not ready."));
					return;
				}
				if (!vlnv.isValid() || !handler || !handler->contains(vlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Export to Excel"),
						QStringLiteral("Component not found in Project Library: %1").arg(vlnv.toString()));
					return;
				}

				_ExportExcelInProgress = true;
				_ExportExcelVlnv = vlnv;
				_ExcelIOIsImport = false;

				MetroDialogSettings progressSettings;
				progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
				progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
				progressSettings.AnimateShow = false;
				progressSettings.AnimateHide = false;
				progressSettings.ContentSideMarginPx = 10;

				_ExportExcelProgress = MetroProgressDialog::Show(
					mainWindow,
					QStringLiteral("Export to Excel"),
					QStringLiteral("Preparing export..."),
					progressSettings);
				if (_ExportExcelProgress)
				{
					_ExportExcelProgress->SetCancelable(false);
					_ExportExcelProgress->SetProgress(0.0);
				}

				QPointer<MetroProgressController> progressController = _ExportExcelProgress;
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryExcel> behavior = _BehaviorExcel;

				QFuture<AL_Interface::ComponentExcelExportResult> future = QtConcurrent::run(
					[behavior, vlnv, progressController]() {
						return behavior->ExportComponentToExcel(
							vlnv,
							QString(),
							[progressController](int done, int total, QString const& status) {
								if (!progressController)
								{
									return;
								}
								QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
									if (!progressController || !progressController->IsOpen())
									{
										return;
									}
									if (total > 0)
									{
										progressController->SetProgress((100.0 * done) / total);
									}
									progressController->SetMessage(status);
								}, Qt::QueuedConnection);
							});
					});

				_ExportExcelWatcher->setFuture(future);
			}

			//-----
			// Function: Library::slotProjectLibraryRequestImportComponentFromExcel()
			// Date: 22.10.2026
			// Metro Yes/No warning, file dialog, then Progress + Concurrent Import.
			//-----
			void Library::slotProjectLibraryRequestImportComponentFromExcel(const VLNV& vlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyFromGlobalInProgress || _CopyFromGlobalWatcher->isRunning())
				{
					return;
				}

				QMainWindow* mainWindow = _ModelSet ? _ModelSet->MainWindow() : nullptr;
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> handler =
					_ModelSet ? _ModelSet->ProjectLibraryHandler() : QSharedPointer<AL_AwmApi::ProjectLibraryHandler>();
				if (!mainWindow || !_BehaviorExcel)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Import All Data from Excel"),
						QStringLiteral("Main window or Behavior is not ready."));
					return;
				}
				if (!vlnv.isValid() || !handler || !handler->contains(vlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Import All Data from Excel"),
						QStringLiteral("Component not found in Project Library: %1").arg(vlnv.toString()));
					return;
				}

				QString const warningTitle = QStringLiteral("Warning : Import All Data from Excel");
				QString const warningBody = QStringLiteral(
					"Importing will replace all existing Parameters, Physical Ports, "
					"Bus interfaces, and Port maps with data from the selected Excel file.<br/><br/>"
					"<span style=\"color:#C42B1C; font-weight:bold;\">This cannot be undone.</span><br/><br/>"
					"Component: %1<br/><br/>"
					"Do you want to continue?")
					.arg(vlnv.toString().toHtmlEscaped());

				if (MetroMessageDialog::ShowWarning(
						mainWindow,
						warningTitle,
						warningBody,
						QStringLiteral("Yes"),
						QStringLiteral("No"),
						true) != EMessageDialogResult::Affirmative)
				{
					return;
				}

				QString defaultImportPath = _BehaviorExcel->GetAbsolutPath(vlnv);
				if (!defaultImportPath.isEmpty())
				{
					defaultImportPath = QDir(defaultImportPath).filePath(QStringLiteral("Export.xlsx"));
				}

				QFileDialog fileDialog(mainWindow, QStringLiteral("Import All Data from Excel"));
				fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
				fileDialog.setFileMode(QFileDialog::ExistingFile);
				fileDialog.setNameFilter(QStringLiteral("Excel files (*.xlsx)"));
				AL_UI::AwmFileDialog::ApplyPlatformPolicy(fileDialog);

				if (!defaultImportPath.isEmpty())
				{
					QFileInfo const defaultInfo(defaultImportPath);
					fileDialog.setDirectory(defaultInfo.absolutePath());
					fileDialog.selectFile(defaultInfo.fileName());
				}
				if (fileDialog.exec() != QDialog::Accepted)
				{
					return;
				}
				QStringList const selectedFiles = fileDialog.selectedFiles();
				if (selectedFiles.isEmpty())
				{
					return;
				}
				QString const selectedImportPath = selectedFiles.first();
				if (selectedImportPath.isEmpty() || !QFile::exists(selectedImportPath))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Import All Data from Excel"),
						QStringLiteral("Import file not found: %1").arg(selectedImportPath));
					return;
				}

				_ExportExcelInProgress = true;
				_ExportExcelVlnv = vlnv;
				_ExcelIOIsImport = true;

				MetroDialogSettings progressSettings;
				progressSettings.AffirmativeButtonText = QStringLiteral("Close now");
				progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
				progressSettings.AnimateShow = false;
				progressSettings.AnimateHide = false;
				progressSettings.ContentSideMarginPx = 10;

				_ExportExcelProgress = MetroProgressDialog::Show(
					mainWindow,
					QStringLiteral("Import All Data from Excel"),
					QStringLiteral("Preparing import..."),
					progressSettings);
				if (_ExportExcelProgress)
				{
					_ExportExcelProgress->SetCancelable(false);
					_ExportExcelProgress->SetProgress(0.0);
				}

				QPointer<MetroProgressController> progressController = _ExportExcelProgress;
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryExcel> behavior = _BehaviorExcel;

				QFuture<AL_Interface::ComponentExcelExportResult> future = QtConcurrent::run(
					[behavior, vlnv, selectedImportPath, progressController]() {
						AL_Interface::ComponentExcelImportResult const importResult =
							behavior->ImportComponentFromExcel(
								vlnv,
								selectedImportPath,
								[progressController](int done, int total, QString const& status) {
									if (!progressController)
									{
										return;
									}
									QMetaObject::invokeMethod(progressController, [progressController, done, total, status]() {
										if (!progressController || !progressController->IsOpen())
										{
											return;
										}
										if (total > 0)
										{
											progressController->SetProgress((100.0 * done) / total);
										}
										progressController->SetMessage(status);
									}, Qt::QueuedConnection);
								});

						AL_Interface::ComponentExcelExportResult result;
						result.success = importResult.success;
						result.errorMessage = importResult.errorMessage;
						result.outputPath = importResult.outputPath;
						result.sheetNamesWritten = importResult.sheetNamesWritten;
						return result;
					});

				_ExportExcelWatcher->setFuture(future);
			}

			//-----
			// Function: Library::slotExportExcelFinished()
			// Date: 22.10.2026
			// Close Progress and show Export/Import result. Import success refreshes open editors.
			//-----
			void Library::slotExportExcelFinished()
			{
				AL_Interface::ComponentExcelExportResult const result = _ExportExcelWatcher->result();
				bool const isImport = _ExcelIOIsImport;

				if (_ExportExcelProgress)
				{
					_ExportExcelProgress->Close();
					_ExportExcelProgress = nullptr;
				}
				_ExportExcelInProgress = false;

				QString const dialogTitle = isImport
					? QStringLiteral("Import All Data from Excel")
					: QStringLiteral("Export to Excel");

				if (!result.success)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						dialogTitle,
						result.errorMessage.isEmpty()
							? (isImport ? QStringLiteral("Import failed.") : QStringLiteral("Export failed."))
							: result.errorMessage);
					return;
				}

				if (isImport && _ExportExcelVlnv.isValid())
				{
					RefreshOpenEditorsForVlnv(_ExportExcelVlnv);
				}

				QMainWindow* mainWindow = _ModelSet ? _ModelSet->MainWindow() : nullptr;
				if (!mainWindow)
				{
					return;
				}

				MetroDialogSettings doneSettings;
				doneSettings.AffirmativeButtonText = QStringLiteral("OK");
				doneSettings.ColorScheme = EMetroDialogColorScheme::Theme;
				doneSettings.AnimateShow = false;
				doneSettings.AnimateHide = false;
				doneSettings.ContentSideMarginPx = 10;

				QStringList bodyLines;
				bodyLines << (isImport
					? QStringLiteral("Import completed successfully.")
					: QStringLiteral("Export completed successfully."));
				bodyLines << QString();
				if (_ExportExcelVlnv.isValid())
				{
					bodyLines << _ExportExcelVlnv.toString();
				}
				bodyLines << result.outputPath;
				if (!result.sheetNamesWritten.isEmpty())
				{
					QStringList sheetSummary;
					int portMapSheetCount = 0;
					for (QString const& sheetName : result.sheetNamesWritten)
					{
						if (sheetName.startsWith(QStringLiteral("Port_maps_")))
						{
							++portMapSheetCount;
						}
						else
						{
							sheetSummary << sheetName;
						}
					}
					if (portMapSheetCount > 0)
					{
						sheetSummary << QStringLiteral("Port maps: %1").arg(portMapSheetCount);
					}
					bodyLines << sheetSummary.join(QLatin1Char(','));
				}

				auto* dialog = new MetroMessageDialog(
					nullptr,
					dialogTitle,
					bodyLines.join(QLatin1Char('\n')),
					EMessageDialogStyle::Affirmative,
					doneSettings);
				dialog->SetTitleWordWrap(false);

				auto* hostWindow = new MetroWidgetDialog(mainWindow);
				hostWindow->SetShrinkToHintOnCenter(false);
				hostWindow->SetDialog(dialog);
				hostWindow->CenterOnOwner();
				QObject::connect(dialog, &MetroBaseDialog::signalFinished, hostWindow, &QDialog::accept);
				hostWindow->exec();
				hostWindow->deleteLater();
			}

		} //end of 'namespace Provider'
	} //end of 'namespace Project'
}//end of 'namespace AL_Model'
