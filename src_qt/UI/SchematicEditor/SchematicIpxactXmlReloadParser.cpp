#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicIpxactXmlReloadParser.h>

#include <algorithm>



namespace AL_UI
{
    namespace
    {
        QString attrValue(const QXmlStreamAttributes& attributes, const QString& name)
        {
            return attributes.value(name).toString().trimmed();
        }

        bool readDoubleAttribute(const QXmlStreamAttributes& attributes, const QString& name, double* value)
        {
            if (value == nullptr)
            {
                return false;
            }

            bool ok = false;

            const double parsed = attrValue(attributes, name).toDouble(&ok);

            if (!ok)
            {
                return false;
            }

            *value = parsed;

            return true;
        }

        QString anchorText(const QString& x, const QString& y)
        {
            if (x.isEmpty() || y.isEmpty())
            {
                return QString();
            }

            return QStringLiteral("%1,%2").arg(x, y);
        }

        bool parseStrictBool(const QString& raw, bool* value)
        {
            if (value == nullptr)
            {
                return false;
            }

            if (raw == QStringLiteral("true"))
            {
                *value = true;
                return true;
            }

            if (raw == QStringLiteral("false"))
            {
                *value = false;
                return true;
            }

            return false;
        }

        void appendDiagnostic(QStringList* diagnostics, const QString& diagnostic)
        {
            if (diagnostics == nullptr || diagnostic.isEmpty())
            {
                return;
            }

            if (!diagnostics->contains(diagnostic))
            {
                diagnostics->append(diagnostic);
            }
        }

        bool isSupportedOwnerBlockType(const QString& ownerBlockType)
        {
            return ownerBlockType == QStringLiteral("component") || ownerBlockType == QStringLiteral("topIo");
        }

        QSet<QString> allowedAwmConnectionAttributes()
        {
            return QSet<QString>()
                << QStringLiteral("connectionId")
                << QStringLiteral("connectionKind")
                << QStringLiteral("sourceComponentInstanceId")
                << QStringLiteral("sourceEndpointId")
                << QStringLiteral("sourceEndpointKind")
                << QStringLiteral("sourceOwnerBlockType")
                << QStringLiteral("sourceIsTopIo")
                << QStringLiteral("sourceEndpointInterfacePath")
                << QStringLiteral("targetComponentInstanceId")
                << QStringLiteral("targetEndpointId")
                << QStringLiteral("targetEndpointKind")
                << QStringLiteral("targetOwnerBlockType")
                << QStringLiteral("targetIsTopIo")
                << QStringLiteral("targetEndpointInterfacePath");
        }

        QString forbiddenAwmConnectionAttributeDiagnostic(const QString& attributeName)
        {
            if (attributeName == QStringLiteral("routeKind") ||
                attributeName == QStringLiteral("routeLane") ||
                attributeName == QStringLiteral("laneOffset"))
            {
                return QStringLiteral("forbidden_route_field_detected");
            }

            if (attributeName == QStringLiteral("sourceAnchor") ||
                attributeName == QStringLiteral("targetAnchor") ||
                attributeName == QStringLiteral("sourceAnchorX") ||
                attributeName == QStringLiteral("sourceAnchorY") ||
                attributeName == QStringLiteral("targetAnchorX") ||
                attributeName == QStringLiteral("targetAnchorY"))
            {
                return QStringLiteral("forbidden_anchor_field_detected");
            }

            if (attributeName == QStringLiteral("previewPathPoints"))
            {
                return QStringLiteral("forbidden_preview_path_field_detected");
            }

            if (attributeName == QStringLiteral("bendPoints") ||
                attributeName == QStringLiteral("manualRoutePoints") ||
                attributeName == QStringLiteral("routeEditState") ||
                attributeName == QStringLiteral("hiddenHandleState") ||
                attributeName == QStringLiteral("visualSelectionState") ||
                attributeName == QStringLiteral("hoverState"))
            {
                return QStringLiteral("forbidden_manual_route_field_detected");
            }

            return QString();
        }

