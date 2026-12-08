#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicReloadSnapshotBuilder.h>



namespace AL_UI
{
    namespace
    {
        void failClosed(SchematicReloadSnapshot* snapshot, const QString& reason)
        {
            if (snapshot == nullptr)
            {
                return;
            }

            snapshot->created = false;
            snapshot->valid = false;
            snapshot->failureReason = reason;
        }

        bool componentRefComplete(const SchematicIpxactReloadComponentInstance& component)
        {
            return !component.componentRefVendor.isEmpty() &&
                !component.componentRefLibrary.isEmpty() &&
                !component.componentRefName.isEmpty() &&
                !component.componentRefVersion.isEmpty();
        }

        bool layoutCoordinateValid(const SchematicIpxactReloadComponentLayout& layout)
        {
            return layout.valid &&
                qIsFinite(layout.x) &&
                qIsFinite(layout.y) &&
                qIsFinite(layout.width) &&
                qIsFinite(layout.height);
        }

        bool topIoLayoutValid(const SchematicIpxactReloadTopIoLayout& layout)
        {
            return layout.valid &&
                !layout.busInterfaceName.isEmpty() &&
                qIsFinite(layout.x) &&
                qIsFinite(layout.y);
        }

        void assignActiveEndpoint(SchematicReloadConnectionEndpointSnapshot* endpoint, const SchematicIpxactReloadActiveInterface& activeInterface)
        {
            if (endpoint == nullptr)
            {
                return;
            }

            endpoint->endpointType = SchematicReloadConnectionEndpointSnapshot::ActiveComponentInterface;
            endpoint->componentRef = activeInterface.componentRef;
            endpoint->busRef = activeInterface.busRef;
        }

        void assignHierEndpoint(SchematicReloadConnectionEndpointSnapshot* endpoint, const SchematicIpxactReloadHierInterface& hierInterface)
        {
            if (endpoint == nullptr)
            {
                return;
            }

            endpoint->endpointType = SchematicReloadConnectionEndpointSnapshot::HierarchicalInterface;
            endpoint->busRef = hierInterface.busRef;
        }

        bool validateActiveEndpoint(SchematicReloadConnectionEndpointSnapshot* endpoint, const QSet<QString>& componentIds, QString* failureReason)
        {
            if (endpoint == nullptr || failureReason == nullptr)
            {
                return false;
            }

            if (endpoint->componentRef.isEmpty())
            {
                endpoint->failureReason = QStringLiteral("active_interface_missing_component_ref");
            }
            else if (endpoint->busRef.isEmpty())
            {
                endpoint->failureReason = QStringLiteral("active_interface_missing_bus_ref");
            }
            else if (!componentIds.contains(endpoint->componentRef))
            {
                endpoint->failureReason = QStringLiteral("active_interface_component_ref_not_found");
            }
            else
            {
                endpoint->valid = true;

                return true;
            }

            *failureReason = endpoint->failureReason;

            return false;
        }

        bool validateHierEndpoint(SchematicReloadConnectionEndpointSnapshot* endpoint, const QSet<QString>& topIoBusInterfaceNames, QString* failureReason)
        {
            if (endpoint == nullptr || failureReason == nullptr)
            {
                return false;
            }

            if (endpoint->busRef.isEmpty() || !topIoBusInterfaceNames.contains(endpoint->busRef))
            {
                endpoint->failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                *failureReason = endpoint->failureReason;

                return false;
            }

            endpoint->valid = true;

            return true;
        }

        QString failReasonForParsedInput(const SchematicIpxactReloadInput& input)
        {
            if (input.failureReason != QStringLiteral("route_hint_invalid"))
            {
                return input.failureReason.isEmpty()
                    ? QStringLiteral("parsed_input_invalid")
                    : input.failureReason;
            }

            QSet<QString> connectionIds;

            for (const SchematicIpxactReloadInterconnection& interconnection : input.interconnections)
            {
                if (!interconnection.connectionId.isEmpty())
                {
                    connectionIds.insert(interconnection.connectionId);
                }
            }

            for (const SchematicIpxactReloadRouteHint& routeHint : input.awmSchematic.routeHints)
            {
                if (routeHint.valid &&
                    !routeHint.connectionId.isEmpty() &&
                    !connectionIds.contains(routeHint.connectionId))
                {
                    return QStringLiteral("route_hint_connection_ref_not_found");
                }
            }

            return QStringLiteral("route_hint_invalid");
        }
    }

