#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionCreateRequest.h>
#include <UI/SchematicEditor/SchematicConnectionRecord.h>
#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    class SchematicConnectionRegistry
    {
    public:
        struct DuplicateCheckResult
        {
            bool existing;
            bool directionalMatch;
            bool canonicalPairMatch;
            QString sourceKey;
            QString targetKey;
            QString directionalKey;
            QString canonicalPairKey;
            int recordCountBefore;

            DuplicateCheckResult()
                : existing(false)
                , directionalMatch(false)
                , canonicalPairMatch(false)
                , sourceKey()
                , targetKey()
                , directionalKey()
                , canonicalPairKey()
                , recordCountBefore(0)
            {

            }
        };

        SchematicConnectionRegistry();

        bool createRecord(const SchematicConnectionCreateRequest& request, SchematicConnectionRecord* record, QString* failureReason);
        bool createRecordWithPersistedConnectionId(const SchematicConnectionCreateRequest& request, const QString& persistedConnectionId, SchematicConnectionRecord* record, QString* failureReason);
        bool seedIssuerFromPersistedConnectionIds(const QStringList& persistedConnectionIds);
        QString nextConnectionIdPreview() const;
        bool containsDuplicate(const SchematicEndpointIdentity& source, const SchematicEndpointIdentity& target) const;
        DuplicateCheckResult duplicateCheckForRequest(const SchematicConnectionCreateRequest& request) const;
        SchematicConnectionRecord recordById(const QString& connectionId) const;
        bool containsRecord(const QString& connectionId) const;
        bool removeRecordById(const QString& connectionId);
        QList<SchematicConnectionRecord> records() const;
        int recordCount() const;

    private:
        bool validateCreateRequest(const SchematicConnectionCreateRequest& request, SchematicConnectionRecord* record, QString* failureReason) const;
        SchematicConnectionRecord recordByCanonicalPairKey(const QString& canonicalPairKey) const;
        QString issueConnectionId();
        void rebuildDuplicateKeys();
        QString endpointKey(const SchematicEndpointIdentity& endpoint) const;
        QString endpointKey(const SchematicEndpointIdentity& endpoint, const SchematicSelectionTargetRef& ref) const;
        QString pairKey(const SchematicEndpointIdentity& source, const SchematicEndpointIdentity& target) const;
        QString directionalPairKey(const QString& sourceKey, const QString& targetKey) const;
        QString canonicalPairKey(const QString& sourceKey, const QString& targetKey) const;

    private:
        QList<SchematicConnectionRecord> records_;
        QSet<QString> directionalPairKeys_;
        QSet<QString> canonicalPairKeys_;
        int nextOrdinal_;
    };
}



