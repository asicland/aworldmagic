#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionRecord.h>
#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



namespace AL_UI
{
    struct SchematicExportComponentSnapshot
    {
        QString componentInstanceId;
        VLNV componentVLNV;
        QString displayName;
        QRectF blockRect;
    };

    struct SchematicExportConnectionSnapshot
    {
        QString connectionId;
        SchematicEndpointIdentity sourceEndpoint;
        SchematicEndpointIdentity targetEndpoint;
        SchematicConnectionRecord::ConnectionKind connectionKind;
        QString sourceComponentInstanceId;
        QString targetComponentInstanceId;
        QString debugLabel;
    };

    struct SchematicExportDesignGraphEdgeSnapshot
    {
        QString edgeId;
        QString connectionId;
        SchematicEndpointIdentity sourceEndpoint;
        SchematicEndpointIdentity targetEndpoint;
    };

    struct SchematicExportWireRouteHintSnapshot
    {
        QString connectionId;
        QString routeKind;
        QPointF sourceAnchor;
        QPointF targetAnchor;
        QString routeLane;
        qreal laneOffset = 0.0;
        QVector<QPointF> previewPathPoints;
    };

    struct SchematicDesignExportSnapshot
    {
        QVector<SchematicExportComponentSnapshot> components;
        QVector<SchematicExportConnectionSnapshot> connections;
        QVector<SchematicExportDesignGraphEdgeSnapshot> edges;
        QVector<SchematicExportWireRouteHintSnapshot> wireRouteHints;

        bool reloadMutation = false;
        bool undoMutation = false;
        bool ipxactComponentMutation = false;
        bool xmlExport = false;
        bool designWriterCall = false;
        bool saveMutation = false;
    };
}



