#include <Global/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ProjectTreeExWidget.cpp
//-----------------------------------------------------------------------------
// Project: AMW
// Author: P.HG
// Date: 04.06.2024
//
// Description:
// ProjectTreeExWidget is the widget that displays the library content in a tree.
//-----------------------------------------------------------------------------

#include <QObject>
#include <QVBoxLayout>

#include <KactusAPI/ProjectTreeExModel.h>

#include "ProjectTreeExFilter.h"
#include "ProjectTreeExView.h"
#include "ProjectTreeExWidget.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ProjectTreeExWidget::ProjectTreeExWidget()
    //-----------------------------------------------------------------------------
    ProjectTreeExWidget::ProjectTreeExWidget(AL_KactusAPI::LibraryInterface* handler, AL_KactusAPI::ProjectTreeExModel* projectTreeExModel, QWidget* parent):
        QTabWidget(parent),
    //QWidget(parent),
        projectTreeExFilter_(new ProjectTreeExFilter(handler, this)),
        projectTreeExView_(handler, projectTreeExFilter_, this),
        projectTreeExModel_(projectTreeExModel)
    {
        QWidget *designTab = new QWidget;
        QWidget *libraryTab = new QWidget;

        projectTreeExFilter_->setSourceModel(projectTreeExModel);

        // set view to use ProjectTreeExFilter as source model
        projectTreeExView_.setModel(projectTreeExFilter_);

	    // the layout to manage the visible items in the widget
        QVBoxLayout* designLayout = new QVBoxLayout(this);
        designLayout->addWidget(&projectTreeExView_);
        designLayout->setContentsMargins(0, 0, 0, 0);

        designTab->setLayout(designLayout);

        addTab(designTab, tr("Design"));
        addTab(libraryTab, tr("Library"));

        setupProjectTreeConnections(projectTreeExModel);

        projectTreeExView_.sortByColumn(0, Qt::AscendingOrder);
        projectTreeExView_.setHeaderHidden(true);


    //    addTreeViewTab("Tab 1", model1);
    //    addTreeViewTab("Tab 2", model2);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectTreeExWidget::~ProjectTreeExWidget()
    //-----------------------------------------------------------------------------
    ProjectTreeExWidget::~ProjectTreeExWidget()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ProjectTreeExWidget::setupProjectTreeConnections()
    //-----------------------------------------------------------------------------
    void ProjectTreeExWidget::setupProjectTreeConnections(AL_KactusAPI::ProjectTreeExModel* dataModel)
    {
        connect(&projectTreeExView_, SIGNAL(errorMessage(QString const&)),
            this, SIGNAL(errorMessage(QString const&)), Qt::UniqueConnection);

        connect(&projectTreeExView_, SIGNAL(noticeMessage(QString const&)),
		    this, SIGNAL(noticeMessage(QString const&)), Qt::UniqueConnection);

	    // Changed: 14.10.2026 — ProjectTreeExModel slots use the slot prefix.
        // View signal names stay. Slots the model does not declare stay commented.
        connect(&projectTreeExView_, &ProjectTreeExView::openComponent,
		        dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenDocument, Qt::UniqueConnection);
        connect(&projectTreeExView_, &ProjectTreeExView::openDesign,
		        dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenDesign, Qt::UniqueConnection);
#if MEMORYDESIGNMENU_SUPPORT_20231229 == 1
        connect(&projectTreeExView_, &ProjectTreeExView::openMemoryDesign,
            dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenMemoryDesign, Qt::UniqueConnection);
#endif // MEMORYDESIGNMENU_SUPPORT_20231229
#if SWDESIGNMENU_SUPPORT_20231229 == 1
        connect(&projectTreeExView_, &ProjectTreeExView::openSWDesign,
                dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenSWDesign, Qt::UniqueConnection);
        connect(&projectTreeExView_, &ProjectTreeExView::createNewSWDesign,
                dataModel, &AL_KactusAPI::ProjectTreeExModel::slotCreateNewSWDesign, Qt::UniqueConnection);
#endif // SWDESIGNMENU_SUPPORT_20231229
#if SYSTEMMENU_SUPPORT_20231229 == 1
        connect(&projectTreeExView_, &ProjectTreeExView::openSystemDesign,
            dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenSystemDesign, Qt::UniqueConnection);
#endif // SYSTEMMENU_SUPPORT_20231229
#if SYSTEMDESIGNMENU_SUPPORT_20231229 == 1
        connect(&projectTreeExView_, &ProjectTreeExView::createNewSystemDesign,
                dataModel, &AL_KactusAPI::ProjectTreeExModel::slotCreateNewSystemDesign, Qt::UniqueConnection);
#endif // SYSTEMDESIGNMENU_SUPPORT_20231229
        // connect(&projectTreeExView_, &ProjectTreeExView::createNewComponent, dataModel, ...);
        // connect(&projectTreeExView_, &ProjectTreeExView::createNewDesign, dataModel, ...);
        connect(&projectTreeExView_, &ProjectTreeExView::openBus,
		        dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenDocument, Qt::UniqueConnection);
        connect(&projectTreeExView_, &ProjectTreeExView::openCatalog,
            dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenDocument, Qt::UniqueConnection);
        // connect(&projectTreeExView_, &ProjectTreeExView::createBus, dataModel, ...);
        // connect(&projectTreeExView_, &ProjectTreeExView::createAbsDef, dataModel, ...);
        connect(&projectTreeExView_, &ProjectTreeExView::openComDef,
                dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenDocument, Qt::UniqueConnection);
        // connect(&projectTreeExView_, &ProjectTreeExView::createComDef, dataModel, ...);
        connect(&projectTreeExView_, &ProjectTreeExView::openApiDef,
                dataModel, &AL_KactusAPI::ProjectTreeExModel::slotOpenDocument, Qt::UniqueConnection);
        // connect(&projectTreeExView_, &ProjectTreeExView::createApiDef, dataModel, ...);
#if DELETEMENU_SUPPORT_20231229 == 1
        connect(&projectTreeExView_, &ProjectTreeExView::deleteItem,
		        dataModel, &AL_KactusAPI::ProjectTreeExModel::slotDeleteItem, Qt::UniqueConnection);
#endif // DELETEMENU_SUPPORT_20231229

    //	connect(&projectTreeExView_, &ProjectTreeExView::exportItem,
    //		dataModel, &AL_KactusAPI::ProjectTreeExModel::slotExportItem, Qt::UniqueConnection);

        connect(&projectTreeExView_, SIGNAL(exportItem()), this, SIGNAL(exportItem()), Qt::UniqueConnection);

        connect(&projectTreeExView_, SIGNAL(importItem()), this, SIGNAL(importItem()), Qt::UniqueConnection);

        connect(&projectTreeExView_, &ProjectTreeExView::showErrors,
            dataModel, &AL_KactusAPI::ProjectTreeExModel::slotShowErrors, Qt::UniqueConnection);

        connect(&projectTreeExView_, SIGNAL(itemSelected(const VLNV&)),
                this, SIGNAL(itemSelected(const VLNV&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — ProjectTreeExModel signal uses the signal prefix.
        connect(dataModel, &AL_KactusAPI::ProjectTreeExModel::signalInvalidateFilter,
            projectTreeExFilter_, &ProjectTreeExFilter::invalidate, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectTreeExWidget::selectItem()
    //-----------------------------------------------------------------------------
    void ProjectTreeExWidget::selectItem(VLNV const& vlnv)
    {	
	    // if vlnv is not valid
	    if (!vlnv.isValid())
        {
            projectTreeExView_.clearSelection();
	    }
	
	    // find the item to be selected
        AL_KactusAPI::LibraryItem* item = projectTreeExModel_->getRoot()->findItem(vlnv);

	    // If item is not found then print an error message telling user that library is corrupted.
	    if (!item)
        {
		    emit errorMessage(tr("Selected item was not found, library is corrupted."));
		    return;
	    }

	    // create an index to the item
        QModelIndex filteredIndex = projectTreeExFilter_->mapFromSource(projectTreeExModel_->index(item));
	
	    // tell view to select the item
        projectTreeExView_.setCurrentIndex(filteredIndex);
    }

    //-----------------------------------------------------------------------------
    // Function: ProjectTreeExWidget::getFilter()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryFilter* ProjectTreeExWidget::getFilter() const
    {
        return projectTreeExFilter_;
    }

}; // end of 'namespace AL_UI'