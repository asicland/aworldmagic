#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BridgesDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 21.6.2012
//
// Description:
// 
//-----------------------------------------------------------------------------

#include "BridgesDelegate.h"

#include "BridgeColumns.h"




#include <UI/Widgets/interfaceSelector/InterfaceSelector.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BridgesDelegate::BridgesDelegate()
    //-----------------------------------------------------------------------------
    BridgesDelegate::BridgesDelegate(AL_KactusAPI::BusInterfaceInterface* busInterface, QObject *parent):
    QStyledItemDelegate(parent),
    busInterface_(busInterface),
    opaqueGroupModify_(false)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: BridgesDelegate::createEditor()
    //-----------------------------------------------------------------------------
    QWidget* BridgesDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option,
        QModelIndex const& index) const
    {
        if (index.column() == BridgeColumns::MASTER_COLUMN)
        {
            return new InterfaceSelector(busInterface_, parent, General::MASTER);
        }
        else
        {
            return QStyledItemDelegate::createEditor(parent, option, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BridgesDelegate::setEditorData()
    //-----------------------------------------------------------------------------
    void BridgesDelegate::setEditorData(QWidget* editor, QModelIndex const& index) const
    {
        if (index.column() == BridgeColumns::MASTER_COLUMN)
        {
            InterfaceSelector* selector = qobject_cast<InterfaceSelector*>(editor);
            Q_ASSERT(selector);

            selector->refresh();
            selector->selectInterface(index.model()->data(index, Qt::DisplayRole).toString());
        }
        else 
        {
            QStyledItemDelegate::setEditorData(editor, index);
        }

    }

    //-----------------------------------------------------------------------------
    // Function: BridgesDelegate::setModelData()
    //-----------------------------------------------------------------------------
    void BridgesDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, QModelIndex const& index) const
    {
        if (index.column() == BridgeColumns::MASTER_COLUMN)
        {
            InterfaceSelector* selector = qobject_cast<InterfaceSelector*>(editor);
            Q_ASSERT(selector);

            QString selected = selector->currentText();
            model->setData(index, selected, Qt::EditRole);
        }
        else
        {
            QStyledItemDelegate::setModelData(editor, model, index);
        }
    }

}; // end of 'namespace AL_UI'