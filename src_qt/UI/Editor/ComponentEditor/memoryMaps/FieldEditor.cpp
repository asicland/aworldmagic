#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: WriteValueConstraintComboBox.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 28.08.2012
//
// Description:
// Editor for editing the enumerated values of a field.
//-----------------------------------------------------------------------------

#include "FieldEditor.h"
#include "EnumeratedValueModel.h"
#include "EnumeratedValueDelegate.h"




#include <UI/Views/EditableTableView/EditableTableView.h>


namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: fieldeditor::FieldEditor()
//-----------------------------------------------------------------------------
FieldEditor::FieldEditor(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::EnumeratedValue> > > enumeratedValues,
    QSharedPointer<AL_KactusAPI::Validator::EnumeratedValueValidator> enumeratedValueValidator, QSharedPointer<AL_IPXACTModels::Component> component,
    AL_KactusAPI::LibraryInterface* handler, QWidget* parent /* = 0 */):
QGroupBox(tr("Enumerated values"), parent),
// Changed: 02.09.2026 — Construct AL_UI_BASE::EditableTableView (class moved out of AL_UI).
enumView_(new AL_UI_BASE::EditableTableView(this)),
enumProxy_(new QSortFilterProxyModel(this)),
enumModel_(new EnumeratedValueModel(enumeratedValues, enumeratedValueValidator, this))
{
	QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(enumView_, 0);

	enumProxy_->setSourceModel(enumModel_);
	enumView_->setModel(enumProxy_);

    const QString compPath = handler->getDirectoryPath(component->getVlnv());
	QString defPath = QString("%1/enumListing.csv").arg(compPath);
	enumView_->SetDefaultCsvExportPath(defPath);
	enumView_->setAllowImportExport(true);

	// items can not be dragged
	enumView_->setItemsDraggable(false);
	enumView_->setSortingEnabled(true);
    enumView_->setAllowElementCopying(true);
	enumView_->setItemDelegate(new EnumeratedValueDelegate(this));

	connect(enumModel_, SIGNAL(contentChanged()), this, SIGNAL(contentChanged()), Qt::UniqueConnection);
	// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
	connect(enumView_, &AL_UI_BASE::EditableTableView::signalAddItem, enumModel_, &EnumeratedValueModel::onAddItem, Qt::UniqueConnection);
	// Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
	connect(enumView_, &AL_UI_BASE::EditableTableView::signalRemoveItem, enumModel_, &EnumeratedValueModel::onRemoveItem, Qt::UniqueConnection);

    connect(enumView_, SIGNAL(copyRows(QModelIndexList)),
        enumModel_, SLOT(onCopyRows(QModelIndexList)), Qt::UniqueConnection);
    connect(enumView_, SIGNAL(pasteRows()), enumModel_, SLOT(onPasteRows()), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: fieldeditor::~FieldEditor()
//-----------------------------------------------------------------------------
FieldEditor::~FieldEditor()
{

}

//-----------------------------------------------------------------------------
// Function: fieldeditor::refresh()
//-----------------------------------------------------------------------------
void FieldEditor::refresh()
{
	enumView_->update();
}

}; // end of 'namespace AL_UI'
