#include <IPXACTModels/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: Array.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 03.08.2015
//
// Description:
// Implementation of ipxact:array element.
//-----------------------------------------------------------------------------

#include "Array.h"

namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
// Function: Array::Array()
//-----------------------------------------------------------------------------
Array::Array(QString left, QString right):
Range(left, right)
{
    
}

//-----------------------------------------------------------------------------
// Function: Array::~Array()
//-----------------------------------------------------------------------------
Array::~Array()
{

}

} // namespace AL_IPXACTModels
