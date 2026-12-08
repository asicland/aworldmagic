/*
 *      Created on: 10.06.2024
 *      Author: P.H.G
 *      Filename: ProjectLibraryTreeModel.h
 *      Project: AWM
 *      Description :
 *          The model that contains the AL_KactusAPI::LibraryItems to display library hierarchically.
 */
#pragma once




namespace AL_AwmApi
{

	//-----------------------------------------------------------------------------
	//! The model that contains the AL_KactusAPI::LibraryItems to display library hierarchically.
	//-----------------------------------------------------------------------------
	//class KACTUS2_API ProjectLibraryTreeModel : public QAbstractItemModel
	class AL_AWMAPI_EXPORT ProjectLibraryTreeModel : public QAbstractItemModel
	{
		Q_OBJECT

	public:

		/*! The constructor
		*
		*      @param [in] handler          The instance that manages the library.
		*      @param [in] parent           The owner of this class
		*
		*/
		ProjectLibraryTreeModel(AL_KactusAPI::LibraryInterface* handler, QObject* parent = 0);

		//! The destructor
		virtual ~ProjectLibraryTreeModel();

		/*! Get the data for the headers of this model.
		*
		*      @param [in] section          Specifies the column of the header.
		*      @param [in] orientation      The orientation of the header, only Qt::Horizontal supported.
		*      @param [in] role             Specifies the role of the data.
		*
		*      @return QVariant containing the data.
		*/
		virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;

		/*! Get the number of columns in this model
		*
		*      @param [in] parent Model index identifying the item that's column count is  wanted.
		*
		*      @return Number of columns.
		*/
		virtual int columnCount(QModelIndex const& parent = QModelIndex()) const;

		/*! Get the number of rows an item has.
		*
		*      @param [in] parent Model index identifying the item that's row count is wanted
		*
		*      @return Number of rows the item has.
		*/
		virtual int rowCount(QModelIndex const& parent = QModelIndex()) const;

		/*! Get the model index of the specified object.
		*
		*      @param [in] row      Row number of the object.
		*      @param [in] column   Column number of the object.
		*      @param [in] parent   Model index of the parent of the object.
		*
		*      @return QModelIndex that identifies the object.
		*/
		virtual QModelIndex index(int row, int column, QModelIndex const& parent = QModelIndex()) const;

		/*! Get the model index of the parent of the object
		*
		*      @param [in] child Model index that identifies the child of the object.
		*
		*      @return QModelIndex that identifies the parent of the given object.
		*/
		virtual QModelIndex parent(QModelIndex const& child) const;

		/*! Get the data associated with given object.
		*
		*      @param [in] index    Model index that identifies the object that's data is wanted.
		*      @param [in] role     Specifies the type of data wanted.
		*
		*      @return QVariant Containing the requested data.
		*/
		virtual QVariant data(QModelIndex const& index, int role = Qt::DisplayRole) const;

		/*! Does the specified item have child items or not.
		*
		*      @param [in] parent Model index identifying the object that's children are asked.
		*
		*      @return True if object has child objects.
		*/
		virtual bool hasChildren(QModelIndex const& parent = QModelIndex()) const;

		/*! Get the flags that identify possible methods for given object.
		*
		*      @param [in] index Model index identifying the object that's flags are requested.
		*
		*      @return Qt::ItemFlags that specify how the object can be handled.
		*/
		Qt::ItemFlags flags(QModelIndex const& index) const;

		/*! Get the root item of the tree.
		*
		*      @return The root item
		*/
		AL_KactusAPI::LibraryItem* getRoot() const;

		/*! Create a model index for a library item
		*
		*      @param [in] item The AL_KactusAPI::LibraryItem that's model index is wanted
		*
		*      @return QModelIndex that identifies the AL_KactusAPI::LibraryItem.
		*/
		QModelIndex index(AL_KactusAPI::LibraryItem* item);

	signals:

		// Changed: 14.10.2026 — Renamed from errorMessage. AWM signal prefix.
		//! Emit an error message to be printed to user.
		void signalErrorMessage(const QString& message);

		// Changed: 14.10.2026 — Renamed from noticeMessage. AWM signal prefix.
		//! Emit a notice message to be printed to user.
		void signalNoticeMessage(const QString& message);

