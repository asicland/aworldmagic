#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: DesignConfigurationInstantiationsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 29.01.2016
//
// Description:
// Editor for AL_IPXACTModels::DesignConfiguration instantiations.
//-----------------------------------------------------------------------------

#include "DesignConfigurationInstantiationsEditor.h"

#include "ComponentInstantiationsColumns.h"
#include "DesignInstantiationsDelegate.h"

#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsEditor::DesignConfigurationInstantiationsEditor()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationsEditor::DesignConfigurationInstantiationsEditor(
        QSharedPointer<AL_IPXACTModels::Component> component, 
        AL_KactusAPI::LibraryInterface* handler, 
        QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator, 
        QWidget* parent):
    ItemEditor(component, handler, parent),
        view_(new AL_UI_BASE::EditableTableView(this)),
        proxy_(new QSortFilterProxyModel(this)),
        model_(component->getDesignConfigurationInstantiations(), validator, this)
    {
	    proxy_->setSourceModel(&model_);	
        proxy_->setDynamicSortFilter(false);

	    view_->setModel(proxy_);    
        view_->setSortingEnabled(true);
        view_->sortByColumn(ComponentInstantiationsColumns::NAME, Qt::AscendingOrder);

	    // items can not be dragged
	    view_->setItemsDraggable(false);
        view_->setDropIndicatorShown(true);   
        view_->setDragDropMode(QAbstractItemView::DropOnly);

        view_->setItemDelegate(new DesignInstantiationsDelegate(this));

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &DesignConfigurationInstantiationsModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &DesignConfigurationInstantiationsModel::designConfigurationInstantiationAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &DesignConfigurationInstantiationsModel::designConfigurationInstantiationRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &DesignConfigurationInstantiationsModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &DesignConfigurationInstantiationsModel::onRemoveItem, Qt::UniqueConnection);

        SummaryLabel* summaryLabel = new SummaryLabel(tr("Design configuration instantiations summary"), this);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
        layout->addWidget(view_);
        layout->setContentsMargins(0, 0, 0, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsEditor::~DesignConfigurationInstantiationsEditor()
    //-----------------------------------------------------------------------------
    DesignConfigurationInstantiationsEditor::~DesignConfigurationInstantiationsEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsEditor::refresh()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationsEditor::refresh()
    {    
        proxy_->invalidate();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignConfigurationInstantiationsEditor::showEvent()
    //-----------------------------------------------------------------------------
    void DesignConfigurationInstantiationsEditor::showEvent(QShowEvent* event)
    {
        proxy_->invalidate();

	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/designConfigurationInstantiations.html");
    }

}; // end of 'namespace AL_UI'