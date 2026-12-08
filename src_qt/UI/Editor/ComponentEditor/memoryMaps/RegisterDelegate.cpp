#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: RegisterDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 25.08.2012
//
// Description:
// The delegate to provide editors to add/remove/edit the fields of register.
//-----------------------------------------------------------------------------

#include "RegisterDelegate.h"
#include "RegisterColumns.h"

#include <UI/Widgets/booleanComboBox/BooleanComboBox.h>
#include <UI/Widgets/accessComboBox/AccessComboBox.h>
#include <UI/Widgets/modWriteComboBox/ModWriteComboBox.h>
#include <UI/Widgets/readActionComboBox/ReadActionComboBox.h>
#include <UI/Widgets/testConstraintComboBox/TestConstraintComboBox.h>






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::RegisterDelegate()
    //-----------------------------------------------------------------------------
    RegisterDelegate::RegisterDelegate(QCompleter* parameterNameCompleter,
                                       QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QObject *parent):
    ExpressionDelegate(parameterNameCompleter, parameterFinder, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::~RegisterDelegate()
    //-----------------------------------------------------------------------------
    RegisterDelegate::~RegisterDelegate() 
    {

    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::createEditor()
    //-----------------------------------------------------------------------------
    QWidget* RegisterDelegate::createEditor( QWidget* parent, const QStyleOptionViewItem& option, 
        const QModelIndex& index ) const 
    {
        if (index.column() == RegisterColumns::VOLATILE_COLUMN || index.column() == RegisterColumns::TESTABLE_COLUMN)
        {
            BooleanComboBox* boolBox = new BooleanComboBox(parent);
            return boolBox;
        }
        else if (index.column() == RegisterColumns::ACCESS_COLUMN)
        {
            AccessComboBox* accessBox = new AccessComboBox(parent);
            return accessBox;
        }
        else if (index.column() == RegisterColumns::MOD_WRITE_COLUMN)
        {
            ModWriteComboBox* modBox = new ModWriteComboBox(parent);
            return modBox;
        }
        else if (index.column() == RegisterColumns::READ_ACTION_COLUMN)
        {
            ReadActionComboBox* readBox = new ReadActionComboBox(parent);
            return readBox;
        }
        else if (index.column() == RegisterColumns::TEST_CONSTR_COLUMN)
        {
            TestConstraintComboBox* testBox = new TestConstraintComboBox(parent);
            return testBox;
        }
        else
        {
            return ExpressionDelegate::createEditor(parent, option, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::setEditorData()
    //-----------------------------------------------------------------------------
    void RegisterDelegate::setEditorData( QWidget* editor, const QModelIndex& index ) const
    {
        if (index.column() == RegisterColumns::VOLATILE_COLUMN || index.column() == RegisterColumns::TESTABLE_COLUMN)
        {
            BooleanComboBox* boolBox = qobject_cast<BooleanComboBox*>(editor);
            Q_ASSERT(boolBox);

            QString value = index.model()->data(index, Qt::DisplayRole).toString();
            boolBox->setCurrentValue(value);
        }
        else if (index.column() == RegisterColumns::ACCESS_COLUMN)
        {
            AccessComboBox* accessBox = qobject_cast<AccessComboBox*>(editor);
            Q_ASSERT(accessBox);

            AL_IPXACTModels::AccessTypes::Access access = AL_IPXACTModels::AccessTypes::str2Access(index.model()->data(
                index, Qt::DisplayRole).toString(), AL_IPXACTModels::AccessTypes::ACCESS_COUNT);
            accessBox->setCurrentValue(access);
        }
        else if (index.column() == RegisterColumns::MOD_WRITE_COLUMN)
        {
            ModWriteComboBox* modBox = qobject_cast<ModWriteComboBox*>(editor);
            Q_ASSERT(modBox);

            General::ModifiedWrite modWrite = General::str2ModifiedWrite(
                index.model()->data(index, Qt::DisplayRole).toString());
            modBox->setCurrentValue(modWrite);
        }
        else if (index.column() == RegisterColumns::READ_ACTION_COLUMN)
        {
            ReadActionComboBox* readBox = qobject_cast<ReadActionComboBox*>(editor);
            Q_ASSERT(readBox);

            General::ReadAction readAction = General::str2ReadAction(
                index.model()->data(index, Qt::DisplayRole).toString());
            readBox->setCurrentValue(readAction);
        }
        else if (index.column() == RegisterColumns::TEST_CONSTR_COLUMN)
        {
            TestConstraintComboBox* testBox = qobject_cast<TestConstraintComboBox*>(editor);
            Q_ASSERT(testBox);

            General::TestConstraint testConstr = General::str2TestConstraint(
                index.model()->data(index, Qt::DisplayRole).toString());
            testBox->setCurrentValue(testConstr);
        }
        else
        {
            ExpressionDelegate::setEditorData(editor, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::setModelData()
    //-----------------------------------------------------------------------------
    void RegisterDelegate::setModelData( QWidget* editor, QAbstractItemModel* model, const QModelIndex& index ) const 
    {
        if (index.column() == RegisterColumns::VOLATILE_COLUMN || index.column() == RegisterColumns::TESTABLE_COLUMN)
        {
            BooleanComboBox* boolBox = qobject_cast<BooleanComboBox*>(editor);
            Q_ASSERT(boolBox);

            QString value = boolBox->getCurrentValue();
            model->setData(index, value, Qt::EditRole);
        }
        else if (index.column() == RegisterColumns::ACCESS_COLUMN)
        {
            AccessComboBox* accessBox = qobject_cast<AccessComboBox*>(editor);
            Q_ASSERT(accessBox);

            AL_IPXACTModels::AccessTypes::Access access = accessBox->getCurrentValue();
            model->setData(index, AL_IPXACTModels::AccessTypes::access2Str(access), Qt::EditRole);
        }
        else if (index.column() == RegisterColumns::MOD_WRITE_COLUMN)
        {
            ModWriteComboBox* modBox = qobject_cast<ModWriteComboBox*>(editor);
            Q_ASSERT(modBox);

            General::ModifiedWrite modWrite = modBox->getCurrentValue();
            model->setData(index, General::modifiedWrite2Str(modWrite), Qt::EditRole);
        }
        else if (index.column() == RegisterColumns::READ_ACTION_COLUMN)
        {
            ReadActionComboBox* readBox = qobject_cast<ReadActionComboBox*>(editor);
            Q_ASSERT(readBox);

            General::ReadAction readAction = readBox->getCurrentValue();
            model->setData(index, General::readAction2Str(readAction), Qt::EditRole);
        }
        else if (index.column() == RegisterColumns::TEST_CONSTR_COLUMN)
        {
            TestConstraintComboBox* testBox = qobject_cast<TestConstraintComboBox*>(editor);
            Q_ASSERT(testBox);

            General::TestConstraint testConstr = testBox->getCurrentValue();
            model->setData(index, General::testConstraint2Str(testConstr), Qt::EditRole);
        }
        else
        {
            ExpressionDelegate::setModelData(editor, model, index);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::columnAcceptsExpression()
    //-----------------------------------------------------------------------------
    bool RegisterDelegate::columnAcceptsExpression(int column) const
    {
        return column == RegisterColumns::WIDTH_COLUMN || column == RegisterColumns::OFFSET_COLUMN ||
            column == RegisterColumns::IS_PRESENT_COLUMN;
    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::descriptionColumn()
    //-----------------------------------------------------------------------------
    int RegisterDelegate::descriptionColumn() const
    {
        return RegisterColumns::DESCRIPTION_COLUMN;
    }

    //-----------------------------------------------------------------------------
    // Function: RegisterDelegate::commitAndCloseEditor()
    //-----------------------------------------------------------------------------
    void RegisterDelegate::commitAndCloseEditor()
    {
	    QWidget* edit = qobject_cast<QWidget*>(sender());
	    Q_ASSERT(edit);

	    emit commitData(edit);
	    emit closeEditor(edit);
    }

}; // end of 'namespace AL_UI'