		// Changed: 14.10.2026 — Renamed from openDesign. AWM signal prefix.
		//! Open the design of a component.
		void signalOpenDesign(VLNV const& vlnv, QString const& viewName);
		// Changed: 14.10.2026 — Renamed from openDesignEx. AWM signal prefix.
		void signalOpenDesignEx(VLNV const& vlnv, QString const& viewName);
		// Changed: 14.10.2026 — Renamed from openSWDesign. AWM signal prefix.
		//! Open the SW design of a component.
		void signalOpenSWDesign(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from openSystemDesign. AWM signal prefix.
		//! Open the system design of a component.
		void signalOpenSystemDesign(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from openMemoryDesign. AWM signal prefix.
		//! Open the memory design of a HW design.
		void signalOpenMemoryDesign(VLNV const& vlnv, QString const& viewName);

		// Changed: 14.10.2026 — Renamed from editItem. AWM signal prefix.
		//! Open the component in a component editor.
		void signalEditItem(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createBus. AWM signal prefix.
		//! Create a new bus definition.
		void signalCreateBus(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createAbsDef. AWM signal prefix.
		//! Create a new abstraction definition for given bus definition.
		void signalCreateAbsDef(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createComponent. AWM signal prefix.
		//! Create a new component with given vlnv.
		void signalCreateComponent(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createDesign. AWM signal prefix.
		//! Create new design with given vlnv.
		void signalCreateDesign(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createSWDesign. AWM signal prefix.
		//! Create new SW design with given vlnv.
		void signalCreateSWDesign(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createSystemDesign. AWM signal prefix.
		//! Create new system design with given vlnv.
		void signalCreateSystemDesign(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createComDef. AWM signal prefix.
		//! Create a new COM definition.
		void signalCreateComDef(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from createApiDef. AWM signal prefix.
		//! Create a new API definition.
		void signalCreateApiDef(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from removeVLNV. AWM signal prefix.
		//! Remove the specified VLNV from the library
		void signalRemoveVLNV(QList<VLNV> vlnvs);

		// Changed: 14.10.2026 — Renamed from exportItems. AWM signal prefix.
		//! Export a list of vlnv items to a new location.
		void signalExportItems(const QString& name, const QList<VLNV> list);

		//    void exportAL_KactusAPI::LibraryItems(const QString& name);

		// Changed: 14.10.2026 — Renamed from showErrors. AWM signal prefix.
			//! Shows errors about the item at the given index.
		void signalShowErrors(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from invalidateFilter. AWM signal prefix.
		//! Refresh the item filtering because changes have been made
		void signalInvalidateFilter();

		// Changed: 14.10.2026 — Renamed from refreshDialer. AWM signal prefix.
		//! Items have changed so th VLNVDialer should refresh itself.
		void signalRefreshDialer();

	public slots:

		// Changed: 14.10.2026 — Renamed from onOpenDesign. AWM slot prefix. 
		//! Open the selected hierarchical design
		void slotOpenDesign(QModelIndex const& index, QString const& viewName);
#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
		// Changed: 14.10.2026 — Renamed from onOpenDesignEx. AWM slot prefix.
		void slotOpenDesignEx(QModelIndex const& index, QString const& viewName);
#endif
		// Changed: 14.10.2026 — Renamed from onOpenMemoryDesign. AWM slot prefix.
		//! Open the selected memory design.
		void slotOpenMemoryDesign(QModelIndex const& index, QString const& viewName);

		// Changed: 14.10.2026 — Renamed from onOpenSWDesign. AWM slot prefix.
		//! Open the selected hierarchical SW design
		void slotOpenSWDesign(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onOpenSystemDesign. AWM slot prefix.
		//! Open the selected hierarchical system design
		void slotOpenSystemDesign(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onOpenDocument. AWM slot prefix.
		//! Open the selected document e.g. component or bus definition.
		void slotOpenDocument(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateNewComponent. AWM slot prefix.
		//! Create new component
		void slotCreateNewComponent(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateNewDesign. AWM slot prefix.
		//! Create new design
		void slotCreateNewDesign(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateNewSWDesign. AWM slot prefix.
		//! Create new SW design
		void slotCreateNewSWDesign(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateNewSystemDesign. AWM slot prefix.
		//! Create new system design
		void slotCreateNewSystemDesign(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onDeleteItem. AWM slot prefix.
		//! When delete is selected in search view
		void slotDeleteItem(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onExportItem. AWM slot prefix.
		//! When export is selected in search view
		void slotExportItem(QModelIndex const& index);

		//    void OnExportAL_KactusAPI::LibraryItem();

		// Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix.
			//! Shows errors about the item at the given index.
		void slotShowErrors(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateBus. AWM slot prefix.
		//! Create a new bus definition
		void slotCreateBus(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateAbsDef. AWM slot prefix.
		//! Create a new abstraction definition for given bus definition.
		void slotCreateAbsDef(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateComDef. AWM slot prefix.
		//! Create a new COM definition
		void slotCreateComDef(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onCreateApiDef. AWM slot prefix.
		//! Create a new API definition
		void slotCreateApiDef(QModelIndex const& index);

		// Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
		//! Remove the specified vlnv branch from the tree.
		void slotRemoveVLNV(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from onAddVLNV. AWM slot prefix.
		//! Add the specified vlnv branch to the tree.
		void slotAddVLNV(VLNV const& vlnv);

		// Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
		//! Reset the model.
		void slotResetModel();

		/*! This function should be called when an IP-XACT document has changed.
		 *
		 * Function updates the hierarchical model so that changes made to the document are visible.
		 *
		 *      @param [in] vlnv Identifies the document that changed.
		*/
		// Changed: 14.10.2026 — Renamed from onDocumentUpdated. AWM slot prefix.
		void slotDocumentUpdated(VLNV const& vlnv);

	private:
		//! No copying
		ProjectLibraryTreeModel(const ProjectLibraryTreeModel& other);

		//! No assignment
		ProjectLibraryTreeModel& operator=(const ProjectLibraryTreeModel& other);

		/*! Removes an item from the treeModel
		 *
		 *      @param [in] toRemove     The AL_KactusAPI::LibraryItem that is the highest-level item to remove.
		*/
		void removeLibraryItem(AL_KactusAPI::LibraryItem* toRemove);

		/*!
		 *  Validates the given item and possible sub-items.
		 *
		 *      @param [in] item   The item to validate.
		 *
		 *      @return True, if the item is valid, otherwise false.
		 */
		bool validate(AL_KactusAPI::LibraryItem* item);

		//-----------------------------------------------------------------------------
		// Data.
		//-----------------------------------------------------------------------------

		/*! The root of the tree.
		 *
		 * The LibraryTreeFilter owns the root item and the root item owns it's child items.
		*/
		AL_KactusAPI::LibraryItem* rootItem_;

		//! The instance that manages the library.
		AL_KactusAPI::LibraryInterface* handler_;
	};

} // end of 'namespace AL_AwmApi'
