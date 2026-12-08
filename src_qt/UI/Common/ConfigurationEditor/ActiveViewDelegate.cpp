/* 
 *  	Created on: 26.8.2011
 *      Author: Antti Kamppi
 * 		filename: ActiveViewDelegate.cpp
 *		Project: Kactus2
 */
#include <UI/BuildOptions.h>
#include "ActiveViewDelegate.h"


namespace AL_UI
{

	//-----------------------------------------------------------------------------
	// Function: ActiveViewDelegate::ActiveViewDelegate()
	// Changed: 15.10.2026 — Document construction. Forwards parent to
	// QStyledItemDelegate and stores no members. ActiveViewEditor creates this
	// object with itself as parent and installs it on the View Configuration
	// QTableView via setItemDelegate(). The view does not take ownership.
	//-----------------------------------------------------------------------------
	ActiveViewDelegate::ActiveViewDelegate(QObject *parent):
	QStyledItemDelegate(parent) {

	}

	//-----------------------------------------------------------------------------
	// Function: ActiveViewDelegate::~ActiveViewDelegate()
	// Changed: 15.10.2026 — Document destruction. The body is empty. Qt deletes
	// the delegate when its QObject parent, ActiveViewEditor, is destroyed.
	//-----------------------------------------------------------------------------
	ActiveViewDelegate::~ActiveViewDelegate() {
	}

	//-----------------------------------------------------------------------------
	// Function: ActiveViewDelegate::createEditor()
	// Changed: 15.10.2026 — Document the per-column editor. Column 1 is the
	// Active view column (ActiveViewModel does not share ActiveViewColumns with
	// this file; the compare is the literal 1). That column gets an empty
	// QComboBox whose parent is the widget Qt passes in, not this delegate.
	// setEditorData() fills the items. Any other column, including Instance
	// name at column 0, calls QStyledItemDelegate::createEditor(). That base
	// uses QItemEditorFactory on Qt::EditRole. ActiveViewModel::data() returns
	// an empty QVariant for EditRole, so the factory creates no editor. The
	// model also omits Qt::ItemIsEditable on column 0, so the view normally
	// does not ask for an editor there. The table opens an editor on
	// DoubleClicked, SelectedClicked, or EditKeyPressed.
	//-----------------------------------------------------------------------------
	QWidget* ActiveViewDelegate::createEditor( QWidget* parent, 
											  const QStyleOptionViewItem& option, 
											  const QModelIndex& index ) const {

		// Changed: 15.10.2026 — Column 1 is Active view. The combo items are
		// not known here; setEditorData() reads them from Qt::UserRole.
		if (index.column() == 1) {
			QComboBox* comboBox = new QComboBox(parent);
			return comboBox;
		}
		else
			return QStyledItemDelegate::createEditor(parent, option, index);
	}

	//-----------------------------------------------------------------------------
	// Function: ActiveViewDelegate::setEditorData()
	// Changed: 15.10.2026 — Document how the Active view combo is filled.
	// The QModelIndex belongs to the table's QSortFilterProxyModel; data()
	// forwards the role to ActiveViewModel. Qt::UserRole on column 1 is the
	// QStringList from Component::getViewNames() for the row's component
	// instance (every view name, hierarchical and flat). Qt::DisplayRole is
	// the current active view string stored on the row. findText() returns -1
	// when that string is empty or absent from the list, and
	// setCurrentIndex(-1) leaves the combo with no selection. Column 0 uses
	// QStyledItemDelegate::setEditorData(), which writes Qt::EditRole into the
	// editor user property.
	//-----------------------------------------------------------------------------
	void ActiveViewDelegate::setEditorData( QWidget* editor, const QModelIndex& index ) const {

		if (index.column() == 1) {
			QComboBox* comboBox = qobject_cast<QComboBox*>(editor);
			Q_ASSERT(comboBox);

			// Changed: 15.10.2026 — UserRole is the view-name candidate list
			// from ActiveViewModel::data(), not a list stored on this delegate.
			// add the possible values for the combo box
			QStringList viewNames = index.model()->data(index, Qt::UserRole).toStringList();
			comboBox->clear();
			comboBox->addItems(viewNames);
		
			// Changed: 15.10.2026 — DisplayRole is the current active view.
			// findText() is -1 when the row has no viewConfiguration yet.
			// find the index of the currently selected item and set it as current.
			QString current = index.model()->data(index, Qt::DisplayRole).toString();
			int selectedIndex = comboBox->findText(current);
			comboBox->setCurrentIndex(selectedIndex);
		}
		else 
			QStyledItemDelegate::setEditorData(editor, index);
	}

	//-----------------------------------------------------------------------------
	// Function: ActiveViewDelegate::setModelData()
	// Changed: 15.10.2026 — Document the commit from the combo back to the
	// model. Column 1 writes QComboBox::currentText() with Qt::EditRole.
	// ActiveViewModel::setData() then pushes a ComponentActiveViewChangeCommand
	// and updates the design configuration viewConfiguration. This delegate
	// does not write the configuration itself. An empty current text still
	// goes to setData(); the model removes the viewConfiguration for that
	// instance. Other columns use QStyledItemDelegate::setModelData(), which
	// reads the editor user property and stores it as Qt::EditRole.
	//-----------------------------------------------------------------------------
	void ActiveViewDelegate::setModelData( QWidget* editor, QAbstractItemModel* model, 
										  const QModelIndex& index ) const {
										  
		// Changed: 15.10.2026 — Commit only the Active view column. EditRole is
		// what ActiveViewModel::setData() accepts for this column.
		if (index.column() == 1) {
			QComboBox* comboBox = qobject_cast<QComboBox*>(editor);
			Q_ASSERT(comboBox);

			QString text = comboBox->currentText();
			model->setData(index, text, Qt::EditRole);
		}
		else 
			QStyledItemDelegate::setModelData(editor, model, index);
	}


}; // end of 'namespace AL_UI'