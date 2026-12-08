#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicReloadComponentReconstruction
    {
        QString componentInstanceId;

        QString componentRefVendor;
        QString componentRefLibrary;
        QString componentRefName;
        QString componentRefVersion;

        QString displayName;

        double layoutX = 0.0;
        double layoutY = 0.0;
        double layoutWidth = 0.0;
        double layoutHeight = 0.0;

        int projectedPortItemCount = 0;

        bool componentBlockPreviewCreated = false;
        bool portProjectionPreviewCreated = false;
        bool reloadable = false;

        QString failureReason;
    };

    struct SchematicReloadEndpointReconstruction
    {
        enum EndpointType
        {
            EndpointUnknown,
            ActiveComponentInterface,
            HierarchicalInterface
        };

        EndpointType endpointType = EndpointUnknown;
        QString componentRef;
        QString busRef;

        QString endpointIdentityCandidate;

        bool endpointIdentityPreviewCreated = false;
        bool valid = false;

        QString failureReason;
    };

    struct SchematicReloadConnectionReconstruction
    {
        QString connectionId;
        QString name;

        SchematicReloadEndpointReconstruction source;
        SchematicReloadEndpointReconstruction target;

        bool connectionRecordPreviewCreated = false;
        bool designGraphEdgePreviewCreated = false;
        bool wireProjectionPreviewCreated = false;

        QString routeKind;
        QString sourceAnchor;
        QString targetAnchor;
        double laneOffset = 0.0;

        bool reloadable = false;
        QString failureReason;
    };

    struct SchematicReloadReconstructionResult
    {
        QVector<SchematicReloadComponentReconstruction> components;
        QVector<SchematicReloadConnectionReconstruction> connections;

        QStringList warnings;
        QString failureReason;

        bool created = false;
        bool valid = false;

        int componentBlockCount = 0;
        int projectedPortItemCount = 0;
        int connectionRecordCount = 0;
        int designGraphEdgeCount = 0;
        int wireProjectionCount = 0;

        bool isValid() const;
        QString toLogString() const;
    };
}



