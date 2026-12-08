#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicAwmWritebackCandidate.h>

#include <algorithm>



namespace AL_UI
{
    bool SchematicAwmWritebackCandidate::isEmpty() const
    {
        return componentSourceInstances.isEmpty() &&
            componentInstanceParameters.isEmpty() &&
            componentLayouts.isEmpty() &&
            topIoLayouts.isEmpty() &&
            connectionIdentities.isEmpty() &&
            awmConnectionDeleteIds.isEmpty() &&
            ipxactInterconnectionDeletes.isEmpty() &&
            componentInstanceDeletes.isEmpty();
    }

    int SchematicAwmWritebackCandidate::componentSourceInstanceCount() const
    {
        return componentSourceInstances.size();
    }

    int SchematicAwmWritebackCandidate::componentLayoutCount() const
    {
        return componentLayouts.size();
    }

    int SchematicAwmWritebackCandidate::topIoLayoutCount() const
    {
        return topIoLayouts.size();
    }

    int SchematicAwmWritebackCandidate::connectionIdentityCount() const
    {
        return connectionIdentities.size();
    }

    int SchematicAwmWritebackCandidate::validConnectionCandidateCount() const
    {
        return connectionIdentities.size();
    }

    QString SchematicAwmWritebackCandidate::candidateXml() const
    {
        QString xml;

        QXmlStreamWriter writer(&xml);
        writer.setAutoFormatting(false);
        writer.writeStartElement(QStringLiteral("awm:schematic-official-writeback-candidate"));

        for (const SchematicAwmComponentSourceInstanceWriteback& source : componentSourceInstances)
        {
            writer.writeStartElement(QStringLiteral("componentSourceInstance"));
            writer.writeAttribute(QStringLiteral("instanceName"), source.instanceName);
            writer.writeAttribute(QStringLiteral("vendor"), source.vendor);
            writer.writeAttribute(QStringLiteral("library"), source.library);
            writer.writeAttribute(QStringLiteral("name"), source.name);
            writer.writeAttribute(QStringLiteral("version"), source.version);

            writer.writeEndElement();
        }

        for (const SchematicAwmComponentInstanceParameterWriteback& parameter : componentInstanceParameters)
        {
            writer.writeStartElement(QStringLiteral("componentInstanceParameter"));
            writer.writeAttribute(QStringLiteral("componentInstanceId"), parameter.componentInstanceId);
            writer.writeAttribute(QStringLiteral("parameterId"), parameter.parameterId);
            writer.writeAttribute(QStringLiteral("value"), parameter.value);

            writer.writeEndElement();
        }

        for (const SchematicAwmComponentLayoutWriteback& layout : componentLayouts)
        {
            writer.writeStartElement(QStringLiteral("componentLayout"));
            writer.writeAttribute(QStringLiteral("componentInstanceId"), layout.componentInstanceId);
            writer.writeAttribute(QStringLiteral("x"), QString::number(layout.position.x()));
            writer.writeAttribute(QStringLiteral("y"), QString::number(layout.position.y()));

            writer.writeEndElement();
        }

        for (const SchematicAwmTopIoLayoutWriteback& layout : topIoLayouts)
        {
            writer.writeStartElement(QStringLiteral("topIoLayout"));
            writer.writeAttribute(QStringLiteral("ownerDesignId"), layout.ownerDesignId);
            writer.writeAttribute(QStringLiteral("busInterfaceName"), layout.busInterfaceName);
            writer.writeAttribute(QStringLiteral("x"), QString::number(layout.position.x()));
            writer.writeAttribute(QStringLiteral("y"), QString::number(layout.position.y()));

            writer.writeEndElement();
        }

        for (const SchematicConnectionIdentityCandidate& connection : connectionIdentities)
        {
            writer.writeStartElement(QStringLiteral("connection"));
            writer.writeAttribute(QStringLiteral("connectionId"), connection.connectionId);
            writer.writeAttribute(QStringLiteral("connectionKind"), connection.connectionKind);
            writer.writeAttribute(QStringLiteral("sourceComponentInstanceId"), connection.source.componentInstanceId);
            writer.writeAttribute(QStringLiteral("sourceEndpointId"), connection.source.endpointId);
            writer.writeAttribute(QStringLiteral("sourceEndpointKind"), connection.source.endpointKind);
            writer.writeAttribute(QStringLiteral("sourceOwnerBlockType"), connection.source.ownerBlockType);
            writer.writeAttribute(QStringLiteral("sourceIsTopIo"), connection.source.isTopIo ? QStringLiteral("true") : QStringLiteral("false"));
            writer.writeAttribute(QStringLiteral("sourceEndpointInterfacePath"), connection.source.endpointInterfacePath);
            writer.writeAttribute(QStringLiteral("targetComponentInstanceId"), connection.target.componentInstanceId);
            writer.writeAttribute(QStringLiteral("targetEndpointId"), connection.target.endpointId);
            writer.writeAttribute(QStringLiteral("targetEndpointKind"), connection.target.endpointKind);
            writer.writeAttribute(QStringLiteral("targetOwnerBlockType"), connection.target.ownerBlockType);
            writer.writeAttribute(QStringLiteral("targetIsTopIo"), connection.target.isTopIo ? QStringLiteral("true") : QStringLiteral("false"));
            writer.writeAttribute(QStringLiteral("targetEndpointInterfacePath"), connection.target.endpointInterfacePath);

            writer.writeEndElement();
        }

        for (const QString& deleteId : awmConnectionDeleteIds)
        {
            writer.writeStartElement(QStringLiteral("connectionDelete"));
            writer.writeAttribute(QStringLiteral("connectionId"), deleteId);

            writer.writeEndElement();
        }

        for (const SchematicIpxactInterconnectionDeleteWriteback& ipxactDelete : ipxactInterconnectionDeletes)
        {
            writer.writeStartElement(QStringLiteral("ipxactInterconnectionDelete"));
            writer.writeAttribute(QStringLiteral("connectionId"), ipxactDelete.connectionId);
            writer.writeAttribute(QStringLiteral("classification"), ipxactDelete.classification);
            writer.writeAttribute(QStringLiteral("interconnectionName"), ipxactDelete.interconnectionName);
            writer.writeAttribute(QStringLiteral("matchedInterconnectionIdOrName"), ipxactDelete.matchedInterconnectionIdOrName);
            writer.writeAttribute(QStringLiteral("expectedEndpointPairKey"), ipxactDelete.expectedEndpointPairKey);
            writer.writeAttribute(QStringLiteral("sourceComponentInstanceId"), ipxactDelete.sourceComponentInstanceId);
            writer.writeAttribute(QStringLiteral("sourceEndpointId"), ipxactDelete.sourceEndpointId);
            writer.writeAttribute(QStringLiteral("sourceOwnerBlockType"), ipxactDelete.sourceOwnerBlockType);
            writer.writeAttribute(QStringLiteral("targetComponentInstanceId"), ipxactDelete.targetComponentInstanceId);
            writer.writeAttribute(QStringLiteral("targetEndpointId"), ipxactDelete.targetEndpointId);
            writer.writeAttribute(QStringLiteral("targetOwnerBlockType"), ipxactDelete.targetOwnerBlockType);
            writer.writeAttribute(QStringLiteral("exactMatchCount"), QString::number(ipxactDelete.exactMatchCount));
            writer.writeAttribute(QStringLiteral("awmConnectionRemovalRequired"), ipxactDelete.awmConnectionRemovalRequired ? QStringLiteral("true") : QStringLiteral("false"));
            writer.writeAttribute(QStringLiteral("ipxactInterconnectionRemovalRequired"), ipxactDelete.ipxactInterconnectionRemovalRequired ? QStringLiteral("true") : QStringLiteral("false"));

            writer.writeEndElement();
        }

        for (const SchematicIpxactComponentInstanceDeleteWriteback& componentDelete :
            componentInstanceDeletes)
        {
            writer.writeStartElement(QStringLiteral("ipxactComponentInstanceDelete"));
            writer.writeAttribute(QStringLiteral("componentInstanceId"), componentDelete.componentInstanceId);
            writer.writeAttribute(QStringLiteral("componentRefVendor"), componentDelete.componentRefVendor);
            writer.writeAttribute(QStringLiteral("componentRefLibrary"), componentDelete.componentRefLibrary);
            writer.writeAttribute(QStringLiteral("componentRefName"), componentDelete.componentRefName);
            writer.writeAttribute(QStringLiteral("componentRefVersion"), componentDelete.componentRefVersion);
            writer.writeAttribute(QStringLiteral("exactMatchCount"), QString::number(componentDelete.exactMatchCount));
            writer.writeAttribute(QStringLiteral("dependentConnectionIds"), componentDelete.dependentConnectionIds.join(QLatin1Char(',')));
            writer.writeAttribute(QStringLiteral("dependentWireDeleteCount"), QString::number(componentDelete.dependentWireDeleteCount));
            
            writer.writeAttribute(QStringLiteral("componentLayoutRemovalRequired"),
                componentDelete.componentLayoutRemovalRequired
                ? QStringLiteral("true")
                : QStringLiteral("false"));

            writer.writeAttribute(QStringLiteral("componentInstanceRemovalRequired"),
                componentDelete.componentInstanceRemovalRequired
                ? QStringLiteral("true")
                : QStringLiteral("false"));
            
            writer.writeAttribute(QStringLiteral("allOrNothing"),
                componentDelete.allOrNothing
                ? QStringLiteral("true")
                : QStringLiteral("false"));
            
            writer.writeEndElement();
        }

        writer.writeEndElement();

        return xml;
    }

