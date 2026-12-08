#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: Component.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 22.08.2012
//
// Description:
// The editor to edit the address blocks of a single memory map.
//-----------------------------------------------------------------------------

#include "MemoryMapEditor.h"

#include "MemoryMapModel.h"
#include "MemoryMapDelegate.h"
#include "MemoryMapColumns.h"






#include <UI/Views/EditableTableView/EditableTableView.h>
#include <UI/Widgets/summaryLabel/SummaryLabel.h>

#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/memoryMaps/MemoryBlockFilter.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: MemoryMapEditor::MemoryMapEditor()
    //-----------------------------------------------------------------------------
    MemoryMapEditor::MemoryMapEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        AL_KactusAPI::AddressBlockInterface* blockInterface, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::MemoryBlockBase>>> blocks,
        QWidget* parent):
    QGroupBox(tr("Address blocks summary"), parent),
    // Changed: 02.09.2026 — Construct AL_UI_BASE::EditableTableView (class moved out of AL_UI).
    view_(new AL_UI_BASE::EditableTableView(this)),
    model_(new MemoryMapModel(blockInterface, expressionParser, parameterFinder, this)),
    interface_(blockInterface),
    blocks_(blocks),
    component_(component),
    proxy_()
    {
        interface_->setMemoryBlocks(blocks_);
        interface_->setupSubInterfaces(component_);

        ComponentParameterModel* componentParameterModel = new ComponentParameterModel(parameterFinder, this);
        componentParameterModel->setExpressionParser(expressionParser);

        ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
        parameterCompleter->setModel(componentParameterModel);

	    QVBoxLayout* layout = new QVBoxLayout(this);
	    layout->addWidget(view_);

        proxy_ = new MemoryBlockFilter(expressionParser, blockInterface, this);
        proxy_->setColumnToAcceptExpressions(MemoryMapColumns::BASE_COLUMN);
        proxy_->setColumnToAcceptExpressions(MemoryMapColumns::RANGE_COLUMN);
        proxy_->setColumnToAcceptExpressions(MemoryMapColumns::WIDTH_COLUMN);
        proxy_->setColumnToAcceptExpressions(MemoryMapColumns::IS_PRESENT);

	    proxy_->setSourceModel(model_);
	    view_->setModel(proxy_);

	    //! Enable import/export csv file
        const QString compPath = handler->getDirectoryPath(component->getVlnv());
	    QString defPath = QString("%1/addrBlockList.csv").arg(compPath);
	    view_->SetDefaultCsvExportPath(defPath);
	    view_->setAllowImportExport(true);
        view_->setAllowElementCopying(true);

	    view_->setItemsDraggable(false);
	    view_->setSortingEnabled(true);

        view_->setItemDelegate(new MemoryMapDelegate(parameterCompleter, parameterFinder, this));

	    view_->sortByColumn(MemoryMapColumns::BASE_COLUMN, Qt::AscendingOrder);

	    connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
        connect(model_, SIGNAL(graphicsChanged(int)), this, SIGNAL(graphicsChanged(int)), Qt::UniqueConnection);
    
        connect(model_, SIGNAL(childAddressingChanged(int)), 
            this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);
	    connect(model_, SIGNAL(itemAdded(int)),	this, SIGNAL(childAdded(int)), Qt::UniqueConnection);
	    connect(model_, SIGNAL(itemRemoved(int)), this, SIGNAL(childRemoved(int)), Qt::UniqueConnection);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_, &MemoryMapModel::onAddItem, Qt::UniqueConnection);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &MemoryMapModel::onRemoveItem, Qt::UniqueConnection);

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
            this, SIGNAL(addressBlockNameChanged(QString const&, QString const&)), Qt::UniqueConnection);

        connect(model_, SIGNAL(invalidateOtherFilter()), this, SIGNAL(invalidateOtherFilter()), Qt::UniqueConnection);

        connect(this, SIGNAL(invalidateThisFilter()), proxy_, SLOT(invalidate()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: MemoryMapEditor::~MemoryMapEditor()
    //-----------------------------------------------------------------------------
    MemoryMapEditor::~MemoryMapEditor()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: MemoryMapEditor::refresh()
    //-----------------------------------------------------------------------------
    void MemoryMapEditor::refresh()
    {
	    view_->update();

        interface_->setMemoryBlocks(blocks_);
        interface_->setupSubInterfaces(component_);
    }

}; // end of 'namespace AL_UI'