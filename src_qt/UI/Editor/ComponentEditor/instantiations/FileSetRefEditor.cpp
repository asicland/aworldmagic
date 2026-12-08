#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileSetRefEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 15.4.2011
//
// Description:
// Editor to set the file set references of a view.
//-----------------------------------------------------------------------------

#include "FileSetRefEditor.h"

#include "FileSetRefEditorDelegate.h"
#include "FileSetRefModel.h"


namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: filesetrefeditor::FileSetRefEditor()
	//-----------------------------------------------------------------------------
	FileSetRefEditor::FileSetRefEditor(AL_KactusAPI::FileSetInterface* fileSetInterface, const QString title, QWidget *parent):
	ListManager(title, parent),
	fileSetInterface_(fileSetInterface)
	{

	}

	//-----------------------------------------------------------------------------
	// Function: filesetrefeditor::~FileSetRefEditor()
	//-----------------------------------------------------------------------------
	FileSetRefEditor::~FileSetRefEditor()
	{

	}

	//-----------------------------------------------------------------------------
	// Function: filesetrefeditor::initialize()
	//-----------------------------------------------------------------------------
	void FileSetRefEditor::initialize( QStringList const& items)
	{
		// remove the previous model and view if there are one
		if (model_)
		{
			delete model_;
			model_ = 0;
		}
		if (view_)
		{
			delete view_;
			view_ = 0;
		}

		// create new model and view
		model_ = new FileSetRefModel(this, fileSetInterface_, items);

		view_ = new EditableListView(this);

		// the signals from the view
		connect(view_, SIGNAL(removeItem(const QModelIndex&)),
			model_, SLOT(remove(const QModelIndex&)), Qt::UniqueConnection);

		connect(view_, SIGNAL(addItem(const QModelIndex&)),
			model_, SLOT(addItem(const QModelIndex&)), Qt::UniqueConnection);

		connect(view_, SIGNAL(moveItem(const QModelIndex&, const QModelIndex&)),
			model_, SLOT(moveItem(const QModelIndex&, const QModelIndex&)), Qt::UniqueConnection);

		// the signals from the model
		connect(model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);

		connect(model_, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)),
			this, SIGNAL(contentChanged()), Qt::UniqueConnection);

		QLayout* topLayout = layout();
		if (!topLayout)
		{
			topLayout = new QHBoxLayout(this);
		}

		// add the view on the left side
		topLayout->addWidget(view_);

		view_->setModel(model_);
		view_->setItemDelegate(new FileSetRefEditorDelegate(this, fileSetInterface_));
	}

}; // end of 'namespace AL_UI'