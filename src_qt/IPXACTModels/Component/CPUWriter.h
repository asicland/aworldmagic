//-----------------------------------------------------------------------------
// File: CPUWriter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 15.09.2015
//
// Description:
// Writer class for IP-XACT CPU element.
//-----------------------------------------------------------------------------

#pragma once

#include "Cpu.h"







namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Writer class for IP-XACT CPU element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT CPUWriter : public CommonItemsWriter
class AL_IPXACTModels_EXPORT CPUWriter : public CommonItemsWriter
{
public:

    /*!
     *  The constructor.
     */
    CPUWriter();

    /*!
     *  The destructor.
     */
    ~CPUWriter();

    /*!
     *  Write a CPU to an XML file.
     *
     *      @param [in] writer  The used xml writer.
     *      @param [in] cpu		The cpu to be written.
     */
    void writeCPU(QXmlStreamWriter& writer, QSharedPointer<Cpu> cpu) const;

private:

    //! No copying allowed.
    CPUWriter(CPUWriter const& rhs);
    CPUWriter& operator=(CPUWriter const& rhs);

    /*!
     *  Writes the name group to an XML file.
     *
     *      @param [in] writer  The used xml writer.
     *      @param [in] cpu		The cpu to be written.
     */
    void writeNameGroup(QXmlStreamWriter& writer, QSharedPointer<Cpu> cpu) const;

    /*!
     *  Writes the presence to an XML file.
     *
     *      @param [in] writer  The used xml writer.
     *      @param [in] cpu		The cpu to be written.
     */
    void writeIsPresent(QXmlStreamWriter& writer, QSharedPointer<Cpu> cpu) const;

    /*!
     *  Writes the address space references.
     *
     *      @param [in] writer  The used xml writer.
     *      @param [in] cpu		The cpu to be written.
     */
    void writeAddressSpaceRefs(QXmlStreamWriter& writer, QSharedPointer<Cpu> cpu) const;

};

} // namespace AL_IPXACTModels

