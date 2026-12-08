#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: RegisterExpressionGatherer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from a register and its fields.
//-----------------------------------------------------------------------------

#include "RegisterExpressionsGatherer.h"
#include "FieldExpressionsGatherer.h"




namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: RegisterExpressionsGatherer::RegisterExpressionsGatherer()
    //-----------------------------------------------------------------------------
    RegisterExpressionsGatherer::RegisterExpressionsGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: RegisterExpressionsGatherer::~RegisterExpressionsGatherer()
    //-----------------------------------------------------------------------------
    RegisterExpressionsGatherer::~RegisterExpressionsGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: RegisterExpressionsGatherer::getExpressions()
    //-----------------------------------------------------------------------------
    QStringList RegisterExpressionsGatherer::getExpressions(QSharedPointer<AL_IPXACTModels::Register> currentRegister) const
    {
        QStringList expressionList;

        expressionList.append(currentRegister->getAddressOffset());
        expressionList.append(currentRegister->getSize());
        expressionList.append(currentRegister->getDimension());
        expressionList.append(currentRegister->getIsPresent());

        FieldExpressionsGatherer fieldGatherer;

        foreach (QSharedPointer<AL_IPXACTModels::Field> field, *currentRegister->getFields())
        {
            expressionList.append(fieldGatherer.getExpressions(field));
        }

        return expressionList;
    }

} // end of 'namespace AL_KactusAPI'