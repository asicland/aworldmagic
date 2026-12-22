#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/Project/Design.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Utils/CopyPathToClipboard.h>

#include <UI/HWDesign/HWComponentItem.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: DragSourceWidget()
		// Date: 17.12.2026
		// QDrag must be owned by a QWidget. The design leaf is a QML item, so the
		// source is the QQuickWidget under the cursor.
		//-----
		QWidget* DragSourceWidget()
		{
			return QApplication::widgetAt(QCursor::pos());
		}

		//-----
		// Function: SetVlnvDragPayload()
		// Date: 17.12.2026
		// Keeps the in-window image VLNV and adds a five-field text form.
		// Type strings such as ipxact:abstractionDefinition contain ':', so '|' separates the fields.
		//-----
		void SetVlnvDragPayload(QMimeData* mimeData, VLNV const& vlnv)
		{
			mimeData->setImageData(QVariant::fromValue(vlnv));

			QString const payload =
				vlnv.getVendor() + QLatin1Char('|')
				+ vlnv.getLibrary() + QLatin1Char('|')
				+ vlnv.getName() + QLatin1Char('|')
				+ vlnv.getVersion() + QLatin1Char('|')
				+ vlnv.getTypestr();
			mimeData->setData(QStringLiteral("application/x-vlnv"), payload.toUtf8());
		}

		// Prefer AWM NewDesign view name "hierarchical"; else first hierarchical view
		// (e.g. RVM "hierarchy"). Empty if the component has no hierarchical view.
		// Added: 26.11.2026
		QString ResolveHierarchicalViewName(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& handler,
			VLNV const& vlnv)
		{
			if (handler.isNull() || !vlnv.isValid())
			{
				return QString();
			}

			QSharedPointer<AL_IPXACTModels::Document> document = handler->getModel(vlnv);
			QSharedPointer<AL_IPXACTModels::Component> component =
				document.dynamicCast<AL_IPXACTModels::Component>();
			if (component.isNull())
			{
				return QString();
			}

			QStringList const hierViews = component->getHierViews();
			if (hierViews.isEmpty())
			{
				return QString();
			}

			QString const awmViewName = QStringLiteral("hierarchical");
			if (hierViews.contains(awmViewName))
			{
				return awmViewName;
			}

			return hierViews.first();
		}
	}
}

namespace AL_ViewModel
{
	namespace Project
	{

		Design::Design(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
			: Base(modelMain, parent)
			, _ProjectDesignHandler(modelMain->ModelProject()->GetProjectDesignHandler())
			, _Filter(new DesignFilter(_ProjectDesignHandler.get(), this))
		{

			// ADD THIS LINE: Set the source model on the filter
			_Filter->setSourceModel(_ProjectDesignHandler->getModel());

			connect(modelMain->ModelGlobalLibrary().get(),
				SIGNAL(signalCreateNewIPDone(QSharedPointer<Component>, QString const&, bool)),
				this,
				SLOT(slotCreateNewIPDone(QSharedPointer<Component>, QString const&, bool)));

			connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &Design::slotDesignDiagramNotifyUserComponentSelected);
			
		}

		const QAbstractItemModel* Design::GetModelData()
		{
			return _Filter.get();
		}

