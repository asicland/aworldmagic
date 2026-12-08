#include <UI/BuildOptions.h>

#include "AddressSpaceConflictedItem.h"

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: AddressSpaceConflictedItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 21.08.2013
//
// Description:
// Overlapping memory item for segments and local memory blocks.
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
// Function: AddressSpaceConflictedItem()
//-----------------------------------------------------------------------------
AddressSpaceConflictedItem::AddressSpaceConflictedItem(VisualizerItem::LabelLayout addrPos,
                                                       QString const& addressSpaceWidth,
                                                       QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
                                                       QGraphicsItem* parent):
AddressSpaceGapItem(addrPos, addressSpaceWidth, expressionParser, parent)
{
    setConflicted(true);
    setName("Conflicted");
}

//-----------------------------------------------------------------------------
// Function: AddressSpaceConflictedItem::refresh()
//-----------------------------------------------------------------------------
void AddressSpaceConflictedItem::refresh()
{
    AddressSpaceGapItem::refresh();

    const int BIT_WIDTH = getBitWidth();
    setToolTip("<b>Two or more memory blocks are mapped to these addresses.<br>First address: </b>" + 
        toHexString(getOffset(), BIT_WIDTH) + "<br>" +
        "<b>Last address: </b>" + toHexString(getLastAddress(), BIT_WIDTH));
}

} // namespace AL_UI
