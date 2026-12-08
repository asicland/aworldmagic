//-----------------------------------------------------------------------------
// File: MemoryMapBaseWriter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 01.10.2015
//
// Description:
// Writer class for ipxact:MemoryMapBase element.
//-----------------------------------------------------------------------------

#pragma once







namespace AL_IPXACTModels
{

class MemoryMapBase;
class MemoryMapBaseBase;

//-----------------------------------------------------------------------------
//! Writer class for ipxact:MemoryMapBase element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT MemoryMapBaseWriter : public CommonItemsWriter
class AL_IPXACTModels_EXPORT MemoryMapBaseWriter : public CommonItemsWriter
{
public:

    /*!
     *  The constructor.
     */
    MemoryMapBaseWriter();

    /*!
     *  The destructor.
     */
    ~MemoryMapBaseWriter();

    /*!
     *  Write a memory map to an XML file.
     *
     *      @param [in] writer          The used XML writer.
     *      @param [in] MemoryMapBase   The memory map to be written.
     */
    void writeMemoryMapBase(QXmlStreamWriter& writer, QSharedPointer<MemoryMapBase> MemoryMapBase) const;

protected:

    /*!
     *  Write the name group.
     *
     *      @param [in] writer              Used XML writer.
     *      @param [in] MemoryMapBaseBase   The selected memory map base.
     */
    void writeNameGroup(QXmlStreamWriter& writer, QSharedPointer<MemoryMapBase> MemoryMapBase) const;

    /*!
     *  Write the memory blocks.
     *
     *      @param [in] writer              Used XML writer.
     *      @param [in] MemoryMapBaseBase   The selected memory map base.
     */
    void writeMemoryBlocks(QXmlStreamWriter& writer, QSharedPointer<MemoryMapBase> MemoryMapBase) const;

private:

    //! No copying allowed.
    MemoryMapBaseWriter(MemoryMapBaseWriter const& rhs);
    MemoryMapBaseWriter& operator=(MemoryMapBaseWriter const& rhs);
};

} // namespace AL_IPXACTModels

