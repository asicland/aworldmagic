#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AddressBlockEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 24.08.2012
//
// Description:
// Editor for editing the details of registers in an address block.
//-----------------------------------------------------------------------------

#include "AddressBlockEditor.h"

#include "AddressBlockDelegate.h"
#include "AddressBlockModel.h"
#include "ExpressionProxyModel.h"
#include "AddressBlockColumns.h"






#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>

#include <UI/Views/EditableTableView/EditableTableView.h>




namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: AddressBlockEditor::AddressBlockEditor()
//-----------------------------------------------------------------------------
AddressBlockEditor::AddressBlockEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::RegisterBase>>> registers,
    AL_KactusAPI::RegisterInterface* registerInterface, QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QWidget* parent):
QGroupBox(tr("Registers summary"), parent),
// Changed: 02.09.2026 — Construct AL_UI_BASE::EditableTableView (class moved out of AL_UI).
view_(new AL_UI_BASE::EditableTableView(this)),
model_(0),
interface_(registerInterface),
registers_(registers)
{
    interface_->setRegisters(registers_);

    view_->verticalHeader()->show();
    view_->verticalHeader()->setMaximumWidth(300);
#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))	
    view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().horizontalAdvance(tr("Name"))*2);
#else	
    // Changed: 02.09.2026 — Keep #endif on its own line; it was glued after // and Linux
    // treated the #if as unterminated (g++ skipped the rest of the translation unit).
    view_->verticalHeader()->setMinimumWidth(view_->horizontalHeader()->fontMetrics().width(tr("Name"))*2);
#endif
    view_->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);

    QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

    model_ = new AddressBlockModel(registerInterface, expressionParser, parameterFinder, this);

    ComponentParameterModel* componentParametersModel = new ComponentParameterModel(parameterFinder, this);
    componentParametersModel->setExpressionParser(expressionParser);

    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(componentParametersModel);

    ExpressionProxyModel* proxy = new ExpressionProxyModel(expressionParser, this);

    proxy->setColumnToAcceptExpressions(AddressBlockColumns::REGISTER_OFFSET);
    proxy->setColumnToAcceptExpressions(AddressBlockColumns::REGISTER_SIZE);
    proxy->setColumnToAcceptExpressions(AddressBlockColumns::REGISTER_DIMENSION);
    proxy->setColumnToAcceptExpressions(AddressBlockColumns::IS_PRESENT);

    proxy->setSourceModel(model_);
	view_->setModel(proxy);

	//! Enable import/export csv file
	const QString compPath = handler->getDirectoryPath(component->getVlnv());
	QString defPath = QString("%1/registerList.csv").arg(compPath);
	view_->SetDefaultCsvExportPath(defPath);
	view_->setAllowImportExport(true);
    view_->setAllowElementCopying(true);
	view_->setItemsDraggable(false);
	view_->setSortingEnabled(true);

    view_->setItemDelegate(new AddressBlockDelegate(parameterCompleter, parameterFinder, this));

    connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(view_->itemDelegate(), SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);

	view_->sortByColumn(AddressBlockColumns::REGISTER_OFFSET, Qt::AscendingOrder);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(view_);

    connect(this, SIGNAL(addressUnitBitsChanged(int)),
        model_, SLOT(addressUnitBitsChanged(int)), Qt::UniqueConnection);

	connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
    connect(model_, SIGNAL(graphicsChanged(int)), this, SIGNAL(graphicsChanged(int)), Qt::UniqueConnection);
    connect(model_, SIGNAL(childAddressingChanged(int)), 
        this, SIGNAL(childAddressingChanged(int)), Qt::UniqueConnection);
    connect(model_, SIGNAL(errorMessage(const QString&)),
        this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
	connect(model_, SIGNAL(itemAdded(int)), this, SIGNAL(childAdded(int)), Qt::UniqueConnection);
	connect(model_, SIGNAL(itemRemoved(int)), this, SIGNAL(childRemoved(int)), Qt::UniqueConnection);

    connect(model_, SIGNAL(registerNameChanged(QString const&, QString const&)),
        this, SIGNAL(registerNameChanged(QString const&, QString const&)), Qt::UniqueConnection);

    // Changed: 14.10.2026 — Select the QModelIndex overload. AddressBlockModel::onAddItem also takes a register.
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(view_, &AL_UI_BASE::EditableTableView::signalAddItem, model_,
        static_cast<void (AddressBlockModel::*)(const QModelIndex&)>(&AddressBlockModel::onAddItem), Qt::UniqueConnection);
   
    // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
    connect(view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, model_, &AddressBlockModel::onRemoveItem, Qt::UniqueConnection);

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
}

//-----------------------------------------------------------------------------
// Function: AddressBlockEditor::refresh()
//-----------------------------------------------------------------------------
void AddressBlockEditor::refresh()
{
	view_->update();

    interface_->setRegisters(registers_);
}

}; // end of 'namespace AL_UI'
