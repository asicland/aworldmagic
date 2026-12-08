#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



namespace AL_UI
{
    class SchematicConnectionDirectionRule
    {
    public:
        SchematicConnectionDirectionRule();

        bool isDirectionPairValid(const SchematicEndpointIdentity& endpointA, const SchematicEndpointIdentity& endpointB) const;
    };
}



