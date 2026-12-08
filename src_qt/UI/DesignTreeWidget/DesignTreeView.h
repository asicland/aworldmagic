//-----------------------------------------------------------------------------
// File: ProjectTreeExView.h
//-----------------------------------------------------------------------------
// Project: AMW
// Author: P.HG
// Date: 04.06.2024
//
// Description:
// The widget to display the library in a tree.
//-----------------------------------------------------------------------------

#pragma once

#include <Global/BuildOptions.h>
#include "ProjectTreeExFilter.h"

#include <UI/Views/ExpandingTreeView/ExpandingTreeView.h>
#include <KactusAPI/LibraryInterface.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! The widget to display the library in a tree.
    //-----------------------------------------------------------------------------
    class ProjectTreeExView : public ExpandingTreeView
    {
        Q_OBJECT

    public:

        /*! The constructor
        *
        *      @param [in] handler  The instance that manages the library.
        *      @param [in] filter   The class that does the filtering for the view.
        *      @param [in] parent   The owner of this widget.
        *
        */
        ProjectTreeExView(AL_KactusAPI::LibraryInterface* handler, ProjectTreeExFilter* filter, QWidget* parent = 0);

        //! The destructor.
        virtual ~ProjectTreeExView() = default;

    signals:

        //! Open the selected hierarchical design
        void openDesign(QModelIndex const& index, QString const& viewName);

        //! Open the SW design of a component
        void openSWDesign(QModelIndex const& index);

        //! Open the Memory design of a HW design.
        void openMemoryDesign(QModelIndex const& index, QString const& viewName);

        //! Open the system design of a component
        void openSystemDesign(QModelIndex const& index);

        //! Open the given object in the component editor
        void openComponent(QModelIndex const& index);

        //! Create new component
        void createNewComponent(QModelIndex const& index);

        //! Create new design
        void createNewDesign(QModelIndex const& index);

        //! Create new SW design
        void createNewSWDesign(QModelIndex const& index);

        //! Create new system design
        void createNewSystemDesign(QModelIndex const& index);

        //! Delete the selected item
        void deleteItem(QModelIndex const& index);

        //! Export the selected item and it's sub-items.
    //	void exportItem(QModelIndex const& index);
        void exportItem();

        //! Import the selected item and it's sub-items.
        void importItem();

        //! Shows errors about the selected item.
        void showErrors(QModelIndex const& index);

        //! Open bus definition in an editor
        void openBus(QModelIndex const& index);

        //! Open catalog in an editor
        void openCatalog(QModelIndex const& index);

        //! Open COM definition in an editor
        void openComDef(QModelIndex const& index);

        //! Open API definition in an editor
        void openApiDef(QModelIndex const& index);

        //! Create a new bus definition
        void createBus(QModelIndex const& index);

        //! Create a new abstraction definition for given bus def.
        void createAbsDef(QModelIndex const& index);

        //! Create a new COM definition
        void createComDef(QModelIndex const& index);

        //! Create a new API definition
        void createApiDef(QModelIndex const& index);

        //! A drag operation has been initiated.
        void dragInitiated(QModelIndex const& index);

        //! Emitted when a library item identifying single vlnv is selected.
        void itemSelected(const VLNV& vlnv);

        //! Send error message to user.
        void errorMessage(QString const& message);

        //! Send notification to user.
        void noticeMessage(QString const& message);

    public slots:

        //! Open a hierarchical component
        void onOpenDesign(QAction* viewAction);

        //! Open the SW design of a component
        void onOpenSWDesign();

        //! Open the Memory design of a HW design.
        void onOpenMemoryDesign(QAction* viewAction);

        //! Open the system design of a component
        void onOpenSystemDesign();

        //! Open component editor
        void onOpenComponent();

        //! Create new component
        void onCreateComponent();

        //! Create new design
        void onCreateDesign();

        //! Create new SW design
        void onCreateSWDesign();

        //! Create new SW design
        void onCreateSystemDesign();

        //! Called when user selects "Delete item" in contextMenu
        void onDeleteAction();

        //! Called when user selects "Export item and sub-items" in contextMenu
        void onExportAction();

        //! Called when user selects "Import item and sub-items" in contextMenu
        void onImportAction();

        //! Open bus.
        void onOpenBus();

        //! Open catalog.
        void onOpenCatalog();

        //! Open COM definition.
        void onOpenComDef();

        //! Open API definition.
        void onOpenApiDef();

        //! Create new bus.
        void onCreateBus();

        //! Create new COM definition.
        void onCreateComDef();

        //! Create new API definition.
        void onCreateApiDef();

        //! Create new abstraction definition for selected bus definition.
        void onAddSignals();

        /*! Set the index to be the current index and select and expand it.
        *
        *      @param [in] index Specified the index to be set as the current index.
        */
        virtual void setCurrentIndex(QModelIndex const& index);

        //! Open the xml of the selected IP-Xact element.
        void onOpenXml();

        //! Opens the folder that contains the IP-XACT object.
        void onOpenContainingFolder();

        //! Called when the user chooses Show Errors from the context menu.
        void onShowErrors();

    protected:

        //! The event handler for mouse double clicks
        virtual void mouseDoubleClickEvent(QMouseEvent* event);

        //! The event handler for mousePress events
        virtual void mousePressEvent(QMouseEvent* event);

        //! The event handler for mouseMove events
        virtual void mouseMoveEvent(QMouseEvent* event);

        //! The event handler for mouse release events
        virtual void mouseReleaseEvent(QMouseEvent* event);

        /*! Handler for the context menu events.
        *
        *      @param [in] event The contextMenuEvent to be handled.
        */
        virtual void contextMenuEvent(QContextMenuEvent* event);

    private slots:

        //! Called when all the children of the current index should be expanded.
        void onExpandBranches();

        //! Called when all the children of the current index should be collapsed.
        void onCollapseBranches();

    private:

        //! No assignment
        ProjectTreeExView(const ProjectTreeExView& other);

        //! No copying
        ProjectTreeExView& operator=(const ProjectTreeExView& other);

        //! Expands/collapses all child indexes recursively.
        void setChildrenExpandStates(QModelIndex index, bool expanded);

        //! Set up the actions for the context menu
        void setupActions();

        //! The instance that gives the xml objects.
        AL_KactusAPI::LibraryInterface* handler_;

        //! The filter that is used to transform model indexes 
        ProjectTreeExFilter* filter_;

        //! The starting position for drag
        QPoint startPos_;

        //! The index that is selected to be dragged
        QModelIndex dragIndex_;

        /**********************************************************************/
        // The actions for the contextMenu

        //! Open the hierarchical design of a component. Single action if only one view available, otherwise a menu.
        QAction* openHWDesignAction_;
        QMenu* openHWDesignMenu_;

#if SWDESIGNMENU_SUPPORT_20231229 == 1
        //! Open the SW design of a component
        QAction* openSWDesignAction_;
#endif

#if MEMORYDESIGNMENU_SUPPORT_20231229 == 1
        //! Action for opening a memory design. Single action if only one view is available, otherwise a menu.
        QAction* openMemoryDesignAction_;
        QMenu* openMemoryDesignMenu_;
#endif

        //! Open the component editor
        QAction* openComponentAction_;

#if NEWDESIGNMENU_SUPPORT_20231229 == 1
        //! Create new design for a component
        QAction* createNewDesignAction_;
#endif // #if NEWDESIGNMENU_SUPPORT_20231229 == 1

#if SWDESIGNMENU_SUPPORT_20231229 == 1
        //! Create new SW design for a component.
        QAction* createNewSWDesignAction_;
#endif

#if SYSTEMDESIGNMENU_SUPPORT_20231229 == 1
        //! Create new system design for a component.
        QAction* createNewSystemDesignAction_;
#endif

#if DELETEMENU_SUPPORT_20231229 == 1
        //! Delete the item from the library
        QAction* deleteAction_;
#endif

#if EXPORTMENU_PRJ_SUPPORT_20240111 == 1
        //! Export the item(s) to a new location in file system
        QAction* exportAction_;
#endif

#if EXPORTMENU_PRJ_SUPPORT_20240111 == 1
        //! Export the item(s) to a new location in file system
        QAction* importAction_;
#endif

#if SHOWERRORSMENU_SUPPORT_20231229 == 1
        //! Show errors about the item.
        QAction* showErrorsAction_;
#endif

#if BUSMENU_SUPPORT_20231229 == 1
        //! Open a bus definition
        QAction* openBusAction_;
#endif

#if CATALOGMENU_SUPPORT_20231229 == 1
        //! Open a catalog.
        QAction* openCatalogAction_;
#endif

#if ADDSIGNALSMENU_SUPPORT_20231229 == 1
        //! Create new abstraction definition for bus definition.
        QAction* addSignalsAction_;
#endif

#if COMDEFMENU_SUPPORT_20231229 == 1
        //! Open a COM definition
        QAction* openComDefAction_;
#endif

#if APIDEFMENU_SUPPORT_20231229 == 1
        //! Open an API definition
        QAction* openApiDefAction_;
#endif

#if SYSTEMMENU_SUPPORT_20231229 == 1
        //! Open an existing system for editing.
        QAction* openSystemAction_;
#endif

#if XMLMENU_SUPPORT_20231229 == 1
        //! Open the xml file to be viewed by the user.
        QAction* openXmlAction_; ion(tr("Open XML File"), this)),
#endif

#if CONTAININGFOLDERMENU_SUPPORT_20231229 == 1
        //! Action to open the containing folder.
        QAction* openContainingFolderAction_;
#endif

#if EXPANDMENU_SUPPORT_20231229 == 1
        //! Action for recursively expand all child indexes of the selected index.
        QAction* expandChilds_;

        //! Action for recursively collapse all child indexes of the selected index.
        QAction* collapseChilds_;

        //! Action to expand the whole library tree.
        QAction* expandAllAction_;

        //! Action to collapse the whole library tree
        QAction* collapseAllAction_;
#endif
    };

}; // end of 'namespace AL_UI'

