#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicEndpointIdentity.h>
#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    struct SchematicConnectionCreateRequest
    {
        enum ValidationStatus
        {
            ValidationUnknown,
            ValidationPass,
            ValidationFail
        };

        QString requestId;
        SchematicEndpointIdentity sourceEndpoint;
        SchematicEndpointIdentity targetEndpoint;
        SchematicSelectionTargetRef sourceRef;
        SchematicSelectionTargetRef targetRef;
        QString sourceComponentInstanceId;
        QString targetComponentInstanceId;
        QString sourceEndpointRole;
        QString targetEndpointRole;
        QString sourceInterfacePath;
        QString targetInterfacePath;
        ValidationStatus validationStatus;
        QString failureReason;
        QString debugMetadata;

        SchematicConnectionCreateRequest()
            : requestId()
            , sourceEndpoint()
            , targetEndpoint()
            , sourceRef()
            , targetRef()
            , sourceComponentInstanceId()
            , targetComponentInstanceId()
            , sourceEndpointRole()
            , targetEndpointRole()
            , sourceInterfacePath()
            , targetInterfacePath()
            , validationStatus(ValidationUnknown)
            , failureReason()
            , debugMetadata()
        {
        }
    };
}



