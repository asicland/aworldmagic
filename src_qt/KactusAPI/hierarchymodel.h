//-----------------------------------------------------------------------------
// File: hierarchymodel.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 01.07.2011
//
// Description:
// Contains the items to display the library component hierarchy to user.
//-----------------------------------------------------------------------------

#pragma once

#include "hierarchyitem.h"







class LibraryData;

namespace AL_KactusAPI
{

    class LibraryInterface;

    //-----------------------------------------------------------------------------
    //! Contains the items to display the library component hierarchy to user.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API HierarchyModel : public QAbstractItemModel
    class AL_KactusAPI_EXPORT HierarchyModel : public QAbstractItemModel
    {
        Q_OBJECT

    public:

        //! Defines the columns for the model.
        enum Column
        {
    	    OBJECT_COLUMN = 0,
    	    INSTANCE_COLUMN,
    	    COLUMN_COUNT
        };

        /*! The constructor
         * 
         *      @param [in] handler         The instance that manages the library.
         *      @param [in] parent          The owner of this model.
         */
        HierarchyModel(LibraryInterface* handler, QObject* parent);
    
        //! The destructor
        virtual ~HierarchyModel() = default;

        /*! Get the data for the headers of this model.
         *
         *      @param [in] section         Specifies the column of the header.
         *      @param [in] orientation     The orientation of the header, only Qt::Horizontal supported.
         *      @param [in] role            Specifies the role of the data.
         *
         *      @return QVariant containing the data.
        */
        virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;

        /*! Get the number of columns in this model
         *
         *      @param [in] parent Model index identifying the item that's column count is 
         * wanted.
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
         *      @param [in] row         Row number of the object.
         *      @param [in] column      Column number of the object.
         *      @param [in] parent      Model index of the parent of the object.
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
         *      @param [in] index Model index that identifies the object that's data is wanted.
         *      @param [in] role Specifies the type of data wanted.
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

        /*! Create a model index for a library item
         *
         *      @param [in] item The LibraryItem that's model index is wanted
         *
         *      @return QModelIndex that identifies the libraryItem.
        */
        QModelIndex index(HierarchyItem* item) const;

        /*! Count how many times the given component is instantiated in the library.
         * 
         * This function does not check if the same owner is counted multiple times
         * if same sub-component is instantiated in several components. If count that 
         * contains only unique owners then you should use getOwners().
         * 
         *      @param [in] vlnv Identifies the component that's instances are searched.
         *
         *      @return Number of found instances.
         */
        int referenceCount(VLNV const& vlnv) const;

        /*! Get the components that have instantiated the given vlnv in their design.
         * 
         * This function makes sure each owner is appended to the list only once.
         *
         *      @param [out] list           QList where the search results are appended.
         *      @param [in] vlnvToSearch    Identifies the component to search for.
         * 
         *      @return Number of owners found.
         *
        */
        virtual int getOwners(QList<VLNV>& list, VLNV const& vlnvToSearch) const;

        /*! Find model indexes of items that represent given vlnv.
         *
         *      @param [in] vlnv Identifies the objects to search for.
         *
         *      @return QModelIndexList contains indexes of items with given vlnv.
        */
        QModelIndexList findIndexes(VLNV const& vlnv);

        /*! Get the child items of given object.
         *
         *      @param [out] childList  The list where the vlnvs of the children are appended.
         *      @param [in] owner       Identifies the object that's children are searched.
         *
        */
        void getChildren(QList<VLNV>& childList, VLNV const& owner);

    public slots:

        // Changed: 14.10.2026 — Renamed from onResetModel. AWM slot prefix.
        //! Reset the model
        void slotResetModel();

