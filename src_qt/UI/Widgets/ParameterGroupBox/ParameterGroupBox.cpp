#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ParameterGroupBox.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 23.2.2012
//
// Description:
// Group box that can be used to edit list of parameters.
//-----------------------------------------------------------------------------

#include "ParameterGroupBox.h"











#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>

#include <UI/Editor/ComponentEditor/parameters/ParametersView.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/parameters/ParameterColumns.h>
#include <UI/Editor/ComponentEditor/parameters/ParameterDelegate.h>
#include <UI/Editor/ComponentEditor/parameters/ParameterEditorHeaderView.h>
#include <UI/Editor/ComponentEditor/parameters/ParametersModel.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParameterGroupBox::ParameterGroupBox()
    //-----------------------------------------------------------------------------
    ParameterGroupBox::ParameterGroupBox(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter>>> parameters,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice>>> choices, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter, QWidget *parent):
    QGroupBox(tr("Parameters"), parent),
    view_(new ParametersView(this)),
    proxy_(new QSortFilterProxyModel(this)),
    model_(0),
    parameterFinder_(parameterFinder),
    parameterInterface_()
    {
        ParameterEditorHeaderView* parameterHorizontalHeader = new ParameterEditorHeaderView(Qt::Horizontal, this);
        view_->setHorizontalHeader(parameterHorizontalHeader);

        view_->verticalHeader()->show();
        view_->verticalHeader()->setMaximumWidth(300);
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
        view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().horizontalAdvance(tr("Name"))*2);
    #else	
        view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().width(tr("Name"))*2);     //. not surported Qt5.11. 부터 지원
    #endif	
        view_->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator(new AL_KactusAPI::Validator::ParameterValidator(expressionParser, 
            choices));

        parameterInterface_ = new AL_KactusAPI::ParametersInterface(validator, expressionParser, expressionFormatter);

        parameterInterface_->setParameters(parameters);
        parameterInterface_->setChoices(choices);

        model_ = new ParametersModel(parameterInterface_, expressionParser, parameterFinder, this);

        connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
            this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(model_, SIGNAL(errorMessage(const QString&)),
            this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
        connect(model_, SIGNAL(noticeMessage(const QString&)),
            this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &ParametersModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &ParametersModel::onRemoveItem, Qt::UniqueConnection);
        // Changed: 10.09.2026 — Bulk Remove all rows via removeAllItems.
        // Changed: 10.09.2026 — Functor connect so moc inheritance cannot miss the slot.
        connect(view_, &AL_UI_BASE::EditableTableView::removeAllItems,
            model_, &ParametersModel::onRemoveAllItems, Qt::UniqueConnection);

        // set view to be sortable
        view_->setSortingEnabled(true);

        // items can not be dragged
        view_->setItemsDraggable(false);

        ComponentParameterModel* parameterModel = new ComponentParameterModel(parameterFinder, this);
        parameterModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(parameterModel);

        view_->setItemDelegate(new ParameterDelegate(choices, parameterCompleter, parameterFinder,
            expressionFormatter, this));

        connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)), 
            this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
        connect(view_->itemDelegate(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        connect(model_, SIGNAL(decreaseReferences(QString)),
            this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

        connect(view_, SIGNAL(recalculateReferenceToIndexes(QModelIndexList)),
            model_, SLOT(onGetParametersMachingIndexes(QModelIndexList)), Qt::UniqueConnection);
        connect(model_,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            this,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            Qt::UniqueConnection);

        // set source model for proxy
        proxy_->setSourceModel(model_);
        // set proxy to be the source for the view
        view_->setModel(proxy_);

        // sort the view
        view_->sortByColumn(0, Qt::AscendingOrder);

        view_->setColumnHidden(ParameterColumns::ID, true);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(view_);
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterGroupBox::~ParameterGroupBox()
    //-----------------------------------------------------------------------------
    ParameterGroupBox::~ParameterGroupBox()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParameterGroupBox::refresh()
    //-----------------------------------------------------------------------------
    void ParameterGroupBox::refresh() 
    {
        proxy_->invalidate();
        view_->update();

        if (!view_->isColumnHidden(ParameterColumns::ID))
        {
            view_->setColumnHidden(ParameterColumns::ID, true);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: parametergroupbox::setNewParameters()
    //-----------------------------------------------------------------------------
    void ParameterGroupBox::setNewParameters(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > newParameters)
    {
        parameterInterface_->setParameters(newParameters);
        model_->resetModelItems();

        QSharedPointer<AL_KactusAPI::ListParameterFinder> listFinder = parameterFinder_.dynamicCast<AL_KactusAPI::ListParameterFinder>();
        if (listFinder)
        {
            listFinder->setParameterList(newParameters);
        }
    }

}; // end of 'namespace AL_UI'