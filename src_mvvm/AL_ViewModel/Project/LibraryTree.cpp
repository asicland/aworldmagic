#include <AL_ViewModel/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/Project/LibraryTree.h>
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
		// QDrag must be owned by a QWidget. The library leaf is a QML item, so the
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
	}
}

namespace AL_ViewModel
{
	namespace Project
	{
		LibraryTree::LibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
			: Base(modelMain, parent)
			, _ProjectLibraryHandler(modelMain->ModelProject()->GetProjectLibraryHandler())
			, _Filter(new LibraryTreeFilter(_ProjectLibraryHandler.get(), this))
		{
			// ADD THIS LINE: Set the source model on the filter
			_Filter->setSourceModel(_ProjectLibraryHandler->getTreeModel());

			connect(modelMain->ModelGlobalLibrary().get(),
				SIGNAL(signalCreateNewIPDone(QSharedPointer<Component>, QString const&, bool)),
				this,
				SLOT(slotCreateNewIPDone(QSharedPointer<Component>, QString const&, bool)));

			connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &LibraryTree::slotDesignDiagramNotifyUserComponentSelected);
		}

		const QAbstractItemModel* LibraryTree::GetModelData()
		{
			//return this->GetModelMain()->GetModelProject()->GetProjectLibraryHandler()->getTreeModel();
			return _Filter.get();
		}

