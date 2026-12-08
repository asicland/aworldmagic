//-----------------------------------------------------------------------------
// File: EnvIdentifierEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 15.04.2011
//
// Description:
// Widget to edit the ipxact:envIdentifiers element within view.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include "EnvIdentifierEditor.h"

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: EnvIdentifierEditor::EnvIdentifierEditor()
	//-----------------------------------------------------------------------------
	EnvIdentifierEditor::EnvIdentifierEditor(QSharedPointer<AL_IPXACTModels::View> view, QWidget *parent): 
	QGroupBox(tr("Environment identifiers"), parent),
	view_(this),
	model_(view, this), 
	proxy_(this) 
	{
		// set view to be sortable
		view_.setSortingEnabled(true);

		// items can not be dragged
		view_.setItemsDraggable(false);

		// set source model for proxy
		proxy_.setSourceModel(&model_);
		// set proxy to be the source for the view
		view_.setModel(&proxy_);

		// sort the view
		view_.sortByColumn(0, Qt::AscendingOrder);

		// create the layout, add widgets to it
		QVBoxLayout* layout = new QVBoxLayout(this);
		layout->addWidget(&view_);

		connect(&model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
		connect(&model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
			this, SIGNAL(contentChanged()), Qt::UniqueConnection);
		connect(&model_, SIGNAL(errorMessage(const QString&)),
			this, SIGNAL(errorMessage(const QString&)), Qt::UniqueConnection);
		connect(&model_, SIGNAL(noticeMessage(const QString&)),
			this, SIGNAL(noticeMessage(const QString&)), Qt::UniqueConnection);

		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_, &EnvIdentifiersModel::onAddItem, Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &EnvIdentifiersModel::onRemoveItem, Qt::UniqueConnection);
	}

	//-----------------------------------------------------------------------------
	// Function: EnvIdentifierEditor::~EnvIdentifierEditor()
	//-----------------------------------------------------------------------------
	EnvIdentifierEditor::~EnvIdentifierEditor()
	{

	}

	//-----------------------------------------------------------------------------
	// Function: EnvIdentifierEditor::refresh()
	//-----------------------------------------------------------------------------
	void EnvIdentifierEditor::refresh()
	{
		view_.update();
	}

	//-----------------------------------------------------------------------------
	// Function: EnvIdentifierEditor::isValid()
	//-----------------------------------------------------------------------------
	bool EnvIdentifierEditor::isValid() const
	{
		return model_.isValid();
	}

}; // end of 'namespace AL_UI'