        void validateAwmConnectionAttributes(const QXmlStreamAttributes& attributes, SchematicAwmReloadConnectionIdentity* identity)
        {
            if (identity == nullptr)
            {
                return;
            }

            const QSet<QString> allowedAttributes = allowedAwmConnectionAttributes();

            for (const QXmlStreamAttribute& attribute : attributes)
            {
                const QString attributeName = attribute.name().toString();
                const QString forbiddenDiagnostic = forbiddenAwmConnectionAttributeDiagnostic(attributeName);

                if (!forbiddenDiagnostic.isEmpty())
                {
                    appendDiagnostic(&identity->diagnostics, forbiddenDiagnostic);
                }
                else if (!allowedAttributes.contains(attributeName))
                {
                    appendDiagnostic(&identity->diagnostics, QStringLiteral("unexpected_connection_attribute_detected"));
                }
            }
        }

        QString boolText(bool value)
        {
            return value ? QStringLiteral("true") : QStringLiteral("false");
        }

        QString sourceEndpointKey(const SchematicAwmReloadConnectionIdentity& identity)
        {
            if (identity.sourceComponentInstanceId.isEmpty() ||
                identity.sourceEndpointId.isEmpty() ||
                identity.sourceEndpointKind.isEmpty() ||
                identity.sourceOwnerBlockType.isEmpty() ||
                identity.sourceEndpointInterfacePath.isEmpty())
            {
                return QString();
            }

            return QStringLiteral("%1/%2/%3/%4/%5/%6")
                .arg(identity.sourceComponentInstanceId,
                     identity.sourceEndpointId,
                     identity.sourceEndpointKind,
                     identity.sourceOwnerBlockType,
                     boolText(identity.sourceIsTopIo),
                     identity.sourceEndpointInterfacePath);
        }

        QString targetEndpointKey(const SchematicAwmReloadConnectionIdentity& identity)
        {
            if (identity.targetComponentInstanceId.isEmpty() ||
                identity.targetEndpointId.isEmpty() ||
                identity.targetEndpointKind.isEmpty() ||
                identity.targetOwnerBlockType.isEmpty() ||
                identity.targetEndpointInterfacePath.isEmpty())
            {
                return QString();
            }

            return QStringLiteral("%1/%2/%3/%4/%5/%6")
                .arg(identity.targetComponentInstanceId,
                     identity.targetEndpointId,
                     identity.targetEndpointKind,
                     identity.targetOwnerBlockType,
                     boolText(identity.targetIsTopIo),
                     identity.targetEndpointInterfacePath);
        }

        QString normalizedEndpointPairKey(const QString& sourceKey, const QString& targetKey)
        {
            if (sourceKey.isEmpty() || targetKey.isEmpty())
            {
                return QString();
            }

            if (sourceKey < targetKey)
            {
                return QStringLiteral("%1<->%2").arg(sourceKey, targetKey);
            }

            return QStringLiteral("%1<->%2").arg(targetKey, sourceKey);
        }

        void appendDiagnosticToRows(
            QVector<SchematicAwmReloadConnectionIdentity>* identities,
            const QVector<int>& rowIndexes,
            const QString& diagnostic)
        {
            if (identities == nullptr || rowIndexes.size() < 2)
            {
                return;
            }

            for (int rowIndex : rowIndexes)
            {
                if (rowIndex >= 0 && rowIndex < identities->size())
                {
                    appendDiagnostic(&(*identities)[rowIndex].diagnostics, diagnostic);
                }
            }
        }

