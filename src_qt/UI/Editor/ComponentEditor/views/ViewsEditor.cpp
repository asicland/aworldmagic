//-----------------------------------------------------------------------------
// File: ViewsEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 12.06.2012
//
// Description:
// The editor to add/remove/edit views of a component.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include "ViewsEditor.h"
#include "ViewsDelegate.h"
#include "ViewColumns.h"

#include <UI/Widgets/summaryLabel/SummaryLabel.h>
#include <UI/Delegates/LineEditDelegate/LineEditDelegate.h>

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: ViewsEditor::ViewsEditor()
	//-----------------------------------------------------------------------------
	ViewsEditor::ViewsEditor(QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
							 QSharedPointer<AL_KactusAPI::Validator::ViewValidator> viewValidator, QWidget* parent /* = 0 */):
	ItemEditor(component, handler, parent),
	view_(this),
	proxy_(this),
	model_(component, viewValidator, this)
	{
		// display a label on top the table
		SummaryLabel* summaryLabel = new SummaryLabel(tr("Views summary"), this);

		QVBoxLayout* layout = new QVBoxLayout(this);
		layout->addWidget(summaryLabel, 0, Qt::AlignCenter);
		layout->addWidget(&view_);
		layout->setContentsMargins(0, 0, 0, 0);

		proxy_.setSourceModel(&model_);	
		proxy_.setDynamicSortFilter(false);

		view_.setModel(&proxy_);    
		view_.sortByColumn(ViewColumns::NAME_COLUMN, Qt::AscendingOrder);
		view_.sortByColumn(ViewColumns::TYPE_COLUMN, Qt::AscendingOrder);

		const QString compPath = ItemEditor::handler()->getDirectoryPath(ItemEditor::component()->getVlnv());
		QString defPath = QString("%1/viewListing.csv").arg(compPath);
		view_.SetDefaultCsvExportPath(defPath);
		view_.setAllowImportExport(true);

		// items can not be dragged
		view_.setItemsDraggable(false);

		view_.setItemDelegate(new ViewsDelegate(this));

		// Changed: 14.10.2026 — Use pointer-to-member connect so mismatched signal/slot names fail at compile time.
		// Changed: 14.10.2026 — Listen to ViewsModel signal* names; ItemEditor contentChanged/childAdded/childRemoved stay.
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &ViewsModel::signalContentChanged, this, &ItemEditor::signalContentChanged, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &ViewsModel::signalContentChanged, this, &ViewsEditor::slotItemChanged, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &ViewsModel::signalViewAdded, this, &ItemEditor::signalChildAdded, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&model_, &ViewsModel::signalViewRemoved, this, &ItemEditor::signalChildRemoved, Qt::UniqueConnection);

		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &ViewsModel::slotAddItem, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &ViewsModel::slotRemoveItem, Qt::UniqueConnection);
	}

	//-----------------------------------------------------------------------------
	// Function: ViewsEditor::~ViewsEditor()
	//-----------------------------------------------------------------------------
	ViewsEditor::~ViewsEditor()
	{

	}

	//-----------------------------------------------------------------------------
	// Function: ViewsEditor::refresh()
	//-----------------------------------------------------------------------------
	void ViewsEditor::refresh()
	{    
		slotItemChanged();
		view_.update();
	}

	//-----------------------------------------------------------------------------
	// Function: ViewsEditor::slotItemChanged()
	// Changed: 14.10.2026 — Renamed from onItemChanged to match the slot prefix rule.
	//-----------------------------------------------------------------------------
	void ViewsEditor::slotItemChanged()
	{
		view_.sortByColumn(ViewColumns::NAME_COLUMN, Qt::AscendingOrder);
		view_.sortByColumn(ViewColumns::TYPE_COLUMN, Qt::AscendingOrder);
		view_.update();
	}

	//-----------------------------------------------------------------------------
	// Function: ViewsEditor::showEvent()
	//-----------------------------------------------------------------------------
	void ViewsEditor::showEvent(QShowEvent* event)
	{
		QWidget::showEvent(event);
		emit AwmSignal::GetInst()->signalHelpUrlRequested("componenteditor/views.html");
	}

}; // end of 'namespace AL_UI'