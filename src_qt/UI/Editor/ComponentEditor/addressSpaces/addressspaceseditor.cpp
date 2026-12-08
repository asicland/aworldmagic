#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include "addressspaceseditor.h"
#include "addressspacesdelegate.h"
#include "AddressSpaceColumns.h"
#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Editor/ComponentEditor/parameters/ComponentParameterModel.h>
#include <UI/Editor/ComponentEditor/common/ParameterCompleter.h>
#include <UI/Editor/ComponentEditor/memoryMaps/ExpressionProxyModel.h>
#include <KactusAPI/LibraryInterface.h>
#include <IPXACTModels/Component/Component.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: addressspaceseditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 11.06.2012
//
// Description:
// The editor to add/remove/edit address spaces of component.
//-----------------------------------------------------------------------------








//-----------------------------------------------------------------------------
// Function: AddressSpacesEditor::AddressSpacesEditor()
//-----------------------------------------------------------------------------
AddressSpacesEditor::AddressSpacesEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
                                         QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
                                         QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
                                         QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
                                         QSharedPointer<AL_KactusAPI::Validator::AddressSpaceValidator> addressSpaceValidator):
ItemEditor(component, handler),
view_(this),
model_(component, parameterFinder, expressionFormatter, addressSpaceValidator, this)
{
    model_.setExpressionParser(expressionParser);

    ExpressionProxyModel* proxy = new ExpressionProxyModel(expressionParser, this);
    proxy->setColumnToAcceptExpressions(AddressSpaceColumns::RANGE);
    proxy->setColumnToAcceptExpressions(AddressSpaceColumns::WIDTH);

	proxy->setSourceModel(&model_);

	view_.setModel(proxy);

	const QString compPath = ItemEditor::handler()->getDirectoryPath(ItemEditor::component()->getVlnv());
	QString defPath = QString("%1/addrSpaceList.csv").arg(compPath);
	view_.SetDefaultCsvExportPath(defPath);
	view_.setAllowImportExport(true);

	view_.setItemsDraggable(false);
    view_.setSortingEnabled(true);
    view_.setAllowElementCopying(true);

    ComponentParameterModel* completionModel = new ComponentParameterModel(parameterFinder, this);
    completionModel->setExpressionParser(expressionParser);


    ParameterCompleter* parameterCompleter = new ParameterCompleter(this);
    parameterCompleter->setModel(completionModel);

    AddressSpacesDelegate* delegate = new AddressSpacesDelegate(parameterCompleter, parameterFinder, this);
 	view_.setItemDelegate(delegate);
    
    // display a label on top the table
    SummaryLabel* summaryLabel = new SummaryLabel(tr("Address spaces summary"), this);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
    layout->addWidget(&view_);
    layout->setContentsMargins(0, 0, 0, 0);

	connect(&model_, SIGNAL(signalContentChanged()), this, SIGNAL(signalContentChanged()), Qt::UniqueConnection);
	
	connect(&model_, SIGNAL(addrSpaceAdded(int)), this, SIGNAL(signalChildAdded(int)), Qt::UniqueConnection);
	connect(&model_, SIGNAL(addrSpaceRemoved(int)),	this, SIGNAL(signalChildRemoved(int)), Qt::UniqueConnection);

	connect(&view_, SIGNAL(signalAddItem(const QModelIndex&)),
		&model_, SLOT(slotAddItem(const QModelIndex&)), Qt::UniqueConnection);
	connect(&view_, SIGNAL(signalRemoveItem(const QModelIndex&)),
		&model_, SLOT(slotRemoveItem(const QModelIndex&)), Qt::UniqueConnection);

	connect(&view_, SIGNAL(doubleClicked(const QModelIndex&)),
		this, SLOT(slotDoubleClick(const QModelIndex&)), Qt::UniqueConnection);

    connect(delegate, SIGNAL(increaseReferences(QString)), 
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
    connect(delegate, SIGNAL(decreaseReferences(QString)), 
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);;

    connect(&model_, SIGNAL(decreaseReferences(QString)),
        this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
    connect(&model_, SIGNAL(increaseReferences(QString)),
        this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);

    connect(&view_, SIGNAL(copyRows(QModelIndexList)),
        &model_, SLOT(slotCopyRows(QModelIndexList)), Qt::UniqueConnection);
    connect(&view_, SIGNAL(pasteRows()), &model_, SLOT(slotPasteRows()), Qt::UniqueConnection);

    connect(&model_, SIGNAL(signalAubChangedOnRow(int)), this, SIGNAL(signalAubChangedOnRow(int)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: AddressSpacesEditor::~AddressSpacesEditor()
//-----------------------------------------------------------------------------
AddressSpacesEditor::~AddressSpacesEditor()
{
}

//-----------------------------------------------------------------------------
// Function: AddressSpacesEditor::refresh()
//-----------------------------------------------------------------------------
void AddressSpacesEditor::refresh()
{
	view_.update();
}

//-----------------------------------------------------------------------------
// Function: AddressSpacesEditor::showEvent()
//-----------------------------------------------------------------------------
void AddressSpacesEditor::showEvent(QShowEvent* event)
{
	QWidget::showEvent(event);
    emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/addressspaces.html");
}

//-----------------------------------------------------------------------------
// Function: AddressSpacesEditor::slotDoubleClick()
//-----------------------------------------------------------------------------
void AddressSpacesEditor::slotDoubleClick(QModelIndex const& index)
{
	// if the column is for interface references
	if (index.isValid() && index.column() == AddressSpaceColumns::INTERFACE_BINDING)
    {
		// get the names of the interface that refer to selected memory map
		QStringList busIfNames = index.data(Qt::UserRole).toStringList();

		// if there is exactly one bus interface
        // inform component editor that bus interface editor should be selected
        if (busIfNames.size() == 1)
        {
		    emit signalSelectBusInterface(busIfNames.first());
		}
	}
}

} // namespace AL_UI
