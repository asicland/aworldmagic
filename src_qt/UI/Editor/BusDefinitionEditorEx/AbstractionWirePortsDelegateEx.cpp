#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AbstractionWirePortsDelegateEx.cpp
//-----------------------------------------------------------------------------
// Project: AWM
// Author: P.H.G
// Date: 19.06.2024
//
// Description:
// The delegate that provides editors for logical port properties in Abstraction Definition.
//-----------------------------------------------------------------------------





#include "LogicalPortColumns.h"

#include "AbstractionWirePortsDelegateEx.h"
#include <IPXACTModels/generaldeclarations.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsDelegateEx::AbstractionWirePortsDelegateEx()
    //-----------------------------------------------------------------------------
    AbstractionWirePortsDelegateEx::AbstractionWirePortsDelegateEx(AL_KactusAPI::LibraryInterface* libraryAccess, QObject *parent):
        AbstractionPortsDelegateEx(libraryAccess, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsDelegateEx::createEditor()
    //-----------------------------------------------------------------------------
    QWidget* AbstractionWirePortsDelegateEx::createEditor(QWidget* parent, QStyleOptionViewItem const& option,
        const QModelIndex& index ) const
    {
        if (index.column() == LogicalPortColumns::DIRECTION)
        {
            QComboBox* box = new QComboBox(parent);

            QStringList list;
            list.append("in");
            list.append("out");
            list.append("inout");
            box->addItems(list);

            connect(box, SIGNAL(activated(int)), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            connect(box, SIGNAL(destroyed()), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            return box;
        }
        else if (index.column() == LogicalPortColumns::DRIVER)
        {
            QComboBox* box = new QComboBox(parent);

            QStringList list;
            list.append(QString("none"));
            list.append(QString("any"));
            list.append(QString("clock"));
            list.append(QString("singleShot"));
            box->addItems(list);

            connect(box, SIGNAL(activated(int)), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            connect(box, SIGNAL(destroyed()), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            return box;
        }
        else if (index.column() == LogicalPortColumns::QUALIFIER)
        {
            QComboBox* box = new QComboBox(parent);
            box->addItems(General::WirePortQualifierUiTokens());

            connect(box, SIGNAL(activated(int)), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            connect(box, SIGNAL(destroyed()), this, SLOT(commitAndCloseEditor()), Qt::UniqueConnection);
            return box;
        }
        else
        {
            return AbstractionPortsDelegateEx::createEditor(parent, option, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsDelegateEx::editorIsLineEditor()
    //-----------------------------------------------------------------------------
    bool AbstractionWirePortsDelegateEx::editorIsLineEditor(int indexColumn) const
    {
        return AbstractionPortsDelegateEx::editorIsLineEditor(indexColumn) ||
            indexColumn == LogicalPortColumns::DEFAULT_VALUE;
    }

    //-----------------------------------------------------------------------------
    // Function: AbstractionWirePortsDelegateEx::editorIsComboBox()
    //-----------------------------------------------------------------------------
    bool AbstractionWirePortsDelegateEx::editorIsComboBox(int indexColumn) const
    {
        return AbstractionPortsDelegateEx::editorIsComboBox(indexColumn) ||
            indexColumn == LogicalPortColumns::DIRECTION || indexColumn == LogicalPortColumns::DRIVER ||
            indexColumn == LogicalPortColumns::QUALIFIER;
    }

}; // end of 'namespace AL_UI'