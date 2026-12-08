#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SubspaceMapsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 25.01.2022
//
// Description:
// The editor to edit the subspace maps of a single memory map.
//-----------------------------------------------------------------------------

#include "SubspaceMapsEditor.h"





#include <UI/Views/EditableTableView/EditableTableView.h>

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/memoryMaps/MemoryBlockFilter.h>
#include <UI/Editor/ComponentEditor/memoryMaps/SubspaceMapColumns.h>
#include <UI/Editor/ComponentEditor/memoryMaps/SubspaceMapModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/SubspaceMapDelegate.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>



namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: MemoryMapEditor::MemoryMapEditor()
//-----------------------------------------------------------------------------
SubspaceMapsEditor::SubspaceMapsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    AL_KactusAPI::SubspaceMapInterface* subspaceMapInterface, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase>>> blocks,
    QWidget* parent):
QGroupBox(tr("Subspace maps summary"), parent),
// Changed: 02.09.2026 — Construct AL_UI_BASE::EditableTableView (class moved out of AL_UI).
view_(new AL_UI_BASE::EditableTableView(this)),
model_(new SubspaceMapModel(subspaceMapInterface, expressionParser, parameterFinder, this)),
interface_(subspaceMapInterface),
blocks_(blocks),
component_(component)
{
    interface_->setMemoryBlocks(blocks_);
    interface_->setupSubInterfaces(component_);

    ComponentParameterModel* componentParameterModel = new ComponentParameterModel(parameterFinder, this);
    componentParameterModel->setExpressionParser(expressionParser);

    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(componentParameterModel);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(view_);

    MemoryBlockFilter* proxy = new MemoryBlockFilter(expressionParser, subspaceMapInterface, this);
    proxy->setColumnToAcceptExpressions(SubspaceMapColumns::BASE);
    proxy->setColumnToAcceptExpressions(SubspaceMapColumns::IS_PRESENT);

	proxy->setSourceModel(model_);
	view_->setModel(proxy);
    view_->setAllowElementCopying(true);
	view_->setItemsDraggable(false);
	view_->setSortingEnabled(true);

    view_->setItemDelegate(new SubspaceMapDelegate(parameterCompleter, parameterFinder, interface_,
        component->getAddressSpaces(), this));
    view_->sortByColumn(SubspaceMapColumns::BASE, Qt::AscendingOrder);

	connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
    connect(model_, SIGNAL(graphicsChanged(int)), this, SIGNAL(graphicsChanged(int)), Qt::UniqueConnection);
    
	connect(model_, SIGNAL(itemAdded(int)),	this, SIGNAL(childAdded(int)), Qt::UniqueConnection);
	connect(model_, SIGNAL(itemRemoved(int)), this, SIGNAL(childRemoved(int)), Qt::UniqueConnection);

    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &SubspaceMapModel::onAddItem, Qt::UniqueConnection);
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &SubspaceMapModel::onRemoveItem, Qt::UniqueConnection);

    connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

    connect(model_, SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

    connect(model_, SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);

    connect(view_, SIGNAL(copyRows(QModelIndexList)),
        model_, SLOT(onCopyRows(QModelIndexList)), Qt::UniqueConnection);
    connect(view_, SIGNAL(pasteRows()), model_, SLOT(onPasteRows()), Qt::UniqueConnection);

    connect(this, SIGNAL(assignNewAddressUnitBits(QString const&)),
        model_, SLOT(addressUnitBitsUpdated(QString const&)), Qt::UniqueConnection);

    connect(model_, SIGNAL(blockNameChanged(QString const&, QString const&)),
        this, SIGNAL(subspaceMapNameChanged(QString const&, QString const&)), Qt::UniqueConnection);

    connect(model_, SIGNAL(invalidateOtherFilter()), this, SIGNAL(invalidateOtherFilter()), Qt::UniqueConnection);

    connect(model_, SIGNAL(childAddressingChanged(int)),
        this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);

    connect(this, SIGNAL(invalidateThisFilter()), proxy, SLOT(invalidate()), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: SubspaceMapsEditor::refresh()
//-----------------------------------------------------------------------------
void SubspaceMapsEditor::refresh()
{
    view_->update();

    interface_->setMemoryBlocks(blocks_);
    interface_->setupSubInterfaces(component_);
}

}; // end of 'namespace AL_UI'

