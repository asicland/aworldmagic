#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_ViewModel/GlobalLibrary/GlobalLibraryTree.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Utils/OpenContainingFolder.h>
#include <AL_Comm/Utils/CopyPathToClipboard.h>
#include <KactusAPI/GlobalLibraryHandler.h>

#include <UI/Dialogs/NewIODialog/NewIODialog.h>
#include <UI/Dialogs/NewIPDialog/NewIPDialog.h>
#include <UI/wizards/ComponentWizard/ComponentWizard.h>

namespace AL_ViewModel
{
	namespace
	{
		namespace Local
		{
			//-----
			// Function: VendorRequiresLicense()
			// Date: 08.12.2026
			// arm.com and andes are licensed vendors. Match is exact and case-insensitive.
			//-----
			bool VendorRequiresLicense(QString const& vendor)
			{
				return vendor.compare(QStringLiteral("arm.com"), Qt::CaseInsensitive) == 0
					|| vendor.compare(QStringLiteral("andes"), Qt::CaseInsensitive) == 0;
			}

			//-----
			// Function: ShowLicenseRequiredMessage()
			// Date: 08.12.2026
			// Metro error for a licensed vendor. Copy dialogs must not open after this.
			//-----
			void ShowLicenseRequiredMessage(QString const& vendor)
			{
				emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
					QStringLiteral("Licensing"),
					QStringLiteral("Copying vendor %1 requires a license.\nPlease contact hthwang@asicland.com.").arg(vendor));
			}
		}
	}

    GlobalLibraryTree::GlobalLibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject *parent)
		: Base(modelMain, parent)
		, _QmlObject(nullptr)
    {
    }

	const QAbstractItemModel* GlobalLibraryTree::GetModelData()
	{
		return this->GetModelMain()->ModelGlobalLibrary()->GetGlobalLibraryHandler()->getTreeModel();
	}

	void GlobalLibraryTree::SetupSignal(QObject *qmlObject)
	{
		_QmlObject = qmlObject;

		connect(qmlObject, SIGNAL(signalLeafItemClicked(int, int, QVariant)),	this, SLOT(slotLeafItemClicked(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalLeafItemDoubleClicked(int, int, QVariant)), this, SLOT(slotLeafItemDoubleClicked(int, int, QVariant)));

		connect(qmlObject, SIGNAL(signalCreateIORequested(int, int, QVariant)), this, SLOT(slotCreateIORequested(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalCreateIPRequested(int, int, QVariant)), this, SLOT(slotCreateIPRequested(int, int, QVariant)));
		// Changed: 08.10.2026 — One QML signal carries xmlKind and openExternally.
		connect(qmlObject, SIGNAL(signalOpenLibraryXmlRequested(int, int, QVariant, int, bool)), this, SLOT(slotOpenLibraryXmlRequested(int, int, QVariant, int, bool)));
		connect(qmlObject, SIGNAL(signalOpenVlnvRequested(int, int, QVariant)), this, SLOT(slotOpenVlnvRequested(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalDeleteVlnvRequested(int, int, QVariant)), this, SLOT(slotDeleteVlnvRequested(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalOpenContainingFolderRequested(int, int, QVariant)), this, SLOT(slotOpenContainingFolderRequested(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalOpenFolderRequested(int, int, QVariant)), this, SLOT(slotOpenFolderRequested(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalOpenComponentWizard(int, int, QVariant)), this, SLOT(slotOpenComponentWizard(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalExportComponentToExcel(int, int, QVariant)), this, SLOT(slotExportComponentToExcel(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalImportComponentFromExcel(int, int, QVariant)), this, SLOT(slotImportComponentFromExcel(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalExportComponentToZip(int, int, QVariant)), this, SLOT(slotExportComponentToZip(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalImportFromZip()), this, SLOT(slotImportFromZip()));
		connect(qmlObject, SIGNAL(signalCopyComponentToProjectLibrary(int, int, QVariant)), this, SLOT(slotCopyComponentToProjectLibrary(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalCopyBusToProjectLibrary(int, int, QVariant)), this, SLOT(slotCopyBusToProjectLibrary(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalCopyVendorToProjectLibrary(int, int, QVariant)), this, SLOT(slotCopyVendorToProjectLibrary(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalCopyComponentToGlobalLibrary(int, int, QVariant)), this, SLOT(slotCopyComponentToGlobalLibrary(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalCopyBusToGlobalLibrary(int, int, QVariant)), this, SLOT(slotCopyBusToGlobalLibrary(int, int, QVariant)));
		connect(qmlObject, SIGNAL(signalDragStarted(int, int, QVariant)), this, SLOT(slotDragStarted(int, int, QVariant)));
		// Added: 19.10.2026 — Leaf Copy to Clipboard uses CopyVlnvFieldToClipboard.
		connect(qmlObject, SIGNAL(signalCopyLeafToClipboardRequested(int, int, QVariant, QString)), this, SLOT(slotCopyLeafToClipboardRequested(int, int, QVariant, QString)));
		// Changed: 14.09.2026 — Reveal New IP VLNV after tree reset (queued past wizard/editor).
		connect(AwmSignal2::GetInst(),
			&AwmSignal2::signalGlobalLibraryRequestRevealVlnv,
			this,
			&GlobalLibraryTree::slotRevealVlnv,
			Qt::QueuedConnection);
	}

	//-----
	// Function: GlobalLibraryTree::slotRevealVlnv()
	// Date: 14.09.2026
	// Call QML selectItemWithVLNV so the new Component is expanded and selected.
	//-----
	void GlobalLibraryTree::slotRevealVlnv(const VLNV& vlnv)
	{
		if (!_QmlObject || !vlnv.isValid())
		{
			return;
		}

		QMetaObject::invokeMethod(_QmlObject, "selectItemWithVLNV",
			Q_ARG(QVariant, vlnv.getVendor()),
			Q_ARG(QVariant, vlnv.getLibrary()),
			Q_ARG(QVariant, vlnv.getName()),
			Q_ARG(QVariant, vlnv.getVersion()));
	}

	//-----------------------------------------------------------------------------
	// Function: GlobalLibraryTree::onLeafItemClicked()
	//-----------------------------------------------------------------------------
	void GlobalLibraryTree::slotLeafItemClicked(int row, int column, QVariant modelData)
	{
		// Handle the leaf item click here
		// You can access model data through modelData
		// For example, if modelData contains a QObject*:
		// QObject* obj = modelData.value<QObject*>();

		// Or if you need to get the model index:
		// QModelIndex index = ... (you'll need to get this from the model)

		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid())
			{
				emit this->GetModelMain()->ModelGlobalLibrary()->GetGlobalLibraryHandler()->itemSelected(vlnv);
				//emit changeDesignProtection(false);
			}
		}
	}

	void GlobalLibraryTree::slotLeafItemDoubleClicked(int row, int column, QVariant modelData)
	{
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			ALOGD("");
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenVlnv(vlnv);
			}
		}
	}

	void GlobalLibraryTree::slotCreateIORequested(int row, int column, QVariant modelData)
	{
		//this->GetModelMain()->GetModelWindow()->DLG_GlobalLibraryNewIO();
		emit AwmSignal2::GetInst()->signalWindowDialogGlobalLibraryNewIO();
	}

	void GlobalLibraryTree::slotCreateIPRequested(int row, int column, QVariant modelData)
	{
		//this->GetModelMain()->GetModelWindow()->DLG_GlobalLibraryNewIP();
		emit AwmSignal2::GetInst()->signalWindowDialogGlobalLibraryNewIP();
	}

	//-----
	// Function: GlobalLibraryTree::slotOpenLibraryXmlRequested()
	// Date: 08.10.2026
	// Forwards the selected VLNV, XML kind, and internal/external choice.
	//-----
	void GlobalLibraryTree::slotOpenLibraryXmlRequested(int row, int column, QVariant modelData, int xmlKind, bool openExternally)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)

		QModelIndex index = modelData.value<QModelIndex>();
		if (!index.isValid())
		{
			return;
		}

		AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
		VLNV vlnv = item->getVLNV();
		if (vlnv.isValid())
		{
			emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenXml(vlnv, xmlKind, openExternally);
		}
	}

	void GlobalLibraryTree::slotOpenContainingFolderRequested(int row, int column, QVariant modelData)
	{
		
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid())
			{
				// TODO: Implement XML file opening logic here
				// For example, you might want to emit a signal or call a method to open the XML file
				//ALOGD("Open XML requested for VLNV: %s", vlnv.toString().toStdString().c_str());
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenContainingFolder(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotOpenFolderRequested()
	// Changed: 05.10.2026 — Open the folder-node parent through OpenContainingFolder.
	// The vendor/library/name node has no VLNV, so this no longer emits a path signal.
	//-----
	void GlobalLibraryTree::slotOpenFolderRequested(int row, int column, QVariant modelData)
	{
		QString dirPath = AwmProperties::Inst()->getDir_GlobalLibrary_Default() + ConvertToDir(modelData);

		QFileInfo dir(dirPath);

		// Changed: 05.10.2026 — Keep the exists check so a missing reconstructed path
		// does not open its parent. OpenContainingFolder resolves that parent once.
		if (dir.isDir() && dir.exists())
		{
			AL_Comm::Utils::OpenContainingFolder(dir.absoluteFilePath());
		}
	}

		
	void GlobalLibraryTree::slotOpenVlnvRequested(int row, int column, QVariant modelData)
	{
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid())
			{
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestOpenVlnv(vlnv);
			}
		}
	}

	void GlobalLibraryTree::slotDeleteVlnvRequested(int row, int column, QVariant modelData)
	{
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* child = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			Q_ASSERT(child);
			AL_KactusAPI::LibraryItem* toRemove = child->findHighestUnique();
			Q_ASSERT(toRemove);

			QList<VLNV> vlnvList = toRemove->getVLNVs().toList();
			emit AwmSignal2::GetInst()->signalGlobalLibraryRequestDeleteVlnv(vlnvList);
		}
	}

	void GlobalLibraryTree::slotOpenComponentWizard(int row, int column, QVariant modelData)
	{
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid()) {
				//emit signalRunComponentWizard(vlnv);
				emit AwmSignal2::GetInst()->signalGlobalLibraryComponentWizardRequest(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotExportComponentToExcel()
	// Changed: 08.12.2026 — Stop arm.com and andes before the Excel export request.
	// Date: 09.09.2026
	// Emit G-Lib bulk Export.xlsx request for the selected Component VLNV.
	//-----
	void GlobalLibraryTree::slotExportComponentToExcel(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not export.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestExportComponentToExcel(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotImportComponentFromExcel()
	// Changed: 08.12.2026 — Stop arm.com and andes before the Excel import request.
	// Date: 09.09.2026
	// Emit G-Lib bulk Import from Export.xlsx request for the selected Component VLNV.
	//-----
	void GlobalLibraryTree::slotImportComponentFromExcel(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not import.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestImportComponentFromExcel(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotExportComponentToZip()
	// Changed: 08.12.2026 — Stop arm.com and andes before the ZIP export request.
	// Date: 13.09.2026
	// Emit G-Lib Component ZIP export request for the selected Component VLNV.
	//-----
	void GlobalLibraryTree::slotExportComponentToZip(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not export.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestExportComponentToZip(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotImportFromZip()
	// Date: 13.09.2026
	// Emit G-Lib ZIP import request (empty-space menu; no VLNV).
	//-----
	void GlobalLibraryTree::slotImportFromZip()
	{
		emit AwmSignal2::GetInst()->signalGlobalLibraryRequestImportFromZip();
	}

	//-----
	// Function: GlobalLibraryTree::slotCopyComponentToProjectLibrary()
	// Changed: 08.12.2026 — Stop arm.com and andes before the copy-confirm dialog.
	// Date: 01.09.2026
	// Open Component copy-confirm dialog (not copy yet).
	//-----
	void GlobalLibraryTree::slotCopyComponentToProjectLibrary(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not copy.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalWindowDialogCopyGLibComponentToPrjLib(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotCopyBusToProjectLibrary()
	// Changed: 08.12.2026 — Stop arm.com and andes before the copy-confirm dialog.
	// Date: 01.09.2026
	// Open Bus copy-confirm dialog (not copy yet).
	//-----
	void GlobalLibraryTree::slotCopyBusToProjectLibrary(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::BUSDEFINITION) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not copy.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalWindowDialogCopyGLibBusToPrjLib(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotCopyComponentToGlobalLibrary()
	// Changed: 08.12.2026 — Stop arm.com and andes before the copy-confirm dialog.
	// Date: 13.09.2026
	// Request Model copy-confirm for the selected Global Component.
	//-----
	void GlobalLibraryTree::slotCopyComponentToGlobalLibrary(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::COMPONENT) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not copy.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestCopyComponentToGlobalLibrary(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotCopyBusToGlobalLibrary()
	// Changed: 08.12.2026 — Stop arm.com and andes before the copy-confirm dialog.
	// Date: 13.09.2026
	// Request Model copy-confirm for the selected Global Bus.
	//-----
	void GlobalLibraryTree::slotCopyBusToGlobalLibrary(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {
			AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			VLNV vlnv = item->getVLNV();
			if (vlnv.isValid() && vlnv.getType() == VLNV::BUSDEFINITION) {
				// Changed: 08.12.2026 — Licensed vendors show the contact error and do not copy.
				if (Local::VendorRequiresLicense(vlnv.getVendor()))
				{
					Local::ShowLicenseRequiredMessage(vlnv.getVendor());
					return;
				}
				emit AwmSignal2::GetInst()->signalGlobalLibraryRequestCopyBusToGlobalLibrary(vlnv);
			}
		}
	}

	//-----
	// Function: GlobalLibraryTree::slotCopyVendorToProjectLibrary()
	// Changed: 08.12.2026 — Stop arm.com and andes before the vendor copy request.
	// Date: 14.09.2026
	// Request Model vendor copy only when the folder node is LibraryItem::VENDOR.
	//-----
	void GlobalLibraryTree::slotCopyVendorToProjectLibrary(int row, int column, QVariant modelData)
	{
		Q_UNUSED(row)
		Q_UNUSED(column)
		QModelIndex index = modelData.value<QModelIndex>();
		if (!index.isValid())
		{
			return;
		}
		AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
		if (!item || item->getLevel() != AL_KactusAPI::LibraryItem::Level::VENDOR)
		{
			return;
		}
		QString const vendor = item->name();
		if (vendor.isEmpty())
		{
			return;
		}
		// Changed: 08.12.2026 — Licensed vendors show the contact error and do not copy.
		if (Local::VendorRequiresLicense(vendor))
		{
			Local::ShowLicenseRequiredMessage(vendor);
			return;
		}
		emit AwmSignal2::GetInst()->signalGlobalLibraryRequestCopyVendorToProjectLibrary(vendor);
	}

	void GlobalLibraryTree::slotDragStarted(int row, int column, QVariant modelData)
	{
		QModelIndex index = modelData.value<QModelIndex>();
		if (!index.isValid() || !_QmlObject)
			return;
		AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
		if (!item)
			return;
		VLNV vlnv = item->getVLNV();
		if (!vlnv.isValid())
			return;

		QMimeData* mimeData = new QMimeData();
		mimeData->setImageData(QVariant::fromValue(vlnv));

		QDrag* drag = new QDrag(_QmlObject);
		drag->setMimeData(mimeData);
		drag->exec(Qt::CopyAction | Qt::MoveAction);
	}

	//-----
	// Function: GlobalLibraryTree::slotCopyLeafToClipboardRequested()
	// Date: 19.10.2026
	// Copies VLNV, Name, XML Path, or Folder Path for the selected global leaf.
	//-----
	void GlobalLibraryTree::slotCopyLeafToClipboardRequested(int row, int column, QVariant modelData, QString const& kind)
	{
		Q_UNUSED(row);
		Q_UNUSED(column);

		VLNV const vlnv = VlnvFromLibraryItem(modelData, nullptr);
		if (!vlnv.isValid())
		{
			return;
		}

		QSharedPointer<AL_Interface::ModelMain> const modelMain = GetModelMain();
		if (modelMain.isNull() || modelMain->ModelGlobalLibrary().isNull())
		{
			return;
		}

		QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> const handler =
			modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler();
		if (handler.isNull())
		{
			return;
		}

		AL_Comm::Utils::CopyVlnvFieldToClipboard(vlnv, handler->getPath(vlnv), kind);
	}

}; // end of 'namespace AL_ViewModels'

