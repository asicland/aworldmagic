
#include <AL_View/BuildOptions.h>
#include "GlobalLibraryTree.h"


namespace AL_View
{
	GlobalLibraryTree::GlobalLibraryTree(QSharedPointer<AL_Interface::ViewModel> viewModel, QWidget* parent) 
		: Base(QUrl("qrc:/qml/GlobalLibrary/GlobalLibraryTree.qml"), viewModel, parent)
	{
		// Changed: 22.12.2026 — Load QML after Base can bind ModelData in LoadQml().
		this->LoadQml();
#if 0
        // Set the QML source file
        this->setSource(QUrl("qrc:/qml/GlobalLibrary/GlobalLibraryTree.qml"));

        // Optional: Set resize mode
        this->setResizeMode(QQuickWidget::SizeRootObjectToView);

        // Optional: Expose C++ objects to QML
        //qmlWidget_->rootContext()->setContextProperty("widgetWindow", this);
		this->rootContext()->setContextProperty("ModelData", (QAbstractItemModel*)viewModel->GetModelData());

		// Connect the QML signal to C++ slot
		QQuickItem* rootObject = this->rootObject();
		if (rootObject) {
			// Cast to QObject* explicitly
			QObject* qmlObject = qobject_cast<QObject*>(rootObject);
			if (qmlObject) {
				
				// Connect leafItemClicked signal from QML to C++ slot
				//connect(qmlObject, SIGNAL(leafItemClicked(int, int, QVariant)),	this, SLOT(onLeafItemClicked(int, int, QVariant)));
				viewModel->SetupSignal(qmlObject);
			}
		}

        //this->SetupConnections(dataModel);
#endif
	}


#if 0
	//-----------------------------------------------------------------------------
	// Function: GlobalLibraryTree::onLeafItemClicked()
	//-----------------------------------------------------------------------------
	void GlobalLibraryTree::onLeafItemClicked(int row, int column, QVariant modelData)
	{
		// Handle the leaf item click here
		// You can access model data through modelData
		// For example, if modelData contains a QObject*:
		// QObject* obj = modelData.value<QObject*>();

		// Or if you need to get the model index:
		// QModelIndex index = ... (you'll need to get this from the model)

		QModelIndex index = modelData.value<QModelIndex>();
		if (index.isValid()) {

			//AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(index.internalPointer());
			//VLNV vlnv = item->getVLNV();

			//if (vlnv.isValid())
			//{
			//	emit itemSelected(vlnv);
			//	//emit changeDesignProtection(false);
			//}
		}
	}

#if 0
	//-----------------------------------------------------------------------------
	// Function: GlobalLibraryTree::setupConnections()
	//-----------------------------------------------------------------------------
	void GlobalLibraryTree::SetupConnections(AL_KactusAPI::LibraryTreeModel* dataModel)
	{
#if 0
		connect(&view_, SIGNAL(noticeMessage(QString const&)),	this, SIGNAL(noticeMessage(QString const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(errorMessage(QString const&)),
			this, SIGNAL(errorMessage(QString const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createNewBus()),
			this, SIGNAL(createNewBus()), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createNewHWComponent()),
			this, SIGNAL(createNewHWComponent()), Qt::UniqueConnection);

		// connect the view to the tree model
		connect(&view_, SIGNAL(openComponent(QModelIndex const&)),
			dataModel, SLOT(slotOpenDocument(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openDesign(QModelIndex const&, QString const&)),
			dataModel, SLOT(slotOpenDesign(QModelIndex const&, QString const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openMemoryDesign(const QModelIndex&, QString const&)),
			dataModel, SLOT(slotOpenMemoryDesign(const QModelIndex&, QString const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openSWDesign(QModelIndex const&)),
			dataModel, SLOT(slotOpenSWDesign(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openSystemDesign(QModelIndex const&)),
			dataModel, SLOT(slotOpenSystemDesign(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createNewComponent(QModelIndex const&)),
			dataModel, SLOT(slotCreateNewComponent(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createNewDesign(QModelIndex const&)),
			dataModel, SLOT(slotCreateNewDesign(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createNewSWDesign(QModelIndex const&)),
			dataModel, SLOT(slotCreateNewSWDesign(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createNewSystemDesign(QModelIndex const&)),
			dataModel, SLOT(slotCreateNewSystemDesign(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openBus(QModelIndex const&)),
			dataModel, SLOT(slotOpenDocument(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openCatalog(QModelIndex const&)),
			dataModel, SLOT(slotOpenDocument(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createBus(QModelIndex const&)),
			dataModel, SLOT(slotCreateBus(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createAbsDef(QModelIndex const&)),
			dataModel, SLOT(slotCreateAbsDef(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openComDef(QModelIndex const&)),
			dataModel, SLOT(slotOpenDocument(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createComDef(QModelIndex const&)),
			dataModel, SLOT(slotCreateComDef(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(openApiDef(QModelIndex const&)),
			dataModel, SLOT(slotOpenDocument(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(createApiDef(QModelIndex const&)),
			dataModel, SLOT(slotCreateApiDef(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(deleteItem(QModelIndex const&)),
			dataModel, SLOT(slotDeleteItem(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(exportItem(QModelIndex const&)),
			dataModel, SLOT(slotExportItem(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(showErrors(QModelIndex const&)),
			dataModel, SLOT(slotShowErrors(QModelIndex const&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(itemSelected(const VLNV&)),
			this, SIGNAL(itemSelected(const VLNV&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(changeDesignProtection(bool const&)),
			this, SIGNAL(changeDesignProtection(bool const&)), Qt::UniqueConnection);

		//connect(dataModel, &AL_KactusAPI::LibraryTreeModel::signalInvalidateFilter, filter_, &QSortFilterProxyModel::invalidate, Qt::UniqueConnection);
#endif
	}
#endif

#endif

} // end of 'namespace AL_UI'



