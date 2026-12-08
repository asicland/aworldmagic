#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicReloadPreviewBuilder.h>



namespace AL_UI
{
    namespace
    {
        void failClosed(SchematicReloadReconstructionResult* result, const QString& reason)
        {
            if (result == nullptr)
            {
                return;
            }

            result->created = false;
            result->valid = false;
            result->failureReason = reason;
        }

        bool componentVlnvComplete(const SchematicReloadComponentSnapshot& component)
        {
            return !component.componentRefVendor.isEmpty() &&
                !component.componentRefLibrary.isEmpty() &&
                !component.componentRefName.isEmpty() &&
                !component.componentRefVersion.isEmpty();
        }

        bool layoutValid(const SchematicReloadComponentSnapshot& component)
        {
            return component.hasLayout &&
                qIsFinite(component.layoutX) &&
                qIsFinite(component.layoutY) &&
                qIsFinite(component.layoutWidth) &&
                qIsFinite(component.layoutHeight);
        }

        QString endpointCandidateText(const QString& componentRef, const QString& busRef)
        {
            if (componentRef.isEmpty() || busRef.isEmpty())
            {
                return QString();
            }

            return QStringLiteral("%1::%2").arg(componentRef, busRef);
        }

        QString hierarchicalEndpointCandidateText(const QString& busRef)
        {
            if (busRef.isEmpty())
            {
                return QString();
            }

            return QStringLiteral("hier::%1").arg(busRef);
        }

        SchematicReloadEndpointReconstruction::EndpointType reconstructionEndpointType(SchematicReloadConnectionEndpointSnapshot::EndpointType snapshotEndpointType)
        {
            if (snapshotEndpointType == SchematicReloadConnectionEndpointSnapshot::ActiveComponentInterface)
            {
                return SchematicReloadEndpointReconstruction::ActiveComponentInterface;
            }

            if (snapshotEndpointType == SchematicReloadConnectionEndpointSnapshot::HierarchicalInterface)
            {
                return SchematicReloadEndpointReconstruction::HierarchicalInterface;
            }

            return SchematicReloadEndpointReconstruction::EndpointUnknown;
        }

        bool validateEndpoint(const SchematicReloadConnectionEndpointSnapshot& endpoint,
            const QSet<QString>& componentIds,
            QString* failureReason)
        {
            if (failureReason == nullptr)
            {
                return false;
            }

            if (endpoint.endpointType == SchematicReloadConnectionEndpointSnapshot::ActiveComponentInterface)
            {
                if (endpoint.componentRef.isEmpty())
                {
                    *failureReason = QStringLiteral("connection_endpoint_missing");

                    return false;
                }

                if (!componentIds.contains(endpoint.componentRef))
                {
                    *failureReason = QStringLiteral("connection_endpoint_component_not_found");

                    return false;
                }

                if (endpoint.busRef.isEmpty())
                {
                    *failureReason = QStringLiteral("connection_endpoint_bus_ref_missing");

                    return false;
                }

                return true;
            }

            if (endpoint.endpointType == SchematicReloadConnectionEndpointSnapshot::HierarchicalInterface)
            {
                if (endpoint.componentRef.isEmpty() && !endpoint.busRef.isEmpty())
                {
                    return true;
                }

                *failureReason = QStringLiteral("connection_endpoint_bus_ref_missing");

                return false;
            }

            *failureReason = QStringLiteral("connection_endpoint_missing");

            return false;
        }

        QString endpointIdentityCandidate(const SchematicReloadConnectionEndpointSnapshot& endpoint)
        {
            if (endpoint.endpointType == SchematicReloadConnectionEndpointSnapshot::ActiveComponentInterface)
            {
                return endpointCandidateText(endpoint.componentRef, endpoint.busRef);
            }

            if (endpoint.endpointType == SchematicReloadConnectionEndpointSnapshot::HierarchicalInterface)
            {
                return hierarchicalEndpointCandidateText(endpoint.busRef);
            }

            return QString();
        }

