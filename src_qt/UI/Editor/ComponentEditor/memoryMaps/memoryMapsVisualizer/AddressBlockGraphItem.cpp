#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AddressBlockGraphItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 18.4.2012
//
// Description:
// The graphical item that represents one address block.
//-----------------------------------------------------------------------------

#include "AddressBlockGraphItem.h"








namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: AddressBlockGraphItem::AddressBlockGraphItem()
//-----------------------------------------------------------------------------
AddressBlockGraphItem::AddressBlockGraphItem(QSharedPointer<AL_IPXACTModels::AddressBlock> addrBlock,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, QGraphicsItem *parent ):
MemoryBlockGraphItem(expressionParser, parent),
addrBlock_(addrBlock)
{
	Q_ASSERT(addrBlock_);
	
	setDefaultBrush(QBrush(KactusColors::ADDR_BLOCK_COLOR));
    updateDisplay();
}

//-----------------------------------------------------------------------------
// Function: AddressBlockGraphItem::getOffset()
//-----------------------------------------------------------------------------
quint64 AddressBlockGraphItem::getOffset() const
{
    return parseExpression(addrBlock_->getBaseAddress());
}

//-----------------------------------------------------------------------------
// Function: AddressBlockGraphItem::getBitWidth()
//-----------------------------------------------------------------------------
int AddressBlockGraphItem::getBitWidth() const
{
    return parseExpression(addrBlock_->getWidth());
}

//-----------------------------------------------------------------------------
// Function: AddressBlockGraphItem::isPresent()
//-----------------------------------------------------------------------------
bool AddressBlockGraphItem::isPresent() const
{
    return addrBlock_->getIsPresent().isEmpty() || parseExpression(addrBlock_->getIsPresent()) == 1;
}

//-----------------------------------------------------------------------------
// Function: addressblockgraphitem::getName()
//-----------------------------------------------------------------------------
QString AddressBlockGraphItem::getName() const
{
    return addrBlock_->name();
}

//-----------------------------------------------------------------------------
// Function: addressblockgraphitem::getRange()
//-----------------------------------------------------------------------------
quint64 AddressBlockGraphItem::getRange() const
{
    return parseExpression(addrBlock_->getRange());
}

}; // end of 'namespace AL_UI'