        void hardenAwmConnectionIdentities(SchematicIpxactReloadAwmSchematic* awmSchematic)
        {
            if (awmSchematic == nullptr)
            {
                return;
            }

            QVector<SchematicAwmReloadConnectionIdentity>& identities = awmSchematic->connectionIdentities;

            if (awmSchematic->awmConnectionsContainerCount > 1)
            {
                awmSchematic->awmConnectionsContainerValid = false;

                appendDiagnostic(&awmSchematic->connectionDiagnostics, QStringLiteral("awm_connections_duplicate_container"));

                for (SchematicAwmReloadConnectionIdentity& identity : identities)
                {
                    appendDiagnostic(&identity.diagnostics, QStringLiteral("awm_connections_duplicate_container"));
                }
            }

            QHash<QString, QVector<int>> connectionIdRows;
            QHash<QString, QVector<int>> directionalEndpointPairRows;
            QHash<QString, QVector<int>> normalizedEndpointPairRows;

            for (int rowIndex = 0; rowIndex < identities.size(); ++rowIndex)
            {
                const SchematicAwmReloadConnectionIdentity& identity = identities.at(rowIndex);

                if (!identity.connectionId.isEmpty())
                {
                    connectionIdRows[identity.connectionId].append(rowIndex);
                }

                if (!identity.diagnostics.isEmpty())
                {
                    continue;
                }

                const QString sourceKey = sourceEndpointKey(identity);
                const QString targetKey = targetEndpointKey(identity);

                if (sourceKey.isEmpty() || targetKey.isEmpty())
                {
                    continue;
                }

                directionalEndpointPairRows[QStringLiteral("%1->%2").arg(sourceKey, targetKey)].append(rowIndex);
                normalizedEndpointPairRows[normalizedEndpointPairKey(sourceKey, targetKey)].append(rowIndex);
            }

            for (auto it = connectionIdRows.constBegin(); it != connectionIdRows.constEnd(); ++it)
            {
                appendDiagnosticToRows(&identities, it.value(), QStringLiteral("duplicate_connection_id"));
            }

            QSet<int> duplicateEndpointPairIndexes;

            for (auto it = directionalEndpointPairRows.constBegin(); it != directionalEndpointPairRows.constEnd(); ++it)
            {
                const QVector<int>& rowIndexes = it.value();

                if (rowIndexes.size() > 1)
                {
                    for (int rowIndex : rowIndexes)
                    {
                        duplicateEndpointPairIndexes.insert(rowIndex);
                    }
                }
            }

            for (auto it = normalizedEndpointPairRows.constBegin(); it != normalizedEndpointPairRows.constEnd(); ++it)
            {
                const QVector<int>& rowIndexes = it.value();

                if (rowIndexes.size() > 1)
                {
                    for (int rowIndex : rowIndexes)
                    {
                        duplicateEndpointPairIndexes.insert(rowIndex);
                    }
                }
            }

            QVector<int> duplicateEndpointPairRowsToMark;

            for (int rowIndex : duplicateEndpointPairIndexes)
            {
                duplicateEndpointPairRowsToMark.append(rowIndex);
            }

            appendDiagnosticToRows(&identities, duplicateEndpointPairRowsToMark, QStringLiteral("duplicate_endpoint_pair"));

            for (SchematicAwmReloadConnectionIdentity& identity : identities)
            {
                identity.validForReadOnlyIdentity = identity.diagnostics.isEmpty();

                if (!identity.validForReadOnlyIdentity)
                {
                    awmSchematic->awmConnectionsContainerValid = false;

                    appendDiagnostic(&awmSchematic->connectionDiagnostics, QStringLiteral("awm_connections_container_invalid"));
                }
            }

            std::stable_sort(
                identities.begin(),
                identities.end(),
                [](const SchematicAwmReloadConnectionIdentity& lhs, const SchematicAwmReloadConnectionIdentity& rhs)
                {
                    if (lhs.validForReadOnlyIdentity != rhs.validForReadOnlyIdentity)
                    {
                        return lhs.validForReadOnlyIdentity;
                    }

                    if (lhs.connectionId == rhs.connectionId)
                    {
                        if (lhs.xmlLine == rhs.xmlLine)
                        {
                            return lhs.xmlColumn < rhs.xmlColumn;
                        }

                        return lhs.xmlLine < rhs.xmlLine;
                    }

                    return lhs.connectionId < rhs.connectionId;
                });
        }