        int projectedPortCountForComponent(const QString& componentInstanceId, const QHash<QString, QSet<QString> >& endpointBusRefsByComponent)
        {
            const int endpointDerivedCount = endpointBusRefsByComponent.value(componentInstanceId).size();

            return qMax(1, endpointDerivedCount);
        }

        bool routeHintValid(const SchematicReloadConnectionSnapshot& connection)
        {
            if (!connection.hasRouteHint)
            {
                return true;
            }

            return !connection.routeKind.isEmpty() &&
                !connection.sourceAnchor.isEmpty() &&
                !connection.targetAnchor.isEmpty() &&
                qIsFinite(connection.laneOffset);
        }
    }

    SchematicReloadReconstructionResult SchematicReloadPreviewBuilder::buildPreview(const SchematicReloadSnapshot& snapshot) const
    {
        SchematicReloadReconstructionResult result;

        if (!snapshot.isValid())
        {
            failClosed(&result, QStringLiteral("reload_snapshot_invalid"));

            return result;
        }

        if (snapshot.components.isEmpty())
        {
            failClosed(&result, QStringLiteral("component_snapshot_missing"));

            return result;
        }

        QSet<QString> componentIds;
        QHash<QString, QSet<QString> > endpointBusRefsByComponent;

        for (const SchematicReloadConnectionSnapshot& connection : snapshot.connections)
        {
            if (!connection.source.componentRef.isEmpty() && !connection.source.busRef.isEmpty())
            {
                endpointBusRefsByComponent[connection.source.componentRef].insert(connection.source.busRef);
            }

            if (!connection.target.componentRef.isEmpty() && !connection.target.busRef.isEmpty())
            {
                endpointBusRefsByComponent[connection.target.componentRef].insert(connection.target.busRef);
            }
        }

        for (const SchematicReloadComponentSnapshot& component : snapshot.components)
        {
            SchematicReloadComponentReconstruction componentPreview;
            componentPreview.componentInstanceId = component.componentInstanceId;
            componentPreview.componentRefVendor = component.componentRefVendor;
            componentPreview.componentRefLibrary = component.componentRefLibrary;
            componentPreview.componentRefName = component.componentRefName;
            componentPreview.componentRefVersion = component.componentRefVersion;
            componentPreview.displayName = component.displayName;
            componentPreview.layoutX = component.layoutX;
            componentPreview.layoutY = component.layoutY;
            componentPreview.layoutWidth = component.layoutWidth;
            componentPreview.layoutHeight = component.layoutHeight;

            if (component.componentInstanceId.isEmpty())
            {
                componentPreview.failureReason = QStringLiteral("component_instance_missing");

                result.components.append(componentPreview);

                failClosed(&result, componentPreview.failureReason);

                return result;
            }

            if (!componentVlnvComplete(component))
            {
                componentPreview.failureReason = QStringLiteral("component_vlnv_incomplete");

                result.components.append(componentPreview);

                failClosed(&result, componentPreview.failureReason);

                return result;
            }

            if (!component.hasLayout)
            {
                componentPreview.failureReason = QStringLiteral("component_layout_missing");

                result.components.append(componentPreview);

                failClosed(&result, componentPreview.failureReason);

                return result;
            }

            if (!layoutValid(component))
            {
                componentPreview.failureReason = QStringLiteral("component_layout_invalid");

                result.components.append(componentPreview);

                failClosed(&result, componentPreview.failureReason);

                return result;
            }

            if (!component.reloadable)
            {
                componentPreview.failureReason =
                    component.failureReason.isEmpty()
                    ? QStringLiteral("component_definition_resolve_failure")
                    : component.failureReason;

                result.components.append(componentPreview);

                failClosed(&result, componentPreview.failureReason);

                return result;
            }

            componentPreview.projectedPortItemCount = projectedPortCountForComponent(component.componentInstanceId, endpointBusRefsByComponent);
            
            if (componentPreview.projectedPortItemCount <= 0)
            {
                componentPreview.failureReason = QStringLiteral("port_projection_failure");

                result.components.append(componentPreview);

                failClosed(&result, componentPreview.failureReason);

                return result;
            }

            componentPreview.componentBlockPreviewCreated = true;
            componentPreview.portProjectionPreviewCreated = true;
            componentPreview.reloadable = true;

            componentIds.insert(component.componentInstanceId);

            result.componentBlockCount += 1;
            result.projectedPortItemCount += componentPreview.projectedPortItemCount;
            result.components.append(componentPreview);
        }

        if (!snapshot.connections.isEmpty())
        {
            for (const SchematicReloadConnectionSnapshot& connection : snapshot.connections)
            {
                SchematicReloadConnectionReconstruction connectionPreview;
                connectionPreview.connectionId = connection.connectionId;
                connectionPreview.name = connection.name;
                connectionPreview.source.endpointType = reconstructionEndpointType(connection.source.endpointType);
                connectionPreview.source.componentRef = connection.source.componentRef;
                connectionPreview.source.busRef = connection.source.busRef;
                connectionPreview.target.endpointType = reconstructionEndpointType(connection.target.endpointType);
                connectionPreview.target.componentRef = connection.target.componentRef;
                connectionPreview.target.busRef = connection.target.busRef;
                connectionPreview.routeKind = connection.routeKind;
                connectionPreview.sourceAnchor = connection.sourceAnchor;
                connectionPreview.targetAnchor = connection.targetAnchor;
                connectionPreview.laneOffset = connection.laneOffset;

                if (connection.connectionId.isEmpty())
                {
                    connectionPreview.failureReason = QStringLiteral("connection_record_preview_failure");

                    result.connections.append(connectionPreview);

                    failClosed(&result, connectionPreview.failureReason);

                    return result;
                }

                if (!connection.reloadable)
                {
                    connectionPreview.failureReason =
                        connection.failureReason.isEmpty()
                        ? QStringLiteral("connection_snapshot_missing")
                        : connection.failureReason;

                    result.connections.append(connectionPreview);

                    failClosed(&result, connectionPreview.failureReason);

                    return result;
                }

                QString endpointFailureReason;

                if (!validateEndpoint(connection.source, componentIds, &endpointFailureReason) || !validateEndpoint(connection.target, componentIds, &endpointFailureReason))
                {
                    connectionPreview.failureReason = endpointFailureReason;

                    result.connections.append(connectionPreview);

                    failClosed(&result, connectionPreview.failureReason);

                    return result;
                }

                connectionPreview.source.endpointIdentityCandidate = endpointIdentityCandidate(connection.source);
                connectionPreview.target.endpointIdentityCandidate = endpointIdentityCandidate(connection.target);

                if (connectionPreview.source.endpointIdentityCandidate.isEmpty() || connectionPreview.target.endpointIdentityCandidate.isEmpty())
                {
                    connectionPreview.failureReason = QStringLiteral("endpoint_identity_reconstruction_failure");

                    result.connections.append(connectionPreview);

                    failClosed(&result, connectionPreview.failureReason);

                    return result;
                }

                connectionPreview.source.endpointIdentityPreviewCreated = true;
                connectionPreview.source.valid = true;

                connectionPreview.target.endpointIdentityPreviewCreated = true;
                connectionPreview.target.valid = true;

                if (!routeHintValid(connection))
                {
                    connectionPreview.failureReason = QStringLiteral("route_hint_invalid");

                    result.connections.append(connectionPreview);

                    failClosed(&result, connectionPreview.failureReason);

                    return result;
                }

                connectionPreview.connectionRecordPreviewCreated = true;
                connectionPreview.designGraphEdgePreviewCreated = true;
                connectionPreview.wireProjectionPreviewCreated = true;
                connectionPreview.reloadable = true;

                result.connectionRecordCount += 1;
                result.designGraphEdgeCount += 1;
                result.wireProjectionCount += 1;
                result.connections.append(connectionPreview);
            }
        }

        result.created = true;
        result.valid = true;

        return result;
    }
}
