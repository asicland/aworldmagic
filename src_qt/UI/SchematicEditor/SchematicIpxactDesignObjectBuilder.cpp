#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicIpxactDesignObjectBuilder.h>

#include <IPXACTModels/common/ConfigurableVLNVReference.h>

#include <IPXACTModels/Design/ActiveInterface.h>
#include <IPXACTModels/Design/ComponentInstance.h>
#include <IPXACTModels/Design/HierInterface.h>
#include <IPXACTModels/Design/Interconnection.h>



namespace AL_UI
{
    namespace
    {
        bool endpointIsTopIo(const SchematicEndpointIdentity& endpoint)
        {
            return endpoint.isTopIo() && endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockTopIo;
        }

        bool endpointIsComponent(const SchematicEndpointIdentity& endpoint)
        {
            return !endpoint.isTopIo() && endpoint.ownerBlockType() == SchematicEndpointIdentity::OwnerBlockComponent;
        }
    }

    SchematicIpxactDesignBuildResult SchematicIpxactDesignObjectBuilder::build(const SchematicDesignExportSnapshot& snapshot) const
    {
        //qInfo() << "[PHASE6H2_IPXACT_DESIGN_BUILD_BEGIN]"
        //    << "componentSnapshotCount=" << snapshot.components.size()
        //    << "connectionSnapshotCount=" << snapshot.connections.size()
        //    << "edgeSnapshotCount=" << snapshot.edges.size()
        //    << "wireRouteHintSnapshotCount=" << snapshot.wireRouteHints.size();

        SchematicIpxactDesignBuildResult result;
        result.design =
            QSharedPointer<AL_IPXACTModels::Design>(
                new AL_IPXACTModels::Design(
                    VLNV(
                        VLNV::DESIGN,
                        QStringLiteral("awm"),
                        QStringLiteral("schematic"),
                        QStringLiteral("phase6h-design-object"),
                        QStringLiteral("preview"))));

        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> componentInstances(new QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>);
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Interconnection>>> interconnections(new QList<QSharedPointer<AL_IPXACTModels::Interconnection>>);

        for (const SchematicExportComponentSnapshot& componentSnapshot : snapshot.components)
        {
            if (componentSnapshot.componentInstanceId.trimmed().isEmpty() || !componentSnapshot.componentVLNV.isValid())
            {
                result.warnings.append(QStringLiteral("component-skipped-invalid-instance-or-vlnv:%1").arg(componentSnapshot.componentInstanceId));

                continue;
            }

            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef(new AL_IPXACTModels::ConfigurableVLNVReference(componentSnapshot.componentVLNV));
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance(new AL_IPXACTModels::ComponentInstance(componentSnapshot.componentInstanceId, componentRef));

            componentInstance->setDisplayName(componentSnapshot.displayName);
            componentInstances->append(componentInstance);

            SchematicIpxactAwLayoutCandidate layout;
            layout.componentInstanceId = componentSnapshot.componentInstanceId;
            layout.displayName = componentSnapshot.displayName;
            layout.blockRect = componentSnapshot.blockRect;

            result.awmComponentLayouts.append(layout);
        }

        QSet<QString> graphEdgeConnectionIds;

        for (const SchematicExportDesignGraphEdgeSnapshot& edge : snapshot.edges)
        {
            if (!edge.connectionId.trimmed().isEmpty())
            {
                graphEdgeConnectionIds.insert(edge.connectionId);
            }
        }

        for (const SchematicExportConnectionSnapshot& connection : snapshot.connections)
        {
            const QString invalidReason = invalidConnectionReason(connection);

            if (!invalidReason.isEmpty())
            {
                ++result.skippedConnectionCount;

                result.warnings.append(QStringLiteral("connection-skipped:%1:%2").arg(connection.connectionId, invalidReason));

                qWarning() << "[PHASE6H2_INTERCONNECTION_SKIPPED]"
                    << "connectionId=" << connection.connectionId
                    << "reason=" << invalidReason;

                continue;
            }

            if (!graphEdgeConnectionIds.contains(connection.connectionId))
            {
                ++result.graphMismatchCount;

                result.warnings.append(QStringLiteral("graph-edge-missing:%1").arg(connection.connectionId));

                qWarning() << "[PHASE6H2_GRAPH_EDGE_MISSING]"
                    << "connectionId=" << connection.connectionId
                    << "reason=no-design-graph-edge-for-connection-record";
            }

            const bool sourceComponent = endpointIsComponent(connection.sourceEndpoint);
            const bool targetComponent = endpointIsComponent(connection.targetEndpoint);
            const bool sourceTopIo = endpointIsTopIo(connection.sourceEndpoint);
            const bool targetTopIo = endpointIsTopIo(connection.targetEndpoint);

            if (sourceComponent && targetComponent)
            {

                const QString sourceComponentRef = connection.sourceEndpoint.ownerBlockId();
                const QString sourceBusRef = connection.sourceEndpoint.portId();
                const QString targetComponentRef = connection.targetEndpoint.ownerBlockId();
                const QString targetBusRef = connection.targetEndpoint.portId();

                QSharedPointer<AL_IPXACTModels::ActiveInterface> sourceInterface(new AL_IPXACTModels::ActiveInterface(sourceComponentRef, sourceBusRef));
                QSharedPointer<AL_IPXACTModels::ActiveInterface> targetInterface(new AL_IPXACTModels::ActiveInterface(targetComponentRef, targetBusRef));
                QSharedPointer<AL_IPXACTModels::Interconnection> interconnection(new AL_IPXACTModels::Interconnection(connection.connectionId, sourceInterface, connection.debugLabel));

                interconnection->getActiveInterfaces()->append(targetInterface);
                interconnections->append(interconnection);


                //qInfo() << "[PHASE6H2_INTERCONNECTION_MAPPED]"
                //    << "connectionId=" << connection.connectionId
                //    << "topology=active-active"
                //    << "sourceComponentRef=" << sourceComponentRef
                //    << "sourceBusRef=" << sourceBusRef
                //    << "targetComponentRef=" << targetComponentRef
                //    << "targetBusRef=" << targetBusRef;

                continue;
            }

            if ((sourceComponent && targetTopIo) || (sourceTopIo && targetComponent))
            {
                const SchematicEndpointIdentity& componentEndpoint = sourceComponent ? connection.sourceEndpoint : connection.targetEndpoint;
                const SchematicEndpointIdentity& hierEndpoint = sourceTopIo ? connection.sourceEndpoint : connection.targetEndpoint;

                QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInterface(new AL_IPXACTModels::ActiveInterface(componentEndpoint.ownerBlockId(), componentEndpoint.portId()));
                QSharedPointer<AL_IPXACTModels::HierInterface> hierInterface(new AL_IPXACTModels::HierInterface(hierEndpoint.portId()));
                QSharedPointer<AL_IPXACTModels::Interconnection> interconnection(new AL_IPXACTModels::Interconnection(connection.connectionId, activeInterface, connection.debugLabel));

                interconnection->getHierInterfaces()->append(hierInterface);
                interconnections->append(interconnection);

                //qInfo() << "[PHASE6H2_INTERCONNECTION_MAPPED]"
                //    << "connectionId=" << connection.connectionId
                //    << "topology=active-hier"
                //    << "activeComponentRef=" << componentEndpoint.ownerBlockId()
                //    << "activeBusRef=" << componentEndpoint.portId()
                //    << "hierBusRef=" << hierEndpoint.portId();

                continue;
            }

            ++result.skippedConnectionCount;

            result.warnings.append(QStringLiteral("connection-skipped:%1:%2").arg(connection.connectionId, QStringLiteral("unsupported-endpoint-topology")));

            qWarning() << "[PHASE6H2_INTERCONNECTION_SKIPPED]"
                << "connectionId=" << connection.connectionId
                << "reason=unsupported-endpoint-topology";
        }

        for (const SchematicExportWireRouteHintSnapshot& routeHintSnapshot : snapshot.wireRouteHints)
        {
            SchematicIpxactAwRouteHintCandidate routeHint;
            routeHint.connectionId = routeHintSnapshot.connectionId;
            routeHint.routeKind = routeHintSnapshot.routeKind;
            routeHint.sourceAnchor = routeHintSnapshot.sourceAnchor;
            routeHint.targetAnchor = routeHintSnapshot.targetAnchor;
            routeHint.routeLane = routeHintSnapshot.routeLane;
            routeHint.laneOffset = routeHintSnapshot.laneOffset;
            routeHint.previewPathPoints = routeHintSnapshot.previewPathPoints;
            result.awmRouteHints.append(routeHint);
        }

        result.design->setComponentInstances(componentInstances);
        result.design->setInterconnections(interconnections);

        result.componentInstanceCount = componentInstances->size();
        result.interconnectionCount = interconnections->size();
        result.awmSchematicComponentLayoutCount = result.awmComponentLayouts.size();
        result.awmSchematicRouteHintCount = result.awmRouteHints.size();
        result.success = !result.design.isNull();

        //qInfo() << "[PHASE6H2_IPXACT_DESIGN_OBJECT_BUILT]"
        //    << "componentInstanceCount=" << result.componentInstanceCount
        //    << "interconnectionCount=" << result.interconnectionCount
        //    << "skippedConnectionCount=" << result.skippedConnectionCount
        //    << "graphMismatchCount=" << result.graphMismatchCount
        //    << "awmSchematicComponentLayoutCount=" << result.awmSchematicComponentLayoutCount
        //    << "awmSchematicRouteHintCount=" << result.awmSchematicRouteHintCount
        //    << "xmlExport=" << result.xmlExport
        //    << "designWriterCall=" << result.designWriterCall
        //    << "saveMutation=" << result.saveMutation
        //    << "reloadMutation=" << result.reloadMutation
        //    << "undoMutation=" << result.undoMutation
        //    << "ipxactComponentMutation=" << result.ipxactComponentMutation
        //    << "libraryMutation=" << result.libraryMutation;

        return result;
    }