		void LibraryTree::SetupSignal(QObject* qmlObject)
		{
			_QmlObject = qmlObject;
			
			connect(qmlObject, SIGNAL(signalLeafItemClicked(int, int, QVariant)), this,	SLOT(slotLeafItemClicked(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalLeafItemDoubleClicked(int, int, QVariant)), this, SLOT(slotLeafItemDoubleClicked(int, int, QVariant)));
			// Changed: 08.10.2026 — One QML signal carries xmlKind and openExternally.
			connect(qmlObject, SIGNAL(signalOpenLibraryXmlRequested(int, int, QVariant, int, bool)), this, SLOT(slotOpenLibraryXmlRequested(int, int, QVariant, int, bool)));
			connect(qmlObject, SIGNAL(signalOpenContainingFolderRequested(int, int, QVariant)), this, SLOT(slotOpenContainingFolderRequested(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalOpenFolderRequested(int, int, QVariant)), this, SLOT(slotOpenFolderRequested(int, int, QVariant)));
			// Added: 02.10.2026 — Component Wizard (SSOT: signalProjectLibraryComponentWizardRequest).
			connect(qmlObject, SIGNAL(signalOpenComponentWizard(int, int, QVariant)), this, SLOT(slotOpenComponentWizard(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalDragStarted(int, int, QVariant)), this, SLOT(slotDragStarted(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalCopyThisVlnv(int, int, QVariant)), this, SLOT(slotCopyThisVlnv(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalDeleteThisVlnv(int, int, QVariant)), this, SLOT(slotDeleteThisVlnv(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalRenameThisVlnv(int, int, QVariant)), this, SLOT(slotRenameThisVlnv(int, int, QVariant)));
			// Added: 22.10.2026 — Component bulk Excel export/import.
			connect(qmlObject, SIGNAL(signalExportComponentToExcel(int, int, QVariant)), this, SLOT(slotExportComponentToExcel(int, int, QVariant)));
			connect(qmlObject, SIGNAL(signalImportComponentFromExcel(int, int, QVariant)), this, SLOT(slotImportComponentFromExcel(int, int, QVariant)));
			// Added: 19.10.2026 — Leaf Copy to Clipboard uses CopyVlnvFieldToClipboard.
			connect(qmlObject, SIGNAL(signalCopyLeafToClipboardRequested(int, int, QVariant, QString)), this, SLOT(slotCopyLeafToClipboardRequested(int, int, QVariant, QString)));
			connect(qmlObject, SIGNAL(signalNewIPRequested()), this, SLOT(slotNewIPRequested()));
			connect(qmlObject, SIGNAL(signalNewIORequested()), this, SLOT(slotNewIORequested()));
			// Added: 27.10.2026 — Component leaf New Design Wrapper uses the dialog signal.
			connect(qmlObject, SIGNAL(signalNewDesignWrapper(int, int, QVariant)), this, SLOT(slotNewDesignWrapper(int, int, QVariant)));

			// Changed: 09.09.2026 — Push projectOpen into QML; refresh after open/close/reload.
			connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectManualReloadDone,
				this, &LibraryTree::slotProjectManualReloadDone, Qt::UniqueConnection);
			// Added: 18.12.2026 — Reveal the copied VLNV after slotAddVLNV has updated the view.
			connect(AwmSignal2::GetInst(),
				&AwmSignal2::signalProjectLibraryRequestRevealVlnv,
				this,
				&LibraryTree::slotRevealVlnv,
				static_cast<Qt::ConnectionType>(Qt::QueuedConnection | Qt::UniqueConnection));
			SyncProjectOpenToQml();
		}

		//-----
		// Function: LibraryTree::slotRevealVlnv()
		// Date: 18.12.2026
		// Expand only the destination path and focus the version leaf.
		//-----
		void LibraryTree::slotRevealVlnv(const VLNV& vlnv)
		{
			if (!_QmlObject || !vlnv.isValid())
			{
				return;
			}

			QMetaObject::invokeMethod(_QmlObject, "revealItemWithVLNV",
				Q_ARG(QVariant, vlnv.getVendor()),
				Q_ARG(QVariant, vlnv.getLibrary()),
				Q_ARG(QVariant, vlnv.getName()),
				Q_ARG(QVariant, vlnv.getVersion()));
		}

		//-----
		// Function: LibraryTree::ProjectOpen()
		// Date: 09.09.2026
		// True when Project_Default Dir is set (same open/close criterion as Loader).
		// Changed: 09.09.2026 — Null-safe Inst/Project_Default before Dir().
		//-----
		bool LibraryTree::ProjectOpen() const
		{
			AwmProperties* const props = AwmProperties::Inst();
			if (!props)
			{
				return false;
			}

			QSharedPointer<AL_Comm::Props::Project::Default const> projectDefault = props->Project_Default();
			if (!projectDefault)
			{
				return false;
			}

			return !projectDefault->Dir().isEmpty();
		}

		//-----
		// Function: LibraryTree::SyncProjectOpenToQml()
		// Date: 09.09.2026
		// Sets TreeView.projectOpen so empty-space menu can gate without ViewModel Q_PROPERTY.
		//-----
		void LibraryTree::SyncProjectOpenToQml()
		{
			if (!_QmlObject)
			{
				return;
			}

			_QmlObject->setProperty("projectOpen", ProjectOpen());
		}

		//-----
		// Function: LibraryTree::slotProjectManualReloadDone()
		// Date: 09.09.2026
		// Keep QML projectOpen in sync after project open/close/reload.
		//-----
		void LibraryTree::slotProjectManualReloadDone()
		{
			SyncProjectOpenToQml();
		}

		//-----------------------------------------------------------------------------
		// Function: LibraryTree::onLeafItemClicked()
		//-----------------------------------------------------------------------------
		void LibraryTree::slotLeafItemClicked(int row, int column, QVariant modelData)
		{
			// Handle the leaf item click here
			// You can access model data through modelData
			// For example, if modelData contains a QObject*:
			// QObject* obj = modelData.value<QObject*>();

			// Or if you need to get the model index:
			// QModelIndex index = ... (you'll need to get this from the model)
#if 0
			QModelIndex index = modelData.value<QModelIndex>();
			if (index.isValid()) {
				AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
				VLNV vlnv = item->getVLNV();
				if (vlnv.isValid())
				{
					emit this->GetModelMain()->GetModelProject()->GetProjectLibraryHandler()->itemSelected(vlnv);
				}
			}
#endif

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit _ProjectLibraryHandler->itemSelected(vlnv);
				//emit changeDesignProtection(false);
			}
		}

		void LibraryTree::slotLeafItemDoubleClicked(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenVlnv(vlnv);
			}
		}
		
		
		//-----
		// Function: LibraryTree::slotOpenLibraryXmlRequested()
		// Date: 08.10.2026
		// Forwards the selected VLNV, XML kind, and internal/external choice.
		//-----
		void LibraryTree::slotOpenLibraryXmlRequested(int row, int column, QVariant modelData, int xmlKind, bool openExternally)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenXml(vlnv, xmlKind, openExternally);
			}
		}

		void LibraryTree::slotOpenContainingFolderRequested(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenContainingFolder(vlnv);
			}
		}

