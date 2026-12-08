#pragma once



#include <UI/BuildOptions.h>

#include <IPXACTModels/Design/Design.h>



namespace AL_UI
{
    struct SchematicIpxactAwLayoutCandidate
    {
        QString componentInstanceId;
        QString displayName;
        QRectF blockRect;
    };

    struct SchematicIpxactAwRouteHintCandidate
    {
        QString connectionId;
        QString routeKind;
        QPointF sourceAnchor;
        QPointF targetAnchor;
        QString routeLane;
        qreal laneOffset = 0.0;
        QVector<QPointF> previewPathPoints;
    };

    struct SchematicIpxactDesignBuildResult
    {
        bool success = false;

        int componentInstanceCount = 0;
        int interconnectionCount = 0;
        int skippedConnectionCount = 0;
        int graphMismatchCount = 0;
        int awmSchematicComponentLayoutCount = 0;
        int awmSchematicRouteHintCount = 0;

        bool xmlExport = false;
        bool designWriterCall = false;
        bool saveMutation = false;
        bool reloadMutation = false;
        bool undoMutation = false;
        bool ipxactComponentMutation = false;
        bool libraryMutation = false;

        QString awmSchematicSchemaVersion = QStringLiteral("phase6h-preview-v1");
        QStringList warnings;
        QSharedPointer<AL_IPXACTModels::Design> design;
        QVector<SchematicIpxactAwLayoutCandidate> awmComponentLayouts;
        QVector<SchematicIpxactAwRouteHintCandidate> awmRouteHints;
    };
}



