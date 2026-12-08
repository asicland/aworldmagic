//-----------------------------------------------------------------------------
// File: WriterGroup.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 29.08.2014
//
// Description:
// Composite for writers.
//-----------------------------------------------------------------------------

#pragma once

#include "Writer.h"





namespace AL_Plugins
{

//-----------------------------------------------------------------------------
//! Composite for writers.
//-----------------------------------------------------------------------------
class /*VERILOGGENERATORPLUGIN_EXPORT */WriterGroup : public Writer
{
public:

    //! The constructor.
    WriterGroup();

	//! The destructor.
    virtual ~WriterGroup();

    /*!
     *  Writes the content to the given output.
     *
     *      @param [in] output   The output to write to.
     */
    virtual void write(QTextStream& outputStream) const;
    
    /*!
     *  Adds a new writer to the group.
     *
     *      @param [in] writer   The writer to add.     
     */
     void add(QSharedPointer<Writer> writer);
    
private:
    // Disable copying.
    WriterGroup(WriterGroup const& rhs);
    WriterGroup& operator=(WriterGroup const& rhs);

    //! The writers in the group.
    QList<QSharedPointer<Writer> > childWriters_;
};

} // namespace AL_Plugins