    SchematicReloadSnapshot SchematicReloadSnapshotBuilder::build( const SchematicIpxactReloadInput& input) const
    {
        SchematicReloadSnapshot snapshot;
        snapshot.routeHintCount = input.awmSchematic.routeHints.size();

        if (!input.parseSuccess || !input.reloadInputValid)
        {
            failClosed(&snapshot, failReasonForParsedInput(input));

            return snapshot;
        }

        if (input.componentInstances.isEmpty())
        {
            failClosed(&snapshot, QStringLiteral("component_instances_missing"));

            return snapshot;
        }

        if (!input.awmSchematic.found)
        {
            failClosed(&snapshot, QStringLiteral("awm_schematic_missing"));

            return snapshot;
        }

        QHash<QString, SchematicIpxactReloadComponentLayout> layoutsByComponentId;

        for (const SchematicIpxactReloadComponentLayout& layout : input.awmSchematic.componentLayouts)
        {
            if (layout.componentInstanceId.isEmpty() || !layoutCoordinateValid(layout))
            {
                failClosed(&snapshot, QStringLiteral("invalid_component_layout_coordinate"));

                return snapshot;
            }

            layoutsByComponentId.insert(layout.componentInstanceId, layout);
        }

        QSet<QString> componentIds;

        for (const SchematicIpxactReloadComponentInstance& component : input.componentInstances)
        {
            SchematicReloadComponentSnapshot componentSnapshot;
            componentSnapshot.componentInstanceId = component.instanceName;
            componentSnapshot.componentRefVendor = component.componentRefVendor;
            componentSnapshot.componentRefLibrary = component.componentRefLibrary;
            componentSnapshot.componentRefName = component.componentRefName;
            componentSnapshot.componentRefVersion = component.componentRefVersion;
            componentSnapshot.displayName = component.displayName;

            if (componentSnapshot.componentInstanceId.isEmpty())
            {
                componentSnapshot.failureReason = QStringLiteral("component_instance_missing_instance_name");

                snapshot.components.append(componentSnapshot);

                failClosed(&snapshot, componentSnapshot.failureReason);

                return snapshot;
            }

            if (!component.hasComponentRef)
            {
                componentSnapshot.failureReason = QStringLiteral("component_instance_missing_component_ref");

                snapshot.components.append(componentSnapshot);

                failClosed(&snapshot, componentSnapshot.failureReason);

                return snapshot;
            }

            if (!componentRefComplete(component))
            {
                componentSnapshot.failureReason = QStringLiteral("component_ref_vlnv_incomplete");
                snapshot.components.append(componentSnapshot);

                failClosed(&snapshot, componentSnapshot.failureReason);

                return snapshot;
            }

            if (componentIds.contains(componentSnapshot.componentInstanceId))
            {
                componentSnapshot.failureReason = QStringLiteral("duplicate_component_instance_id");

                snapshot.components.append(componentSnapshot);

                failClosed(&snapshot, componentSnapshot.failureReason);

                return snapshot;
            }

            if (!layoutsByComponentId.contains(componentSnapshot.componentInstanceId))
            {
                componentSnapshot.failureReason = QStringLiteral("component_layout_missing_for_instance");

                snapshot.components.append(componentSnapshot);

                failClosed(&snapshot, componentSnapshot.failureReason);

                return snapshot;
            }

            const SchematicIpxactReloadComponentLayout layout = layoutsByComponentId.value(componentSnapshot.componentInstanceId);

            componentSnapshot.layoutX = layout.x;
            componentSnapshot.layoutY = layout.y;
            componentSnapshot.layoutWidth = layout.width;
            componentSnapshot.layoutHeight = layout.height;
            componentSnapshot.hasLayout = true;
            componentSnapshot.reloadable = true;

            componentIds.insert(componentSnapshot.componentInstanceId);

            snapshot.components.append(componentSnapshot);
        }

        QHash<QString, SchematicIpxactReloadRouteHint> routeHintsByConnectionId;

        QSet<QString> topIoBusInterfaceNames;

        for (const SchematicIpxactReloadTopIoLayout& layout : input.awmSchematic.topIoLayouts)
        {
            if (!topIoLayoutValid(layout))
            {
                failClosed(&snapshot, QStringLiteral("invalid_top_io_layout_coordinate"));

                return snapshot;
            }

            topIoBusInterfaceNames.insert(layout.busInterfaceName);
        }

        for (const SchematicIpxactReloadRouteHint& routeHint : input.awmSchematic.routeHints)
        {
            if (!routeHint.valid ||
                routeHint.connectionId.isEmpty() ||
                routeHint.routeKind.isEmpty() ||
                routeHint.sourceAnchor.isEmpty() ||
                routeHint.targetAnchor.isEmpty() ||
                !qIsFinite(routeHint.laneOffset))
            {
                failClosed(&snapshot, QStringLiteral("route_hint_invalid"));

                return snapshot;
            }

            if (routeHintsByConnectionId.contains(routeHint.connectionId))
            {
                failClosed(&snapshot, QStringLiteral("route_hint_invalid"));

                return snapshot;
            }

            routeHintsByConnectionId.insert(routeHint.connectionId, routeHint);
        }

        QSet<QString> connectionIds;

        for (const SchematicIpxactReloadInterconnection& interconnection : input.interconnections)
        {
            SchematicReloadConnectionSnapshot connectionSnapshot;
            connectionSnapshot.connectionId = interconnection.connectionId;
            connectionSnapshot.name = interconnection.name;

            if (connectionSnapshot.connectionId.isEmpty())
            {
                connectionSnapshot.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                snapshot.connections.append(connectionSnapshot);

                failClosed(&snapshot, connectionSnapshot.failureReason);

                return snapshot;
            }

            if (connectionIds.contains(connectionSnapshot.connectionId))
            {
                connectionSnapshot.failureReason = QStringLiteral("duplicate_connection_id");

                snapshot.connections.append(connectionSnapshot);
                
                failClosed(&snapshot, connectionSnapshot.failureReason);

                return snapshot;
            }

            if (interconnection.endpointTopology == SchematicIpxactReloadInterconnection::EndpointTopologyActiveActive)
            {
                if (interconnection.activeInterfaces.size() != 2 || !interconnection.hierInterfaces.isEmpty())
                {
                    connectionSnapshot.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                    snapshot.connections.append(connectionSnapshot);

                    failClosed(&snapshot, connectionSnapshot.failureReason);

                    return snapshot;
                }

                assignActiveEndpoint(&connectionSnapshot.source, interconnection.activeInterfaces.at(0));
                assignActiveEndpoint(&connectionSnapshot.target, interconnection.activeInterfaces.at(1));
            }
            else if (interconnection.endpointTopology == SchematicIpxactReloadInterconnection::EndpointTopologyActiveHierarchical)
            {
                if (interconnection.activeInterfaces.size() != 1 || interconnection.hierInterfaces.size() != 1)
                {
                    connectionSnapshot.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                    snapshot.connections.append(connectionSnapshot);

                    failClosed(&snapshot, connectionSnapshot.failureReason);

                    return snapshot;
                }

                assignActiveEndpoint(&connectionSnapshot.source, interconnection.activeInterfaces.first());
                assignHierEndpoint(&connectionSnapshot.target, interconnection.hierInterfaces.first());
            }
            else
            {
                connectionSnapshot.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                snapshot.connections.append(connectionSnapshot);
                
                failClosed(&snapshot, connectionSnapshot.failureReason);

                return snapshot;
            }

            QString endpointFailureReason;

            if (connectionSnapshot.source.endpointType == SchematicReloadConnectionEndpointSnapshot::ActiveComponentInterface)
            {
                if (!validateActiveEndpoint(&connectionSnapshot.source, componentIds, &endpointFailureReason))
                {
                    connectionSnapshot.failureReason = endpointFailureReason;

                    snapshot.connections.append(connectionSnapshot);

                    failClosed(&snapshot, connectionSnapshot.failureReason);

                    return snapshot;
                }
            }
            else if (!validateHierEndpoint(&connectionSnapshot.source, topIoBusInterfaceNames, &endpointFailureReason))
            {
                connectionSnapshot.failureReason = endpointFailureReason;

                snapshot.connections.append(connectionSnapshot);

                failClosed(&snapshot, connectionSnapshot.failureReason);

                return snapshot;
            }

            if (connectionSnapshot.target.endpointType == SchematicReloadConnectionEndpointSnapshot::ActiveComponentInterface)
            {
                if (!validateActiveEndpoint(&connectionSnapshot.target, componentIds, &endpointFailureReason))
                {
                    connectionSnapshot.failureReason = endpointFailureReason;

                    snapshot.connections.append(connectionSnapshot);

                    failClosed(&snapshot, connectionSnapshot.failureReason);

                    return snapshot;
                }
            }
            else if (!validateHierEndpoint(&connectionSnapshot.target, topIoBusInterfaceNames, &endpointFailureReason))
            {
                connectionSnapshot.failureReason = endpointFailureReason;

                snapshot.connections.append(connectionSnapshot);

                failClosed(&snapshot, connectionSnapshot.failureReason);

                return snapshot;
            }

            if (routeHintsByConnectionId.contains(connectionSnapshot.connectionId))
            {
                const SchematicIpxactReloadRouteHint routeHint = routeHintsByConnectionId.value(connectionSnapshot.connectionId);
                connectionSnapshot.hasRouteHint = true;
                connectionSnapshot.routeKind = routeHint.routeKind;
                connectionSnapshot.sourceAnchor = routeHint.sourceAnchor;
                connectionSnapshot.targetAnchor = routeHint.targetAnchor;
                connectionSnapshot.laneOffset = routeHint.laneOffset;
            }
            else
            {
                snapshot.warnings.append(QStringLiteral("route_hint_missing:%1").arg(connectionSnapshot.connectionId));
            }

            connectionSnapshot.reloadable = true;

            connectionIds.insert(connectionSnapshot.connectionId);

            snapshot.connections.append(connectionSnapshot);
        }

        for (const QString& routeHintConnectionId : routeHintsByConnectionId.keys())
        {
            if (!connectionIds.contains(routeHintConnectionId))
            {
                failClosed(&snapshot, QStringLiteral("route_hint_connection_ref_not_found"));

                return snapshot;
            }
        }

        snapshot.created = true;
        snapshot.valid = true;

        return snapshot;
    }
}
