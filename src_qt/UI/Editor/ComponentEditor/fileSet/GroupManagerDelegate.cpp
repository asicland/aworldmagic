#include <UI/BuildOptions.h>
/* 
 *  	Created on: 9.12.2011
 *      Author: Antti Kamppi
 * 		filename: GroupManagerDelegate.cpp
 *		Project: Kactus2
 */

#include "GroupManagerDelegate.h"

#include <UI/Widgets/assistedLineEdit/AssistedLineEdit.h>
#include <UI/Widgets/assistedLineEdit/BasicLineContentMatcher.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: GroupManagerDelegate::GroupManagerDelegate()
    //-----------------------------------------------------------------------------
    GroupManagerDelegate::GroupManagerDelegate(QObject *parent):
    QStyledItemDelegate(parent),
        matcher_(new BasicLineContentMatcher())
    {
        QStringList suggestedItems;
        suggestedItems.append(tr("diagnostics"));
        suggestedItems.append(tr("documentation"));
        suggestedItems.append(tr("generatedFiles"));
        suggestedItems.append(tr("projectFiles"));
        suggestedItems.append(tr("simulation"));
        suggestedItems.append(tr("sourceFiles"));

        matcher_->setItems(suggestedItems);
    }

    //-----------------------------------------------------------------------------
    // Function: GroupManagerDelegate::~GroupManagerDelegate()
    //-----------------------------------------------------------------------------
    GroupManagerDelegate::~GroupManagerDelegate() 
    {
        delete matcher_;
    }

    //-----------------------------------------------------------------------------
    // Function: GroupManagerDelegate::createEditor()
    //-----------------------------------------------------------------------------
    QWidget* GroupManagerDelegate::createEditor(QWidget* parent, QStyleOptionViewItem const& /*option*/,
        QModelIndex const& /*index*/) const
    {
        AssistedLineEdit* editor = new AssistedLineEdit(parent->window(), parent);
        editor->setContentMatcher(matcher_);

        return editor;
    }

    //-----------------------------------------------------------------------------
    // Function: GroupManagerDelegate::setEditorData()
    //-----------------------------------------------------------------------------
    void GroupManagerDelegate::setEditorData(QWidget* editor, QModelIndex const& index) const
    {
        QString text = index.model()->data(index, Qt::EditRole).toString();

        AssistedLineEdit* assistedEditor = qobject_cast<AssistedLineEdit*>(editor);
        Q_ASSERT(assistedEditor);

        assistedEditor->setText(text);
    }

    //-----------------------------------------------------------------------------
    // Function: GroupManagerDelegate::setModelData()
    //-----------------------------------------------------------------------------
    void GroupManagerDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, QModelIndex const& index) const
    {
        AssistedLineEdit* assistedEditor = qobject_cast<AssistedLineEdit*>(editor);
        Q_ASSERT(assistedEditor);

        model->setData(index, assistedEditor->text(), Qt::EditRole);
    }

}; // end of 'namespace AL_UI'