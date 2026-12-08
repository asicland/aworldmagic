#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



namespace AL_UI
{
    struct SchematicConnectionRecord
    {
        enum ConnectionKind
        {
            BusInterfaceConnection,
            AdHocConnectionDeferred
        };

        QString connectionId;
        SchematicEndpointIdentity sourceEndpoint;
        SchematicEndpointIdentity targetEndpoint;
        ConnectionKind connectionKind;
        QString validationSnapshot;
        QString sourceComponentInstanceId;
        QString targetComponentInstanceId;
        QString sourceInterfacePath;
        QString targetInterfacePath;
        bool created;
        QString debugLabel;

        SchematicConnectionRecord()
            : connectionId()
            , sourceEndpoint()
            , targetEndpoint()
            , connectionKind(BusInterfaceConnection)
            , validationSnapshot()
            , sourceComponentInstanceId()
            , targetComponentInstanceId()
            , sourceInterfacePath()
            , targetInterfacePath()
            , created(false)
            , debugLabel()
        {

        }
    };
}



