#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfacesDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 15.06.2012
//
// Description:
// The delegate that provides editors for bus interfaces.
//-----------------------------------------------------------------------------

#include "BusInterfacesDelegate.h"
#include "BusInterfaceColumns.h"

namespace AL_UI
{

    namespace
    {
        // Summary-table Interface mode list (Std14 names). Added: 10.09.2026
        void PopulateInterfaceModeCombo(QComboBox* combo)
        {
            combo->setEditable(false);
            // Avoid AdjustToContents + blank entry collapsing the popup width. Added: 10.09.2026
            combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            combo->setMinimumContentsLength(14);

            combo->addItem(QStringLiteral("master"));
            combo->addItem(QStringLiteral("slave"));
            combo->addItem(QStringLiteral("system"));
            combo->addItem(QStringLiteral("mirroredMaster"));
            combo->addItem(QStringLiteral("mirroredSlave"));
            combo->addItem(QStringLiteral("mirroredSystem"));
            combo->addItem(QStringLiteral("monitor"));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::BusInterfacesDelegate()
    //-----------------------------------------------------------------------------
    BusInterfacesDelegate::BusInterfacesDelegate(QObject *parent):
    MultilineDescriptionDelegate(parent)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::~BusInterfacesDelegate()
    //-----------------------------------------------------------------------------
    BusInterfacesDelegate::~BusInterfacesDelegate()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::createEditor()
    // Changed: 10.09.2026 — Plain QComboBox with explicit mode items (WirePortsDelegate pattern).
    //-----------------------------------------------------------------------------
    QWidget* BusInterfacesDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, 
        QModelIndex const& index) const
    {
        if (index.column() == BusInterfaceColumns::NAME)
        {
            QLineEdit* edit = new QLineEdit(parent);
            connect(edit, SIGNAL(editingFinished()), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            return edit;
        }
        else if (index.column() == BusInterfaceColumns::BUSDEF ||
            index.column() == BusInterfaceColumns::ABSDEF) 
        {    		
            Q_ASSERT_X(false, "BusInterfacesDelegate::createEditor()", 
                "Attempting to create editor for non-editable index.");
            return 0;
        }
        else if (index.column() == BusInterfaceColumns::INTERFACE_MODE)
        {
            // Changed: 10.09.2026 — Do not use InterfaceModeSelector here; its AdjustToContents +
            // empty item / currentIndexChanged commit made the popup appear empty.
            QComboBox* selector = new QComboBox(parent);
            PopulateInterfaceModeCombo(selector);
            connect(selector, QOverload<int>::of(&QComboBox::activated),
                this, &BusInterfacesDelegate::commitAndCloseEditor, Qt::UniqueConnection);
            return selector;
        }
        else
        {
            return MultilineDescriptionDelegate::createEditor(parent, option, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::setEditorData()
    // Changed: 10.09.2026 — QComboBox + QSignalBlocker; blank/undefined → no selection.
    //-----------------------------------------------------------------------------
    void BusInterfacesDelegate::setEditorData(QWidget* editor, QModelIndex const& index) const
    {
        if (index.column() == BusInterfaceColumns::NAME)
        {
            QLineEdit* edit = qobject_cast<QLineEdit*>(editor);
            Q_ASSERT(edit);

            const QString text = index.data(Qt::DisplayRole).toString();
            edit->setText(text);
        }
        else if (index.column() == BusInterfaceColumns::BUSDEF ||
            index.column() ==  BusInterfaceColumns::ABSDEF)
        {
            Q_ASSERT(false);			
        }
        else if (index.column() == BusInterfaceColumns::INTERFACE_MODE)
        {
            QComboBox* selector = qobject_cast<QComboBox*>(editor);
            Q_ASSERT(selector);

            QString modeName = index.data(Qt::DisplayRole).toString().trimmed();
            if (modeName.compare(QStringLiteral("undefined"), Qt::CaseInsensitive) == 0)
            {
                modeName.clear();
            }

            QSignalBlocker blocker(selector);
            int const comboIndex = modeName.isEmpty() ? -1 : selector->findText(modeName, Qt::MatchFixedString);
            selector->setCurrentIndex(comboIndex);
        }
        else
        {
            MultilineDescriptionDelegate::setEditorData(editor, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::setModelData()
    // Changed: 10.09.2026 — Read currentText from plain QComboBox.
    //-----------------------------------------------------------------------------
    void BusInterfacesDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, 
        QModelIndex const& index) const
    {
        if (index.column() == BusInterfaceColumns::NAME)
        {
            QLineEdit* edit = qobject_cast<QLineEdit*>(editor);
            Q_ASSERT(edit);

            QString text = edit->text();
            model->setData(index, text, Qt::EditRole);
        }
        else if (index.column() == BusInterfaceColumns::BUSDEF || 
            index.column() == BusInterfaceColumns::ABSDEF)
        {
            Q_ASSERT(false);			
        }
        else if (index.column() == BusInterfaceColumns::INTERFACE_MODE)
        {
            QComboBox* selector = qobject_cast<QComboBox*>(editor);
            Q_ASSERT(selector);

            model->setData(index, selector->currentText(), Qt::EditRole);
        }	
        else
        {
            MultilineDescriptionDelegate::setModelData(editor, model, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::descriptionColumn()
    //-----------------------------------------------------------------------------
    int BusInterfacesDelegate::descriptionColumn() const
    {
        return BusInterfaceColumns::DESCRIPTION;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacesDelegate::commitAndCloseEditor()
    // Changed: 10.09.2026 — Always close combo editor after activated (show selected value).
    //-----------------------------------------------------------------------------
    void BusInterfacesDelegate::commitAndCloseEditor()
    {
	    QWidget* edit = qobject_cast<QWidget*>(sender());
	    Q_ASSERT(edit);

	    emit commitData(edit);
	    emit closeEditor(edit);
    }

}; // end of 'namespace AL_UI'
