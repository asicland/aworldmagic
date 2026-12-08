#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/graphicsItems/RouteConnRefIdentityResolver.h>

#include <UI/SchematicEditor/SchematicAwmWritebackCandidate.h>



namespace AL_UI
{
    struct SchematicIpxactControlledWritebackResult
    {
        bool success = false;
        bool candidateValidationPassed = false;
        bool targetValidationPassed = false;
        bool xmlGenerationPassed = false;
        bool backupCreated = false;
        bool backupVerificationPassed = false;
        bool tempWriteCreated = false;
        bool tempValidationPassed = false;
        bool controlledReplaceExecuted = false;
        bool postWriteVerificationPassed = false;
        bool successClaimAllowed = false;
        bool backupPreserved = false;
        bool manualRecoveryAvailable = false;
        bool duplicateAwmSchematicDetected = false;
        bool sourceXmlMutation = false;
        bool officialWritebackApplied = false;
        bool atomicReplace = false;
        bool activeTargetXmlAudited = false;
        bool activeTargetPathCanonical = false;
        bool backupTempArtifactTargetRejected = false;
        bool awmSchematicFound = false;
        int awmConnectionsBlockCount = 0;
        bool awmConnectionsBlockCountValid = false;
        bool allowedAttributeWhitelistEnforced = false;
        QString unexpectedAwmConnectionAttributes = QStringLiteral("None");
        bool duplicateAwmConnectionsBlock = false;
        bool duplicateAwmConnectionRows = false;
        bool preExistingAwmConnectionsReplaced = false;
        bool replacementLogicCodeAudited = false;
        bool connectionIdsSorted = true;
        bool topIoFlagsConsistent = false;
        bool postWriteVerificationHardened = false;

        QString approvedTargetPath;
        QString backupPath;
        QString tempPath;
        QString failedStage = QStringLiteral("none");
        QString failureReason = QStringLiteral("none");
        QString originalHash;
        QString backupHash;
        QString targetPostWriteHash;
        int componentSourceInstanceExpectedCount = 0;
        int componentSourceInstanceFoundCount = 0;
        int componentRefFoundCount = 0;
        int componentSourceInstanceWrittenCount = 0;
        int componentSourceInstanceSkippedExistingCount = 0;
        bool componentInstancesContainerCreated = false;
        bool componentSourcePostWriteVerificationPassed = false;
        int componentInstanceParameterExpectedCount = 0;
        int componentInstanceParameterWrittenCount = 0;
        int componentInstanceParameterSkippedUnresolvedCount = 0;
        int componentInstanceParameterUpdatedCount = 0;
        int componentInstanceParameterInsertedCount = 0;
        bool componentInstanceParameterPostWriteVerificationPassed = false;
        int componentLayoutExpectedCount = 0;
        int componentLayoutWrittenCount = 0;
        int componentLayoutUniqueIdCount = 0;
        QString duplicateComponentLayoutIds = QStringLiteral("None");
        bool componentLayoutUniquenessVerificationPassed = false;
        int topIoLayoutExpectedCount = 0;
        int topIoLayoutWrittenCount = 0;
        int awmConnectionExpectedCount = 0;
        int awmConnectionWrittenCount = 0;
        bool awmConnectionsXmlEmitted = false;
        bool awmConnectionsCountMatchesCandidate = false;
        bool connectionIdsUnique = false;
        bool endpointIdentitiesComplete = false;
        bool endpointInterfacePathsComplete = false;
        bool ownerBlockTypesValid = false;
        bool topIoEndpointSerialized = false;
        bool forbiddenRouteFieldsAbsent = false;
        bool forbiddenAnchorFieldsAbsent = false;
        bool forbiddenPreviewPathPointsAbsent = false;
        bool forbiddenManualRouteFieldsAbsent = false;
    };

    class SchematicIpxactControlledWritebackExecutor
    {
    public:
        SchematicIpxactControlledWritebackResult execute(
            const QString& approvedTargetPath,
            const SchematicAwmWritebackCandidate& candidate) const;

    private:
        QString hashFile(const QString& path) const;
        QString uniqueSiblingPath(const QString& targetPath, const QString& suffix) const;
        bool mutateAwmSchematicXml(
            const QString& sourceXml,
            const SchematicAwmWritebackCandidate& candidate,
            QString* mutatedXml,
            QString* failureReason,
            bool* duplicateAwmSchematicDetected,
            bool* preExistingAwmConnectionsReplaced,
            bool* componentInstancesContainerCreated,
            int* componentSourceInstanceWrittenCount,
            int* componentSourceInstanceSkippedExistingCount) const;
        bool validateWrittenXml(
            const QString& xml,
            const SchematicAwmWritebackCandidate& candidate,
            int* componentSourceInstanceCount,
            int* componentRefCount,
            int* componentLayoutCount,
            int* componentLayoutUniqueIdCount,
            QString* duplicateComponentLayoutIds,
            int* topIoLayoutCount,
            int* awmConnectionCount,
            int* componentInstanceParameterWrittenCount,
            QString* failureReason,
            SchematicIpxactControlledWritebackResult* auditResult) const;
    };
}



