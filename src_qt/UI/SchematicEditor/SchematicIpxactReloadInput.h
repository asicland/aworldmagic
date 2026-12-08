#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicIpxactReloadComponentInstance
    {
        QString instanceName;
        QString componentRefVendor;
        QString componentRefLibrary;
        QString componentRefName;
        QString componentRefVersion;
        QString displayName;

        bool hasComponentRef = false;
        bool reloadable = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadActiveInterface
    {
        QString componentRef;
        QString busRef;

        bool valid = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadHierInterface
    {
        QString busRef;

        bool valid = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadInterconnection
    {
        enum EndpointTopology
        {
            EndpointTopologyInvalid,
            EndpointTopologyActiveActive,
            EndpointTopologyActiveHierarchical
        };

        QString connectionId;
        QString name;

        QVector<SchematicIpxactReloadActiveInterface> activeInterfaces;
        QVector<SchematicIpxactReloadHierInterface> hierInterfaces;

        bool hasTwoActiveInterfaces = false;
        bool hasActiveHierInterface = false;
        EndpointTopology endpointTopology = EndpointTopologyInvalid;
        bool reloadable = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadComponentLayout
    {
        QString componentInstanceId;
        double x = 0.0;
        double y = 0.0;
        double width = 0.0;
        double height = 0.0;

        bool valid = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadRouteHint
    {
        QString connectionId;
        QString routeKind;
        QString sourceAnchor;
        QString targetAnchor;
        double laneOffset = 0.0;

        bool valid = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadTopIoLayout
    {
        QString ownerDesignId;
        QString busInterfaceName;
        double x = 0.0;
        double y = 0.0;

        bool valid = false;
        QString failureReason;
    };

    struct SchematicAwmReloadConnectionIdentity
    {
        QString connectionId;
        QString connectionKind;

        QString sourceComponentInstanceId;
        QString sourceEndpointId;
        QString sourceEndpointKind;
        QString sourceOwnerBlockType;
        bool sourceIsTopIo = false;
        QString sourceEndpointInterfacePath;

        QString targetComponentInstanceId;
        QString targetEndpointId;
        QString targetEndpointKind;
        QString targetOwnerBlockType;
        bool targetIsTopIo = false;
        QString targetEndpointInterfacePath;

        QStringList diagnostics;
        bool validForReadOnlyIdentity = false;

        QString sourceIsTopIoRaw;
        QString targetIsTopIoRaw;
        int xmlLine = -1;
        int xmlColumn = -1;
    };

    struct SchematicIpxactReloadAwmSchematic
    {
        QString schemaKind;
        QString schemaVersion;

        QVector<SchematicIpxactReloadComponentLayout> componentLayouts;
        QVector<SchematicIpxactReloadTopIoLayout> topIoLayouts;
        QVector<SchematicIpxactReloadRouteHint> routeHints;
        QVector<SchematicAwmReloadConnectionIdentity> connectionIdentities;
        QStringList connectionDiagnostics;
        bool awmConnectionsContainerFound = false;
        bool awmConnectionsContainerValid = true;
        int awmConnectionsContainerCount = 0;

        bool found = false;
        bool valid = false;
        QString failureReason;
    };

    struct SchematicIpxactReloadInput
    {
        QVector<SchematicIpxactReloadComponentInstance> componentInstances;
        QVector<SchematicIpxactReloadInterconnection> interconnections;
        SchematicIpxactReloadAwmSchematic awmSchematic;

        QStringList parseWarnings;
        QString failureReason;

        bool parseSuccess = false;
        bool reloadInputValid = false;

        int activeInterfaceCount() const;
    };
}



