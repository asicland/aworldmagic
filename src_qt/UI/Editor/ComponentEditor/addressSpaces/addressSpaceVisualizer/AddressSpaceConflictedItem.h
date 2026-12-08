#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/addressSpaces/addressSpaceVisualizer/addressspacegapitem.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: AddressSpaceConflictedItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 21.08.2013
//
// Description:
// Overlapping memory item for segments and local memory blocks.
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
//! Visual item for overlapping memory segments and local memory blocks.
//-----------------------------------------------------------------------------
class AddressSpaceConflictedItem : public AddressSpaceGapItem
{
	Q_OBJECT

public:

	/*!
	 *  The constructor.
	 *
	 *    @param [in] addrPos             Address alignment.
	 *    @param [in] addressSpaceWidth   Address space width.
	 *    @param [in] expressionParser    The used expression parser.
	 *    @param [in] parent              Pointer to the parent graph item.
	 */
	AddressSpaceConflictedItem(VisualizerItem::LabelLayout addrPos,
        QString const& addressSpaceWidth,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
		QGraphicsItem* parent = 0);
	
	//! The destructor.
	virtual ~AddressSpaceConflictedItem() = default;

    //! No copying
    AddressSpaceConflictedItem(const AddressSpaceConflictedItem& other) = delete;

    //! No assignment
    AddressSpaceConflictedItem& operator=(const AddressSpaceConflictedItem& other) = delete;

	//! Refresh the item.
    virtual void refresh() override final;

};


} // namespace AL_UI
