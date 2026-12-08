#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// File: DesignInstantiationsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 28.01.2016
//
// Description:
// Editor for design instantiations.
//-----------------------------------------------------------------------------

#include "DesignInstantiationsEditor.h"

#include "ComponentInstantiationsColumns.h"
#include "DesignInstantiationsDelegate.h"

#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsEditor::DesignInstantiationsEditor()
    //-----------------------------------------------------------------------------
    DesignInstantiationsEditor::DesignInstantiationsEditor(QSharedPointer<AL_IPXACTModels::Component> component, 
        AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_KactusAPI::Validator::InstantiationsValidator> validator, QWidget* parent):
    ItemEditor(component, handler, parent),
        view_(new AL_UI_BASE::EditableTableView(this)),
        proxy_(new QSortFilterProxyModel(this)),
        model_(component->getDesignInstantiations(), validator, this)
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
        connect(&model_, &DesignInstantiationsModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &DesignInstantiationsModel::designInstantiationAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&model_, &DesignInstantiationsModel::designInstantiationRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &DesignInstantiationsModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &DesignInstantiationsModel::onRemoveItem, Qt::UniqueConnection);

        SummaryLabel* summaryLabel = new SummaryLabel(tr("Design instantiations summary"), this);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
        layout->addWidget(view_);
        layout->setContentsMargins(0, 0, 0, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsEditor::~DesignInstantiationsEditor()
    //-----------------------------------------------------------------------------
    DesignInstantiationsEditor::~DesignInstantiationsEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsEditor::refresh()
    //-----------------------------------------------------------------------------
    void DesignInstantiationsEditor::refresh()
    {    
        proxy_->invalidate();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignInstantiationsEditor::showEvent()
    //-----------------------------------------------------------------------------
    void DesignInstantiationsEditor::showEvent(QShowEvent* event)
    {
        proxy_->invalidate();

	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/designInstantiations.html");
    }

}; // end of 'namespace AL_UI'