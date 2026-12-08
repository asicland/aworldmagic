#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AddressBlockExpressionGatherer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from an address block and its registers.
//-----------------------------------------------------------------------------

#include "AddressBlockExpressionsGatherer.h"
#include "RegisterExpressionsGatherer.h"
#include "RegisterFileExpressionsGatherer.h"




namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: AddressBlockExpressionsGatherer::AddressBlockExpressionGatherer()
    //-----------------------------------------------------------------------------
    AddressBlockExpressionGatherer::AddressBlockExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AddressBlockExpressionsGatherer::~AddressBlockExpressionGatherer()
    //-----------------------------------------------------------------------------
    AddressBlockExpressionGatherer::~AddressBlockExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AddressBlockExpressionsGatherer::getExpressions()
    //-----------------------------------------------------------------------------
    QStringList AddressBlockExpressionGatherer::getExpressions(QSharedPointer<AL_IPXACTModels::AddressBlock> currentAddressBlock) const
    {
        QStringList expressionList;

        expressionList.append(currentAddressBlock->getBaseAddress());
        expressionList.append(currentAddressBlock->getRange());
        expressionList.append(currentAddressBlock->getWidth());
        expressionList.append(currentAddressBlock->getIsPresent());

        RegisterExpressionsGatherer registerGatherer;
        RegisterFileExpressionsGatherer registerFileGatherer;

        foreach (QSharedPointer<AL_IPXACTModels::RegisterBase> registerModel, *currentAddressBlock->getRegisterData())
        {
            QSharedPointer<AL_IPXACTModels::Register> targetRegister = registerModel.dynamicCast<AL_IPXACTModels::Register>();
            QSharedPointer<AL_IPXACTModels::RegisterFile> targetRegisterFile = registerModel.dynamicCast<AL_IPXACTModels::RegisterFile>();
            if (targetRegister)
            {
              expressionList.append(registerGatherer.getExpressions(targetRegister));
            }
            else if(targetRegisterFile){
              expressionList.append(registerFileGatherer.getExpressions(targetRegisterFile));
            }
        }

        return expressionList;
    }

} // end of 'namespace AL_KactusAPI'