        // Changed: 14.10.2026 — Renamed from onOpenDesign. AWM slot prefix.
        //! Open the selected hierarchical design
        void slotOpenDesign(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onOpenMemoryDesign. AWM slot prefix.
        //! Open the memory design of the selected design.
        void slotOpenMemoryDesign(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onOpenItem. AWM slot prefix.
       //! Open the selected component.
        void slotOpenItem(QModelIndex const& index);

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

        // Changed: 14.10.2026 — Renamed from onCreateNewBus. AWM slot prefix.
        //! Create new bus
        void slotCreateNewBus(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onCreateNewAbsDef. AWM slot prefix.
        //! Create new abstraction definition
        void slotCreateNewAbsDef(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onCreateNewComDef. AWM slot prefix.
        //! Create new COM definition
        void slotCreateNewComDef(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onCreateNewApiDef. AWM slot prefix.
        //! Create new API definition
        void slotCreateNewApiDef(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onExportItem. AWM slot prefix.
        //! When export is selected in search view
        void slotExportItem(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onDeleteItem. AWM slot prefix.
        //! When delete is selected.
        void slotDeleteItem(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix.
        //! Shows errors about the item at the given index.
        void slotShowErrors(QModelIndex const& index);

        // Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
        //! Remove the specified vlnv from the tree.
        void slotRemoveVLNV(VLNV const& vlnv);
    
        /*! This function should be called when an IP-XACT document has changed.
         * 
         * Function updates the hierarchical model so that changes made to the document are visible.
         * 
         *      @param [in] vlnv Identifies the document that changed.
        */
        // Changed: 14.10.2026 — Renamed from onDocumentUpdated. AWM slot prefix.
        void slotDocumentUpdated(VLNV const& vlnv);

    signals:

        // Changed: 14.10.2026 — Renamed from errorMessage. AWM signal prefix.
        //! Send an error message to be printed to user.
        void signalErrorMessage(const QString& msg);

        // Changed: 14.10.2026 — Renamed from noticeMessage. AWM signal prefix.
        //! Send a notification to be printed to user.
        void signalNoticeMessage(const QString& msg);

        // Changed: 14.10.2026 — Renamed from openDesign. AWM signal prefix.
        //! Open the design of a component.
        void signalOpenDesign(VLNV const& vlnv, const QString& viewName);

        // Changed: 14.10.2026 — Renamed from openMemoryDesign. AWM signal prefix.
        //! Open the memory design of a component.
        void signalOpenMemoryDesign(VLNV const& vlnv, const QString& viewName);

        // Changed: 14.10.2026 — Renamed from openSWDesign. AWM signal prefix.
        //! Open the SW design of a component.
        void signalOpenSWDesign(VLNV const& vlnv, const QString& viewName);

        // Changed: 14.10.2026 — Renamed from openSystemDesign. AWM signal prefix.
        //! Open the system design of a component.
        void signalOpenSystemDesign(VLNV const& vlnv, const QString& viewName);

        // Changed: 14.10.2026 — Renamed from editItem. AWM signal prefix.
        //! Open the component in a component editor.
        void signalEditItem(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createBusDef. AWM signal prefix.
        //! Create a new bus definition.
        void signalCreateBusDef(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createComponent. AWM signal prefix.
        //! Create a new component with given vlnv.
        void signalCreateComponent(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createBus. AWM signal prefix.
        //! Create a new bus with given vlnv.
        void signalCreateBus(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createAbsDef. AWM signal prefix.
        //! Create a new abstraction definition for given bus definition.
        void signalCreateAbsDef(VLNV const& busDefVLNV);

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
        //! Create a new COM definition with given vlnv.
        void signalCreateComDef(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createApiDef. AWM signal prefix.
        //! Create a new API definition with given vlnv.
        void signalCreateApiDef(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from exportItem. AWM signal prefix.
        //! Export an item to a new location.
        void signalExportItem(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from removeVLNV. AWM signal prefix.
        //! Remove the specified VLNV from the library
        void signalRemoveVLNV(QList<VLNV> vlnv);

        // Changed: 14.10.2026 — Renamed from showErrors. AWM signal prefix.
        //! Shows errors about the item at the given index.
        void signalShowErrors(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from invalidateFilter. AWM signal prefix.
        //! Refresh the item filtering because changes have been made
        void signalInvalidateFilter();

    private:
        //! No copying
        HierarchyModel(const HierarchyModel& other);

        //! No assignment
        HierarchyModel& operator=(const HierarchyModel& other);

        //! The root item of the model
        HierarchyItem* rootItem_;

        //! The instance that manages the library.
        LibraryInterface* handler_;
    };

} // end of 'namespace AL_KactusAPI'

