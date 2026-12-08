#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionRegistry.h>



namespace AL_UI
{
    SchematicConnectionRegistry::SchematicConnectionRegistry()
        : records_()
        , directionalPairKeys_()
        , canonicalPairKeys_()
        , nextOrdinal_(1)
    {

    }

    bool SchematicConnectionRegistry::createRecord(const SchematicConnectionCreateRequest& request, SchematicConnectionRecord* record, QString* failureReason)
    {
        if (!validateCreateRequest(request, record, failureReason))
        {
            return false;
        }

        const DuplicateCheckResult duplicateCheck = duplicateCheckForRequest(request);

        //qInfo() << "DUPLICATE_GUARD_CHECK"
        //    << "source=" << duplicateCheck.sourceKey
        //    << "target=" << duplicateCheck.targetKey
        //    << "directionalKey=" << duplicateCheck.directionalKey
        //    << "canonicalPairKey=" << duplicateCheck.canonicalPairKey
        //    << "existing=" << duplicateCheck.existing
        //    << "recordCountBefore=" << duplicateCheck.recordCountBefore;

        if (duplicateCheck.existing)
        {
            //qInfo() << "DUPLICATE_GUARD_HIT"
            //    << "reason=duplicate-connection"
            //    << "directionalMatch=" << duplicateCheck.directionalMatch
            //    << "canonicalPairMatch=" << duplicateCheck.canonicalPairMatch
            //    << "recordCountBefore=" << duplicateCheck.recordCountBefore
            //    << "recordCountAfter=" << recordCount();

            //qInfo() << "DUPLICATE_GUARD_PROOF"
            //    << "connectionCreated=false"
            //    << "recordCreated=false"
            //    << "graphEdgeCreated=false"
            //    << "wireCreated=false"
            //    << "recordCountUnchanged=" << (duplicateCheck.recordCountBefore == recordCount());

            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("duplicate-connection");
            }

            return false;
        }

        SchematicConnectionRecord createdRecord;
        createdRecord.connectionId = issueConnectionId();
        createdRecord.sourceEndpoint = request.sourceEndpoint;
        createdRecord.targetEndpoint = request.targetEndpoint;
        createdRecord.connectionKind = SchematicConnectionRecord::BusInterfaceConnection;
        createdRecord.validationSnapshot = QStringLiteral("PASS");
        createdRecord.sourceComponentInstanceId = request.sourceComponentInstanceId;
        createdRecord.targetComponentInstanceId = request.targetComponentInstanceId;
        createdRecord.sourceInterfacePath = request.sourceInterfacePath.trimmed();
        createdRecord.targetInterfacePath = request.targetInterfacePath.trimmed();
        createdRecord.created = true;
        createdRecord.debugLabel = QStringLiteral("%1->%2").arg(duplicateCheck.sourceKey, duplicateCheck.targetKey);

        records_.append(createdRecord);

        directionalPairKeys_.insert(duplicateCheck.directionalKey);
        canonicalPairKeys_.insert(duplicateCheck.canonicalPairKey);

        *record = createdRecord;

