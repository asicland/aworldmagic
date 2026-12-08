#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

//-----------------------------------------------------------------------------
// File: BusInterfacesEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 15.06.2012
//
// Description:
// Editor to add/remove/edit the bus interfaces of a component.
//-----------------------------------------------------------------------------

#include "BusInterfacesEditor.h"
#include "BusInterfacesDelegate.h"

#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI_View/ComponentEditor/BusInterfaces/BusInterfacesTableSupport.h>

namespace AL_UI
{

	//-----
	// Function: BusInterfacesEditor::BusInterfacesEditor()
	// Changed: 18.10.2026 — Forward referenceLibrary to the summary model for AbsDef drop checks.
	//-----
	BusInterfacesEditor::BusInterfacesEditor(AL_KactusAPI::LibraryInterface* handler, QSharedPointer<AL_IPXACTModels::Component> component,
		AL_KactusAPI::BusInterfaceInterface* busInterface, QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QWidget* parent,
		AL_KactusAPI::LibraryInterface* referenceLibrary):
	ItemEditor(component, handler, parent),
	view_(this),
	proxy_(busInterface, this),
	model_(handler, parameterFinder, busInterface, this, referenceLibrary)
	{
		SummaryLabel* summaryLabel = new SummaryLabel(tr("Bus Interfaces Summary"), this);

#ifdef __AL_AWM_MODIFY__
		//QWidget* wireEditorContainer = new QWidget(this);
		//QVBoxLayout* wireLayout = new QVBoxLayout(wireEditorContainer);
		//wireLayout->setContentsMargins(0, 0, 0, 0);
		//wireLayout->setSpacing(0);

		// Create text box
		//_WirePortsFilterTextBox = new QTextEdit(wireEditorContainer);
		//_WirePortsFilterTextBox->setPlaceholderText(tr("Enter notes or comments here..."));
		//_WirePortsFilterTextBox->setMaximumHeight(100);  // Adjust height as needed

		UI_View::Base* busIfsTableSupport = new UI_View::ComponentEditor::BusInterfacesTableSupport(this);
#endif

#if 1
		proxy_.setSourceModel(&model_);
		
		view_.setModel(&proxy_);
		view_.setFitColumnsToContent(false);  // 선택: 다른 컬럼도 자동 리사이즈 안 함
		const int nameWidth = view_.columnWidth(BusInterfaceColumns::NAME);
		view_.setColumnWidth(BusInterfaceColumns::NAME, nameWidth * 2);
		const int busDefWidth = view_.columnWidth(BusInterfaceColumns::BUSDEF);
		view_.setColumnWidth(BusInterfaceColumns::BUSDEF, busDefWidth * 2);
		const int absDefWidth = view_.columnWidth(BusInterfaceColumns::ABSDEF);
		view_.setColumnWidth(BusInterfaceColumns::ABSDEF, absDefWidth * 2);
#else
		view_.setModel(&model_);
#endif

		const QString componentPath = handler->getDirectoryPath(component->getVlnv());
		QString defaultPath = QString("%1/busIfListing.csv").arg(componentPath);
		view_.SetDefaultCsvExportPath(defaultPath);
		// Changed: 09.09.2026 — Shared Export.xlsx + Bus_interfaces sheet; VLNV for success Message.
		view_.SetDefaultExcelExportPath(componentPath + QStringLiteral("/Export.xlsx"));
		view_.SetExcelSheetName(QStringLiteral("Bus_interfaces"));
		view_.SetComponentVlnv(component->getVlnv().toString());
		view_.setAllowImportExport(true);
		view_.setAllowElementCopying(true);

		// Items can be dragged to change positions. Drop is enabled for vlnv columns.
		view_.setItemsDraggable(true);
		view_.viewport()->setAcceptDrops(true);
		view_.setDropIndicatorShown(true);
		view_.setDragDropMode(QAbstractItemView::DropOnly);
		view_.setItemDelegate(new BusInterfacesDelegate(this));

		QVBoxLayout* layout = new QVBoxLayout(this);
		layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
		layout->addWidget(&view_);
#ifdef __AL_AWM_MODIFY__
		layout->addWidget(busIfsTableSupport);
#endif
		layout->setContentsMargins(0, 0, 0, 0);

		
		
    
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &BusInterfacesModel::contentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &BusInterfacesModel::busifAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &BusInterfacesModel::busifRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);
		connect(&model_, SIGNAL(busIfMoved(int, int)), this, SIGNAL(childMoved(int, int)), Qt::UniqueConnection);

		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &BusInterfacesModel::onAddItem, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &BusInterfacesModel::onRemoveItem, Qt::UniqueConnection);
		// Changed: 10.09.2026 — Bulk Remove all rows / Import clear via removeAllItems.
		// Changed: 10.09.2026 — Functor connect so moc inheritance cannot miss the slot.
		connect(&view_, &AL_UI_BASE::EditableTableView::removeAllItems,
			&model_, &BusInterfacesModel::onRemoveAllItems, Qt::UniqueConnection);
		connect(&view_, SIGNAL(moveItem(const QModelIndex&, const QModelIndex&)),
			&model_, SLOT(onMoveItem(const QModelIndex&, const QModelIndex&)), Qt::UniqueConnection);

		connect(&view_, SIGNAL(copyRows(QModelIndexList)),
			&model_, SLOT(onCopyRows(QModelIndexList)), Qt::UniqueConnection);
		connect(&view_, SIGNAL(pasteRows()), &model_, SLOT(onPasteRows()), Qt::UniqueConnection);

		connect(&model_, SIGNAL(increaseReferences(QString)),
			this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
		connect(&model_, SIGNAL(decreaseReferences(QString)),
			this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);
	}

	//-----------------------------------------------------------------------------
	// Function: BusInterfacesEditor::refresh()
	//-----------------------------------------------------------------------------
	void BusInterfacesEditor::refresh()
	{
#ifndef __AL_AWM_MODIFY__
		view_.setModel(&model_);
#endif
	}

	//-----------------------------------------------------------------------------
	// Function: BusInterfacesEditor::showEvent()
	//-----------------------------------------------------------------------------
	void BusInterfacesEditor::showEvent(QShowEvent* event)
	{
		QWidget::showEvent(event);
		emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/businterfaces.html");
	}

}; // end of 'namespace AL_UI'