    QString SchematicAwmWritebackCandidate::candidateHash() const
    {
        if (isEmpty())
        {
            return QStringLiteral("null");
        }

        return QString::fromLatin1(QCryptographicHash::hash(candidateXml().toUtf8(), QCryptographicHash::Sha256).toHex());
    }

    int SchematicAwmWritebackCandidate::candidateLength() const
    {
        return isEmpty() ? 0 : candidateXml().size();
    }

    void SchematicAwmWritebackCandidate::sortDeterministically()
    {
        const int rawComponentLayoutCount = componentLayouts.size();

        QMap<QString, SchematicAwmComponentLayoutWriteback> componentLayoutsById;

        QStringList duplicateComponentLayoutIds;

        for (const SchematicAwmComponentLayoutWriteback& layout : componentLayouts)
        {
            const QString componentInstanceId = layout.componentInstanceId.trimmed();

            if (componentInstanceId.isEmpty())
            {
                continue;
            }
            if (componentLayoutsById.contains(componentInstanceId) && !duplicateComponentLayoutIds.contains(componentInstanceId))
            {
                duplicateComponentLayoutIds.append(componentInstanceId);
            }

            SchematicAwmComponentLayoutWriteback normalized = layout;
            normalized.componentInstanceId = componentInstanceId;

            componentLayoutsById.insert(componentInstanceId, normalized);
        }

        componentLayouts = componentLayoutsById.values().toVector();

        duplicateComponentLayoutIds.sort();

        //qInfo("PHASE9D_PRE_FIX3_COMPONENT_LAYOUT_UNIQUENESS_CANDIDATE "
        //    "componentLayoutCandidateRawCount=%d "
        //    "componentLayoutCandidateUniqueCount=%d "
        //    "duplicateComponentLayoutIds=%s "
        //    "componentLayoutDedupApplied=true "
        //    "componentLayoutDuplicatePreventionKey=componentInstanceId "
        //    "connectionContentChanged=false "
        //    "routePersistence=false",
        //    rawComponentLayoutCount,
        //    componentLayouts.size(),
        //    qPrintable(duplicateComponentLayoutIds.isEmpty()
        //        ? QStringLiteral("None")
        //        : duplicateComponentLayoutIds.join(QLatin1Char(','))));

        std::sort(
            componentSourceInstances.begin(),
            componentSourceInstances.end(),
            [](const SchematicAwmComponentSourceInstanceWriteback& lhs, const SchematicAwmComponentSourceInstanceWriteback& rhs)
            {
                return lhs.instanceName < rhs.instanceName;
            });

        auto sourceLast = std::unique(
            componentSourceInstances.begin(),
            componentSourceInstances.end(),
            [](const SchematicAwmComponentSourceInstanceWriteback& lhs, const SchematicAwmComponentSourceInstanceWriteback& rhs)
            {
                return lhs.instanceName == rhs.instanceName;
            });

        componentSourceInstances.erase(sourceLast, componentSourceInstances.end());

        std::sort(
            componentInstanceParameters.begin(),
            componentInstanceParameters.end(),
            [](const SchematicAwmComponentInstanceParameterWriteback& lhs, const SchematicAwmComponentInstanceParameterWriteback& rhs)
            {
                const int instanceCompare =
                    QString::compare(
                        lhs.componentInstanceId,
                        rhs.componentInstanceId,
                        Qt::CaseInsensitive);

                if (instanceCompare != 0)
                {
                    return instanceCompare < 0;
                }

                return QString::compare(lhs.parameterId, rhs.parameterId, Qt::CaseInsensitive) < 0;
            });

        auto parameterLast = std::unique(
            componentInstanceParameters.begin(),
            componentInstanceParameters.end(),
            [](const SchematicAwmComponentInstanceParameterWriteback& lhs, const SchematicAwmComponentInstanceParameterWriteback& rhs)
            {
                return lhs.componentInstanceId.compare(
                    rhs.componentInstanceId,
                    Qt::CaseInsensitive) == 0 &&
                    lhs.parameterId.compare(rhs.parameterId, Qt::CaseInsensitive) == 0;
            });

        componentInstanceParameters.erase(parameterLast, componentInstanceParameters.end());

        std::sort(
            topIoLayouts.begin(),
            topIoLayouts.end(),
            [](const SchematicAwmTopIoLayoutWriteback& lhs, const SchematicAwmTopIoLayoutWriteback& rhs)
            {
                if (lhs.ownerDesignId == rhs.ownerDesignId)
                {
                    return lhs.busInterfaceName < rhs.busInterfaceName;
                }
            
                return lhs.ownerDesignId < rhs.ownerDesignId;
            });

        auto topIoLast = std::unique(
            topIoLayouts.begin(),
            topIoLayouts.end(),
            [](const SchematicAwmTopIoLayoutWriteback& lhs, const SchematicAwmTopIoLayoutWriteback& rhs)
            {
                return lhs.ownerDesignId == rhs.ownerDesignId &&
                    lhs.busInterfaceName == rhs.busInterfaceName &&
                    lhs.position == rhs.position;
            });

        topIoLayouts.erase(topIoLast, topIoLayouts.end());

        std::sort(
            connectionIdentities.begin(),
            connectionIdentities.end(),
            [](const SchematicConnectionIdentityCandidate& lhs, const SchematicConnectionIdentityCandidate& rhs)
            {
                return lhs.connectionId < rhs.connectionId;
            });

        auto connectionLast = std::unique(
            connectionIdentities.begin(),
            connectionIdentities.end(),
            [](const SchematicConnectionIdentityCandidate& lhs, const SchematicConnectionIdentityCandidate& rhs)
            {
                return lhs.connectionId == rhs.connectionId;
            });

        connectionIdentities.erase(connectionLast, connectionIdentities.end());

        awmConnectionDeleteIds.removeAll(QString());
        awmConnectionDeleteIds.removeDuplicates();
        awmConnectionDeleteIds.sort();

        std::sort(
            ipxactInterconnectionDeletes.begin(),
            ipxactInterconnectionDeletes.end(),
            [](const SchematicIpxactInterconnectionDeleteWriteback& lhs, const SchematicIpxactInterconnectionDeleteWriteback& rhs)
            {
                if (lhs.connectionId == rhs.connectionId)
                {
                    return lhs.interconnectionName < rhs.interconnectionName;
                }

                return lhs.connectionId < rhs.connectionId;
            });

        auto ipxactDeleteLast = std::unique(
            ipxactInterconnectionDeletes.begin(),
            ipxactInterconnectionDeletes.end(),
            [](const SchematicIpxactInterconnectionDeleteWriteback& lhs, const SchematicIpxactInterconnectionDeleteWriteback& rhs)
            {
                return lhs.connectionId == rhs.connectionId && lhs.interconnectionName == rhs.interconnectionName;
            });

        ipxactInterconnectionDeletes.erase(ipxactDeleteLast, ipxactInterconnectionDeletes.end());

        for (SchematicIpxactComponentInstanceDeleteWriteback& componentDelete : componentInstanceDeletes)
        {
            componentDelete.componentInstanceId = componentDelete.componentInstanceId.trimmed();
            componentDelete.dependentConnectionIds.removeAll(QString());
            componentDelete.dependentConnectionIds.removeDuplicates();
            componentDelete.dependentConnectionIds.sort();
        }

        std::sort(
            componentInstanceDeletes.begin(),
            componentInstanceDeletes.end(),
            [](const SchematicIpxactComponentInstanceDeleteWriteback& lhs, const SchematicIpxactComponentInstanceDeleteWriteback& rhs)
            {
                return lhs.componentInstanceId < rhs.componentInstanceId;
            });
        
        auto componentDeleteLast = std::unique(
            componentInstanceDeletes.begin(),
            componentInstanceDeletes.end(),
            [](const SchematicIpxactComponentInstanceDeleteWriteback& lhs, const SchematicIpxactComponentInstanceDeleteWriteback& rhs)
            {
                return lhs.componentInstanceId == rhs.componentInstanceId;
            });

        componentInstanceDeletes.erase(componentDeleteLast, componentInstanceDeletes.end());
    }
}
