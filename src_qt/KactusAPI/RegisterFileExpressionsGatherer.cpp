#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: RegisterExpressionGatherer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Dan Chianucci
// Date: 11.06.2018
//
// Description:
// Gathers expressions from a register file and its registers.
//-----------------------------------------------------------------------------

#include "RegisterFileExpressionsGatherer.h"
#include "RegisterExpressionsGatherer.h"




namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: RegisterFileExpressionsGatherer::RegisterFileExpressionsGatherer()
    //-----------------------------------------------------------------------------
    RegisterFileExpressionsGatherer::RegisterFileExpressionsGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: RegisterFileExpressionsGatherer::getExpressions()
    //-----------------------------------------------------------------------------
    QStringList RegisterFileExpressionsGatherer::getExpressions(QSharedPointer<AL_IPXACTModels::RegisterFile> currentRegisterFile) const
    {
        QStringList expressionList;

        expressionList.append(currentRegisterFile->getAddressOffset());
        expressionList.append(currentRegisterFile->getRange());
        expressionList.append(currentRegisterFile->getDimension());
        expressionList.append(currentRegisterFile->getIsPresent());

        RegisterExpressionsGatherer regGatherer;

        foreach (QSharedPointer<AL_IPXACTModels::RegisterBase> regBase, *currentRegisterFile->getRegisterData())
        {
            QSharedPointer<AL_IPXACTModels::Register> regItem = regBase.dynamicCast<AL_IPXACTModels::Register>();
            QSharedPointer<AL_IPXACTModels::RegisterFile> regFileItem = regBase.dynamicCast<AL_IPXACTModels::RegisterFile>();

            if(regItem)
            {
                expressionList.append(regGatherer.getExpressions(regItem));
            }
            else if(regFileItem)
            {
                expressionList.append(getExpressions(regFileItem));
            }
        }

        return expressionList;
    }

} // end of 'namespace AL_KactusAPI'