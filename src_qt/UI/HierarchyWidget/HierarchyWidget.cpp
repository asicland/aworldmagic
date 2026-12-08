#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HierarchyWidget.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 01.07.2011
//
// Description:
// The container for hierarchy view and hierarchy filter.
//-----------------------------------------------------------------------------

#include "HierarchyWidget.h"





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HierarchyWidget::HierarchyWidget()
    //-----------------------------------------------------------------------------
    HierarchyWidget::HierarchyWidget(AL_KactusAPI::LibraryInterface* handler, AL_KactusAPI::HierarchyModel* dataModel, QWidget *parent):
    QWidget(parent), 
    filter_(new HierarchyFilter(handler, this)),
    view_(this, handler, filter_),
    model_(dataModel)
    {
	    Q_ASSERT_X(handler, "HierarchyWidget constructor", "Null AL_KactusAPI::LibraryInterface pointer given as parameter");
	    Q_ASSERT_X(dataModel, "HierarchyWidget constructor", "Null AL_KactusAPI::HierarchyModel pointer given as parameter");

	    QHBoxLayout* layout = new QHBoxLayout(this);
	    layout->addWidget(&view_);
	    layout->setContentsMargins(0, 0, 0, 0);

	    filter_->setSourceModel(dataModel);
	    view_.setModel(filter_);

	    view_.sortByColumn(0, Qt::AscendingOrder);
	    view_.setColumnWidth(0, 200);

	    setupConnections(dataModel);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyWidget::~HierarchyWidget()
    //-----------------------------------------------------------------------------
    HierarchyWidget::~HierarchyWidget()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyWidget::setupConnections()
    //-----------------------------------------------------------------------------
    void HierarchyWidget::setupConnections(AL_KactusAPI::HierarchyModel* dataModel)
    {

        connect(&view_, SIGNAL(inputMessage(const QString&)),
            this, SIGNAL(inputMessage(const QString&)), Qt::UniqueConnection);

        connect(&view_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

        connect(&view_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — HierarchyModel slots use the slot prefix. View signal names stay.
        connect(&view_, &HierarchyView::openItem,
            dataModel, &AL_KactusAPI::HierarchyModel::slotOpenItem, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::openDesign,
            dataModel, &AL_KactusAPI::HierarchyModel::slotOpenDesign, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::openMemoryDesign,
            dataModel, &AL_KactusAPI::HierarchyModel::slotOpenMemoryDesign, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewComponent,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewComponent, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewDesign,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewDesign, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewSWDesign,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewSWDesign, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewSystemDesign,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewSystemDesign, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewBus,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewBus, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewAbsDef,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewAbsDef, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewComDef,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewComDef, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewComDef,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewComDef, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewApiDef,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewApiDef, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::createNewApiDef,
            dataModel, &AL_KactusAPI::HierarchyModel::slotCreateNewApiDef, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::deleteItem,
            dataModel, &AL_KactusAPI::HierarchyModel::slotDeleteItem, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::exportItem,
            dataModel, &AL_KactusAPI::HierarchyModel::slotExportItem, Qt::UniqueConnection);
        connect(&view_, &HierarchyView::showErrors,
            dataModel, &AL_KactusAPI::HierarchyModel::slotShowErrors, Qt::UniqueConnection);

        connect(&view_, SIGNAL(componentSelected(const VLNV&)),
            this, SIGNAL(componentSelected(const VLNV&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — HierarchyModel signal uses the signal prefix.
        connect(dataModel, &AL_KactusAPI::HierarchyModel::signalInvalidateFilter,
            filter_, &HierarchyFilter::invalidate, Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyWidget::selectItems()
    //-----------------------------------------------------------------------------
    void HierarchyWidget::selectItems(VLNV const& vlnv)
    {
	    // if vlnv is not valid
	    if (!vlnv.isValid())
        {
		    // do not select anything
		    view_.clearSelection();
	    }

	    // convert the model indexes to view indexes
	    QModelIndexList viewIndexes;
	    for (QModelIndex const& index : model_->findIndexes(vlnv))
        {
		    if (index.isValid())
            {
			    viewIndexes.append(filter_->mapFromSource(index));
            }
	    }

        if (viewIndexes.isEmpty() == false)
        {
            view_.setCurrentIndex(viewIndexes.first());
        }

	    view_.setSelectedIndexes(viewIndexes);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyWidget::getFilter()
    //-----------------------------------------------------------------------------
    AL_AwmApi::LibraryFilter* HierarchyWidget::getFilter() const
    {
        return filter_;
    }

}; // end of 'namespace AL_UI'