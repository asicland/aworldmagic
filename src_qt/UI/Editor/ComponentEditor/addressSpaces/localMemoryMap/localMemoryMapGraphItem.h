#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Editor/ComponentEditor/memoryMaps/memoryMapsVisualizer/MemoryMapGraphItem.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// File: localMemoryMapGraphItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 17.12.2012
//
// Description:
// The graph item that visualizes a local memory map within address space.
//-----------------------------------------------------------------------------




//-----------------------------------------------------------------------------
//! The graph item that visualizes a local memory map within address space.
//-----------------------------------------------------------------------------
class LocalMemoryMapGraphItem : public MemoryMapGraphItem
{
    Q_OBJECT

public:

    /*! The constructor
     *
     *    @param [in] addrSpace       The address space that contains the local memory map.
     *    @param [in] localMemoryMap  The local memory map.
     *    @param [in] parent          The owner of the graphics item.
     *
    */
    LocalMemoryMapGraphItem(QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace,
        QSharedPointer<AL_IPXACTModels::MemoryMapBase> localMemoryMap,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
        QGraphicsItem* parent = 0);

    //! The destructor.
    virtual ~LocalMemoryMapGraphItem() = default;

    //! No copying.
    LocalMemoryMapGraphItem(const LocalMemoryMapGraphItem& other) = delete;

    //! No assignment.
    LocalMemoryMapGraphItem& operator=(const LocalMemoryMapGraphItem& other) = delete;

    /*!
     *  Get number of bits the addressable unit contains.
     *
     *    @return The size of least addressable unit.
     */
    virtual unsigned int getAddressUnitSize() const override final;
 

private:
    
    //! The address space containing the local memory map.
    QSharedPointer<AL_IPXACTModels::AddressSpace> addrSpace_;
};


} // namespace AL_UI
