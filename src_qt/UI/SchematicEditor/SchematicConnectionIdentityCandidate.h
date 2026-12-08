#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/SchematicEditor/SchematicConnectionRecord.h>

namespace AL_UI
{
    struct SchematicConnectionEndpointIdentityCandidate
    {
        QString componentInstanceId;
        QString endpointId;
        QString endpointKind;
        QString ownerBlockType;
        bool isTopIo = false;
        QString endpointInterfacePath;
    };

    struct SchematicConnectionIdentityCandidate
    {
        QString connectionId;
        QString connectionKind;
        SchematicConnectionEndpointIdentityCandidate source;
        SchematicConnectionEndpointIdentityCandidate target;
        QString validationSummary;
    };

    struct SchematicConnectionIdentityCandidateDryRunResult
    {
        QVector<SchematicConnectionIdentityCandidate> candidates;
        QStringList invalidReasons;
        QStringList skippedReasons;
        QString candidateHash;

        int candidateLength = 0;

        bool validationPassed = false;
        bool routeFieldsExcluded = true;
        bool manualRouteFieldsExcluded = true;
        bool candidateFieldsCompleteForD1B = false;

        int candidateCount() const;
        int invalidCount() const;
        int skippedCount() const;
    };

    class SchematicConnectionIdentityCandidateBuilder
    {
    public:
        SchematicConnectionIdentityCandidateDryRunResult build(const QList<SchematicConnectionRecord>& connectionRecords) const;

    private:
        QString connectionKindText(SchematicConnectionRecord::ConnectionKind kind) const;
        QString ownerBlockTypeText(SchematicEndpointIdentity::OwnerBlockType ownerBlockType) const;
        SchematicConnectionEndpointIdentityCandidate endpointCandidate(const SchematicEndpointIdentity& endpoint, const QString& componentInstanceId,const QString& endpointInterfacePath) const;
        QString endpointStableKey(const SchematicConnectionEndpointIdentityCandidate& endpoint) const;
        QString canonicalCandidateText(const QVector<SchematicConnectionIdentityCandidate>& candidates) const;
    };
}

