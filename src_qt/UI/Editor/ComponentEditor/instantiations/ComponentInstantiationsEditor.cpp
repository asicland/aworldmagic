#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: ComponentInstantiationsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 28.01.2016
//
// Description:
// Editor for component instantiations.
//-----------------------------------------------------------------------------

#include "ComponentInstantiationsEditor.h"

#include "ComponentInstantiationsColumns.h"

#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>







namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsEditor::ComponentInstantiationsEditor()
    //-----------------------------------------------------------------------------
    ComponentInstantiationsEditor::ComponentInstantiationsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        AL_KactusAPI::ComponentInstantiationInterface* instantiationInterface, QWidget* parent):
    ItemEditor(component, handler, parent),
    view_(new AL_UI_BASE::EditableTableView(this)),
    proxy_(new QSortFilterProxyModel(this)),
    model_(0),
    instantiationInterface_(instantiationInterface),
    availableInstantiations_(component->getComponentInstantiations())
    {
        instantiationInterface_->setComponentInstantiations(availableInstantiations_);

        model_ = new ComponentInstantiationsModel(parameterFinder, instantiationInterface_, this);

	    proxy_->setSourceModel(model_);
        proxy_->setDynamicSortFilter(false);

	    view_->setModel(proxy_);    
        view_->setSortingEnabled(true);
        view_->sortByColumn(ComponentInstantiationsColumns::NAME, Qt::AscendingOrder);

	    // items can not be dragged
	    view_->setItemsDraggable(false);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(model_, &ComponentInstantiationsModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(model_, &ComponentInstantiationsModel::componentInstantiationAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(model_, &ComponentInstantiationsModel::componentInstantiationRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &ComponentInstantiationsModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &ComponentInstantiationsModel::onRemoveItem, Qt::UniqueConnection);

        connect(model_, SIGNAL(decreaseReferences(QString)), this,
            SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        SummaryLabel* summaryLabel = new SummaryLabel(tr("Component instantiations summary"), this);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
        layout->addWidget(view_);
        layout->setContentsMargins(0, 0, 0, 0);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsEditor::refresh()
    //-----------------------------------------------------------------------------
    void ComponentInstantiationsEditor::refresh()
    {
        proxy_->invalidate();
        view_->update();

        instantiationInterface_->setComponentInstantiations(availableInstantiations_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationsEditor::showEvent()
    //-----------------------------------------------------------------------------
    void ComponentInstantiationsEditor::showEvent(QShowEvent* event)
    {
        proxy_->invalidate();

	    QWidget::showEvent(event);
	    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/componentInstantiations.html");
    }

}; // end of 'namespace AL_UI'