		//-----
		// Function: LibraryTree::slotOpenComponentWizard()
		// Date: 02.10.2026
		// Emit Project Library Component Wizard request for leaf VLNV (Designer Shell SSOT).
		//-----
		void LibraryTree::slotOpenComponentWizard(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT)
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryComponentWizardRequest(vlnv);
			}
		}

		void LibraryTree::slotOpenFolderRequested(int row, int column, QVariant modelData)
		{
			QString dirPath = AwmProperties::Inst()->Project_Default_awm()->library() + ConvertToDir(modelData, _Filter);

			QFileInfo dir(dirPath);

			if (dir.isDir() && dir.exists())
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestOpenFolder(dir.absoluteFilePath());
			}
		}

		//-----
		// Function: LibraryTree::slotCopyThisVlnv()
		// Changed: 09.11.2026 — Read LibraryItem::getVLNV() so the copy dialog title
		// follows Component, Bus Definition, or Abstraction Definition.
		//-----
		void LibraryTree::slotCopyThisVlnv(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)
			VLNV const vlnv = VlnvFromLibraryItem(modelData, _Filter.get());
			if (vlnv.isValid())
			{
				//emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyThisVlnvWithNewVersion(vlnv);
				emit AwmSignal2::GetInst()->signalWindowDialogProjectLibraryCopy(vlnv);
			}
		}

		void LibraryTree::slotDeleteThisVlnv(int row, int column, QVariant modelData)
		{
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid())
			{
				//emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyThisVlnvWithNewVersion(vlnv);
				emit AwmSignal2::GetInst()->signalWindowDialogProjectLibraryDelete(vlnv);
			}
		}

		//-----
		// Function: LibraryTree::slotRenameThisVlnv()
		// Date: 31.08.2026
		// Changed: 31.08.2026 — Emit current VLNV and ProjectLibrary source; dialog
		// loads Vendor/Library/Name candidates from the handler singleton.
		// Preserve Bus/Component type via LibraryItem::getVLNV().
		//-----
		void LibraryTree::slotRenameThisVlnv(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			QModelIndex index = modelData.value<QModelIndex>();
			if (!index.isValid() || _Filter.isNull())
			{
				return;
			}

			QModelIndex sourceIndex = _Filter->mapToSource(index);
			if (!sourceIndex.isValid())
			{
				return;
			}

			auto* item = static_cast<AL_KactusAPI::LibraryItem*>(sourceIndex.internalPointer());
			if (item == nullptr)
			{
				return;
			}

			VLNV const currentVlnv = item->getVLNV();
			if (!currentVlnv.isValid())
			{
				return;
			}

			emit AwmSignal2::GetInst()->signalWindowDialogChangeVLNV(
				currentVlnv,
				EVlnvTreeSource::ProjectLibrary);
		}

		//-----
		// Function: LibraryTree::slotExportComponentToExcel()
		// Date: 22.10.2026
		// Emit Project Library bulk Export.xlsx request for the selected Component VLNV.
		//-----
		void LibraryTree::slotExportComponentToExcel(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT)
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestExportComponentToExcel(vlnv);
			}
		}

		//-----
		// Function: LibraryTree::slotImportComponentFromExcel()
		// Date: 22.10.2026
		// Emit Project Library bulk Import from Excel request for the selected Component VLNV.
		//-----
		void LibraryTree::slotImportComponentFromExcel(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)
			VLNV vlnv = this->ConvertToVlnv(modelData, _Filter);
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT)
			{
				emit AwmSignal2::GetInst()->signalProjectLibraryRequestImportComponentFromExcel(vlnv);
			}
		}

		//-----
		// Function: LibraryTree::slotCopyLeafToClipboardRequested()
		// Changed: 06.11.2026 — kind projectPath copies the open project root and
		// does not read the leaf VLNV or document path.
		// Date: 19.10.2026
		// Copies VLNV, Name, XML Path, or Folder Path for the selected library leaf.
		//-----
		void LibraryTree::slotCopyLeafToClipboardRequested(int row, int column, QVariant modelData, QString const& kind)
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
			if (!vlnv.isValid() || _ProjectLibraryHandler.isNull())
			{
				return;
			}

			AL_Comm::Utils::CopyVlnvFieldToClipboard(
				vlnv,
				_ProjectLibraryHandler->getPath(vlnv),
				kind);
		}

		//-----
		// Function: LibraryTree::slotNewIPRequested()
		// Date: 31.08.2026
		// Same emit as MainMenuBar::slotProjectNewIP (Project > New > IP).
		// Changed: 09.09.2026 — Skip when project is closed (empty Project_Default Dir).
		//-----
		void LibraryTree::slotNewIPRequested()
		{
			if (!ProjectOpen())
			{
				return;
			}

			emit AwmSignal2::GetInst()->signalWindowDialogProjectNewIP();
		}

		//-----
		// Function: LibraryTree::slotNewIORequested()
		// Date: 31.08.2026
		// Same emit as MainMenuBar::slotProjectNewIO (Project > New > IO).
		// Changed: 09.09.2026 — Skip when project is closed (empty Project_Default Dir).
		//-----
		void LibraryTree::slotNewIORequested()
		{
			if (!ProjectOpen())
			{
				return;
			}

			emit AwmSignal2::GetInst()->signalWindowDialogProjectNewIO();
		}

		//-----
		// Function: LibraryTree::slotNewDesignWrapper()
		// Date: 27.10.2026
		// Open Design Wrapper with the selected Project Library Component VLNV.
		//-----
		void LibraryTree::slotNewDesignWrapper(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			VLNV const vlnv = VlnvFromLibraryItem(modelData, _Filter.get());
			if (!vlnv.isValid() || vlnv.getType() != VLNV::COMPONENT)
			{
				return;
			}

			emit AwmSignal2::GetInst()->signalWindowDialogProjectNewDesignWrapper(vlnv);
		}

		void LibraryTree::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
		{
			AL_UI::ComponentItem* component = (AL_UI::ComponentItem*)componentItem;
			VLNV vlnv = component->componentModel()->getVlnv();

			if (vlnv.isValid()) {
				if (_ProjectLibraryHandler->contains(vlnv)) {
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

		//-----
		// Function: LibraryTree::slotDragStarted()
		// Changed: 17.12.2026 — Drag from the QQuickWidget under the cursor and also
		// store vendor|library|name|version|type so a tear-off window can rebuild the VLNV.
		//-----
		void LibraryTree::slotDragStarted(int row, int column, QVariant modelData)
		{
			Q_UNUSED(row)
			Q_UNUSED(column)

			QModelIndex index = modelData.value<QModelIndex>();
			if (!index.isValid() || !_QmlObject)
				return;

			QModelIndex sourceIndex = _Filter->mapToSource(index);
			if (!sourceIndex.isValid())
				return;

			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(sourceIndex.internalPointer());
			if (!item)
				return;

			VLNV vlnv = item->getVLNV();
			if (!vlnv.isValid())
				return;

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

	} // end of 'namespace Project'

}; // end of 'namespace AL_ViewModels'

