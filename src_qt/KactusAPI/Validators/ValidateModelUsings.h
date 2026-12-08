//-----------------------------------------------------------------------------
// File: ValidateModelUsings.h
//-----------------------------------------------------------------------------
// Description:
// Brings IP-XACT model types into AL_KactusAPI::Validate for unqualified lookup.
// Include Validators/Header.h (or this file after IPXACTModels/Header.h).
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>

namespace AL_KactusAPI
{
    class ExpressionParser;
    class LibraryInterface;
    class ListParameterFinder;
    class ComponentParameterFinder;
}

namespace AL_KactusAPI
{
namespace Validate
{

using AL_KactusAPI::ExpressionParser;
using AL_KactusAPI::LibraryInterface;
using AL_KactusAPI::ListParameterFinder;
using AL_KactusAPI::ComponentParameterFinder;

using namespace AL_IPXACTModels;

} // namespace Validate
} // namespace AL_KactusAPI

