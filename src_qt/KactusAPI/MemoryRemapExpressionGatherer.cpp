#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: MemoryRemapExpressionsGatherer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from a memory remap and its address blocks.
//-----------------------------------------------------------------------------

#include "MemoryRemapExpressionGatherer.h"
#include "AddressBlockExpressionsGatherer.h"





namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: MemoryRemapExpressionGatherer::MemoryRemapExpressionGatherer()
    //-----------------------------------------------------------------------------
    MemoryRemapExpressionGatherer::MemoryRemapExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: MemoryRemapExpressionGatherer::~MemoryRemapExpressionGatherer()
    //-----------------------------------------------------------------------------
    MemoryRemapExpressionGatherer::~MemoryRemapExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: MemoryRemapExpressionsGatherer::getExpressions()
    //-----------------------------------------------------------------------------
    QStringList MemoryRemapExpressionGatherer::getExpressions(QSharedPointer<AL_IPXACTModels::MemoryMapBase> memoryMap) const
    {
        QStringList expressionList;

        expressionList.append(memoryMap->getIsPresent());

        AddressBlockExpressionGatherer addressBlockGatherer;

        foreach(QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock, *memoryMap->getMemoryBlocks())
        {
            QSharedPointer<AL_IPXACTModels::AddressBlock> addressBlock = memoryBlock.dynamicCast<AL_IPXACTModels::AddressBlock>();
            if (addressBlock)
            {
                expressionList.append(addressBlockGatherer.getExpressions(addressBlock));
            }
        }

        return expressionList;
    }

} // end of 'namespace AL_KactusAPI'