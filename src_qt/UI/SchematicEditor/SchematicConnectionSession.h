#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionRecord.h>
#include <UI/SchematicEditor/SchematicConnectionRegistry.h>
#include <UI/SchematicEditor/SchematicDesignGraphEdge.h>
#include <UI/SchematicEditor/SchematicDesignGraphRegistry.h>
#include <UI/SchematicEditor/SchematicEndpointIdentity.h>
#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicConnectionSession
    {
    public:
        enum State
        {
            Idle,
            SourceCaptured,
            Dragging,
            TargetCaptured,
            Ordered,
            ValidationGateRequested,
            ValidationRejected,
            ValidationAcceptedDryRun,
            ValidationAcceptedCreate,
            Cleared
        };

        SchematicConnectionSession();

        struct CreateResult
        {
            bool connectionCreated;
            bool recordCreated;
            bool graphEdgeCreated;
            SchematicConnectionRecord record;
            SchematicDesignGraphEdge edge;
            QString failureReason;
            bool duplicateGuardHit;
            bool duplicateDirectionalMatch;
            bool duplicateCanonicalPairMatch;
            int recordCountBefore;
            int recordCountAfter;
            int edgeCountBefore;
            int edgeCountAfter;
            int wireCountBefore;
            int wireCountAfter;

            CreateResult()
                : connectionCreated(false)
                , recordCreated(false)
                , graphEdgeCreated(false)
                , record()
                , edge()
                , failureReason()
                , duplicateGuardHit(false)
                , duplicateDirectionalMatch(false)
                , duplicateCanonicalPairMatch(false)
                , recordCountBefore(0)
                , recordCountAfter(0)
                , edgeCountBefore(0)
                , edgeCountAfter(0)
                , wireCountBefore(0)
                , wireCountAfter(0)
            {
            }
        };

        bool consume(const SchematicInterpretationContext& context);
        bool consumeForCreate(const SchematicInterpretationContext& context, CreateResult* result);
        bool createReconstructedConnection(const QString& debugId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            CreateResult* result);
        bool createReconstructedConnectionWithPersistedId(
            const QString& debugId,
            const QString& persistedConnectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            CreateResult* result);
        bool seedConnectionIssuerFromPersistedIds(const QStringList& persistedConnectionIds);
        QString nextIssuedConnectionIdPreview() const;
        void setCreateProofWireCountBefore(int wireCountBefore);
        void completeCreateProofWireCountAfter(CreateResult* result, int wireCountAfter) const;

        //void setCreateBusInterfaceMetadata(const SchematicSelectionTargetRef& sourceRef,
        //    const QString& sourceModeKey,
        //    const QString& sourceBusTypeKey,
        //    const QString& sourceAbstractionTypeKey,
        //    const SchematicSelectionTargetRef& targetRef,
        //    const QString& targetModeKey,
        //    const QString& targetBusTypeKey,
        //    const QString& targetAbstractionTypeKey);

        void setCreateBusInterfaceMetadata(
            const SchematicSelectionTargetRef& sourceRef,
            const QString& sourceModeKey,
            const QString& sourceDirectionKey,
            const QString& sourceBusTypeKey,
            const QString& sourceAbstractionTypeKey,
            const SchematicSelectionTargetRef& targetRef,
            const QString& targetModeKey,
            const QString& targetDirectionKey,
            const QString& targetBusTypeKey,
            const QString& targetAbstractionTypeKey);

        void clearCreateBusInterfaceMetadata();
        void setTopIoBusInterfaceCreateAllowance(bool allowed, const QString& reason);
        void clearTopIoBusInterfaceCreateAllowance();
        //void logCreateFailClosed(const QString& reason) const;
        State state() const;
        bool containsConnectionRecord(const QString& connectionId) const;
        bool containsDesignGraphEdge(const QString& connectionId) const;
        bool removeConnectionTruthForUndo(const QString& connectionId);
        bool removeConnectionTruthForRuntimeDelete(const QString& connectionId);
        QList<SchematicConnectionRecord> connectionRecords() const;
        QList<SchematicDesignGraphEdge> designGraphEdges() const;

    private:
        bool captureSource(const SchematicConnectCandidateContext& candidate);
        bool captureTarget(const SchematicInterpretationContext& context);
        bool orderEndpoints();
        bool requestValidationGate();
        bool requestCreateGate(CreateResult* result);
        bool failClosed(const QString& reason);
        bool failCreateClosed(const QString& reason, CreateResult* result);
        //void logNoCreateProof() const;
        //void logCreateFailClosedProof() const;
        void clear();

        bool isValidPortTarget(const SchematicSelectionTargetRef& ref) const;
        bool materializeCompleteEndpointIdentity(const SchematicSelectionTargetRef& ref, SchematicEndpointIdentity* identity) const;
        QString endpointLogValue(const SchematicSelectionTargetRef& ref) const;
        QString stateName() const;
        QString topIoBusInterfaceCreateAllowanceRejectionReason(
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint) const;
        bool isTopIoBusInterfaceCreateAllowanceValid(
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            QString* rejectionReason) const;
        void logPhase9DPreFix2cValidationLifecycle(
            const SchematicInterpretationContext& context,
            const QString& validationResult,
            const QString& validationResultState,
            bool noCreateProofEmitted,
            const QString& noCreateProofReason,
            bool sessionClearEmittedAfterValidation,
            bool sessionClearAfterAcceptedDryRun,
            bool sessionClearAfterRejected,
            bool targetMissing) const;

    private:
        struct BusInterfaceEndpointMetadata
        {
            SchematicSelectionTargetRef ref;

            QString modeKey;
            QString directionKey;
            QString busTypeKey;
            QString abstractionTypeKey;

            bool isClockLike;
            bool isResetLike;

            BusInterfaceEndpointMetadata()
                : ref()
                , modeKey()
                , directionKey()
                , busTypeKey()
                , abstractionTypeKey()
                , isClockLike(false)
                , isResetLike(false)
            {

            }
        };

        State state_;
        SchematicSelectionTargetRef sourcePort_;
        SchematicSelectionTargetRef targetPort_;
        SchematicSelectionTargetRef startEndpoint_;
        SchematicSelectionTargetRef endEndpoint_;
        SchematicConnectionRegistry connectionRegistry_;
        SchematicDesignGraphRegistry designGraphRegistry_;
        int createProofWireCountBefore_;
        bool createBusInterfaceMetadataValid_;
        BusInterfaceEndpointMetadata createSourceMetadata_;
        BusInterfaceEndpointMetadata createTargetMetadata_;
        bool topIoBusInterfaceCreateAllowance_;
        QString topIoBusInterfaceCreateAllowanceReason_;

    public:
        SchematicConnectionRecord connectionRecordById(const QString& connectionId) const;
    };
}