        return true;
    }

    bool SchematicConnectionRegistry::createRecordWithPersistedConnectionId(
        const SchematicConnectionCreateRequest& request,
        const QString& persistedConnectionId,
        SchematicConnectionRecord* record,
        QString* failureReason)
    {
        if (!validateCreateRequest(request, record, failureReason))
        {
            return false;
        }

        const QString normalizedConnectionId = persistedConnectionId.trimmed();

        if (normalizedConnectionId.isEmpty())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("persisted-connection-id-empty");
            }

            return false;
        }

        const DuplicateCheckResult duplicateCheck = duplicateCheckForRequest(request);

        const SchematicConnectionRecord existingById = recordById(normalizedConnectionId);
        const SchematicConnectionRecord existingByPair = recordByCanonicalPairKey(duplicateCheck.canonicalPairKey);

        if (!existingById.connectionId.isEmpty() && existingById.connectionId != existingByPair.connectionId && !existingByPair.connectionId.isEmpty())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("persisted-id-and-endpoint-pair-conflict");
            }

            return false;
        }

        if (!existingByPair.connectionId.isEmpty() && existingByPair.connectionId == normalizedConnectionId)
        {
            *record = existingByPair;

            return true;
        }

        if (!existingById.connectionId.isEmpty())
        {
            const QString existingSourceKey = endpointKey(existingById.sourceEndpoint, request.sourceRef);
            const QString existingTargetKey = endpointKey(existingById.targetEndpoint, request.targetRef);
            const QString existingCanonicalPairKey = canonicalPairKey(existingSourceKey, existingTargetKey);

            if (existingCanonicalPairKey == duplicateCheck.canonicalPairKey)
            {
                *record = existingById;

                return true;
            }

            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("persisted-connection-id-conflict");
            }

            return false;
        }

        if (!existingByPair.connectionId.isEmpty())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("endpoint-pair-existing-different-connection-id");
            }

            return false;
        }

        SchematicConnectionRecord createdRecord;
        createdRecord.connectionId = normalizedConnectionId;
        createdRecord.sourceEndpoint = request.sourceEndpoint;
        createdRecord.targetEndpoint = request.targetEndpoint;
        createdRecord.connectionKind = SchematicConnectionRecord::BusInterfaceConnection;
        createdRecord.validationSnapshot = QStringLiteral("PASS");
        createdRecord.sourceComponentInstanceId = request.sourceComponentInstanceId;
        createdRecord.targetComponentInstanceId = request.targetComponentInstanceId;
        createdRecord.sourceInterfacePath = request.sourceInterfacePath.trimmed();
        createdRecord.targetInterfacePath = request.targetInterfacePath.trimmed();
        createdRecord.created = true;
        createdRecord.debugLabel = QStringLiteral("%1->%2").arg(duplicateCheck.sourceKey, duplicateCheck.targetKey);

        records_.append(createdRecord);

        directionalPairKeys_.insert(duplicateCheck.directionalKey);
        canonicalPairKeys_.insert(duplicateCheck.canonicalPairKey);

        *record = createdRecord;

        return true;
    }

    bool SchematicConnectionRegistry::seedIssuerFromPersistedConnectionIds(const QStringList& persistedConnectionIds)
    {
        int maxPersistedOrdinal = 0;

        const QRegularExpression persistedIdPattern(QStringLiteral("^conn_(\\d+)$"));

        for (const QString& connectionId : persistedConnectionIds)
        {
            const QRegularExpressionMatch match = persistedIdPattern.match(connectionId.trimmed());

            if (match.hasMatch())
            {
                maxPersistedOrdinal = qMax(maxPersistedOrdinal, match.captured(1).toInt());
            }
        }

        if (maxPersistedOrdinal + 1 > nextOrdinal_)
        {
            nextOrdinal_ = maxPersistedOrdinal + 1;

            return true;
        }

        return false;
    }

    QString SchematicConnectionRegistry::nextConnectionIdPreview() const
    {
        return QStringLiteral("conn_%1").arg(nextOrdinal_, 4, 10, QChar('0'));
    }

    bool SchematicConnectionRegistry::containsDuplicate(const SchematicEndpointIdentity& source, const SchematicEndpointIdentity& target) const
    {
        const QString sourceKey = endpointKey(source);
        const QString targetKey = endpointKey(target);

        return directionalPairKeys_.contains(directionalPairKey(sourceKey, targetKey)) || canonicalPairKeys_.contains(canonicalPairKey(sourceKey, targetKey));
    }

    SchematicConnectionRegistry::DuplicateCheckResult SchematicConnectionRegistry::duplicateCheckForRequest(const SchematicConnectionCreateRequest& request) const
    {
        DuplicateCheckResult result;
        result.sourceKey = endpointKey(request.sourceEndpoint, request.sourceRef);
        result.targetKey = endpointKey(request.targetEndpoint, request.targetRef);
        result.directionalKey = directionalPairKey(result.sourceKey, result.targetKey);
        result.canonicalPairKey = canonicalPairKey(result.sourceKey, result.targetKey);
        result.directionalMatch = directionalPairKeys_.contains(result.directionalKey);
        result.canonicalPairMatch = canonicalPairKeys_.contains(result.canonicalPairKey);
        result.existing = result.directionalMatch || result.canonicalPairMatch;
        result.recordCountBefore = recordCount();

        return result;
    }

    SchematicConnectionRecord SchematicConnectionRegistry::recordById(const QString& connectionId) const
    {
        for (const SchematicConnectionRecord& record : records_)
        {
            if (record.connectionId == connectionId)
            {
                return record;
            }
        }

        return SchematicConnectionRecord();
    }

    bool SchematicConnectionRegistry::containsRecord(const QString& connectionId) const
    {
        return !recordById(connectionId).connectionId.isEmpty();
    }

    bool SchematicConnectionRegistry::removeRecordById(const QString& connectionId)
    {
        for (int index = 0; index < records_.size(); ++index)
        {
            if (records_.at(index).connectionId == connectionId)
            {
                records_.removeAt(index);

                rebuildDuplicateKeys();

                return true;
            }
        }
        return false;
    }

    QList<SchematicConnectionRecord> SchematicConnectionRegistry::records() const
    {
        return records_;
    }

    int SchematicConnectionRegistry::recordCount() const
    {
        return records_.size();
    }

    QString SchematicConnectionRegistry::issueConnectionId()
    {
        QString issuedConnectionId;

        do
        {
            issuedConnectionId = QStringLiteral("conn_%1").arg(nextOrdinal_++, 4, 10, QChar('0'));
        } while (containsRecord(issuedConnectionId));

        return issuedConnectionId;
    }

    void SchematicConnectionRegistry::rebuildDuplicateKeys()
    {
        directionalPairKeys_.clear();
        canonicalPairKeys_.clear();

        for (const SchematicConnectionRecord& record : records_)
        {
            QString sourceKey = endpointKey(record.sourceEndpoint);
            QString targetKey = endpointKey(record.targetEndpoint);

            const QStringList debugParts = record.debugLabel.split(QStringLiteral("->"));

            if (debugParts.size() == 2 && !debugParts.at(0).trimmed().isEmpty() && !debugParts.at(1).trimmed().isEmpty())
            {
                sourceKey = debugParts.at(0);
                targetKey = debugParts.at(1);
            }

            directionalPairKeys_.insert(directionalPairKey(sourceKey, targetKey));
            canonicalPairKeys_.insert(canonicalPairKey(sourceKey, targetKey));
        }
    }

    QString SchematicConnectionRegistry::endpointKey(const SchematicEndpointIdentity& endpoint) const
    {
        return QStringLiteral("%1/%2").arg(endpoint.ownerBlockId(), endpoint.portId());
    }

    QString SchematicConnectionRegistry::endpointKey(const SchematicEndpointIdentity& endpoint, const SchematicSelectionTargetRef& ref) const
    {
        if (ref.isValid() && !ref.interfacePath().trimmed().isEmpty())
        {
            return QStringLiteral("%1::%2::%3").arg(endpoint.ownerBlockId(), endpoint.portId(), ref.interfacePath().trimmed());
        }

        return endpointKey(endpoint);
    }

    QString SchematicConnectionRegistry::pairKey(const SchematicEndpointIdentity& source, const SchematicEndpointIdentity& target) const
    {
        return directionalPairKey(endpointKey(source), endpointKey(target));
    }

    QString SchematicConnectionRegistry::directionalPairKey(const QString& sourceKey, const QString& targetKey) const
    {
        return sourceKey + QStringLiteral("->") + targetKey;
    }

    QString SchematicConnectionRegistry::canonicalPairKey(const QString& sourceKey, const QString& targetKey) const
    {
        if (sourceKey <= targetKey)
        {
            return sourceKey + QStringLiteral("<->") + targetKey;
        }

        return targetKey + QStringLiteral("<->") + sourceKey;
    }

    bool SchematicConnectionRegistry::validateCreateRequest(const SchematicConnectionCreateRequest& request, SchematicConnectionRecord* record, QString* failureReason) const
    {
        if (record == nullptr)
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("record-output-missing");
            }

            return false;
        }

        if (request.validationStatus != SchematicConnectionCreateRequest::ValidationPass)
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("validation-status-not-pass");
            }

            return false;
        }

        if (!request.sourceEndpoint.isComplete())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("source-incomplete");
            }

            return false;
        }

        if (!request.targetEndpoint.isComplete())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("target-incomplete");
            }

            return false;
        }

        if (request.sourceEndpoint.isSameEndpointAs(request.targetEndpoint))
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("same-endpoint");
            }

            return false;
        }

        return true;
    }

    SchematicConnectionRecord SchematicConnectionRegistry::recordByCanonicalPairKey(const QString& requestedCanonicalPairKey) const
    {
        for (const SchematicConnectionRecord& record : records_)
        {
            QString sourceKey = endpointKey(record.sourceEndpoint);
            QString targetKey = endpointKey(record.targetEndpoint);

            const QStringList debugParts = record.debugLabel.split(QStringLiteral("->"));

            if (debugParts.size() == 2 && !debugParts.at(0).trimmed().isEmpty() && !debugParts.at(1).trimmed().isEmpty())
            {
                sourceKey = debugParts.at(0);
                targetKey = debugParts.at(1);
            }

            if (canonicalPairKey(sourceKey, targetKey) == requestedCanonicalPairKey)
            {
                return record;
            }
        }

        return SchematicConnectionRecord();
    }
}
