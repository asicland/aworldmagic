#include <AL_Model/BuildOptions.h>

#include <AL_Sim/Header.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/AwmAppLifecycle.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewFileList.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroProgressDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <UI/Common/AwmFileDialog.h>
#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Widgets/TabDocument/TabDocument.h>

#include <AL_Model/Project/Provider/Design.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>
#include <IPXACTModels/Component/Component.h>
#include <AL_Comm/Utils/OpenContainingFolder.h>
#include <AL_Comm/Utils/OpenLocalFile.h>
#include <AL_Comm/Utils/DesignVerilogModuleName.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			Design::Design(QSharedPointer<ModelSet> modelSet, QObject* parent)
				: QObject(parent)
                , _ModelSet(modelSet)
				, _reloadWatcherDesign()
				, _ExportExcelWatcher(new QFutureWatcher<AL_Interface::ComponentExcelExportResult>(this))
				, _ExportExcelInProgress(false)
				, _ExportExcelProgress(nullptr)
				, _ExcelIOIsImport(false)
				, _BehaviorExcel(AL_Behavior::IPXact::Factory::ProjectDesignExcel(modelSet->ProjectDesignHandler()))
				, _CopyToDesignWatcher(new QFutureWatcher<AL_Interface::CopyToDesignResult>(this))
				, _CopyToDesignInProgress(false)
				, _BehaviorCopyToDesign(AL_Behavior::IPXact::Factory::ProjectDesignCopy(modelSet->ProjectDesignHandler()))
				, _NewDesignWatcher(new QFutureWatcher<AL_Interface::NewDesignResult>(this))
				, _NewDesignInProgress(false)
				, _NewDesignIsWrapper(false)
				, _BehaviorNewDesign(AL_Behavior::IPXact::Factory::ProjectDesignNew(modelSet->ProjectDesignHandler()))
				, _DeleteDesignWatcher(new QFutureWatcher<AL_Interface::DeleteDesignResult>(this))
				, _DeleteDesignInProgress(false)
				, _BehaviorDeleteDesign(AL_Behavior::IPXact::Factory::ProjectDesignDelete(modelSet->ProjectDesignHandler()))
			{
				// Changed: 08.10.2026 — One Open XML signal for component, design, and
				// designcfg, opened in the internal editor or via OpenLocalFile.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestOpenXml, this, &Design::slotProjectDesignRequestOpenXml);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestOpenContainingFolder, this, &Design::slotProjectDesignRequestOpenContainingFolder);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestOpenFolder, this, &Design::slotRequestOpenFolder);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignVerilogGenerate, this, &Design::slotProjectDesignVerilogGenerate);
				// Changed: 14.10.2026 — Open generated Verilog in the editor or via OpenLocalFile.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestOpenVerilog, this, &Design::slotProjectDesignRequestOpenVerilog);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationGenerateVerilogList, this, &Design::slotProjectDesignSimulationGenerateVerilogList);
				// Changed: 14.10.2026 — Open system_rtl.f in the editor or via OpenLocalFile.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignSimulationRequestOpenVerilogList, this, &Design::slotProjectDesignSimulationRequestOpenVerilogList);
				// Changed: 14.09.2026 — Project Design Excel export/import (Busy + Concurrent).
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestExportComponentToExcel,
					this, &Design::slotProjectDesignRequestExportComponentToExcel);
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestImportComponentFromExcel,
					this, &Design::slotProjectDesignRequestImportComponentFromExcel);
				connect(_ExportExcelWatcher.get(),
					&QFutureWatcher<AL_Interface::ComponentExcelExportResult>::finished,
					this,
					&Design::slotExportExcelFinished);
				// Changed: 15.09.2026 — Copy to Design (Busy + Concurrent).
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestCopyToDesign,
					this, &Design::slotProjectDesignRequestCopyToDesign);
				connect(_CopyToDesignWatcher.get(),
					&QFutureWatcher<AL_Interface::CopyToDesignResult>::finished,
					this,
					&Design::slotCopyToDesignFinished);
				// Changed: 17.09.2026 — New Design (Busy + Concurrent); was Loader MassMgr RunAsync.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectNewDesignRun,
					this, &Design::slotProjectNewDesignRun);
				// Added: 27.10.2026 — Design Wrapper shares the New Design watcher.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectNewDesignWrapperRun,
					this, &Design::slotProjectNewDesignWrapperRun);
				connect(_NewDesignWatcher.get(),
					&QFutureWatcher<AL_Interface::NewDesignResult>::finished,
					this,
					&Design::slotNewDesignFinished);
				// Changed: 17.09.2026 — Delete this Design (Warning + Busy + Concurrent).
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestDeleteThisDesign,
					this, &Design::slotProjectDesignRequestDeleteThisDesign);
				connect(_DeleteDesignWatcher.get(),
					&QFutureWatcher<AL_Interface::DeleteDesignResult>::finished,
					this,
					&Design::slotDeleteDesignFinished);
			}

			//-----
			// Function: Design::ProjectDesignXmlPath()
			// Date: 08.10.2026
			// Builds the component, design, or designcfg XML path (see header).
			//-----
			QString Design::ProjectDesignXmlPath(VLNV const& vlnv, int xmlKind) const
			{
				// xmlKind values shared with Design.qml signalOpenDesignXmlRequested. Added: 08.10.2026
				constexpr int xmlKindComponent = 0;
				constexpr int xmlKindDesign = 1;
				constexpr int xmlKindDesignCfg = 2;

				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				// Component XML path; design and designcfg files share its folder. Added: 08.10.2026
				QString const componentXmlPath = handler->getPath(vlnv);
				if (xmlKind == xmlKindComponent)
				{
					return componentXmlPath;
				}

				// ".design." or ".designcfg." placed between the VLNV name and version. Added: 08.10.2026
				QString suffix;
				if (xmlKind == xmlKindDesign)
				{
					suffix = QStringLiteral(".design.");
				}
				else if (xmlKind == xmlKindDesignCfg)
				{
					suffix = QStringLiteral(".designcfg.");
				}
				else
				{
					return QString();
				}

				// Companion file name: name + suffix + version + .xml. Added: 08.10.2026
				QString const fileName = vlnv.getName() + suffix + vlnv.getVersion() + QStringLiteral(".xml");
				return QFileInfo(componentXmlPath).absolutePath() + QStringLiteral("/") + fileName;
			}

			//-----
			// Function: Design::slotProjectDesignRequestOpenXml()
			// Date: 08.10.2026
			// Opens the resolved XML in the internal editor or via OpenLocalFile.
			//-----
			void Design::slotProjectDesignRequestOpenXml(const VLNV& vlnv, int xmlKind, bool openExternally)
			{
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!handler->contains(vlnv))
				{
					return;
				}

				// Resolved XML path for xmlKind. Added: 08.10.2026
				QString const xmlPath = ProjectDesignXmlPath(vlnv, xmlKind);
				if (xmlPath.isEmpty())
				{
					return;
				}

				// Added: 08.10.2026 — Missing companion XML must not open an empty editor tab.
				if (!QFileInfo(xmlPath).isFile())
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
			// Function: Design::ProjectDesignVerilogPath()
			// Changed: 23.10.2026 — subplat0 and subplat1 open library_vlnvName.v.
			// Date: 14.10.2026
			// Builds designs_vlnv(vlnv)/{moduleName}.v. moduleName follows
			// MetaComponent and VerilogWriterFactory. View choice follows
			// ViewSelection when lastViewName is empty.
			//-----
			QString Design::ProjectDesignVerilogPath(VLNV const& vlnv) const
			{
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!handler->contains(vlnv))
				{
					return QString();
				}

				QSharedPointer<AL_Comm::Props::Project::Default_awm const> awm =
					AwmProperties::Inst()->Project_Default_awm();
				if (!awm)
				{
					return QString();
				}

				// Same directory the generator passes to VerilogGenerator::Generate. Added: 14.10.2026
				QString const outputDirectory = awm->designs_vlnv(vlnv);
				if (outputDirectory.isEmpty())
				{
					return QString();
				}

				// VLNV name is the MetaComponent fallback when no module name is set. Added: 14.10.2026
				QString moduleName = vlnv.getName();

				QSharedPointer<AL_IPXACTModels::Document> document = handler->getModel(vlnv);
				QSharedPointer<AL_IPXACTModels::Component> component =
					document.dynamicCast<AL_IPXACTModels::Component>();
				if (component)
				{
					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> views = component->getViews();
					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstantiation>>> instantiations =
						component->getComponentInstantiations();

					// ViewSelection stores views in a QMap, so name order is the tie break. Added: 14.10.2026
					QMap<QString, QSharedPointer<AL_IPXACTModels::View>> viewsByName;
					if (views)
					{
						for (QSharedPointer<AL_IPXACTModels::View> const& view : *views)
						{
							if (view)
							{
								viewsByName.insert(view->name(), view);
							}
						}
					}

					QSharedPointer<AL_IPXACTModels::View> selectedView;
					QSharedPointer<AL_IPXACTModels::ComponentInstantiation> selectedInstantiation;
					for (QSharedPointer<AL_IPXACTModels::View> const& view : viewsByName)
					{
						QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation;
						if (instantiations && view)
						{
							QString const refName = view->getComponentInstantiationRef();
							for (QSharedPointer<AL_IPXACTModels::ComponentInstantiation> const& candidate : *instantiations)
							{
								if (candidate && candidate->name() == refName)
								{
									instantiation = candidate;
									break;
								}
							}
						}

						if (instantiation &&
							instantiation->getLanguage().compare(QStringLiteral("verilog"), Qt::CaseInsensitive) == 0)
						{
							selectedView = view;
							selectedInstantiation = instantiation;
							break;
						}
					}

					if (!selectedView && !viewsByName.isEmpty())
					{
						selectedView = viewsByName.first();
					}

					if (selectedView && !selectedInstantiation && instantiations)
					{
						QString const refName = selectedView->getComponentInstantiationRef();
						for (QSharedPointer<AL_IPXACTModels::ComponentInstantiation> const& candidate : *instantiations)
						{
							if (candidate && candidate->name() == refName)
							{
								selectedInstantiation = candidate;
								break;
							}
						}
					}

					if (selectedInstantiation && !selectedInstantiation->getModuleName().isEmpty())
					{
						moduleName = selectedInstantiation->getModuleName();
					}
				}

				// Changed: 23.10.2026 — Open the same library_vlnvName.v the generator writes.
				QString const subplatModuleName = AL_Comm::Utils::DesignVerilogModuleName::ForLibrary(
					vlnv.getLibrary(),
					vlnv.getName());
				if (!subplatModuleName.isEmpty())
				{
					moduleName = subplatModuleName;
				}

				return QDir(outputDirectory).filePath(moduleName + QStringLiteral(".v"));
			}

			//-----
			// Function: Design::slotProjectDesignRequestOpenVerilog()
			// Date: 14.10.2026
			// Opens the resolved .v in the internal editor or via OpenLocalFile.
			//-----
			void Design::slotProjectDesignRequestOpenVerilog(const VLNV& vlnv, bool openExternally)
			{
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!handler->contains(vlnv))
				{
					return;
				}

				// Resolved top-module Verilog path. Added: 14.10.2026
				QString const verilogPath = ProjectDesignVerilogPath(vlnv);
				if (verilogPath.isEmpty() || !QFileInfo(verilogPath).isFile())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Verilog"),
						QStringLiteral("File does not exist.\n%1").arg(verilogPath));
					return;
				}

				// Changed: 14.10.2026 — Both open paths succeed, so use if/else instead of return.
				if (openExternally)
				{
					// Added: 14.10.2026 — OS default app is AL_Comm::Utils::OpenLocalFile.
					if (!AL_Comm::Utils::OpenLocalFile(verilogPath))
					{
						emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
							QStringLiteral("Verilog"),
							QStringLiteral("Could not open the file in an external application.\n%1").arg(verilogPath));
					}
				}
				else
				{
					emit AwmSignal::GetInst()->signalOpenTextEditor(verilogPath, 0, 0);
				}
			}

			//-----
			// Function: Design::slotProjectDesignRequestOpenContainingFolder()
			// Changed: 05.10.2026 — Open the VLNV XML parent folder through OpenContainingFolder.
			//-----
			void Design::slotProjectDesignRequestOpenContainingFolder(const VLNV& vlnv)
			{
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (handler->contains(vlnv))
				{
					AL_Comm::Utils::OpenContainingFolder(handler->getPath(vlnv));
				}
			}

			//-----
			// Function: Design::slotRequestOpenFolder()
			// Changed: 05.10.2026 — Open the parent of dirPath through OpenContainingFolder.
			//-----
			void Design::slotRequestOpenFolder(const QString dirPath)
			{
				AL_Comm::Utils::OpenContainingFolder(dirPath);
			}

			void Design::slotProjectDesignVerilogGenerate(const VLNV& vlnv)
			{
				QSharedPointer<AL_Interface::BehaviorIPXact_VerilogGenerator> verilogGenerator = AL_Behavior::IPXact::Factory::VerilogGenerator();
				QString outputPath = AwmProperties::Inst()->Project_Default_awm()->designs_vlnv(vlnv);
				verilogGenerator->Generate(_ModelSet->ProjectDesignHandler(), _ModelSet->ProjectLibraryHandler(), vlnv, outputPath);
			}

			//-----
			// Function: Design::slotProjectDesignSimulationGenerateVerilogList()
			// Changed: 08.12.2026 — When generateVerilog is set, write each design
			// component's Verilog into the folder that contains its XML, then always
			// write the selected-view list. The legacy all-file-set list is not used.
			// Changed: 28.11.2026 — Selected-view paths use the tool server already stored by project load.
			// Changed: 18.11.2026 — Pass rtlListPathFileName into both Verilog list writers.
			// Changed: 18.11.2026 — rtlListPathFileName is the path written into the log lines.
			// Changed: 17.11.2026 — VLNV, view, and Legacy come from Select Design View.
			// The card is opened by Window before this slot. Cancel never calls it.
			// Changed: 13.10.2026 — Log a distinct Error line when either flist write fails.
			// Changed: 13.10.2026 — Log a distinct Info line after each successful flist write.
			// Changed: 13.10.2026 — Unchecked Legacy writes system_rtl.f from the selected
			//   view tree. Checked Legacy still calls SimulationGenerateVerilogList.
			// Changed: 12.10.2026 — Legacy checked runs SimulationGenerateVerilogList.
			//   Unchecked Select only logs the VLNV and view.
			// Changed: 12.10.2026 — Select one system component and view via SelectDesignViewSystem.
			//   Log that VLNV and view name. Generate call below is unchanged.
			// Changed: 12.10.2026 — List only library "system" COMPONENT VLNVs.
			// Changed: 08.10.2026 — Log checked system-name VLNVs from the check list dialog.
			// Existing SimulationGenerateVerilogList call is unchanged.
			//-----
			void Design::slotProjectDesignSimulationGenerateVerilogList(
				const VLNV& selectedVlnv,
				const QString& selectedView,
				bool generateVerilog,
				const QString& rtlListPathFileName,
				bool* succeeded)
			{
				if (succeeded != nullptr)
				{
					*succeeded = false;
				}

				// Changed: 28.11.2026 — Use the tool server stored at project load. Do not construct another one.
				QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer;
				if (_ModelSet && _ModelSet->SimulationToolServerModel())
				{
					toolServer = _ModelSet->SimulationToolServerModel()->GetSimConfigToolServer();
				}

				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentSystem> systemComponent =
					AL_Behavior::IPXact::Factory::SystemComponent(_ModelSet->ProjectDesignHandler(), _ModelSet->ProjectLibraryHandler());
				if (!systemComponent)
				{
					return;
				}

				// Changed: 08.12.2026 — Generate design components before the file list.
				if (generateVerilog)
				{
					AL_Behavior::IPXact::ProjectDesign::ViewFileList fileList(
						_ModelSet->ProjectDesignHandler(),
						_ModelSet->ProjectLibraryHandler(),
						selectedVlnv,
						selectedView);
					const AL_Behavior::IPXact::ProjectDesign::ViewDesignComponentListResult targets =
						fileList.DesignComponents();
					if (!targets.Ok)
					{
						emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
							QStringLiteral("Generate Verilog"),
							targets.Error);
						emit AwmSignal::GetInst()->signalLogWork(
							EWorkType::Design_ProjectDesign,
							ELogType::Error,
							QStringLiteral("Generate Verilog failed: %1").arg(targets.Error));
						return;
					}

					QSharedPointer<AL_Interface::BehaviorIPXact_VerilogGenerator> verilogGenerator =
						AL_Behavior::IPXact::Factory::VerilogGenerator();
					for (const AL_Behavior::IPXact::ProjectDesign::ViewDesignComponent& target : targets.Components)
					{
						const QString xmlPath = _ModelSet->ProjectDesignHandler()->getPath(target.Vlnv);
						const QString outputDirectory = QFileInfo(xmlPath).absolutePath();
						if (xmlPath.isEmpty() || outputDirectory.isEmpty()
							|| !verilogGenerator->GenerateForView(
								_ModelSet->ProjectDesignHandler(),
								_ModelSet->ProjectLibraryHandler(),
								target.Vlnv,
								target.ViewName,
								outputDirectory))
						{
							const QString error = QStringLiteral("Could not generate Verilog for %1 view=%2.")
								.arg(target.Vlnv.toString(), target.ViewName);
							emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
								QStringLiteral("Generate Verilog"),
								error);
							emit AwmSignal::GetInst()->signalLogWork(
								EWorkType::Design_ProjectDesign,
								ELogType::Error,
								QStringLiteral("Generate Verilog failed: %1").arg(error));
							return;
						}

						emit AwmSignal::GetInst()->signalLogWork(
							EWorkType::Design_ProjectDesign,
							ELogType::Info,
							QStringLiteral("Generate Verilog: wrote %1 view=%2 into %3")
								.arg(target.Vlnv.toString(), target.ViewName, outputDirectory));
					}
				}

				// Changed: 08.12.2026 — The list is always the selected view tree.
				// Changed: 18.11.2026 — Log path comes from rtlListPathFileName. The slot no
				// longer reads simulation_testbench__system_rtl_f().
				QString error;
				if (!systemComponent->SimulationGenerateVerilogListFromView(
						selectedVlnv, selectedView, rtlListPathFileName, toolServer, &error))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Generate Verilog List"),
						error);
					emit AwmSignal::GetInst()->signalLogWork(
						EWorkType::Design_ProjectDesign,
						ELogType::Error,
						QStringLiteral("Generate Verilog List (selected view) failed: %1").arg(error));
					return;
				}

				emit AwmSignal::GetInst()->signalLogWork(
					EWorkType::Design_ProjectDesign,
					ELogType::Info,
					QStringLiteral("Generate Verilog List (selected view): wrote %1 for %2 view=%3")
						.arg(rtlListPathFileName, selectedVlnv.toString(), selectedView));
				if (succeeded != nullptr)
				{
					*succeeded = true;
				}
			}

			//-----
			// Function: Design::slotProjectDesignSimulationRequestOpenVerilogList()
			// Date: 14.10.2026
			// Opens simulation_testbench__system_rtl_f in the editor or via OpenLocalFile.
			//-----
			void Design::slotProjectDesignSimulationRequestOpenVerilogList(bool openExternally)
			{
				QSharedPointer<AL_Comm::Props::Project::Default_awm const> awm =
					AwmProperties::Inst()->Project_Default_awm();
				// Same path Generate writes. Added: 14.10.2026
				QString const rtlListPath = awm
					? awm->simulation_testbench__system_rtl_f()
					: QString();
				if (rtlListPath.isEmpty() || !QFileInfo(rtlListPath).isFile())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Verilog List"),
						QStringLiteral("File does not exist.\n%1").arg(rtlListPath));
					return;
				}

				// Changed: 14.10.2026 — Both open paths succeed, so use if/else.
				if (openExternally)
				{
					if (!AL_Comm::Utils::OpenLocalFile(rtlListPath))
					{
						emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
							QStringLiteral("Verilog List"),
							QStringLiteral("Could not open the file in an external application.\n%1").arg(rtlListPath));
					}
				}
				else
				{
					emit AwmSignal::GetInst()->signalOpenTextEditor(rtlListPath, 0, 0);
				}
			}

			//-----
			// Function: Design::slotProjectDesignRequestExportComponentToExcel()
			// Date: 14.09.2026
			// Show Metro Progress on GUI thread; run Behavior Export on Concurrent worker.
			//-----
			void Design::slotProjectDesignRequestExportComponentToExcel(const VLNV& vlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyToDesignInProgress || _CopyToDesignWatcher->isRunning()
					|| _NewDesignInProgress || _NewDesignWatcher->isRunning()
					|| _DeleteDesignInProgress || _DeleteDesignWatcher->isRunning())
				{
					return;
				}

				QMainWindow* mainWindow = _ModelSet->MainWindow();
				if (!mainWindow || !_BehaviorExcel)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Export to Excel"),
						QStringLiteral("Main window or Behavior is not ready."));
					return;
				}

				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!vlnv.isValid() || !handler || !handler->contains(vlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Export to Excel"),
						QStringLiteral("Component not found in Project Design: %1").arg(vlnv.toString()));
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
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignExcel> behavior = _BehaviorExcel;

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
			// Function: Design::slotProjectDesignRequestImportComponentFromExcel()
			// Date: 14.09.2026
			// Metro Yes/No warning, file dialog, then Progress + Concurrent Import.
			// Changed: 14.09.2026 — Confirm via MetroMessageDialog::ShowWarning (rich text).
			//-----
			void Design::slotProjectDesignRequestImportComponentFromExcel(const VLNV& vlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyToDesignInProgress || _CopyToDesignWatcher->isRunning()
					|| _NewDesignInProgress || _NewDesignWatcher->isRunning()
					|| _DeleteDesignInProgress || _DeleteDesignWatcher->isRunning())
				{
					return;
				}

				QMainWindow* mainWindow = _ModelSet->MainWindow();
				if (!mainWindow || !_BehaviorExcel)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Import All Data from Excel"),
						QStringLiteral("Main window or Behavior is not ready."));
					return;
				}

				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!vlnv.isValid() || !handler || !handler->contains(vlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Import All Data from Excel"),
						QStringLiteral("Component not found in Project Design: %1").arg(vlnv.toString()));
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
				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignExcel> behavior = _BehaviorExcel;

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
			// Function: Design::slotExportExcelFinished()
			// Date: 14.09.2026
			// Close Progress and show Export/Import result on the GUI thread.
			// Changed: 18.09.2026 — On Import success, refresh open HW-Design tabs before
			// the result dialog so DrawingBoard shows the updated diagram immediately.
			//-----
			void Design::slotExportExcelFinished()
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

				// Changed: 18.09.2026 — Rebuild open design diagram(s) for the imported component.
				if (isImport && _ExportExcelVlnv.isValid())
				{
					RefreshOpenDesignTabsForComponent(_ExportExcelVlnv);
				}

				QMainWindow* mainWindow = _ModelSet->MainWindow();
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

			//-----
			// Function: Design::RefreshOpenDesignTabsForComponent()
			// Date: 18.09.2026
			// Call TabDocument::refresh() on every open Design tab whose document VLNV
			// matches the imported Component (primary + detached DrawingBoards).
			//-----
			void Design::RefreshOpenDesignTabsForComponent(VLNV const& componentVlnv)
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
			// Function: Design::slotProjectDesignRequestCopyToDesign()
			// Date: 15.09.2026
			// Show Busy on GUI thread; run Behavior Copy on Concurrent worker.
			//-----
			void Design::slotProjectDesignRequestCopyToDesign(const VLNV& srcVlnv, const VLNV& destVlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_CopyToDesignInProgress || _CopyToDesignWatcher->isRunning()
					|| _ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _NewDesignInProgress || _NewDesignWatcher->isRunning()
					|| _DeleteDesignInProgress || _DeleteDesignWatcher->isRunning())
				{
					return;
				}

				if (!_BehaviorCopyToDesign)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Copy to Design"),
						QStringLiteral("Copy Behavior is not ready."));
					return;
				}

				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!srcVlnv.isValid() || !destVlnv.isValid() || !handler || !handler->contains(srcVlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Copy to Design"),
						QStringLiteral("Source Component not found in Project Design: %1").arg(srcVlnv.toString()));
					return;
				}

				_CopyToDesignInProgress = true;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
					QStringLiteral("Copy to Design"),
					QStringLiteral("Copying %1 → %2...")
						.arg(srcVlnv.toDisplayString(), destVlnv.toDisplayString()));

				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignCopy> behavior = _BehaviorCopyToDesign;
				QFuture<AL_Interface::CopyToDesignResult> future = QtConcurrent::run(
					[behavior, srcVlnv, destVlnv]() {
						return behavior->Copy(srcVlnv, destVlnv, {});
					});
				_CopyToDesignWatcher->setFuture(future);
			}

			//-----
			// Function: Design::slotCopyToDesignFinished()
			// Date: 15.09.2026
			// Hide Busy and report Copy to Design result on the GUI thread.
			//-----
			void Design::slotCopyToDesignFinished()
			{
				AL_Interface::CopyToDesignResult const result = _CopyToDesignWatcher->result();
				_CopyToDesignInProgress = false;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

				if (!result.success)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Copy to Design"),
						result.errorMessage.isEmpty()
							? QStringLiteral("Copy to Design failed.")
							: result.errorMessage);
					return;
				}

				emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpInfo(
					QStringLiteral("Copy to Design"),
					QStringLiteral("Copied successfully.\n%1")
						.arg(result.destComponentVlnv.toDisplayString()));
			}

			//-----
			// Function: Design::slotProjectNewDesignRun()
			// Date: 17.09.2026
			// Show Busy on GUI thread; run Behavior NewDesign::Create on Concurrent worker.
			//-----
			void Design::slotProjectNewDesignRun(const VLNV& vlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_NewDesignInProgress || _NewDesignWatcher->isRunning()
					|| _ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyToDesignInProgress || _CopyToDesignWatcher->isRunning()
					|| _DeleteDesignInProgress || _DeleteDesignWatcher->isRunning())
				{
					return;
				}

				if (!_BehaviorNewDesign)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("New Design"),
						QStringLiteral("New Design Behavior is not ready."));
					return;
				}

				if (!vlnv.isValid())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("New Design"),
						QStringLiteral("Invalid VLNV."));
					return;
				}

				// Changed: 27.10.2026 — Clear the wrapper flag so a New Design result is not labeled Design Wrapper.
				_NewDesignIsWrapper = false;
				_NewDesignInProgress = true;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
					QStringLiteral("New Design"),
					QStringLiteral("Creating %1...").arg(vlnv.toDisplayString()));

				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignNew> behavior = _BehaviorNewDesign;
				QFuture<AL_Interface::NewDesignResult> future = QtConcurrent::run(
					[behavior, vlnv]() {
						return behavior->Create(vlnv, {});
					});
				_NewDesignWatcher->setFuture(future);
			}

			//-----
			// Function: Design::slotNewDesignFinished()
			// Changed: 27.10.2026 — Message title is Design Wrapper when that run is active.
			// Date: 17.09.2026
			// Hide Busy, report result, emit Done so Loader reloads Project Design tree.
			//-----
			void Design::slotNewDesignFinished()
			{
				AL_Interface::NewDesignResult const result = _NewDesignWatcher->result();
				// Changed: 27.10.2026 — Design Wrapper uses the same watcher and Done signal.
				bool const wrapper = _NewDesignIsWrapper;
				QString const title = wrapper
					? QStringLiteral("Design Wrapper")
					: QStringLiteral("New Design");
				_NewDesignIsWrapper = false;
				_NewDesignInProgress = false;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

				if (!result.success)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						title,
						result.errorMessage.isEmpty()
							? QStringLiteral("%1 failed.").arg(title)
							: result.errorMessage);
					emit AwmSignal2::GetInst()->signalProjectNewDesignDone(false, result.componentVlnv);
					return;
				}

				emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpInfo(
					title,
					QStringLiteral("Created successfully.\n%1")
						.arg(result.componentVlnv.toDisplayString()));
				emit AwmSignal2::GetInst()->signalProjectNewDesignDone(true, result.componentVlnv);
			}

			//-----
			// Function: Design::slotProjectNewDesignWrapperRun()
			// Date: 27.10.2026
			// Clone the Project Library Component on the GUI thread, then CreateWrapper.
			//-----
			void Design::slotProjectNewDesignWrapperRun(const VLNV& designVlnv, const VLNV& sourceComponentVlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_NewDesignInProgress || _NewDesignWatcher->isRunning()
					|| _ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyToDesignInProgress || _CopyToDesignWatcher->isRunning()
					|| _DeleteDesignInProgress || _DeleteDesignWatcher->isRunning())
				{
					return;
				}

				if (!_BehaviorNewDesign)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Design Wrapper"),
						QStringLiteral("New Design Behavior is not ready."));
					return;
				}

				if (!designVlnv.isValid() || !sourceComponentVlnv.isValid()
					|| sourceComponentVlnv.getType() != VLNV::COMPONENT)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Design Wrapper"),
						QStringLiteral("Invalid VLNV."));
					return;
				}

				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler = _ModelSet->ProjectLibraryHandler();
				if (libraryHandler.isNull() || !libraryHandler->contains(sourceComponentVlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Design Wrapper"),
						QStringLiteral("The Project Library does not contain this Component VLNV."));
					return;
				}

				QSharedPointer<AL_IPXACTModels::Document const> sourceDocument =
					libraryHandler->getModelReadOnly(sourceComponentVlnv);
				QSharedPointer<AL_IPXACTModels::Component const> sourceComponent =
					sourceDocument.dynamicCast<AL_IPXACTModels::Component const>();
				if (sourceComponent.isNull())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Design Wrapper"),
						QStringLiteral("Could not read the Project Library Component."));
					return;
				}

				QSharedPointer<AL_IPXACTModels::Component> clonedComponent =
					sourceComponent->clone().dynamicCast<AL_IPXACTModels::Component>();
				if (clonedComponent.isNull())
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Design Wrapper"),
						QStringLiteral("Could not read the Project Library Component."));
					return;
				}

				_NewDesignIsWrapper = true;
				_NewDesignInProgress = true;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
					QStringLiteral("Design Wrapper"),
					QStringLiteral("Creating %1...").arg(designVlnv.toDisplayString()));

				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignNew> behavior = _BehaviorNewDesign;
				QFuture<AL_Interface::NewDesignResult> future = QtConcurrent::run(
					[behavior, designVlnv, clonedComponent]() {
						return behavior->CreateWrapper(designVlnv, clonedComponent, {});
					});
				_NewDesignWatcher->setFuture(future);
			}

			//-----
			// Function: Design::slotProjectDesignRequestDeleteThisDesign()
			// Date: 17.09.2026
			// Warning confirm, close related tabs, GUI removeObject, Busy + Concurrent folder wipe.
			// Changed: 17.09.2026 — Split removeObject (GUI) from removeRecursively (Concurrent)
			// to avoid QObject thread-affinity assert in ProjectTreeExModel.
			//-----
			void Design::slotProjectDesignRequestDeleteThisDesign(const VLNV& vlnv)
			{
				if (AwmAppLifecycle::IsApplicationShuttingDown())
				{
					return;
				}
				if (_DeleteDesignInProgress || _DeleteDesignWatcher->isRunning()
					|| _ExportExcelInProgress || _ExportExcelWatcher->isRunning()
					|| _CopyToDesignInProgress || _CopyToDesignWatcher->isRunning()
					|| _NewDesignInProgress || _NewDesignWatcher->isRunning())
				{
					return;
				}

				QMainWindow* mainWindow = _ModelSet->MainWindow();
				if (!mainWindow || !_BehaviorDeleteDesign)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Delete this Design"),
						QStringLiteral("Main window or Delete Behavior is not ready."));
					return;
				}

				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler = _ModelSet->ProjectDesignHandler();
				if (!vlnv.isValid() || !handler || !handler->contains(vlnv))
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Delete this Design"),
						QStringLiteral("Component not found in Project Design: %1").arg(vlnv.toString()));
					return;
				}

				QString const warningTitle = QStringLiteral("Warning : Delete this Design");
				QString const warningBody = QStringLiteral(
					"This will delete all content of this Design and cannot be restored.\n\n%1\n\nDo you want to continue?")
					.arg(vlnv.toDisplayString());

				if (MetroMessageDialog::ShowWarning(
						mainWindow,
						warningTitle,
						warningBody,
						QStringLiteral("Continue"),
						QStringLiteral("Cancel")) != EMessageDialogResult::Affirmative)
				{
					return;
				}

				// Close open Design tabs for Component / Design / DesignCfg before file removal.
				QString baseName = vlnv.getName().trimmed();
				if (baseName.endsWith(QStringLiteral(".designcfg")))
				{
					baseName.chop(QStringLiteral(".designcfg").size());
				}
				else if (baseName.endsWith(QStringLiteral(".design")))
				{
					baseName.chop(QStringLiteral(".design").size());
				}

				VLNV const componentVLNV(
					VLNV::COMPONENT,
					vlnv.getVendor(),
					vlnv.getLibrary(),
					baseName,
					vlnv.getVersion());
				VLNV const designVLNV(
					VLNV::DESIGN,
					vlnv.getVendor(),
					vlnv.getLibrary(),
					baseName + QStringLiteral(".design"),
					vlnv.getVersion());
				VLNV const designCfgVLNV(
					VLNV::DESIGNCONFIGURATION,
					vlnv.getVendor(),
					vlnv.getLibrary(),
					baseName + QStringLiteral(".designcfg"),
					vlnv.getVersion());

				QList<VLNV> closeVlnvs;
				closeVlnvs << componentVLNV << designVLNV << designCfgVLNV;
				emit AwmSignal2::GetInst()->signalWindowsCloseDesignTabsByVlnv(closeVlnvs);

				// Changed: 17.09.2026 — removeObject on GUI thread only (tree QObject affinity);
				// Concurrent worker only removes the designs_vlnv folder.
				AL_Interface::DeleteDesignResult const objectResult =
					_BehaviorDeleteDesign->RemoveLibraryObjects(vlnv, {});
				if (!objectResult.success)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Delete this Design"),
						objectResult.errorMessage.isEmpty()
							? QStringLiteral("Failed to remove Design from the library.")
							: objectResult.errorMessage);
					return;
				}

				_DeleteDesignInProgress = true;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
					QStringLiteral("Delete this Design"),
					QStringLiteral("Deleting %1...").arg(vlnv.toDisplayString()));

				QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDelete> behavior = _BehaviorDeleteDesign;
				QFuture<AL_Interface::DeleteDesignResult> future = QtConcurrent::run(
					[behavior, vlnv]() {
						return behavior->RemoveDesignFolder(vlnv, {});
					});
				_DeleteDesignWatcher->setFuture(future);
			}

			//-----
			// Function: Design::slotDeleteDesignFinished()
			// Date: 17.09.2026
			// Hide Busy and report Delete this Design result on the GUI thread.
			//-----
			void Design::slotDeleteDesignFinished()
			{
				AL_Interface::DeleteDesignResult const result = _DeleteDesignWatcher->result();
				_DeleteDesignInProgress = false;
				emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();

				if (!result.success)
				{
					emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
						QStringLiteral("Delete this Design"),
						result.errorMessage.isEmpty()
							? QStringLiteral("Delete this Design failed.")
							: result.errorMessage);
					return;
				}

				emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpInfo(
					QStringLiteral("Delete this Design"),
					QStringLiteral("Deleted successfully.\n%1")
						.arg(result.componentVlnv.toDisplayString()));
			}
			
		} //end of 'namespace Provider'
	} //end of 'namespace Project'
}//end of 'namespace AL_Model'
