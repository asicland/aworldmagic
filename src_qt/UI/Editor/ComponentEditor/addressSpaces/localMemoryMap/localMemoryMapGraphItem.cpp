#include <UI/BuildOptions.h>

#include "localMemoryMapGraphItem.h"
#include <IPXACTModels/Component/MemoryMap.h>
#include <IPXACTModels/Component/AddressSpace.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: localmemorymapgraphitem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 17.12.2012
//
// Description:
// The graph item that visualizes a local memory map within address space.
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
// Function: LocalMemoryMapGraphItem::LocalMemoryMapGraphItem()
//-----------------------------------------------------------------------------
LocalMemoryMapGraphItem::LocalMemoryMapGraphItem(QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace,
    QSharedPointer<AL_IPXACTModels::MemoryMapBase> localMemoryMap, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QGraphicsItem* parent):
MemoryMapGraphItem(QSharedPointer<AL_IPXACTModels::MemoryMap> (new AL_IPXACTModels::MemoryMap()), localMemoryMap, expressionParser, parent),
addrSpace_(addrSpace)
{

}

//-----------------------------------------------------------------------------
// Function: LocalMemoryMapGraphItem::getAddressUnitSize()
//-----------------------------------------------------------------------------
unsigned int LocalMemoryMapGraphItem::getAddressUnitSize() const
{
    return parseExpression(addrSpace_->getAddressUnitBits());
}

} // namespace AL_UI
