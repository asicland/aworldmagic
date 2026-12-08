#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicDesignExportSnapshotBuilder.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>
#include <UI/SchematicEditor/SchematicWireItem.h>



namespace AL_UI
{
    SchematicDesignExportSnapshot SchematicDesignExportSnapshotBuilder::build(
        const QList<SchematicComponentBlockItem*>& componentBlocks,
        const QHash<QString, VLNV>& componentVLNVBindings,
        const QList<SchematicConnectionRecord>& connectionRecords,
        const QList<SchematicDesignGraphEdge>& designGraphEdges,
        const QList<SchematicWireItem*>& wireItems) const
    {
        SchematicDesignExportSnapshot snapshot;

        for (SchematicComponentBlockItem* block : componentBlocks)
        {
            if (block == nullptr)
            {
                continue;
            }

            const QString componentInstanceId = block->componentInstanceId();

            SchematicExportComponentSnapshot component;
            component.componentInstanceId = componentInstanceId;
            component.componentVLNV = componentVLNVBindings.value(componentInstanceId, VLNV());
            component.displayName = block->title();
            component.blockRect = block->mapRectToScene(block->blockRect());

            snapshot.components.append(component);
        }

        for (const SchematicConnectionRecord& record : connectionRecords)
        {
            SchematicExportConnectionSnapshot connection;
            connection.connectionId = record.connectionId;
            connection.sourceEndpoint = record.sourceEndpoint;
            connection.targetEndpoint = record.targetEndpoint;
            connection.connectionKind = record.connectionKind;
            connection.sourceComponentInstanceId = record.sourceComponentInstanceId;
            connection.targetComponentInstanceId = record.targetComponentInstanceId;
            connection.debugLabel = record.debugLabel;

            snapshot.connections.append(connection);
        }

        for (const SchematicDesignGraphEdge& graphEdge : designGraphEdges)
        {
            SchematicExportDesignGraphEdgeSnapshot edge;
            edge.edgeId = graphEdge.edgeId;
            edge.connectionId = graphEdge.connectionId;
            edge.sourceEndpoint = graphEdge.sourceEndpoint;
            edge.targetEndpoint = graphEdge.targetEndpoint;

            snapshot.edges.append(edge);
        }

        for (SchematicWireItem* wire : wireItems)
        {
            if (wire == nullptr || wire->isPreviewWire())
            {
                continue;
            }

            SchematicExportWireRouteHintSnapshot routeHint;
            routeHint.connectionId = wire->connectionId();
            routeHint.routeKind = wire->routeKind();
            routeHint.sourceAnchor = wire->sourceAnchorScenePos();
            routeHint.targetAnchor = wire->targetAnchorScenePos();
            routeHint.routeLane = QString::number(wire->routeLane());
            routeHint.laneOffset = wire->laneOffset();
            routeHint.previewPathPoints = wire->previewPathPoints();
            snapshot.wireRouteHints.append(routeHint);
        }

        return snapshot;
    }
}
