#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include "memorymapseditor.h"
#include "memorymapsmodel.h"
#include "MemoryMapsColumns.h"
#include "MemoryMapsView.h"
#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Views/EditableTreeView/EditableTreeSortFilter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <KactusAPI/MemoryMapInterface.h>
#include <KactusAPI/LibraryInterface.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/MemoryMap.h>
#include <IPXACTModels/Component/RemapState.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: memorymapseditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 11.04.2012
//
// Description:
// Editor for editing the memory maps of a component.
//-----------------------------------------------------------------------------







//-----------------------------------------------------------------------------
// Function: memorymapseditor::MemoryMapsEditor()
//-----------------------------------------------------------------------------
MemoryMapsEditor::MemoryMapsEditor(AL_KactusAPI::MemoryMapInterface* mapInterface, QSharedPointer<AL_IPXACTModels::Component> component,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    AL_KactusAPI::LibraryInterface* handler, QWidget *parent):
ItemEditor(component, handler, parent),
view_(new MemoryMapsView(this)),
proxy_(new EditableTreeSortFilter(this)),
model_(new MemoryMapsModel(parameterFinder, expressionParser, mapInterface,
    fontMetrics().height() + 8, this)),
delegate_(),
interface_(mapInterface),
component_(component)
{
    view_->setUniformRowHeights(true);

    mapInterface->setMemoryMaps(component);

    // display a label on top the table
    SummaryLabel* summaryLabel = new SummaryLabel(tr("Memory maps summary"), this);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
	layout->addWidget(view_);
	layout->setContentsMargins(0, 0, 0, 0);

	proxy_->setSourceModel(model_);
	view_->setModel(proxy_);

    // Set case-insensitive sorting.
    proxy_->setSortCaseSensitivity(Qt::CaseInsensitive);

	const QString compPath = ItemEditor::handler()->getDirectoryPath(ItemEditor::component()->getVlnv());
	QString defPath = QString("%1/memMapsList.csv").arg(compPath);
	view_->SetDefaultCsvExportPath(defPath);
	view_->setAllowImportExport(true);
	view_->setSortingEnabled(true);

    ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
    componentParametersModel->setExpressionParser(expressionParser);

    // Changed: 26.10.2026 — Expression delegates take a parameter completer, not the completion model.
    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(componentParametersModel);

    delegate_ = new MemoryMapsDelegate(parameterCompleter, parameterFinder, getRemapStateNames(), this);
    view_->setItemDelegate(delegate_);

    QHeaderView* header = new QHeaderView(Qt::Horizontal, this);
    header->setStretchLastSection(true);
    view_->setHeader(header);

    connectSignals();
}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::~MemoryMapsEditor()
//-----------------------------------------------------------------------------
MemoryMapsEditor::~MemoryMapsEditor()
{

}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::connectSignals()
//-----------------------------------------------------------------------------
void MemoryMapsEditor::connectSignals()
{
    connect(model_, SIGNAL(signalContentChanged()), this, SIGNAL(signalContentChanged()), Qt::UniqueConnection);
    connect(model_, SIGNAL(graphicsChanged()), this, SIGNAL(graphicsChanged()), Qt::UniqueConnection);
    connect(model_, SIGNAL(signalMemoryMapAdded(int)), this, SIGNAL(signalChildAdded(int)), Qt::UniqueConnection);
    connect(model_, SIGNAL(signalMemoryMapRemoved(int)), this, SIGNAL(signalChildRemoved(int)), Qt::UniqueConnection);

    connect(model_, SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(model_, SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

    connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(view_->itemDelegate(), SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

    connect(model_, SIGNAL(signalMemoryRemapAdded(int, QString const&)),
        this, SIGNAL(signalMemoryRemapAdded(int, QString const&)), Qt::UniqueConnection);
    connect(model_, SIGNAL(signalMemoryRemapRemoved(int, QString const&)),
        this, SIGNAL(signalMemoryRemapRemoved(int, QString const&)), Qt::UniqueConnection);

    connect(model_, SIGNAL(signalAubChangedOnRow(int)), 
        this, SIGNAL(signalChangeInAddressUnitBitsOnRow(int)), Qt::UniqueConnection);

    connect(view_, SIGNAL(addItems(QModelIndexList const&)),
        proxy_, SLOT(onAddItem(QModelIndexList const&)), Qt::UniqueConnection);
    connect(proxy_, SIGNAL(addItem(QModelIndex const&)),
        model_, SLOT(slotAddItem(QModelIndex const&)), Qt::UniqueConnection);

    connect(view_, SIGNAL(addSubItem(QModelIndexList const&)), 
        proxy_, SLOT(onAddSubItem(QModelIndexList const&)), Qt::UniqueConnection);
    connect(proxy_, SIGNAL(addSubItem(QModelIndex const&)),
        model_, SLOT(slotAddMemoryRemap(const QModelIndex&)), Qt::UniqueConnection);

    connect(view_, SIGNAL(removeSelectedItems(QModelIndexList const&)),
        proxy_, SLOT(onRemoveSelectedRows(QModelIndexList const&)), Qt::UniqueConnection);
    connect(proxy_, SIGNAL(removeItem(QModelIndex const&)),
        model_, SLOT(slotRemoveItem(QModelIndex const&)), Qt::UniqueConnection);

    connect(view_, SIGNAL(removeAllSubItems(QModelIndexList const&)),
        proxy_, SLOT(onRemoveAllSubItemsFromIndexes(QModelIndexList const&)), Qt::UniqueConnection);
    connect(proxy_, SIGNAL(removeAllSubItemsFromIndex(QModelIndex const&)),
        model_, SLOT(slotRemoveAllChildItemsFrom(QModelIndex const&)), Qt::UniqueConnection);

    connect(view_, SIGNAL(doubleClicked(const QModelIndex&)),
        this, SLOT(slotDoubleClick(const QModelIndex&)), Qt::UniqueConnection);

    connect(view_, SIGNAL(signalCopyRows(QModelIndexList)),
        model_, SLOT(slotCopyRows(QModelIndexList)), Qt::UniqueConnection);
    connect(view_, SIGNAL(signalPasteRows(QModelIndex)), model_, SLOT(slotPasteRows(QModelIndex)), Qt::UniqueConnection);

    connect(model_, SIGNAL(signalMemoryMapNameChanged(QString const&, QString const&)),
        this, SIGNAL(signalMemoryMapNameChanged(QString const&, QString const&)), Qt::UniqueConnection);
    connect(model_, SIGNAL(signalMemoryRemapNameChanged(QString const&, QString const&, QString const&)), this,
        SIGNAL(signalMemoryRemapNameChanged(QString const&, QString const&, QString const&)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::refresh()
//-----------------------------------------------------------------------------
void MemoryMapsEditor::refresh()
{
    delegate_->updateRemapStateNames(getRemapStateNames());
	view_->update();
    view_->expandAll();

    interface_->setMemoryMaps(component_);
}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::getRemapStateNames()
//-----------------------------------------------------------------------------
QStringList MemoryMapsEditor::getRemapStateNames() const
{
    QStringList remapStateNames;
    for (auto const& remapState : *component()->getRemapStates())
    {
        remapStateNames.append(remapState->name());
    }

    return remapStateNames;
}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::showEvent()
//-----------------------------------------------------------------------------
void MemoryMapsEditor::showEvent( QShowEvent* event )
{
	QWidget::showEvent(event);
    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/memorymaps.html");
}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::slotDoubleClick()
//-----------------------------------------------------------------------------
void MemoryMapsEditor::slotDoubleClick( const QModelIndex& index )
{
	QModelIndex origIndex = proxy_->mapToSource(index);
	
	// index must be valid
	if (!origIndex.isValid())
    {
		return;
	}

	// if the column is for interface references
    if (origIndex.column() == MemoryMapsColumns::INTERFACE_COLUMN)
    {
		// get the names of the interface that refer to selected memory map
		QStringList busIfNames = model_->data(origIndex, Qt::UserRole).toStringList();

		// if there are no bus interfaces or there are many
		if (busIfNames.size() != 1)
        {
			return;
		}
		
		// inform component editor that bus interface editor should be selected
		emit signalSelectBusInterface(busIfNames.first());
	}
}

//-----------------------------------------------------------------------------
// Function: memorymapseditor::sizeHint()
//-----------------------------------------------------------------------------
QSize MemoryMapsEditor::sizeHint() const
{
	return QSize(MemoryMapsEditor::WIDTH, MemoryMapsEditor::HEIGHT);
}

} // namespace AL_UI
