#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ResetsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 11.01.2019
//
// Description:
// Editor for editing the resets of a field.
//-----------------------------------------------------------------------------

#include "ResetsEditor.h"



#include <UI/Views/EditableTableView/EditableTableView.h>

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/ResetsModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/ResetsDelegate.h>



namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: ResetsEditor::ResetsEditor()
//-----------------------------------------------------------------------------
ResetsEditor::ResetsEditor(AL_KactusAPI::ResetInterface* resetInterface,
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ResetType>>> resetTypes, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_IPXACTModels::Field> containingField, QWidget* parent):
QGroupBox(tr("Resets"), parent),
// Changed: 02.09.2026 — Construct AL_UI_BASE::EditableTableView (class moved out of AL_UI).
resetsView_(new AL_UI_BASE::EditableTableView(this)),
resetsProxy_(new QSortFilterProxyModel(this)),
resetsModel_(new ResetsModel(resetInterface, expressionParser, parameterFinder, this)),
containingField_(containingField),
interface_(resetInterface)
{
    interface_->setResets(containingField_);

	QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(resetsView_, 0);

    resetsProxy_->setSourceModel(resetsModel_);
	resetsView_->setModel(resetsProxy_);

	resetsView_->setItemsDraggable(false);
	resetsView_->setSortingEnabled(true);

    ComponentParameterModel* parametersModel = new ComponentParameterModel(parameterFinder, this);
    parametersModel->setExpressionParser(expressionParser);

    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(parametersModel);

    resetsView_->setItemDelegate(new ResetsDelegate(parameterCompleter, parameterFinder, resetTypes, this));

	connect(resetsModel_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(resetsView_, &AL_UI_BASE::EditableTableView::signalAddItem, resetsModel_, &ResetsModel::onAddItem, Qt::UniqueConnection);
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(resetsView_, &AL_UI_BASE::EditableTableView::signalRemoveItem, resetsModel_, &ResetsModel::onRemoveItem, Qt::UniqueConnection);

    connect(resetsView_->itemDelegate(), SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(resetsView_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

    connect(resetsModel_, SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
    connect(resetsModel_, SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: ResetsEditor::~ResetsEditor()
//-----------------------------------------------------------------------------
ResetsEditor::~ResetsEditor()
{

}

//-----------------------------------------------------------------------------
// Function: ResetsEditor::refresh()
//-----------------------------------------------------------------------------
void ResetsEditor::refresh()
{
	resetsView_->update();

    interface_->setResets(containingField_);
}

}; // end of 'namespace AL_UI'
