#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AddressSpaceExpressionsGatherer.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.04.2015
//
// Description:
// Gathers expressions from an address space and its memory maps.
//-----------------------------------------------------------------------------

#include "AddressSpaceExpressionsGatherer.h"

//#include <MemoryMapExpressionsGatherer.h>
#include "MemoryMapExpressionsGatherer.h"





namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: AddressSpaceExpressionsGatherer::AddressSpaceExpressionGatherer()
    //-----------------------------------------------------------------------------
    AddressSpaceExpressionGatherer::AddressSpaceExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AddressSpaceExpressionsGatherer::~AddressSpaceExpressionGatherer()
    //-----------------------------------------------------------------------------
    AddressSpaceExpressionGatherer::~AddressSpaceExpressionGatherer()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AddressSpaceExpressionsGatherer::getExpressions()
    //-----------------------------------------------------------------------------
    QStringList AddressSpaceExpressionGatherer::getExpressions(QSharedPointer<AL_IPXACTModels::AddressSpace> addressSpace) const
    {
        QStringList expressionList;

        expressionList.append(addressSpace->getRange());
        expressionList.append(addressSpace->getWidth());
        expressionList.append(getExpressionsFromSegments(addressSpace->getSegments()));

        if (addressSpace->hasLocalMemoryMap())
        {
            MemoryMapExpressionGatherer memoryMapGatherer;

            QSharedPointer<AL_IPXACTModels::MemoryMap> transformedMemoryMap (new AL_IPXACTModels::MemoryMap(addressSpace->getLocalMemoryMap()->name()));
            transformedMemoryMap->setAddressUnitBits(addressSpace->getAddressUnitBits());

            foreach (QSharedPointer<AL_IPXACTModels::MemoryBlockBase> memoryBlock, *addressSpace->getLocalMemoryMap()->getMemoryBlocks())
            {
                transformedMemoryMap->getMemoryBlocks()->append(memoryBlock);
            }

            expressionList.append(memoryMapGatherer.getExpressions(transformedMemoryMap));
        }

        return expressionList;
    }

    //-----------------------------------------------------------------------------
    // Function: AddressSpaceExpressionsGatherer::getExpressionsFromSegments()
    //-----------------------------------------------------------------------------
    QStringList AddressSpaceExpressionGatherer::getExpressionsFromSegments(
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Segment> > > segmentList) const
    {
        QStringList segmentExpressions;

        foreach (QSharedPointer<AL_IPXACTModels::Segment> segment, *segmentList)
        {
            segmentExpressions.append(segment->getAddressOffset());
            segmentExpressions.append(segment->getRange());
        }

        return segmentExpressions;
    }

} // end of 'namespace AL_KactusAPI'