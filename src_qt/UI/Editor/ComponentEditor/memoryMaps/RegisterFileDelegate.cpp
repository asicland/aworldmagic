#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: RegisterFileDelegate.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Dan Chianucci
// Date: 19.06.2018
//
// Description:
// The delegate that provides editors to add/remove/edit the details of register file
//-----------------------------------------------------------------------------

#include "RegisterFileDelegate.h"

#include "RegisterFileColumns.h"

#include <UI/Widgets/booleanComboBox/BooleanComboBox.h>
#include <UI/Widgets/accessComboBox/AccessComboBox.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: RegisterFileDelegate::RegisterFileDelegate()
//-----------------------------------------------------------------------------
RegisterFileDelegate::RegisterFileDelegate(QCompleter* parameterNameCompleter,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
    QObject *parent) :
    ExpressionDelegate(parameterNameCompleter, parameterFinder, parent)
{

}


//-----------------------------------------------------------------------------
// Function: RegisterFileDelegate::descriptionColumn()
//-----------------------------------------------------------------------------
int RegisterFileDelegate::descriptionColumn() const
{
    return RegisterFileColumns::DESCRIPTION;
}

//-----------------------------------------------------------------------------
// Function: RegisterFileDelegate::columnAcceptsExpression()
//-----------------------------------------------------------------------------
bool RegisterFileDelegate::columnAcceptsExpression(int column) const
{
    return column == RegisterFileColumns::DIMENSION ||
        column == RegisterFileColumns::RANGE ||
        column == RegisterFileColumns::ADDRESS_OFFSET ||
        column == RegisterFileColumns::IS_PRESENT;
}

}; // end of 'namespace AL_UI'