		void Design::SetupSignal(QObject* qmlObject)
		{
			_QmlObject = qmlObject;

			connect(qmlObject, SIGNAL(signalLeafItemClicked(int, int, QVariant)), this, SLOT(slotLeafItemClicked(int, int, QVariant)));
			// Added: 22.10.2026 — Leaf drag uses the same VLNV image MIME as Project Library.
			connect(qmlObject, SIGNAL(signalDragStarted(int, int, QVariant)), this, SLOT(slotDragStarted(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalOpenComponentRequested(int, int, QVariant)), this, SLOT(slotOpenComponentRequested(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalOpenHwDesignRequested(int, int, QVariant)), this, SLOT(slotOpenHwDesignRequested(int, int, QVariant)));
#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)			
			connect(qmlObject, SIGNAL(signalOpenHwDesignExRequested(int, int, QVariant)), this, SLOT(slotOpenHwDesignExRequested(int, int, QVariant)));
#endif			
			// Changed: 08.10.2026 — One QML signal carries xmlKind and openExternally.
			connect(qmlObject, SIGNAL(signalOpenDesignXmlRequested(int, int, QVariant, int, bool)), this, SLOT(slotOpenDesignXmlRequested(int, int, QVariant, int, bool)));
			connect(qmlObject, SIGNAL(signalOpenContainingFolderRequested(int, int, QVariant)), this, SLOT(slotOpenContainingFolderRequested(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalOpenFolderRequested(int, int, QVariant)), this, SLOT(slotOpenFolderRequested(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalNewDesignRequested(int, int, QVariant)), this, SLOT(slotNewDesignRequested(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalGenerateVerilogRequested(int, int, QVariant)), this, SLOT(slotGenerateVerilogRequested(int, int, QVariant)));
			// Changed: 14.10.2026 — Leaf Verilog submenu Open in AWM / Open Externally.
			connect(qmlObject, SIGNAL(signalOpenVerilogRequested(int, int, QVariant, bool)), this, SLOT(slotOpenVerilogRequested(int, int, QVariant, bool)));
			// Changed: 15.09.2026 — Leaf menu Copy to Design.
			connect(qmlObject, SIGNAL(signalCopyToDesignRequested(int, int, QVariant)), this, SLOT(slotCopyToDesignRequested(int, int, QVariant)));
			// Changed: 17.09.2026 — Leaf menu Delete this Design.
			connect(qmlObject, SIGNAL(signalDeleteThisDesignRequested(int, int, QVariant)), this, SLOT(slotDeleteThisDesignRequested(int, int, QVariant)));
			// Changed: 14.09.2026 — Leaf menu Export/Import All Data to/from Excel.
			connect(qmlObject, SIGNAL(signalExportComponentToExcel(int, int, QVariant)), this, SLOT(slotExportComponentToExcel(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalImportComponentFromExcel(int, int, QVariant)), this, SLOT(slotImportComponentFromExcel(int, int, QVariant)));
			// Added: 19.10.2026 — Leaf Copy to Clipboard uses CopyVlnvFieldToClipboard.
			connect(qmlObject, SIGNAL(signalCopyLeafToClipboardRequested(int, int, QVariant, QString)), this, SLOT(slotCopyLeafToClipboardRequested(int, int, QVariant, QString)));

			connect(qmlObject, SIGNAL(signalSimulationBuildAndRunAllTestCase(int, int, QVariant)), this, SLOT(slotSimulationBuildAndRunAllTestCase(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalSimulationTestCaseBuildSelectDlg(int, int, QVariant)), this, SLOT(slotSimulationTestCaseBuildSelectDlg(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalSimulationTestCaseBuildAll(int, int, QVariant)), this, SLOT(slotSimulationTestCaseBuildAll(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalSimulationTestCaseRegressionSelectDlg(int, int, QVariant)), this, SLOT(slotSimulationTestCaseRegressionSelectDlg(int, int, QVariant)));
			// Changed: 19.11.2026 — Regression All TestCase is hidden. Do not connect the QML signal.
			//connect(qmlObject, SIGNAL(signalSimulationTestCaseRegressionAll(int, int, QVariant)), this, SLOT(slotSimulationTestCaseRegressionAll(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalSimulationMakeTestBench(int, int, QVariant)), this, SLOT(slotSimulationMakeTestBench(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalSimulationSyncRemoteProject(int, int, QVariant)), this, SLOT(slotSimulationSyncRemoteProject(int, int, QVariant)));

			connect(AwmProperties::Inst(), &AwmProperties::signalAwmPropProjectDefaultChanged, this, &Design::slotAwmPropProjectDefaultChanged);

			//qmlObject->setProperty("projectName", "");
		}

		//-----
		// Function: Design::slotDragStarted()
		// Changed: 17.12.2026 — Drag from the QQuickWidget under the cursor and also
		// store vendor|library|name|version|type so a tear-off window can rebuild the VLNV.
		//-----
		//-----
		// Function: Design::slotDragStarted()
		// Date: 22.10.2026
		// Starts a VLNV image drag for a Project Design leaf (see header).
		//-----
		void Design::slotDragStarted(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			if (_QmlObject == nullptr)
			{
				return;
			}

			VLNV vlnv = VlnvFromLibraryItem(modelData, _Filter.get());
			if (!vlnv.isValid())
			{
				return;
			}

			// Changed: 17.12.2026 — A QQuickItem source does not cross into the tear-off HWND.
			QWidget* dragSource = Local::DragSourceWidget();
			if (dragSource == nullptr)
			{
				return;
			}

			QMimeData* mimeData = new QMimeData();
			Local::SetVlnvDragPayload(mimeData, vlnv);

			QDrag* drag = new QDrag(dragSource);
			drag->setMimeData(mimeData);
			drag->exec(Qt::CopyAction | Qt::MoveAction);
		}

		//-----------------------------------------------------------------------------
		// Function: Design::onLeafItemClicked()
		//-----------------------------------------------------------------------------
		void Design::slotLeafItemClicked(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit _ProjectDesignHandler->itemSelected(vlnv);
				//emit changeDesignProtection(false);
			}
		}

		//-----
		// Function: Design::slotOpenComponentRequested()
		// Changed: 12.10.2026 — Open through Window::slotOpenComponent_ProjectDesign.
		//-----
		void Design::slotOpenComponentRequested(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal::GetInst()->signalOpenComponent_ProjectDesign(vlnv);
			}

		}

		//-----
		// Function: Design::slotOpenHwDesignRequested()
		// Changed: 26.11.2026 — Resolve hierarchical view via getHierViews() instead of
		// hardcoding "hierarchical" (RVM designs use "hierarchy").
		//-----
		void Design::slotOpenHwDesignRequested(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (!vlnv.isValid())
			{
				return;
			}

			QString const viewName = Local::ResolveHierarchicalViewName(_ProjectDesignHandler, vlnv);
			if (viewName.isEmpty())
			{
				emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
					QStringLiteral("HW Design"),
					QStringLiteral(
						"Component %1 has no hierarchical view.\n"
						"Open HW Design requires a view with a design or design configuration reference.")
						.arg(vlnv.toString()));
				return;
			}

			emit _ProjectDesignHandler->openDesign(vlnv, viewName);
		}

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
		// NOTE : Dev Feature
		//-----
		// Function: Design::slotOpenHwDesignExRequested()
		// Changed: 26.11.2026 — Same hierarchical view resolution as slotOpenHwDesignRequested.
		//-----
		void Design::slotOpenHwDesignExRequested(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (!vlnv.isValid())
			{
				return;
			}

			QString const viewName = Local::ResolveHierarchicalViewName(_ProjectDesignHandler, vlnv);
			if (viewName.isEmpty())
			{
				emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
					QStringLiteral("HW Design"),
					QStringLiteral(
						"Component %1 has no hierarchical view.\n"
						"Open HW Design requires a view with a design or design configuration reference.")
						.arg(vlnv.toString()));
				return;
			}

			emit _ProjectDesignHandler->openDesignEx(vlnv, viewName);
		}
#endif		

		//-----
		// Function: Design::slotOpenDesignXmlRequested()
		// Date: 08.10.2026
		// Forwards the selected VLNV, XML kind, and internal/external choice.
		//-----
		void Design::slotOpenDesignXmlRequested(int row, int column, QVariant modelData, int xmlKind, bool openExternally)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestOpenXml(vlnv, xmlKind, openExternally);
			}
		}

		void Design::slotOpenContainingFolderRequested(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestOpenContainingFolder(vlnv);
			}
		}

		void Design::slotOpenFolderRequested(int row, int column, QVariant modelData)
		{
			QString dirPath = AwmProperties::Inst()->Project_Default_awm()->designs() + ConvertToDir(modelData, _Filter);

			QFileInfo dir(dirPath);

			if (dir.isDir() && dir.exists())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestOpenFolder(dir.absoluteFilePath());
			}
		}

		void Design::slotNewDesignRequested(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);

			ALOGD( QStringLiteral("VLNV=[%1]").arg(vlnv.toDisplayString()) );
			emit AwmSignal2::GetInst()->signalWindowDialogProjectNewDesign(vlnv);
		}

