#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicReloadComponentSnapshot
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

        bool hasLayout = false;
        bool reloadable = false;
        QString failureReason;
    };

    struct SchematicReloadConnectionEndpointSnapshot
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

        bool valid = false;
        QString failureReason;
    };

    struct SchematicReloadConnectionSnapshot
    {
        QString connectionId;
        QString name;

        SchematicReloadConnectionEndpointSnapshot source;
        SchematicReloadConnectionEndpointSnapshot target;

        bool hasRouteHint = false;
        QString routeKind;
        QString sourceAnchor;
        QString targetAnchor;
        double laneOffset = 0.0;

        bool reloadable = false;
        QString failureReason;
    };

    struct SchematicReloadSnapshot
    {
        QVector<SchematicReloadComponentSnapshot> components;
        QVector<SchematicReloadConnectionSnapshot> connections;

        QStringList warnings;
        QString failureReason;

        bool created = false;
        bool valid = false;

        int routeHintCount = 0;

        int componentCount() const;
        int connectionCount() const;
        int reloadableComponentCount() const;
        int reloadableConnectionCount() const;
        bool isValid() const;
        QString toLogString() const;
    };
}



