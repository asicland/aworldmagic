#include <UI/BuildOptions.h>

#include "localmemorymapeditor.h"
#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Widgets/nameGroupEditor/NameGroupEditor.h>
#include <UI/Views/EditableTableView/EditableTableView.h>
#include <KactusAPI/IPXactSystemVerilogParser.h>
#include <UI/Editor/ComponentEditor/memoryMaps/MemoryMapColumns.h>
#include <UI/Editor/ComponentEditor/memoryMaps/MemoryMapDelegate.h>
#include <UI/Editor/ComponentEditor/memoryMaps/MemoryMapModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/ExpressionProxyModel.h>
#include <KactusAPI/AddressBlockInterface.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <KactusAPI/LibraryInterface.h>
#include <IPXACTModels/Component/AddressSpace.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/MemoryMapBase.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: localmemorymapeditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 13.10.2012
//
// Description:
// LocalMemoryMapEditor is used to edit a local memory map of an address space.
//-----------------------------------------------------------------------------









//-----------------------------------------------------------------------------
// Function: LocalMemoryMapEditor::LocalMemoryMapEditor()
//-----------------------------------------------------------------------------
LocalMemoryMapEditor::LocalMemoryMapEditor(QSharedPointer<AL_IPXACTModels::AddressSpace> addressSpace,
    QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, AL_KactusAPI::AddressBlockInterface* blockInterface, QWidget *parent):
QGroupBox(tr("Local memory map"), parent),
addressSpace_(addressSpace),
localMemoryMap_(0),
nameEditor_(0),
view_(new AL_UI_BASE::EditableTableView(this)),
model_(0),
component_(component),
handler_(handler)
{
    bool hasLocalMemoryMap = !addressSpace->getLocalMemoryMap().isNull();

    localMemoryMap_ = addressSpace->getLocalMemoryMap();
    if (!hasLocalMemoryMap)
    {
        localMemoryMap_ = QSharedPointer<AL_IPXACTModels::MemoryMapBase>(new AL_IPXACTModels::MemoryMapBase());
    }

    blockInterface->setMemoryBlocks(localMemoryMap_->getMemoryBlocks());

    nameEditor_ = (new NameGroupEditor(localMemoryMap_, this));

    setCheckable(true);
    setChecked(hasLocalMemoryMap);

    nameEditor_->setTitle(tr("Memory map name and description"));

    QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

    model_ = new MemoryMapModel(blockInterface, expressionParser, parameterFinder, this);

    ComponentParameterModel* componentParameterModel = new ComponentParameterModel(parameterFinder, this);
    componentParameterModel->setExpressionParser(expressionParser);


    ExpressionProxyModel* proxy = new ExpressionProxyModel(expressionParser, this);
    proxy->setColumnToAcceptExpressions(MemoryMapColumns::BASE_COLUMN);
    proxy->setColumnToAcceptExpressions(MemoryMapColumns::RANGE_COLUMN);

	proxy->setSourceModel(model_);
	view_->setModel(proxy);

	// display a label on top the table
	SummaryLabel* summaryLabel = new SummaryLabel(tr("Address blocks"), this);

	proxy->setSourceModel(model_);
	view_->setModel(proxy);

	const QString compPath = handler_->getDirectoryPath(component_->getVlnv());
	QString defPath = QString("%1/localAddrBlockList.csv").arg(compPath);
	view_->SetDefaultCsvExportPath(defPath);
	view_->setAllowImportExport(true);

	// items can not be dragged
	view_->setItemsDraggable(false);
    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(componentParameterModel);
    view_->setItemDelegate(new MemoryMapDelegate(parameterCompleter, parameterFinder, this));
	view_->setSortingEnabled(true);
    view_->setAllowElementCopying(true);

	view_->sortByColumn(MemoryMapColumns::BASE_COLUMN, Qt::AscendingOrder);

    connect(this, SIGNAL(toggled(bool)), this, SLOT(slotCheckStateChanged()), Qt::UniqueConnection);

	connect(nameEditor_, SIGNAL(contentChanged()), this, SIGNAL(signalContentChanged()), Qt::UniqueConnection);
    
	connect(model_, SIGNAL(contentChanged()), this, SIGNAL(signalContentChanged()), Qt::UniqueConnection);
	connect(model_, SIGNAL(itemAdded(int)), this, SIGNAL(signalItemAdded(int)), Qt::UniqueConnection);
	connect(model_, SIGNAL(itemRemoved(int)), this, SIGNAL(signalItemRemoved(int)), Qt::UniqueConnection);
    connect(model_, SIGNAL(childAddressingChanged(int)),
        this, SIGNAL(signalChildAddressingChanged(int)), Qt::UniqueConnection);

    connect(model_, SIGNAL(graphicsChanged(int)), this, SIGNAL(signalChildGraphicsChanged(int)), Qt::UniqueConnection);
    connect(model_, SIGNAL(itemAdded(int)), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
    connect(model_, SIGNAL(itemRemoved(int)), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);

	// connect view to model
	connect(view_, SIGNAL(signalAddItem(const QModelIndex&)),
        model_, SLOT(onAddItem(const QModelIndex&)), Qt::UniqueConnection);
	connect(view_, SIGNAL(signalRemoveItem(const QModelIndex&)),
		model_, SLOT(onRemoveItem(const QModelIndex&)), Qt::UniqueConnection);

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

    connect(this, SIGNAL(signalAssignNewAddressUnitBits(QString const&)),
        model_, SLOT(addressUnitBitsUpdated(QString const&)), Qt::UniqueConnection);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(nameEditor_);
	layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
	layout->addWidget(view_);
}

//-----------------------------------------------------------------------------
// Function: LocalMemoryMapEditor::refresh()
//-----------------------------------------------------------------------------
void LocalMemoryMapEditor::refresh()
{
	nameEditor_->refresh();
	view_->update();
    
    slotCheckStateChanged();
}

//-----------------------------------------------------------------------------
// Function: LocalMemoryMapEditor::slotCheckStateChanged()
//-----------------------------------------------------------------------------
void LocalMemoryMapEditor::slotCheckStateChanged()
{
    /*if (!isChecked() && !localMemoryMap_->getMemoryBlocks()->isEmpty())
    {
        setChecked(true);
        emit errorMessage("Cannot unselect local memory map since all fields are not empty.");        
    }
    */

    if (isChecked())
    {
        addressSpace_->setLocalMemoryMap(localMemoryMap_);
    }
    else
    {
        addressSpace_->setLocalMemoryMap(QSharedPointer<AL_IPXACTModels::MemoryMapBase>(nullptr));
    }

    emit signalContentChanged();
}

} // namespace AL_UI