    QString SchematicIpxactDesignObjectBuilder::invalidConnectionReason(const SchematicExportConnectionSnapshot& connection) const
    {
        if (connection.connectionId.trimmed().isEmpty())
        {
            return QStringLiteral("connection-id-empty");
        }

        if (connection.sourceComponentInstanceId.trimmed().isEmpty())
        {
            return QStringLiteral("source-component-instance-id-empty");
        }

        if (connection.targetComponentInstanceId.trimmed().isEmpty())
        {
            return QStringLiteral("target-component-instance-id-empty");
        }

        if (!endpointIsComponent(connection.sourceEndpoint) && !endpointIsTopIo(connection.sourceEndpoint))
        {
            return QStringLiteral("source-endpoint-type-unsupported");
        }
        
        if (!endpointIsComponent(connection.targetEndpoint) && !endpointIsTopIo(connection.targetEndpoint))
        {
            return QStringLiteral("target-endpoint-type-unsupported");
        }

        if (endpointIsTopIo(connection.sourceEndpoint) && endpointIsTopIo(connection.targetEndpoint))
        {
            return QStringLiteral("top-io-to-top-io-unsupported");
        }

        if (endpointIsComponent(connection.sourceEndpoint) && connection.sourceEndpoint.ownerBlockId().trimmed().isEmpty())
        {
            return QStringLiteral("source-component-ref-empty");
        }

        if (endpointIsComponent(connection.targetEndpoint) && connection.targetEndpoint.ownerBlockId().trimmed().isEmpty())
        {
            return QStringLiteral("target-component-ref-empty");
        }

        if (connection.sourceEndpoint.portId().trimmed().isEmpty())
        {
            return QStringLiteral("source-bus-ref-empty");
        }

        if (connection.targetEndpoint.portId().trimmed().isEmpty())
        {
            return QStringLiteral("target-bus-ref-empty");
        }

        if (connection.sourceEndpoint.isSameEndpointAs(connection.targetEndpoint))
        {
            return QStringLiteral("same-endpoint");
        }

        return QString();
    }
}
