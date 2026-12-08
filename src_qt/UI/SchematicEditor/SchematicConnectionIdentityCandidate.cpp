#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionIdentityCandidate.h>

#include <algorithm>



namespace AL_UI
{
    int SchematicConnectionIdentityCandidateDryRunResult::candidateCount() const
    {
        return candidates.size();
    }

    int SchematicConnectionIdentityCandidateDryRunResult::invalidCount() const
    {
        return invalidReasons.size();
    }

    int SchematicConnectionIdentityCandidateDryRunResult::skippedCount() const
    {
        return skippedReasons.size();
    }

    SchematicConnectionIdentityCandidateDryRunResult SchematicConnectionIdentityCandidateBuilder::build(const QList<SchematicConnectionRecord>& connectionRecords) const
    {
        SchematicConnectionIdentityCandidateDryRunResult result;

        QSet<QString> connectionIds;

        for (const SchematicConnectionRecord& record : connectionRecords)
        {
            const QString connectionId = record.connectionId.trimmed();

            if (record.connectionKind == SchematicConnectionRecord::AdHocConnectionDeferred)
            {
                result.skippedReasons.append(QStringLiteral("%1:adhoc-connection-deferred").arg(connectionId.isEmpty() ? QStringLiteral("<empty>") : connectionId));

                continue;
            }

            QStringList failures;

            if (connectionId.isEmpty())
            {
                failures.append(QStringLiteral("connectionId-empty"));
            }
            else if (connectionIds.contains(connectionId))
            {
                failures.append(QStringLiteral("connectionId-duplicate"));
            }

            if (record.connectionKind != SchematicConnectionRecord::BusInterfaceConnection)
            {
                failures.append(QStringLiteral("connectionKind-not-busInterface"));
            }

            const SchematicConnectionEndpointIdentityCandidate source = endpointCandidate(record.sourceEndpoint, record.sourceComponentInstanceId, record.sourceInterfacePath);
            const SchematicConnectionEndpointIdentityCandidate target = endpointCandidate(record.targetEndpoint, record.targetComponentInstanceId, record.targetInterfacePath);

            if (source.componentInstanceId.isEmpty())
            {
                failures.append(QStringLiteral("sourceComponentInstanceId-empty"));
            }

            if (target.componentInstanceId.isEmpty())
            {
                failures.append(QStringLiteral("targetComponentInstanceId-empty"));
            }

            if (source.endpointId.isEmpty())
            {
                failures.append(QStringLiteral("sourceEndpointId-empty"));
            }

            if (target.endpointId.isEmpty())
            {
                failures.append(QStringLiteral("targetEndpointId-empty"));
            }

            if (source.endpointInterfacePath.isEmpty())
            {
                failures.append(QStringLiteral("sourceEndpointInterfacePath-empty"));
            }

            if (target.endpointInterfacePath.isEmpty())
            {
                failures.append(QStringLiteral("targetEndpointInterfacePath-empty"));
            }

            if (source.ownerBlockType != QStringLiteral("component") && source.ownerBlockType != QStringLiteral("topIo"))
            {
                failures.append(QStringLiteral("sourceOwnerBlockType-invalid"));
            }

            if (target.ownerBlockType != QStringLiteral("component") && target.ownerBlockType != QStringLiteral("topIo"))
            {
                failures.append(QStringLiteral("targetOwnerBlockType-invalid"));
            }

            if ((source.ownerBlockType == QStringLiteral("topIo")) != source.isTopIo)
            {
                failures.append(QStringLiteral("sourceIsTopIo-inconsistent"));
            }

            if ((target.ownerBlockType == QStringLiteral("topIo")) != target.isTopIo)
            {
                failures.append(QStringLiteral("targetIsTopIo-inconsistent"));
            }

            if (record.sourceEndpoint.isSameEndpointAs(record.targetEndpoint))
            {
                failures.append(QStringLiteral("same-endpoint"));
            }

            if (!failures.isEmpty())
            {
                result.invalidReasons.append(QStringLiteral("%1:%2")
                    .arg(connectionId.isEmpty() ? QStringLiteral("<empty>") : connectionId,
                        failures.join(QStringLiteral(","))));

                continue;
            }

            connectionIds.insert(connectionId);

            SchematicConnectionIdentityCandidate candidate;
            candidate.connectionId = connectionId;
            candidate.connectionKind = connectionKindText(record.connectionKind);
            candidate.source = source;
            candidate.target = target;
            candidate.validationSummary = record.validationSnapshot.trimmed();

            result.candidates.append(candidate);
        }

        std::sort(
            result.candidates.begin(),
            result.candidates.end(),
            [](const SchematicConnectionIdentityCandidate& lhs, const SchematicConnectionIdentityCandidate& rhs)
            {
                return lhs.connectionId < rhs.connectionId;
            });

        result.invalidReasons.removeDuplicates();
        result.invalidReasons.sort();
        result.skippedReasons.removeDuplicates();
        result.skippedReasons.sort();

        const QString candidateText = canonicalCandidateText(result.candidates);

        result.candidateLength = candidateText.size();

        result.candidateHash =
            candidateText.isEmpty()
            ? QStringLiteral("null")
            : QString::fromLatin1(QCryptographicHash::hash(candidateText.toUtf8(), QCryptographicHash::Sha256).toHex());

        result.candidateFieldsCompleteForD1B =
            result.invalidReasons.isEmpty() &&
            result.routeFieldsExcluded &&
            result.manualRouteFieldsExcluded;

        result.validationPassed = result.candidateFieldsCompleteForD1B;

        return result;
    }