        SchematicAwmReloadConnectionIdentity readAwmConnectionIdentity(const QXmlStreamReader& reader, const QXmlStreamAttributes& attributes)
        {
            SchematicAwmReloadConnectionIdentity identity;
            identity.connectionId = attrValue(attributes, QStringLiteral("connectionId"));
            identity.connectionKind = attrValue(attributes, QStringLiteral("connectionKind"));

            identity.sourceComponentInstanceId = attrValue(attributes, QStringLiteral("sourceComponentInstanceId"));
            identity.sourceEndpointId = attrValue(attributes, QStringLiteral("sourceEndpointId"));
            identity.sourceEndpointKind = attrValue(attributes, QStringLiteral("sourceEndpointKind"));
            identity.sourceOwnerBlockType = attrValue(attributes, QStringLiteral("sourceOwnerBlockType"));
            identity.sourceIsTopIoRaw = attrValue(attributes, QStringLiteral("sourceIsTopIo"));
            identity.sourceEndpointInterfacePath = attrValue(attributes, QStringLiteral("sourceEndpointInterfacePath"));

            identity.targetComponentInstanceId = attrValue(attributes, QStringLiteral("targetComponentInstanceId"));
            identity.targetEndpointId = attrValue(attributes, QStringLiteral("targetEndpointId"));
            identity.targetEndpointKind = attrValue(attributes, QStringLiteral("targetEndpointKind"));
            identity.targetOwnerBlockType = attrValue(attributes, QStringLiteral("targetOwnerBlockType"));
            identity.targetIsTopIoRaw = attrValue(attributes, QStringLiteral("targetIsTopIo"));
            identity.targetEndpointInterfacePath = attrValue(attributes, QStringLiteral("targetEndpointInterfacePath"));

            identity.xmlLine = static_cast<int>(reader.lineNumber());
            identity.xmlColumn = static_cast<int>(reader.columnNumber());

            validateAwmConnectionAttributes(attributes, &identity);

            if (identity.connectionId.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_connection_id"));
            }

            if (identity.connectionKind.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_connection_kind"));
            }
            else if (identity.connectionKind != QStringLiteral("busInterface"))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("unsupported_connection_kind"));
            }

