#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: WriterGroup.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 29.08.2014
//
// Description:
// Composite for writers.
//-----------------------------------------------------------------------------

#include "WriterGroup.h"

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: WriterGroup::WriterGroup()
//-----------------------------------------------------------------------------
WriterGroup::WriterGroup(): childWriters_()
{

}

//-----------------------------------------------------------------------------
// Function: WriterGroup::~WriterGroup()
//-----------------------------------------------------------------------------
WriterGroup::~WriterGroup()
{

}

//-----------------------------------------------------------------------------
// Function: WriterGroup::write()
//-----------------------------------------------------------------------------
void WriterGroup::write(QTextStream& output) const
{
    foreach(QSharedPointer<Writer> writer, childWriters_)
    {
        writer->write(output);
    }

    if (!childWriters_.isEmpty())
    {
#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
        output << Qt::endl;
#else
        output << endl;
#endif		
    }
}

//-----------------------------------------------------------------------------
// Function: WriterGroup::add()
//-----------------------------------------------------------------------------
void WriterGroup::add(QSharedPointer<Writer> writer)
{
    childWriters_.append(writer);
}

} // namespace AL_Plugins
