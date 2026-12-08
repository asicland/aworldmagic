//-----------------------------------------------------------------------------
// File: FilesEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 1.6.2012
//
// Description:
// The editor to add/remove/edit files of a file set.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include "FilesEditor.h"
#include "FilesDelegate.h"
#include <UI/Common/AwmFileDialog.h>

namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: fileseditor::FilesEditor()
	//-----------------------------------------------------------------------------
	FilesEditor::FilesEditor(
		const QString& fileSetName,
		QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::File>>> availableFiles, AL_KactusAPI::FileInterface* fileInterface,
		QSharedPointer<AL_IPXACTModels::Component> component, AL_KactusAPI::LibraryInterface* handler,
		QWidget *parent, const QString& title):
	QGroupBox(title, parent),
	handler_(handler),
	component_(component),
	view_(handler, component, this),
	model_(fileSetName, handler, component, fileInterface, this),
	fileInterface_(fileInterface),
	availableFiles_(availableFiles)
	{
		fileInterface_->setFiles(availableFiles_);

		QVBoxLayout* layout = new QVBoxLayout(this);
		layout->addWidget(&view_);

		view_.setAlternatingRowColors(false);

		view_.setAcceptDrops(true);
		view_.setDropIndicatorShown(true);
    
		view_.setAllowImportExport(true);

		view_.setModel(&model_);

		// the order of files must be maintained
		view_.setSortingEnabled(false);

		view_.setItemsDraggable(true);

		// set the delegate to provide editors
		view_.setItemDelegate(new FilesDelegate(this));

		connect(&view_, SIGNAL(addItemByBrowsing()), this, SLOT(onAddFiles()), Qt::UniqueConnection);
#ifdef __AL_AWM_MODIFY__
		connect(&view_, SIGNAL(singalCopyAndAddItemByBrowsing()), this, SLOT(slotCopyAndAddItemByBrowsing()), Qt::UniqueConnection);
#endif

		// Changed: 14.10.2026 — Select the QModelIndex overload. FilesModel::onAddItem also takes a file path.
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalAddItem, &model_,
			static_cast<void (FilesModel::*)(QModelIndex const&)>(&FilesModel::onAddItem), Qt::UniqueConnection);
		// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
		connect(&view_, &AL_UI_BASE::EditableTableView::signalRemoveItem, &model_, &FilesModel::onRemoveItem, Qt::UniqueConnection);
		connect(&view_, SIGNAL(moveItem(const QModelIndex&, const QModelIndex&)),
			&model_, SLOT(onMoveItem(const QModelIndex&, const QModelIndex&)), Qt::UniqueConnection);
		connect(&model_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);

		// the signals from model informing that a child is added/removed
		connect(&model_, SIGNAL(fileAdded(int)), this, SIGNAL(fileAdded(int)), Qt::UniqueConnection);
		connect(&model_, SIGNAL(fileRemoved(int)), this, SIGNAL(fileRemoved(int)), Qt::UniqueConnection);
		connect(&model_, SIGNAL(fileMoved(int, int)), this, SIGNAL(fileMoved(int, int)), Qt::UniqueConnection);

		connect(&model_, SIGNAL(fileRenamed(std::string const&, std::string const&)),
			this, SIGNAL(fileRenamed(std::string const&, std::string const&)), Qt::UniqueConnection);


		//view_.setAllowImportExport(true);
	}

	//-----------------------------------------------------------------------------
	// Function: fileseditor::~FilesEditor()
	//-----------------------------------------------------------------------------
	FilesEditor::~FilesEditor()
	{

	}

	//-----------------------------------------------------------------------------
	// Function: fileseditor::refresh()
	//-----------------------------------------------------------------------------
	void FilesEditor::refresh()
	{
		fileInterface_->setFiles(availableFiles_);

		view_.update();
	}

    //-----------------------------------------------------------------------------
	// Function: fileseditor::onAddFiles()
    // Changed: 13.09.2026 — Linux Qt file dialog via PlatformOptions; Windows native.
	//-----------------------------------------------------------------------------
	void FilesEditor::onAddFiles()
	{
		QStringList filePaths = QFileDialog::getOpenFileNames(this, tr("Select files to add."),
			handler_->getPath(component_->getVlnv()), QString(), nullptr,
			AL_UI::AwmFileDialog::PlatformOptions());

		foreach (QString const& file, filePaths)
		{
			model_.onAddItem(QModelIndex(), file);
		}
	}

#ifdef __AL_AWM_MODIFY__
	// Changed: 13.09.2026 — Linux Qt file dialog via PlatformOptions; Windows native.
	void FilesEditor::slotCopyAndAddItemByBrowsing()
	{
		QStringList filePaths = QFileDialog::getOpenFileNames(
			this, tr("Select files to add."), handler_->getPath(component_->getVlnv()),
			QString(), nullptr, AL_UI::AwmFileDialog::PlatformOptions());
		foreach(QString const& file, filePaths)
		{
			model_.slotCopyAndAddItem(QModelIndex(), file);
		}
	}
#endif

}; // end of 'namespace AL_UI'