    QString SchematicConnectionIdentityCandidateBuilder::connectionKindText(SchematicConnectionRecord::ConnectionKind kind) const
    {
        switch (kind)
        {
        case SchematicConnectionRecord::BusInterfaceConnection:
            return QStringLiteral("busInterface");
        case SchematicConnectionRecord::AdHocConnectionDeferred:
            return QStringLiteral("adHocConnectionDeferred");
        default:
            return QStringLiteral("unknown");
        }
    }

    QString SchematicConnectionIdentityCandidateBuilder::ownerBlockTypeText(SchematicEndpointIdentity::OwnerBlockType ownerBlockType) const
    {
        switch (ownerBlockType)
        {
        case SchematicEndpointIdentity::OwnerBlockComponent:
            return QStringLiteral("component");
        case SchematicEndpointIdentity::OwnerBlockTopIo:
            return QStringLiteral("topIo");
        case SchematicEndpointIdentity::OwnerBlockUnknown:
        default:
            return QStringLiteral("unknown");
        }
    }

    SchematicConnectionEndpointIdentityCandidate SchematicConnectionIdentityCandidateBuilder::endpointCandidate(
        const SchematicEndpointIdentity& endpoint,
        const QString& componentInstanceId,
        const QString& endpointInterfacePath) const
    {
        SchematicConnectionEndpointIdentityCandidate candidate;
        candidate.componentInstanceId = componentInstanceId.trimmed();

        if (candidate.componentInstanceId.isEmpty())
        {
            candidate.componentInstanceId = endpoint.ownerBlockId().trimmed();
        }

        candidate.endpointId = endpoint.portId().trimmed();
        candidate.endpointKind = QStringLiteral("busInterface");
        candidate.ownerBlockType = ownerBlockTypeText(endpoint.ownerBlockType());
        candidate.isTopIo = endpoint.isTopIo();
        candidate.endpointInterfacePath = endpointInterfacePath.trimmed();

        return candidate;
    }

    QString SchematicConnectionIdentityCandidateBuilder::endpointStableKey(const SchematicConnectionEndpointIdentityCandidate& endpoint) const
    {
        return QStringLiteral("%1/%2/%3/%4/%5/%6")
            .arg(endpoint.componentInstanceId,
                endpoint.endpointId,
                endpoint.endpointKind,
                endpoint.ownerBlockType,
                endpoint.isTopIo ? QStringLiteral("true") : QStringLiteral("false"),
                endpoint.endpointInterfacePath);
    }

    QString SchematicConnectionIdentityCandidateBuilder::canonicalCandidateText(const QVector<SchematicConnectionIdentityCandidate>& candidates) const
    {
        QStringList lines;

        for (const SchematicConnectionIdentityCandidate& candidate : candidates)
        {
            lines.append(QStringLiteral("%1|%2|%3|%4|%5")
                .arg(candidate.connectionId,
                    candidate.connectionKind,
                    endpointStableKey(candidate.source),
                    endpointStableKey(candidate.target),
                    candidate.validationSummary));
        }

        return lines.join(QStringLiteral("\n"));
    }
}
