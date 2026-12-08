//-----------------------------------------------------------------------------
// File: ConfigurableElementEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 12.08.2011
//
// Description:
// Editor for configurable elements of a component instance.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>

#include <UI/Common/ComponentInstanceEditor/ConfigurableElementsColumns.h>
#include <UI/Common/ComponentInstanceEditor/ComponentInstanceConfigurableElementsFilter.h>

#include "ConfigurableElementEditor.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementEditor::ConfigurableElementEditor()
    //-----------------------------------------------------------------------------
    ConfigurableElementEditor::ConfigurableElementEditor(QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> configurableElementFormatter, QAbstractItemModel* completionModel,
        QWidget *parent):
    QGroupBox(tr("Configurable element values"), parent),
    view_(this),
    delegate_(nullptr),
    filterSelection_(new QCheckBox(tr("Show immediate values"), this))
    {
        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(completionModel);

	    // set options for the view
	    view_.setSortingEnabled(true);
        view_.setSelectionBehavior(QAbstractItemView::SelectItems);
        view_.setSelectionMode(QAbstractItemView::SingleSelection);

        delegate_ = new ConfigurableElementDelegate(parameterCompleter, parameterFinder, configurableElementFormatter, this);
        view_.setItemDelegate(delegate_);

	    QVBoxLayout* topLayout = new QVBoxLayout(this);
	    topLayout->addWidget(&view_);
        topLayout->addWidget(filterSelection_);

        // Changed: 14.10.2026 — Select the single-index overload. The delegate also takes a QModelIndexList.
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, delegate_,
            static_cast<void (ConfigurableElementDelegate::*)(QModelIndex const&)>(
                &ConfigurableElementDelegate::onCreateRemoveElementCommands),
            Qt::UniqueConnection);

        connect(delegate_, SIGNAL(increaseReferences(QString)),
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(delegate_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(&view_, SIGNAL(createElementChangeCommand(
            QString const&, QString const&, QModelIndex const&, QAbstractItemModel*)),
            delegate_, SLOT(createElementChangeCommand(
            QString const&, QString const&, QModelIndex const&, QAbstractItemModel*)), Qt::UniqueConnection);
    }


    //-----------------------------------------------------------------------------
    // Function: configurableelementeditor::setModel()
    //-----------------------------------------------------------------------------
    void ConfigurableElementEditor::setModel(QAbstractItemModel* newModel, QSortFilterProxyModel* newFilter)
    {
        newFilter->setSourceModel(newModel);
        newFilter->setSortCaseSensitivity(Qt::CaseInsensitive);
        view_.setModel(newFilter);
    }

    //-----------------------------------------------------------------------------
    // Function: configurableelementeditor::hideUnnecessaryColumns()
    //-----------------------------------------------------------------------------
    void ConfigurableElementEditor::hideUnnecessaryColumns()
    {
        view_.setAlternatingRowColors(false);
        view_.setColumnHidden(ConfigurableElementsColumns::CHOICE, true);
        view_.setColumnHidden(ConfigurableElementsColumns::ARRAY_LEFT, true);
        view_.setColumnHidden(ConfigurableElementsColumns::ARRAY_RIGHT, true);
        view_.setColumnHidden(ConfigurableElementsColumns::TYPE, true);
    }

}; // end of 'namespace AL_UI'