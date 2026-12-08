#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: MemoryMapExpressionsGatherer.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from a memory map and its memory remaps.
//-----------------------------------------------------------------------------

#include "MemoryMapExpressionsGatherer.h"
#include "MemoryRemapExpressionGatherer.h"




namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: MemoryMapExpressionsGatherer::MemoryMapExpressionGatherer()
    //-----------------------------------------------------------------------------
    MemoryMapExpressionGatherer::MemoryMapExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: MemoryMapExpressionsGatherer::~MemoryMapExpressionGatherer()
    //-----------------------------------------------------------------------------
    MemoryMapExpressionGatherer::~MemoryMapExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: MemoryMapExpressionsGatherer::getExpressions()
    //-----------------------------------------------------------------------------
    QStringList MemoryMapExpressionGatherer::getExpressions(QSharedPointer<AL_IPXACTModels::MemoryMap> memoryMap) const
    {
        QStringList expressionList;

        MemoryRemapExpressionGatherer memoryRemapGatherer;

        expressionList.append(memoryRemapGatherer.getExpressions(memoryMap));

        foreach (QSharedPointer<AL_IPXACTModels::MemoryRemap> memoryRemap, *memoryMap->getMemoryRemaps())
        {
            expressionList.append(memoryRemapGatherer.getExpressions(memoryRemap));
        }

        return expressionList;
    }

} // end of 'namespace AL_KactusAPI'