            if (identity.sourceComponentInstanceId.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics,
                                 QStringLiteral("missing_source_component_instance_id"));
            }

            if (identity.sourceEndpointId.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_source_endpoint_id"));
            }

            if (identity.sourceEndpointKind.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_source_endpoint_kind"));
            }
            else if (identity.sourceEndpointKind != QStringLiteral("busInterface"))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("invalid_source_endpoint_kind"));
            }

            if (identity.sourceOwnerBlockType.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_source_owner_block_type"));
            }
            else if (!isSupportedOwnerBlockType(identity.sourceOwnerBlockType))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("invalid_source_owner_block_type"));
            }

            if (identity.sourceIsTopIoRaw.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_source_is_top_io"));
            }
            else if (!parseStrictBool(identity.sourceIsTopIoRaw, &identity.sourceIsTopIo))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("invalid_source_is_top_io_boolean"));
            }

            if (!identity.sourceOwnerBlockType.isEmpty() && (identity.sourceOwnerBlockType == QStringLiteral("topIo")) != identity.sourceIsTopIo)
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("source_is_top_io_owner_type_mismatch"));
            }

            if (identity.sourceEndpointInterfacePath.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_source_endpoint_interface_path"));
            }

            if (identity.targetComponentInstanceId.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_target_component_instance_id"));
            }

            if (identity.targetEndpointId.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_target_endpoint_id"));
            }

            if (identity.targetEndpointKind.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_target_endpoint_kind"));
            }
            else if (identity.targetEndpointKind != QStringLiteral("busInterface"))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("invalid_target_endpoint_kind"));
            }

            if (identity.targetOwnerBlockType.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_target_owner_block_type"));
            }
            else if (!isSupportedOwnerBlockType(identity.targetOwnerBlockType))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("invalid_target_owner_block_type"));
            }

            if (identity.targetIsTopIoRaw.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_target_is_top_io"));
            }
            else if (!parseStrictBool(identity.targetIsTopIoRaw, &identity.targetIsTopIo))
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("invalid_target_is_top_io_boolean"));
            }

            if (!identity.targetOwnerBlockType.isEmpty() &&
                (identity.targetOwnerBlockType == QStringLiteral("topIo")) != identity.targetIsTopIo)
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("target_is_top_io_owner_type_mismatch"));
            }

            if (identity.targetEndpointInterfacePath.isEmpty())
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("missing_target_endpoint_interface_path"));
            }

            if (!identity.sourceComponentInstanceId.isEmpty() &&
                !identity.sourceEndpointId.isEmpty() &&
                identity.sourceComponentInstanceId == identity.targetComponentInstanceId &&
                identity.sourceEndpointId == identity.targetEndpointId)
            {
                appendDiagnostic(&identity.diagnostics, QStringLiteral("same_endpoint_pair"));
            }

            identity.validForReadOnlyIdentity = identity.diagnostics.isEmpty();

            return identity;
        }
    }

    SchematicIpxactReloadInput SchematicIpxactXmlReloadParser::parsePreviewXml(const QString& xmlPreview) const
    {
        SchematicIpxactReloadInput input;

        if (xmlPreview.trimmed().isEmpty())
        {
            input.failureReason = QStringLiteral("xml_preview_missing");

            return input;
        }

        QXmlStreamReader reader(xmlPreview);

        bool designRootFound = false;
        bool componentInstancesContainerFound = false;
        bool inComponentInstance = false;
        bool inInterconnection = false;
        bool inAwmConnections = false;

        SchematicIpxactReloadComponentInstance currentComponent;
        SchematicIpxactReloadInterconnection currentInterconnection;

        while (!reader.atEnd())
        {
            reader.readNext();

            if (reader.isStartElement())
            {
                const QString localName = reader.name().toString();
                const QXmlStreamAttributes attributes = reader.attributes();

                if (localName == QStringLiteral("design"))
                {
                    designRootFound = true;

                    continue;
                }

                if (localName == QStringLiteral("componentInstances"))
                {
                    componentInstancesContainerFound = true;

                    continue;
                }

                if (localName == QStringLiteral("componentInstance"))
                {
                    inComponentInstance = true;

                    currentComponent = SchematicIpxactReloadComponentInstance();

                    continue;
                }

                if (inComponentInstance && localName == QStringLiteral("instanceName"))
                {
                    currentComponent.instanceName = reader.readElementText().trimmed();

                    continue;
                }

                if (inComponentInstance && localName == QStringLiteral("displayName"))
                {
                    currentComponent.displayName = reader.readElementText().trimmed();

                    continue;
                }

                if (inComponentInstance && localName == QStringLiteral("componentRef"))
                {
                    currentComponent.componentRefVendor = attrValue(attributes, QStringLiteral("vendor"));
                    currentComponent.componentRefLibrary = attrValue(attributes, QStringLiteral("library"));
                    currentComponent.componentRefName = attrValue(attributes, QStringLiteral("name"));
                    currentComponent.componentRefVersion = attrValue(attributes, QStringLiteral("version"));
                    currentComponent.hasComponentRef = true;

                    continue;
                }

                if (localName == QStringLiteral("interconnection"))
                {
                    inInterconnection = true;

                    currentInterconnection = SchematicIpxactReloadInterconnection();

                    continue;
                }

                if (inInterconnection && localName == QStringLiteral("name"))
                {
                    currentInterconnection.name = reader.readElementText().trimmed();
                    currentInterconnection.connectionId = currentInterconnection.name;

                    continue;
                }

                if (inInterconnection && localName == QStringLiteral("activeInterface"))
                {
                    SchematicIpxactReloadActiveInterface activeInterface;
                    activeInterface.componentRef = attrValue(attributes, QStringLiteral("componentRef"));
                    activeInterface.busRef = attrValue(attributes, QStringLiteral("busRef"));

                    if (activeInterface.componentRef.isEmpty())
                    {
                        activeInterface.failureReason = QStringLiteral("active_interface_missing_component_ref");
                    }
                    else if (activeInterface.busRef.isEmpty())
                    {
                        activeInterface.failureReason = QStringLiteral("active_interface_missing_bus_ref");
                    }
                    else
                    {
                        activeInterface.valid = true;
                    }

                    currentInterconnection.activeInterfaces.append(activeInterface);

                    continue;
                }

                if (inInterconnection && localName == QStringLiteral("hierInterface"))
                {
                    SchematicIpxactReloadHierInterface hierInterface;
                    hierInterface.busRef = attrValue(attributes, QStringLiteral("busRef"));

                    if (hierInterface.busRef.isEmpty())
                    {
                        hierInterface.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");
                    }
                    else
                    {
                        hierInterface.valid = true;
                    }

                    currentInterconnection.hierInterfaces.append(hierInterface);

                    continue;
                }

                if (localName == QStringLiteral("schematic"))
                {
                    input.awmSchematic.found = true;
                    input.awmSchematic.schemaKind = QStringLiteral("awm_schematic_phase6i_minimal_reload");
                    input.awmSchematic.schemaVersion = attrValue(attributes, QStringLiteral("schemaVersion"));

                    continue;
                }

                if (input.awmSchematic.found && localName == QStringLiteral("connections"))
                {
                    inAwmConnections = true;

                    input.awmSchematic.awmConnectionsContainerFound = true;

                    ++input.awmSchematic.awmConnectionsContainerCount;

                    if (input.awmSchematic.awmConnectionsContainerCount > 1)
                    {
                        input.awmSchematic.awmConnectionsContainerValid = false;

                        appendDiagnostic(&input.awmSchematic.connectionDiagnostics, QStringLiteral("awm_connections_duplicate_container"));
                    }

                    continue;
                }

                if (inAwmConnections && localName == QStringLiteral("connection"))
                {
                    SchematicAwmReloadConnectionIdentity identity = readAwmConnectionIdentity(reader, attributes);

                    if (!identity.validForReadOnlyIdentity)
                    {
                        input.awmSchematic.awmConnectionsContainerValid = false;

                        appendDiagnostic(&input.awmSchematic.connectionDiagnostics, QStringLiteral("awm_connections_container_invalid"));
                    }

                    input.awmSchematic.connectionIdentities.append(identity);

                    continue;
                }

                if (inAwmConnections)
                {
                    input.awmSchematic.awmConnectionsContainerValid = false;

                    appendDiagnostic(&input.awmSchematic.connectionDiagnostics, QStringLiteral("awm_connections_unexpected_child"));

                    continue;
                }

                if (input.awmSchematic.found && localName == QStringLiteral("componentLayout"))
                {
                    SchematicIpxactReloadComponentLayout layout;
                    layout.componentInstanceId = attrValue(attributes, QStringLiteral("componentInstanceId"));

                    const bool coordinatesValid =
                        readDoubleAttribute(attributes, QStringLiteral("x"), &layout.x) &&
                        readDoubleAttribute(attributes, QStringLiteral("y"), &layout.y);

                    readDoubleAttribute(attributes, QStringLiteral("width"), &layout.width);
                    readDoubleAttribute(attributes, QStringLiteral("height"), &layout.height);

                    if (layout.componentInstanceId.isEmpty() || !coordinatesValid)
                    {
                        layout.failureReason = QStringLiteral("invalid_component_layout_coordinate");
                    }
                    else
                    {
                        layout.valid = true;
                    }

                    input.awmSchematic.componentLayouts.append(layout);

                    continue;
                }

                if (input.awmSchematic.found && localName == QStringLiteral("topIoLayout"))
                {
                    SchematicIpxactReloadTopIoLayout layout;
                    layout.ownerDesignId = attrValue(attributes, QStringLiteral("ownerDesignId"));
                    layout.busInterfaceName = attrValue(attributes, QStringLiteral("busInterfaceName"));

                    const bool coordinatesValid =
                        readDoubleAttribute(attributes, QStringLiteral("x"), &layout.x) &&
                        readDoubleAttribute(attributes, QStringLiteral("y"), &layout.y);

                    if (layout.busInterfaceName.isEmpty() || !coordinatesValid)
                    {
                        layout.failureReason = QStringLiteral("invalid_top_io_layout_coordinate");
                    }
                    else
                    {
                        layout.valid = true;
                    }

                    input.awmSchematic.topIoLayouts.append(layout);

                    continue;
                }

                if (input.awmSchematic.found && localName == QStringLiteral("connectionRouteHint"))
                {
                    SchematicIpxactReloadRouteHint routeHint;
                    routeHint.connectionId = attrValue(attributes, QStringLiteral("connectionId"));
                    routeHint.routeKind = attrValue(attributes, QStringLiteral("routeKind"));

                    routeHint.sourceAnchor = anchorText(
                        attrValue(attributes, QStringLiteral("sourceAnchorX")),
                        attrValue(attributes, QStringLiteral("sourceAnchorY")));

                    routeHint.targetAnchor = anchorText(
                        attrValue(attributes, QStringLiteral("targetAnchorX")),
                        attrValue(attributes, QStringLiteral("targetAnchorY")));

                    const bool laneOffsetValid = readDoubleAttribute(attributes, QStringLiteral("laneOffset"), &routeHint.laneOffset);

                    if (routeHint.connectionId.isEmpty() || routeHint.routeKind.isEmpty() ||
                        routeHint.sourceAnchor.isEmpty() || routeHint.targetAnchor.isEmpty() ||
                        !laneOffsetValid)
                    {
                        routeHint.failureReason = QStringLiteral("route_hint_invalid");
                    }
                    else
                    {
                        routeHint.valid = true;
                    }

                    input.awmSchematic.routeHints.append(routeHint);

                    continue;
                }
            }

            if (reader.isEndElement())
            {
                const QString localName = reader.name().toString();

                if (localName == QStringLiteral("componentInstance"))
                {
                    inComponentInstance = false;

                    input.componentInstances.append(currentComponent);

                    currentComponent = SchematicIpxactReloadComponentInstance();

                    continue;
                }

                if (localName == QStringLiteral("interconnection"))
                {
                    inInterconnection = false;

                    input.interconnections.append(currentInterconnection);

                    currentInterconnection = SchematicIpxactReloadInterconnection();

                    continue;
                }

                if (localName == QStringLiteral("connections"))
                {
                    inAwmConnections = false;

                    continue;
                }
            }
        }

        if (reader.hasError())
        {
            input.failureReason = QStringLiteral("xml_parse_failure");
            input.parseWarnings.append(reader.errorString());

            return input;
        }

        if (!designRootFound)
        {
            input.failureReason = QStringLiteral("design_root_missing");

            return input;
        }

        if (!componentInstancesContainerFound)
        {
            input.failureReason = QStringLiteral("component_instances_missing");

            return input;
        }

        hardenAwmConnectionIdentities(&input.awmSchematic);
        validateParsedInput(&input);

        return input;
    }

    void SchematicIpxactXmlReloadParser::validateParsedInput(SchematicIpxactReloadInput* input) const
    {
        if (input == nullptr)
        {
            return;
        }

        QSet<QString> componentIds;
        QSet<QString> layoutComponentIds;
        QSet<QString> connectionIds;
        QSet<QString> topIoBusInterfaceNames;

        for (SchematicIpxactReloadComponentInstance& component : input->componentInstances)
        {
            if (component.instanceName.isEmpty())
            {
                component.failureReason = QStringLiteral("component_instance_missing_instance_name");

                input->failureReason = component.failureReason;

                return;
            }

            if (!component.hasComponentRef)
            {
                component.failureReason = QStringLiteral("component_instance_missing_component_ref");

                input->failureReason = component.failureReason;

                return;
            }

            if (component.componentRefVendor.isEmpty() || component.componentRefLibrary.isEmpty() ||
                component.componentRefName.isEmpty() || component.componentRefVersion.isEmpty())
            {
                component.failureReason = QStringLiteral("component_ref_vlnv_incomplete");

                input->failureReason = component.failureReason;

                return;
            }

            if (componentIds.contains(component.instanceName))
            {
                component.failureReason = QStringLiteral("duplicate_component_instance_id");

                input->failureReason = component.failureReason;

                return;
            }

            componentIds.insert(component.instanceName);

            component.reloadable = true;
        }

        for (SchematicIpxactReloadInterconnection& interconnection : input->interconnections)
        {
            if (interconnection.connectionId.isEmpty())
            {
                interconnection.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                input->failureReason = interconnection.failureReason;

                return;
            }

            if (connectionIds.contains(interconnection.connectionId))
            {
                interconnection.failureReason = QStringLiteral("duplicate_connection_id");

                input->failureReason = interconnection.failureReason;

                return;
            }

            connectionIds.insert(interconnection.connectionId);

            for (SchematicIpxactReloadActiveInterface& activeInterface : interconnection.activeInterfaces)
            {
                if (activeInterface.componentRef.isEmpty())
                {
                    activeInterface.failureReason = QStringLiteral("active_interface_missing_component_ref");

                    input->failureReason = activeInterface.failureReason;

                    return;
                }

                if (activeInterface.busRef.isEmpty())
                {
                    activeInterface.failureReason = QStringLiteral("active_interface_missing_bus_ref");

                    input->failureReason = activeInterface.failureReason;

                    return;
                }

                if (!componentIds.contains(activeInterface.componentRef))
                {
                    activeInterface.failureReason = QStringLiteral("active_interface_component_ref_not_found");

                    input->failureReason = activeInterface.failureReason;

                    return;
                }

                activeInterface.valid = true;
            }

            for (SchematicIpxactReloadHierInterface& hierInterface : interconnection.hierInterfaces)
            {
                if (hierInterface.busRef.isEmpty())
                {
                    hierInterface.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                    input->failureReason = hierInterface.failureReason;

                    return;
                }

                hierInterface.valid = true;
            }

            const int activeInterfaceCount = interconnection.activeInterfaces.size();
            const int hierInterfaceCount = interconnection.hierInterfaces.size();

            interconnection.hasTwoActiveInterfaces = activeInterfaceCount == 2 && hierInterfaceCount == 0;
            interconnection.hasActiveHierInterface = activeInterfaceCount == 1 && hierInterfaceCount == 1;

            if (interconnection.hasTwoActiveInterfaces)
            {
                interconnection.endpointTopology = SchematicIpxactReloadInterconnection::EndpointTopologyActiveActive;
            }
            else if (interconnection.hasActiveHierInterface)
            {
                interconnection.endpointTopology = SchematicIpxactReloadInterconnection::EndpointTopologyActiveHierarchical;
            }
            else
            {
                interconnection.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                input->failureReason = interconnection.failureReason;

                return;
            }

            interconnection.reloadable = true;
        }

        if (!input->awmSchematic.found)
        {
            input->failureReason = QStringLiteral("awm_schematic_missing");

            return;
        }

        if (input->awmSchematic.schemaKind != QStringLiteral("awm_schematic_phase6i_minimal_reload"))
        {
            input->awmSchematic.failureReason = QStringLiteral("unsupported_awm_schema_kind");
            input->failureReason = input->awmSchematic.failureReason;

            return;
        }

        QStringList duplicateComponentLayoutIds;

        for (SchematicIpxactReloadComponentLayout& layout : input->awmSchematic.componentLayouts)
        {
            if (!layout.valid)
            {
                input->failureReason = QStringLiteral("invalid_component_layout_coordinate");

                return;
            }

            if (layoutComponentIds.contains(layout.componentInstanceId) && !duplicateComponentLayoutIds.contains(layout.componentInstanceId))
            {
                duplicateComponentLayoutIds.append(layout.componentInstanceId);
            }

            layoutComponentIds.insert(layout.componentInstanceId);
        }

        for (SchematicIpxactReloadTopIoLayout& layout : input->awmSchematic.topIoLayouts)
        {
            if (!layout.valid)
            {
                input->failureReason = QStringLiteral("invalid_top_io_layout_coordinate");
                return;
            }

            topIoBusInterfaceNames.insert(layout.busInterfaceName);
        }

        for (SchematicIpxactReloadInterconnection& interconnection : input->interconnections)
        {
            if (interconnection.endpointTopology != SchematicIpxactReloadInterconnection::EndpointTopologyActiveHierarchical)
            {
                continue;
            }

            const SchematicIpxactReloadHierInterface hierInterface = interconnection.hierInterfaces.first();

            if (!topIoBusInterfaceNames.contains(hierInterface.busRef))
            {
                interconnection.failureReason = QStringLiteral("interconnection_missing_active_interface_pair");

                input->failureReason = interconnection.failureReason;

                return;
            }
        }

        duplicateComponentLayoutIds.sort();

        //qInfo("PHASE9D_PRE_FIX3_RELOAD_COMPONENT_LAYOUT_DUPLICATE_DIAG "
        //      "duplicateComponentLayoutDetected=%s "
        //      "duplicateComponentLayoutIds=%s "
        //      "duplicateLayoutPolicy=lastWins/readOnlyDiagnostic "
        //      "connectionContentChanged=false "
        //      "routePersistence=false",
        //      duplicateComponentLayoutIds.isEmpty() ? "false" : "true",
        //      qPrintable(duplicateComponentLayoutIds.isEmpty()
        //                     ? QStringLiteral("None")
        //                     : duplicateComponentLayoutIds.join(QLatin1Char(','))));

        for (const QString& componentId : componentIds)
        {
            if (!layoutComponentIds.contains(componentId))
            {
                input->failureReason = QStringLiteral("component_layout_missing_for_instance");

                return;
            }
        }

        for (SchematicIpxactReloadRouteHint& routeHint : input->awmSchematic.routeHints)
        {
            if (!routeHint.valid)
            {
                input->failureReason = QStringLiteral("route_hint_invalid");

                return;
            }

            if (!connectionIds.contains(routeHint.connectionId))
            {
                input->failureReason = QStringLiteral("route_hint_invalid");

                routeHint.failureReason = input->failureReason;

                return;
            }
        }

        input->awmSchematic.valid = true;
        input->parseSuccess = true;
        input->reloadInputValid = true;
    }
}
