#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ModuleParameterEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 19.02.2015
//
// Description:
// Editor for module parameters.
//-----------------------------------------------------------------------------

#include "ModuleParameterEditor.h"

#include "ModuleParameterModel.h"
#include "ModuleParameterDelegate.h"
#include "ModuleParameterHeaderView.h"
#include "ModuleParameterColumns.h"
#include "ModuleParameterHeaderView.h"








#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ParametersView.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ModuleParameterEditor::ModuleParameterEditor()
    //-----------------------------------------------------------------------------
    ModuleParameterEditor::ModuleParameterEditor(QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice>>> componentChoices,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        AL_KactusAPI::ModuleParameterInterface* parameterInterface, QWidget* parent):
    QGroupBox(tr("Module parameters"), parent),
    proxy_(new QSortFilterProxyModel(this)),
    model_(0),
    moduleParameterInterface_(parameterInterface),
    view_(0),
    instantiation_(instantiation)
    {
        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

        model_ = new ModuleParameterModel(moduleParameterInterface_, expressionParser, parameterFinder, this);

        view_ = new ParametersView(this);

        ModuleParameterHeaderView* horizontalHeader = new ModuleParameterHeaderView(Qt::Horizontal, view_);
        view_->setHorizontalHeader(horizontalHeader);

        view_->verticalHeader()->setMaximumWidth(300);
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
        view_->verticalHeader()->setMinimumWidth(horizontalHeader->fontMetrics().horizontalAdvance(tr("Name"))*2);
    #else	
        view_->verticalHeader()->setMinimumWidth(horizontalHeader->fontMetrics().width(tr("Name"))*2);     //. not surported Qt5.11. 부터 지원
    #endif
        view_->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
        view_->verticalHeader()->show();
  
        ComponentParameterModel* parameterModel = new ComponentParameterModel(parameterFinder, this);
        parameterModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(parameterModel);

        view_->setItemDelegate(new ModuleParameterDelegate(componentChoices, parameterCompleter, parameterFinder,
            expressionFormatter, this));

        connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(model_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(model_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &ModuleParameterModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &ModuleParameterModel::onRemoveItem, Qt::UniqueConnection);
        // Changed: 10.09.2026 — Bulk Remove all rows via removeAllItems.
        // Changed: 10.09.2026 — Functor connect so moc inheritance cannot miss the slot.
        connect(view_, &AL_UI_BASE::EditableTableView::removeAllItems,
            model_, &ModuleParameterModel::onRemoveAllItems, Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)), 
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(model_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(view_->itemDelegate(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        connect(view_, SIGNAL(recalculateReferenceToIndexes(QModelIndexList)),
            model_, SLOT(onGetParametersMachingIndexes(QModelIndexList)), Qt::UniqueConnection);
        connect(model_,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            this,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            Qt::UniqueConnection);

        view_->setSortingEnabled(true);
        view_->setItemsDraggable(false);

        proxy_->setSourceModel(model_);
        view_->setModel(proxy_);

        view_->sortByColumn(0, Qt::AscendingOrder);
    
        view_->setColumnHidden(ModuleParameterColumns::ID, true);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(view_);

        setModuleParameters(instantiation_);
    }

    //-----------------------------------------------------------------------------
    // Function: ModuleParameterEditor::~ModuleParameterEditor()
    //-----------------------------------------------------------------------------
    ModuleParameterEditor::~ModuleParameterEditor()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ModuleParameterEditor::refresh()
    //-----------------------------------------------------------------------------
    void ModuleParameterEditor::refresh()
    {
        setModuleParameters(instantiation_);

        proxy_->invalidate();

        if (!view_->isColumnHidden(ModuleParameterColumns::ID))
        {
            view_->setColumnHidden(ModuleParameterColumns::ID, true);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ModuleParameterEditor::enableEditing()
    //-----------------------------------------------------------------------------
    void ModuleParameterEditor::enableEditing()
    {
        model_->enableEditing();
    }

    //-----------------------------------------------------------------------------
    // Function: ModuleParameterEditor::disableEditing()
    //-----------------------------------------------------------------------------
    void ModuleParameterEditor::disableEditing()
    {
        model_->disableEditing();
    }

    //-----------------------------------------------------------------------------
    // Function: ModuleParameterEditor::setModuleParameters()
    //-----------------------------------------------------------------------------
    void ModuleParameterEditor::setModuleParameters(QSharedPointer<AL_IPXACTModels::ComponentInstantiation> containingInstantiation)
    {
        instantiation_ = containingInstantiation;
        moduleParameterInterface_->setModuleParameters(instantiation_);

        model_->resetModelItems();
    }

}; // end of 'namespace AL_UI'