		void Design::slotGenerateVerilogRequested(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignVerilogGenerate(vlnv);
			}
		}

		//-----
		// Function: Design::slotOpenVerilogRequested()
		// Date: 14.10.2026
		// Forwards the selected VLNV and internal/external choice. The Model
		// resolves the .v path, missing-file error, and open action.
		//-----
		void Design::slotOpenVerilogRequested(int row, int column, QVariant modelData, bool openExternally)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestOpenVerilog(vlnv, openExternally);
			}
		}

		//-----
		// Function: Design::slotCopyToDesignRequested()
		// Date: 15.09.2026
		// Ask MainWindow to host MetroCopyPrjDesignDialog for the selected Component VLNV.
		//-----
		void Design::slotCopyToDesignRequested(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalWindowDialogCopyToDesign(vlnv);
			}
		}

		//-----
		// Function: Design::slotDeleteThisDesignRequested()
		// Date: 17.09.2026
		// Emit Project Design Delete this Design request for the selected Component VLNV.
		//-----
		void Design::slotDeleteThisDesignRequested(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestDeleteThisDesign(vlnv);
			}
		}

		//-----
		// Function: Design::slotExportComponentToExcel()
		// Date: 14.09.2026
		// Emit Project Design bulk Export.xlsx request for the selected Component VLNV.
		//-----
		void Design::slotExportComponentToExcel(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestExportComponentToExcel(vlnv);
			}
		}

		//-----
		// Function: Design::slotImportComponentFromExcel()
		// Date: 14.09.2026
		// Emit Project Design bulk Import from Excel request for the selected Component VLNV.
		//-----
		void Design::slotImportComponentFromExcel(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignRequestImportComponentFromExcel(vlnv);
			}
		}

		//-----
		// Function: Design::slotCopyLeafToClipboardRequested()
		// Changed: 06.11.2026 — kind projectPath copies the open project root and
		// does not read the leaf VLNV or document path.
		// Date: 19.10.2026
		// Copies VLNV, Name, XML Path, or Folder Path for the selected design leaf.
		//-----
		void Design::slotCopyLeafToClipboardRequested(int row, int column, QVariant modelData, QString const& kind)
		{
			Q_UNUSED(row);
			Q_UNUSED(column);

			// Changed: 06.11.2026 — Project Path is the open project directory, not a leaf field.
			if (kind == QLatin1String("projectPath"))
			{
				AL_Comm::Utils::CopyProjectPathToClipboard();
				return;
			}

			VLNV const vlnv = VlnvFromLibraryItem(modelData, _Filter.get());
			if (!vlnv.isValid() || _ProjectDesignHandler.isNull())
			{
				return;
			}

			AL_Comm::Utils::CopyVlnvFieldToClipboard(
				vlnv,
				_ProjectDesignHandler->getPath(vlnv),
				kind);
		}

		void Design::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
		{
			AL_UI::ComponentItem* component = (AL_UI::ComponentItem*)componentItem;
			VLNV vlnv = component->componentModel()->getVlnv();

			if (vlnv.isValid()) {
				if (_ProjectDesignHandler->contains(vlnv)) {
					// Extract vendor, library, name, and version from VLNV
					QString vendor = vlnv.getVendor();
					QString library = vlnv.getLibrary();
					QString name = vlnv.getName();
					QString version = vlnv.getVersion();
					// Call QML function with 4 QString parameters
					if (_QmlObject) {
						QMetaObject::invokeMethod(_QmlObject, "selectItemWithVLNV",
							Q_ARG(QVariant, vendor),
							Q_ARG(QVariant, library),
							Q_ARG(QVariant, name),
							Q_ARG(QVariant, version));
					}
				}
			}
		}

		void Design::slotAwmPropProjectDefaultChanged(const QString& newPath)
		{
			QFileInfo finfo(newPath);
			_QmlObject->setProperty("projectName", finfo.baseName());
		}

		void Design::signalSimulationBuildAndRunAllTestCase(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignSimulationBuildAndRunAllTestCase(vlnv);
			}
		}

		void Design::slotSimulationTestCaseBuildSelectDlg(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalWindowDialogSimulationTestCaseBuildSelect(vlnv);
			}
		}

		void Design::slotSimulationTestCaseBuildAll(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseBuildAll(vlnv);
			}
		}

		void Design::slotSimulationTestCaseRegressionSelectDlg(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalWindowDialogSimulationTestCaseRegressionSelect(vlnv);
			}
		}

		// Changed: 19.11.2026 — Regression All TestCase is hidden. The slot stays in source.
		//void Design::slotSimulationTestCaseRegressionAll(int row, int column, QVariant modelData)
		//{
		//	VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
		//	if (vlnv.isValid())
		//	{
		//		emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseRegressionAll(vlnv);
		//	}
		//}

		void Design::slotSimulationMakeTestBench(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				// Changed: 18.11.2026 — Match the Make TestBench signal. This path has no
				// Select Design View result, so the view is empty and Legacy is false.
				emit AwmSignal2::GetInst()->signalProjectDesignSimulationMakeTestBench(
					vlnv,
					QString(),
					false,
					QDateTime::currentDateTime());
			}
		}

		void Design::slotSimulationSyncRemoteProject(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectDesignSimulationSyncRemoteProject(vlnv);
			}
		}
		
	} // end of 'namespace Project'

}; // end of 'namespace AL_ViewModels'

