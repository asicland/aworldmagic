#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



namespace AL_UI
{
    struct SchematicDesignGraphEdge
    {
        QString edgeId;
        QString connectionId;
        SchematicEndpointIdentity sourceEndpoint;
        SchematicEndpointIdentity targetEndpoint;

        SchematicDesignGraphEdge()
            : edgeId()
            , connectionId()
            , sourceEndpoint()
            , targetEndpoint()
        {

        }
    };
}



