#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileTypeEditorDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 07.12.2011
//
// Description:
// Provides editor to select a type for a file.
//-----------------------------------------------------------------------------

#include "FileTypeEditorDelegate.h"

#include <UI/Widgets/assistedLineEdit/AssistedLineEdit.h>
#include <UI/Widgets/assistedLineEdit/BasicLineContentMatcher.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: FileTypeEditorDelegate::FileTypeEditorDelegate()
    //-----------------------------------------------------------------------------
    FileTypeEditorDelegate::FileTypeEditorDelegate(QObject *parent):
    QStyledItemDelegate(parent),
        matcher_(new BasicLineContentMatcher())
    {

    }

    //-----------------------------------------------------------------------------
    // Function: FileTypeEditorDelegate::~FileTypeEditorDelegate()
    //-----------------------------------------------------------------------------
    FileTypeEditorDelegate::~FileTypeEditorDelegate()
    {
        delete matcher_;
    }

    //-----------------------------------------------------------------------------
    // Function: FileTypeEditorDelegate::createEditor()
    //-----------------------------------------------------------------------------
    QWidget* FileTypeEditorDelegate::createEditor(QWidget* parent, QStyleOptionViewItem const& /*option*/,
	    QModelIndex const& /*index*/ ) const
    {
        AssistedLineEdit* editor = new AssistedLineEdit(parent->window(), parent);

        updateSuggestedItems();
        editor->setContentMatcher(matcher_);
    
	    return editor;
    }

    //-----------------------------------------------------------------------------
    // Function: FileTypeEditorDelegate::setEditorData()
    //-----------------------------------------------------------------------------
    void FileTypeEditorDelegate::setEditorData(QWidget* editor, QModelIndex const& index) const
    {
	    QString text = index.model()->data(index, Qt::EditRole).toString();

	    AssistedLineEdit* assistedEditor = qobject_cast<AssistedLineEdit*>(editor);
	    Q_ASSERT(assistedEditor);

	    assistedEditor->setText(text);
    }

    //-----------------------------------------------------------------------------
    // Function: FileTypeEditorDelegate::setModelData()
    //-----------------------------------------------------------------------------
    void FileTypeEditorDelegate::setModelData(QWidget* editor, QAbstractItemModel* model,
        QModelIndex const& index) const
    {
	    AssistedLineEdit* assistedEditor = qobject_cast<AssistedLineEdit*>(editor);
	    Q_ASSERT(assistedEditor);

	    model->setData(index, assistedEditor->text(), Qt::EditRole);
    }

    //-----------------------------------------------------------------------------
    // Function: FileTypeEditorDelegate::updateSuggestedItems()
    //-----------------------------------------------------------------------------
    void FileTypeEditorDelegate::updateSuggestedItems() const
    {
        QSettings settings;
        settings.beginGroup("FileTypes");
        QStringList typeNames = settings.childGroups();
        settings.endGroup();

        if (typeNames.isEmpty())
        {
            for (unsigned int i = 0; i < AL_IPXACTModels::FileTypes::FILE_TYPE_COUNT; i++)
            {
                typeNames.append(AL_IPXACTModels::FileTypes::FILE_TYPES[i]);
            }
        }

        matcher_->setItems(typeNames);
    }

}; // end of 'namespace AL_UI'