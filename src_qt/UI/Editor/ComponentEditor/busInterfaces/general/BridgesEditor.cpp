#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: bridgeseditor.app
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 21.06.2012
//
// Description:
// Editor to edit the transparent bridge-elements within a slave interface mode or indirect interface.
//-----------------------------------------------------------------------------

#include "BridgesEditor.h"
#include "BridgesDelegate.h"
#include "BridgeColumns.h"








namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: BridgesEditor::BridgesEditor()
	//-----------------------------------------------------------------------------
	BridgesEditor::BridgesEditor(AL_KactusAPI::BusInterfaceInterface* busInterface,
		QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge>>> bridges, QWidget* parent) :
	QGroupBox(tr("Transparent bridge(s)"), parent),
	view_(this),
	proxy_(this),
	model_(busInterface->getBridgeInterface(), this),
	bridgeInterface_(busInterface->getBridgeInterface()),
	bridges_(bridges)
	{
		view_.setItemDelegate(new BridgesDelegate(busInterface, this));

		// items can not be dragged
		view_.setItemsDraggable(false);

		proxy_.setSourceModel(&model_);
		view_.setModel(&proxy_);

		view_.setColumnWidth(BridgeColumns::MASTER_COLUMN, 200);    

		QVBoxLayout* layout = new QVBoxLayout(this);
		layout->addWidget(&view_);

		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &BridgesModel::onAddItem, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &BridgesModel::onRemoveItem, Qt::UniqueConnection);

		connect(&model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
	}

	//-----------------------------------------------------------------------------
	// Function: BridgesEditor::~BridgesEditor()
	//-----------------------------------------------------------------------------
	BridgesEditor::~BridgesEditor()
	{

	}

	//-----------------------------------------------------------------------------
	// Function: bridgeseditor::setupBridges()
	//-----------------------------------------------------------------------------
	void BridgesEditor::setupBridges(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > newBridges)
	{
		bridges_ = newBridges;

		refresh();
	}

	//-----------------------------------------------------------------------------
	// Function: BridgesEditor::refresh()
	//-----------------------------------------------------------------------------
	void BridgesEditor::refresh()
	{
		bridgeInterface_->setBridges(bridges_);

		model_.refresh();
	}

}; // end of 'namespace AL_UI'