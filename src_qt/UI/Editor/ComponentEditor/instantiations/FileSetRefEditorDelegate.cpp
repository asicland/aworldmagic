#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileSetRefEditorDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.12.2011
//
// Description:
// Delegate that manages the editors to select a file set in a component.
//-----------------------------------------------------------------------------

#include "FileSetRefEditorDelegate.h"





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: filesetrefeditordelegate::FileSetRefEditorDelegate()
    //-----------------------------------------------------------------------------
    FileSetRefEditorDelegate::FileSetRefEditorDelegate(QObject *parent, AL_KactusAPI::FileSetInterface* fileSetInterface):
    ComboDelegate(parent),
    fileSetInterface_(fileSetInterface)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: filesetrefeditordelegate::~FileSetRefEditorDelegate()
    //-----------------------------------------------------------------------------
    FileSetRefEditorDelegate::~FileSetRefEditorDelegate()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: filesetrefeditordelegate::createEditor()
    //-----------------------------------------------------------------------------
    QWidget* FileSetRefEditorDelegate::createEditor( QWidget* parent, const QStyleOptionViewItem& option,
        const QModelIndex& index) const
    {
	    QComboBox* combo = qobject_cast<QComboBox*>(ComboDelegate::createEditor(parent, option, index));
	    Q_ASSERT(combo);

        QStringList filesetNames;
        for (auto setName : fileSetInterface_->getItemNames())
        {
            filesetNames.append(QString::fromStdString(setName));
        }

        combo->addItems(filesetNames);
	    return combo;
    }

}; // end of 'namespace AL_UI'