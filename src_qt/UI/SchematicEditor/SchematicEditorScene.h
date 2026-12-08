#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/common/ConfigurableVLNVReference.h>

#include <UI/Common/graphicsItems/RouteConnRefIdentityResolver.h>

#include <UI/SchematicEditor/SchematicAutoConnector/SchematicAutoConnectorContext.h>
#include <UI/SchematicEditor/SchematicAwmReloadRoundTripVerifier.h>
#include <UI/SchematicEditor/SchematicAwmWritebackCandidate.h>
#include <UI/SchematicEditor/SchematicComponentClipboard.h>
#include <UI/SchematicEditor/SchematicComponentVLNVRegistry.h>
#include <UI/SchematicEditor/SchematicConnectionIdentityCandidate.h>
#include <UI/SchematicEditor/SchematicConnectionSession.h>
#include <UI/SchematicEditor/SchematicConnectionUndoCandidate.h>
#include <UI/SchematicEditor/SchematicConnectionUndoController.h>
#include <UI/SchematicEditor/SchematicConnectorInterfaceMap.h>
#include <UI/SchematicEditor/SchematicDesignAbnormalIssue.h>
#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicDesignExportSnapshot.h>
#include <UI/SchematicEditor/SchematicDl1OpenContext.h>
#include <UI/SchematicEditor/SchematicEndpointIdentity.h>
#include <UI/SchematicEditor/SchematicGridRenderer.h>
#include <UI/SchematicEditor/SchematicInterfaceBindingModel.h>
#include <UI/SchematicEditor/SchematicInterfaceMetadataResolver.h>
#include <UI/SchematicEditor/SchematicInterfaceVisualAnnotationResolver.h>
#include <UI/SchematicEditor/SchematicInterpretationContext.h>
#include <UI/SchematicEditor/SchematicIpxactControlledWritebackExecutor.h>
#include <UI/SchematicEditor/SchematicIpxactDesignBuildResult.h>
#include <UI/SchematicEditor/SchematicIpxactXmlPreviewResult.h>
#include <UI/SchematicEditor/SchematicPlacementUndoCandidate.h>
#include <UI/SchematicEditor/SchematicPlacementUndoController.h>
#include <UI/SchematicEditor/SchematicSceneGraphAdapter.h>
#include <UI/SchematicEditor/SchematicScenePhase5Bridge.h>
#include <UI/SchematicEditor/SchematicSelectionAuthority.h>
#include <UI/SchematicEditor/SchematicSelectionOverlaySync.h>
#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>
#include <UI/SchematicEditor/SchematicTargetResolver.h>
#include <UI/SchematicEditor/SchematicMoveUndoCandidate.h>
#include <UI/SchematicEditor/SchematicMoveUndoController.h>



class QGraphicsItem;
class QGraphicsLineItem;
class QGraphicsSceneDragDropEvent;
class QGraphicsSceneMouseEvent;
class QPainter;
class QRectF;
class QElapsedTimer;

class LibraryInterface;



namespace AL_UI
{
    class SchematicComponentBlockItem;
    class SchematicComponentClipboardPayload;
    class SchematicComponentVLNVRegistry;
    class SchematicHiddenWirePointItem;
    class SchematicInterfaceDescriptor;
    class SchematicPortItem;
    class SchematicSelectionTargetRef;
    class SchematicTopIoBlockItem;
    class SchematicWireItem;

    class SchematicEditorScene : public QGraphicsScene
    {
        Q_OBJECT

    public:
        explicit SchematicEditorScene(QObject* parent = nullptr);

        QRectF logicalCanvasRect() const;
        SchematicTopIoBlockItem* topIoBlockItem() const;
        SchematicComponentBlockItem* sampleComponentBlockItem() const;
        SchematicSelectionAuthority* selectionAuthority();
        const SchematicSelectionAuthority* selectionAuthority() const;

        SchematicToolType activeTool() const;
        bool selectAllBlockFamilyItems();

    public slots:
        void setActiveTool(SchematicToolType tool);
        void setAllPhase7WireVisibility(bool visible);
        void toggleAllPhase7WireVisibility();
        void togglePhase7WireVisibilityByTag(SchematicWireTag tag);
        void setPhase7WireHighlightByTag(SchematicWireTag tag, bool enabled);
        //void applyPhase7SelectedComponentWireHighlight();
        void resetPhase7WireVisibility();
        void resetPhase7WireHighlight();

    public:
        bool addVisualItem(QGraphicsItem* item);
        bool removeVisualItem(QGraphicsItem* item);
        bool hasComponentClipboardData() const;
        bool canUndo() const;
        bool canRedo() const;
        SchematicTargetSummary contextMenuTargetSummaryAt(const QPointF& scenePos) const;
        bool prepareContextMenuSelection(const SchematicTargetSummary& targetSummary);
        bool openDetailForTarget(const SchematicSelectionTargetRef& target);
        bool emitConnectToAutoConnectorFailClosedProbe(const SchematicSelectionTargetRef& target);
        SchematicComponentClipboardPayload componentClipboardPayload() const;
        bool copySelectedComponentsToClipboard(QStringList* copiedInstanceIds = nullptr);
        bool canCutSingleUnconnectedComponentBlock(QString* componentInstanceId = nullptr) const;
        bool cutSingleUnconnectedComponentBlockToClipboard(QStringList* cutInstanceIds = nullptr);
        bool canCutSingleAwmOnlyConnectedComponentBlock() const;
        bool cutSingleAwmOnlyConnectedComponentBlockToClipboard( QStringList* cutInstanceIds = nullptr);
        bool canCutMultipleUnconnectedComponentBlocks() const;
        bool cutMultipleUnconnectedComponentBlocksToClipboard(QStringList* cutInstanceIds = nullptr);
        bool canCutAggregateAwmOnlyComponentBlocks() const;
        bool cutAggregateAwmOnlyComponentBlocksToClipboard( QStringList* cutInstanceIds = nullptr);
        void clearComponentClipboard();
        void undo();
        void redo();

        bool pasteComponentPayload(const SchematicComponentClipboardPayload& payload,
            const QPointF& destinationAnchor,
            QStringList* createdInstanceIds = nullptr);
        
        bool pasteComponentPayloadUndoable(const SchematicComponentClipboardPayload& payload,
            const QPointF& destinationAnchor,
            QStringList* createdInstanceIds = nullptr);
        
        void finalizeVerifiedSuccessfulSaveCommandBoundary();

        bool resolveComponentInterfaceMetadataOnDrop(const QString& componentInstanceId,
            const VLNV& componentVLNV,
            const QList<SchematicInterfaceDescriptor>& descriptors);
        
        bool resolveComponentInterfaceMetadataOnLoad(const QString& componentInstanceId,
            const VLNV& componentVLNV,
            const QList<SchematicInterfaceDescriptor>& descriptors);
        
        bool resolveComponentInterfaceMetadataOnReplace(const QString& componentInstanceId,
            const VLNV& componentVLNV,
            const QList<SchematicInterfaceDescriptor>& descriptors);
        
        void refreshInterfaceVisualAnnotationsAfterCommit();
        void beginEndpointPreview(SchematicPortItem* sourcePort);
        void clearEndpointPreview(const QString& reason);

        SchematicDesignExportSnapshot buildPhase6HExportSnapshot() const;
        SchematicIpxactDesignBuildResult buildPhase6H2IpxactDesignObject() const;
        SchematicIpxactXmlPreviewResult buildPhase6H3XmlExportPreview() const;
        SchematicIpxactControlledWritebackResult executePhase9C3ControlledWritebackForApprovedTarget(const QString& approvedTargetPath) const;
        QString phase9C3AApprovedDesignXmlPath() const;
        VLNV phase9C3AApprovedDesignVlnv() const;
        AwmSchematicReloadVerificationResult verifyPhase9C4ReloadRoundTripForApprovedTarget(const QString& approvedTargetPath) const;
        void reconstructDl1ReadOnlyFromComponentView(const SchematicDl1OpenContext& context);
        void setIgnoredAbnormalIssues(const QVector<SchematicDesignAbnormalIssue>& issues);
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);
        void clearIgnoredAbnormalIssueOverlays(const QString& reason);
        int applyIgnoredAbnormalIssueOverlays();
        void logPhase6IReloadInputPolicyLock() const;
        bool hasPhase6JComponentPlacementUndoCandidate() const;
        SchematicPlacementUndoResult tryUndoLatestComponentPlacementCandidateForPhase6JProof();
        bool hasPhase6JComponentMoveUndoCandidate() const;
        SchematicMoveUndoResult tryUndoLatestComponentMoveCandidateForPhase6JProof();
        bool hasPhase6JConnectionCreateUndoCandidate() const;
        SchematicConnectionUndoResult tryUndoLatestConnectionCreateCandidateForPhase6JProof();
        bool handlePhase8BRuntimeDeleteKey();
        bool handleHiddenWirePointHover(SchematicHiddenWirePointItem* hiddenHandle);
        bool shouldPaintHiddenWireHandle(SchematicHiddenWirePointItem* hiddenHandle) const;
        bool isHiddenWireHandleOccludedByTopComponent(SchematicHiddenWirePointItem* hiddenHandle, const QPointF& scenePos) const;
        void armSelectBusInterfaceWireSelectionGuard(const SchematicSelectionTargetRef& target, const QStringList& connectionIds);
        bool shouldSuppressSelectBusInterfaceConnectedWireSelection(const QString& connectionId) const;
        SchematicSelectionTargetRef selectBusInterfaceWireSelectionGuardTarget() const;
        QString selectBusInterfaceWireSelectionGuardTargetId() const;
        void clearSelectBusInterfaceWireSelectionGuard(const QString& reason);
        void armSelectBusInterfaceWireItemSelectionGuard(const QString& targetId, const QStringList& connectionIds);
        bool shouldSuppressWireItemQtSelectionForSelectBusInterfaceClick(const QString& connectionId) const;
        bool isSelectBusInterfaceWireItemGuardConnection(const QString& connectionId) const;
        void clearSelectBusInterfaceWireItemSelectionGuard(const QString& reason);
        bool commitPhase8BVisibleWireQtSelectionBridge(const QString& connectionId);

    signals:
        void schematicLayoutDirtyIntent(QString source);
        void signalActionDesignDiagramBlockOpened(const VLNV& vlnv);

        void signalActionDesignDiagramToolAutoConnector(
            SchematicComponentBlockItem* firstItem,
            const QString& componentInstanceId,
            const QString& blockTitle,
            const QString& componentVlnv);

        void connectToAutoConnectorProbeNotice(QString message);

        void ignoredAbnormalOverlaySummary(int issueCount,
            int overlayCreatedCount,
            int overlaySkippedCount);

    protected:
        void drawBackground(QPainter* painter, const QRectF& rect) override;
        void dragEnterEvent(QGraphicsSceneDragDropEvent* event) override;
        void dragMoveEvent(QGraphicsSceneDragDropEvent* event) override;
        void dropEvent(QGraphicsSceneDragDropEvent* event) override;
        void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
        void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
        void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
        void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

    private:
        enum class ConnectionDisplayState
        {
            NoConnection,
            WireVisible,
            WireHiddenWithHandle,
            HiddenWirePreviewVisible,
            HiddenWireSelected,
            Unknown
        };

        struct HiddenHandleInteractionDecision
        {
            HiddenHandleInteractionDecision();

            SchematicHiddenWirePointItem* hiddenHandle;
            QGraphicsItem* componentOrPortWinner;
            bool shouldPaint;
            bool canHitTest;
            bool hiddenHandleWins;
            bool componentOrPortWins;
            bool coveredHiddenHandleIgnored;
            bool suppressUnderlyingSelection;
        };

        struct Phase6GLastCompatibleSnapTarget
        {
            bool valid;
            SchematicSelectionTargetRef targetRef;
            SchematicEndpointIdentity endpointIdentity;
            SchematicPortItem* portItem;
            QPointF anchorScenePos;
            QString sourceEndpointKey;
            QString targetEndpointKey;
            QString busTypeKey;
            QString abstractionTypeKey;
            QString sourceModeKey;
            QString targetModeKey;

            Phase6GLastCompatibleSnapTarget()
                : valid(false)
                , targetRef()
                , endpointIdentity()
                , portItem(nullptr)
                , anchorScenePos()
                , sourceEndpointKey()
                , targetEndpointKey()
                , busTypeKey()
                , abstractionTypeKey()
                , sourceModeKey()
                , targetModeKey()
            {

            }
        };

        struct Phase8BDeleteOwner
        {
            enum Kind
            {
                None,
                ComponentBlock,
                Wire
            };

            Kind kind;
            SchematicComponentBlockItem* componentBlock;
            SchematicWireItem* wire;
            QString componentInstanceId;
            QString connectionId;
            QString rejectReason;
            int validOwnerCount;
            int authoritySelectionCount;
            int qtSelectionCount;

            Phase8BDeleteOwner()
                : kind(None)
                , componentBlock(nullptr)
                , wire(nullptr)
                , componentInstanceId()
                , connectionId()
                , rejectReason()
                , validOwnerCount(0)
                , authoritySelectionCount(0)
                , qtSelectionCount(0)
            {
            }
        };

        struct SchematicConnectionDeleteIntent
        {
            QString connectionId;
            QString connectionKind;
            QString sourceComponentInstanceId;
            QString sourceEndpointId;
            QString sourceEndpointInterfacePath;
            QString sourceOwnerBlockType;
            bool sourceIsTopIo = false;
            QString targetComponentInstanceId;
            QString targetEndpointId;
            QString targetEndpointInterfacePath;
            QString targetOwnerBlockType;
            bool targetIsTopIo = false;
            QString deleteClassification;
            QString deleteReason;
            QStringList diagnostics;
            bool awmConnectionRemovalRequired = false;
            bool ipxactInterconnectionRemovalRequired = false;
            QString matchedIpxactInterconnectionIdOrName;
            QString phase9D1F3ExpectedEndpointPairKey;
            QStringList phase9D1F3CandidateEndpointPairKeys;
            int exactIpxactEndpointPairMatchCount = 0;
            bool ambiguousIpxactEndpointPairMatch = false;
        };

        struct SchematicComponentDeleteIntent
        {
            QString componentInstanceId;
            QString componentRefVendor;
            QString componentRefLibrary;
            QString componentRefName;
            QString componentRefVersion;
            QStringList dependentConnectionIds;
            QVector<SchematicConnectionDeleteIntent> dependentConnectionDeleteIntents;
            int dependentWireIntentCount = 0;
            int componentInstanceExactMatchCount = 0;
            int componentLayoutExactMatchCount = 0;
            bool componentInstanceRemovalRequired = false;
            bool componentLayoutRemovalRequired = false;
            bool allOrNothing = true;
            QStringList diagnostics;
        };

        void initializeSceneFoundation();
        void initializeVisualSkeleton();
        bool isAcceptedLibraryComponentDrop(QGraphicsSceneDragDropEvent* event, VLNV* componentVLNV) const;

        struct ProjectLibraryGuardResult
        {
            QString droppedComponentVlnv;
            bool projectModelInitialResolved = false;
            QString projectXmlPath;
            bool projectXmlPathInProjectScope = false;
            bool cacheRefreshAttempted = false;
            bool cacheRefreshSucceeded = false;
            bool projectModelFinalResolved = false;
            QString failClosedReason = QStringLiteral("model-unresolved");
        };

        bool ensureDroppedComponentProjectModelAvailable(const VLNV& componentVLNV, ProjectLibraryGuardResult* guardResult) const;

        //void logAwm013V5ProjectLibraryGuard(const ProjectLibraryGuardResult& result,
        //    bool dropAccepted,
        //    bool registryBound,
        //    bool componentInstanceCreated,
        //    bool visualBlockCreated,
        //    bool designDependencyCreated) const;

        QString issueComponentInstanceId(const VLNV& componentVLNV);

        SchematicComponentBlockItem* createDroppedComponentBlock(const VLNV& componentVLNV, const QString& componentInstanceId) const;

        struct FrozenPasteComponent
        {
            QString componentInstanceId;
            QString componentVlnvText;
            QPointF scenePos;
        };

        enum class RuntimePasteLifecycleState
        {
            Provisional,
            PresentRuntime,
            DeletedRuntime,
            PasteUndone,
            PromotedPersisted,
            Retired
        };

        struct RuntimePasteProvenance
        {
            FrozenPasteComponent frozen;
            QString displayLabel;
            quint64 generationId = 0;
            RuntimePasteLifecycleState lifecycleState = RuntimePasteLifecycleState::Provisional;
        };

        struct RuntimePastedDeleteUndoState
        {
            FrozenPasteComponent frozen;
            QString displayLabel;
            quint64 generationId = 0;
        };

        struct DeletedComponentBlockUndoState
        {
            QString componentInstanceId;
            QString componentVlnvText;
            QPointF scenePos;
            QString displayLabel;
        };

        struct DeletedAwmOnlyConnectionUndoState
        {
            QString connectionId;
            SchematicEndpointIdentity sourceEndpoint;
            SchematicEndpointIdentity targetEndpoint;
            SchematicSelectionTargetRef sourceRef;
            SchematicSelectionTargetRef targetRef;
            QString displayLabel;
        };

        enum class ComponentBlockCutConnectionAuthority
        {
            AwmOnly,
            MatchedAwmIpxact,
            IpxactOnlyActiveActive
        };

        struct DeletedAuthorityAwareConnectionUndoState
        {
            QString connectionId;
            ComponentBlockCutConnectionAuthority authorityClass = ComponentBlockCutConnectionAuthority::AwmOnly;
            SchematicEndpointIdentity sourceEndpoint;
            SchematicEndpointIdentity targetEndpoint;
            SchematicSelectionTargetRef sourceRef;
            SchematicSelectionTargetRef targetRef;
            QString canonicalEndpointPairKey;
            QString persistedAuthorityIdentity;
            SchematicConnectionDeleteIntent frozenDeleteIntent;
            QString displayLabel;
        };

        QString componentBlockCutConnectionAuthorityText(ComponentBlockCutConnectionAuthority authority) const;
        int componentBlockCutConnectionAuthoritySortKey(ComponentBlockCutConnectionAuthority authority) const;

        QString componentBlockCutEndpointPairKey(
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef) const;

        QString componentBlockCutPersistedAuthorityIdentity(const SchematicConnectionDeleteIntent& intent, ComponentBlockCutConnectionAuthority authority) const;
        bool componentBlockCutIntentMatchesAuthority(const SchematicConnectionDeleteIntent& intent, ComponentBlockCutConnectionAuthority authority) const;

        struct UnsavedRuntimeConnectionCreateUndoState
        {
            QString connectionId;
            SchematicEndpointIdentity sourceEndpoint;
            SchematicEndpointIdentity targetEndpoint;
            SchematicSelectionTargetRef sourceRef;
            SchematicSelectionTargetRef targetRef;
            QString displayLabel;
        };

        struct ConnectedComponentBlockDeleteUndoState
        {
            DeletedComponentBlockUndoState component;
            QList<DeletedAuthorityAwareConnectionUndoState> connections;
            QStringList dependencyConnectionIds;
            QString displayLabel;
        };

        struct AuthorityAwareAggregateComponentBlockCutUndoState
        {
            QList<DeletedComponentBlockUndoState> components;
            QList<DeletedAuthorityAwareConnectionUndoState> connections;
            QString displayLabel;
        };

        struct AuthorityAwareComponentBlockCutMutationLedger
        {
            QStringList registeredAwmConnectionIntentIds;
            QStringList registeredIpxactConnectionIntentIds;
            QStringList registeredComponentIntentIds;
            QStringList appliedConnectionIds;
            QStringList appliedComponentIds;
        };

        bool resolveFrozenPasteComponents(const SchematicComponentClipboardPayload& payload,
            const QPointF& destinationAnchor,
            QList<FrozenPasteComponent>* frozenComponents) const;

        bool applyFrozenPasteComponents(const QList<FrozenPasteComponent>& frozenComponents,
            const QString& dirtySource,
            QStringList* createdInstanceIds = nullptr);

        bool removeFrozenPasteComponents(const QList<FrozenPasteComponent>& frozenComponents, const QString& dirtySource);

        bool transitionRuntimePasteProvenance(
            const QList<FrozenPasteComponent>& frozenComponents,
            quint64 generationId,
            RuntimePasteLifecycleState expectedState,
            RuntimePasteLifecycleState nextState);

        bool captureRuntimePastedUnconnectedDeleteState(const Phase8BDeleteOwner& owner, RuntimePastedDeleteUndoState* state) const;
        bool applyRuntimePastedDelete(const RuntimePastedDeleteUndoState& state);
        bool undoRuntimePastedDelete(const RuntimePastedDeleteUndoState& state);
        bool redoRuntimePastedDelete(const RuntimePastedDeleteUndoState& state);
        bool componentHasPendingWireEndpoint(const QString& componentInstanceId) const;
        QString componentTitleFromVLNV(const VLNV& componentVLNV) const;
        void recordPhase6JComponentPlacementUndoCandidate(SchematicComponentBlockItem* block, const VLNV& componentVLNV);
        SchematicComponentBlockItem* componentBlockForInstanceId(const QString& componentInstanceId) const;
        int dependentConnectionCountForComponent(const QString& componentInstanceId) const;
        int dependentConnectionRecordCountForComponent(const QString& componentInstanceId) const;
        int dependentDesignGraphEdgeCountForComponent(const QString& componentInstanceId) const;
        int dependentWireProjectionCountForComponent(const QString& componentInstanceId) const;
        bool captureSingleUnconnectedComponentBlockDeleteUndoState(const Phase8BDeleteOwner& owner, DeletedComponentBlockUndoState* state) const;
        void pushComponentBlockDeleteUndoCommand(const DeletedComponentBlockUndoState& state);
        bool resolveFrozenUnconnectedComponentBlockCutTargets(QList<DeletedComponentBlockUndoState>& frozenStates, QString* failureReason = nullptr) const;

        bool buildComponentClipboardPayloadFromFrozenCutTargets(
            const QList<DeletedComponentBlockUndoState>& frozenStates,
            SchematicComponentClipboardPayload& payload,
            QString* failureReason = nullptr) const;

        bool deleteMultipleUnconnectedComponentBlocksForCut(
            const QList<DeletedComponentBlockUndoState>& frozenStates,
            QString* failureReason = nullptr);

        bool restoreMultipleDeletedComponentBlocksForUndo(
            const QList<DeletedComponentBlockUndoState>& frozenStates,
            QString* failureReason = nullptr);

        bool deleteMultipleComponentBlocksByCapturedIdsAtomic(
            const QList<DeletedComponentBlockUndoState>& frozenStates,
            const QString& operation,
            QString* failureReason = nullptr);

        bool deleteMultipleComponentBlocksByCapturedIdsForRedo(
            const QList<DeletedComponentBlockUndoState>& frozenStates,
            QString* failureReason = nullptr);

        bool validateComponentBlockMultiDeleteUndoCommandState(
            const QList<DeletedComponentBlockUndoState>& states,
            QString* failureReason = nullptr) const;

        bool pushComponentBlockMultiDeleteUndoCommand(const QList<DeletedComponentBlockUndoState>& states, QString* failureReason = nullptr);

        bool restoreDeletedComponentBlockForUndo(const QString& componentInstanceId,
            const QString& componentVlnvText,
            const QPointF& scenePos,
            const QString& displayLabel);

        bool deleteComponentBlockByCapturedIdForRedo(const QString& componentInstanceId,
            const QString& componentVlnvText,
            const QPointF& scenePos,
            const QString& displayLabel);

        enum class PersistentReferenceCheckStatus
        {
            NoReference,
            ReferencePresent,
            TargetAuthorityUnavailable,
            GlobalAuthorityUnavailable
        };

        struct PersistentReferenceCheckResult
        {
            PersistentReferenceCheckStatus status = PersistentReferenceCheckStatus::NoReference;
            QStringList referenceIds;
            QString authoritySource;
            QString affectedIdentity;
            QString failureReason;
        };

        PersistentReferenceCheckResult checkPersistentComponentReferencesForMultiCut(
            const QString& componentInstanceId,
            const QList<RouteConnRefEndpointIdentity>& routeConnRefEndpoints,
            const QSet<QString>& actualRouteConnRefs,
            const QStringList& actualRouteConnRefsInOrder) const;

        bool hasZeroDependentConnectionsForDeleteUndo(const QString& componentInstanceId) const;
        bool hasPendingComponentDeleteIntentForUndo(const QString& componentInstanceId) const;
        bool clearComponentDeleteIntentForUndo(const QString& componentInstanceId, SchematicComponentDeleteIntent* removedIntent);
        void restoreComponentDeleteIntentForUndoRollback(const SchematicComponentDeleteIntent& intent);
        bool captureAwmOnlyEndpointDerivedConnectionDeleteUndoState(const Phase8BDeleteOwner& owner, DeletedAwmOnlyConnectionUndoState* state) const;
        void pushAwmOnlyConnectionDeleteUndoCommand( const DeletedAwmOnlyConnectionUndoState& state);

        bool restoreAwmOnlyEndpointDerivedConnectionForUndo(
            const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            const QString& displayLabel);

        bool deleteAwmOnlyConnectionByCapturedIdForRedo(
            const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            const QString& displayLabel);

        bool hasPendingAwmOnlyConnectionDeleteIntentForUndo(const QString& connectionId) const;
        bool clearAwmOnlyConnectionDeleteIntentForUndo(const QString& connectionId, SchematicConnectionDeleteIntent* removedIntent);
        void restoreAwmOnlyConnectionDeleteIntentForUndoRollback(const SchematicConnectionDeleteIntent& intent);
        bool removeRestoredAwmOnlyConnectionForUndoRollback(const QString& connectionId);

        bool captureUnsavedRuntimeConnectionCreateUndoState(
            const SchematicConnectionSession::CreateResult& createResult,
            SchematicWireItem* wire,
            SchematicPortItem* sourcePort,
            SchematicPortItem* targetPort,
            UnsavedRuntimeConnectionCreateUndoState* state) const;
        void pushUnsavedRuntimeConnectionCreateUndoCommand(
            const UnsavedRuntimeConnectionCreateUndoState& state);
        bool isConnectionPersistedForCreateUndo(const QString& connectionId) const;
        bool hasAwmOnlyDeleteIntentForConnection(const QString& connectionId) const;
        bool removeUnsavedRuntimeConnectionForCreateUndo(
            const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            const QString& displayLabel);
        bool recreateUnsavedRuntimeConnectionForCreateRedo(
            const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            const QString& displayLabel);
        bool removeRecreatedUnsavedRuntimeConnectionForRedoRollback(
            const QString& connectionId);
        SchematicPortItem* resolveEndpointPortForConnectionUndo(
            const SchematicEndpointIdentity& endpoint,
            const SchematicSelectionTargetRef& endpointRef) const;
        bool captureSingleAwmOnlyConnectedComponentBlockDeleteUndoState(
            const Phase8BDeleteOwner& owner,
            ConnectedComponentBlockDeleteUndoState* state) const;
        bool pushConnectedComponentBlockDeleteUndoCommand(
            const ConnectedComponentBlockDeleteUndoState& state);
        QStringList aggregateCutComponentIds(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state) const;
        QStringList aggregateCutConnectionIds(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state) const;
        bool captureAuthorityAwareComponentBlockConnectionUndoState(
            const QString& connectionId,
            DeletedAuthorityAwareConnectionUndoState* state,
            QString* failureReason = nullptr) const;
        bool resolveFrozenAggregateAwmOnlyComponentBlockCutState(
            AuthorityAwareAggregateComponentBlockCutUndoState* state,
            QString* failureReason = nullptr) const;
        bool validateAggregateAwmOnlyComponentBlockCutState(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            bool requireRuntimePresent,
            QString* failureReason = nullptr) const;
        bool revalidateFrozenAggregateAwmOnlyComponentBlockCutState(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            QString* failureReason = nullptr) const;
        bool registerAggregateAwmOnlyComponentBlockDeleteIntents(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            AuthorityAwareComponentBlockCutMutationLedger* ledger,
            QString* failureReason = nullptr);
        bool deleteCapturedComponentBlockAfterDependencyCleanup(
            const DeletedComponentBlockUndoState& component,
            QString* failureReason = nullptr);
        bool restoreAggregateAwmOnlyComponentBlockState(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            QString* failureReason = nullptr);
        bool rollbackAggregateAwmOnlyComponentBlockDelete(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            AuthorityAwareComponentBlockCutMutationLedger* ledger,
            const QString& primaryFailureStage,
            QString* failureReason = nullptr);
        bool deleteAggregateAwmOnlyComponentBlocksAtomically(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            QString* failureReason = nullptr);
        bool restoreAggregateAwmOnlyComponentBlockCutForUndo(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            QString* failureReason = nullptr);
        bool deleteAggregateAwmOnlyComponentBlockCutForRedo(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            QString* failureReason = nullptr);
        bool pushAggregateAwmOnlyComponentBlockDeleteUndoCommand(
            const AuthorityAwareAggregateComponentBlockCutUndoState& state,
            QString* failureReason = nullptr);
        bool revalidateFrozenAwmOnlyConnectedComponentBlockDeleteState(
            const ConnectedComponentBlockDeleteUndoState& state,
            QString* failureReason = nullptr) const;
        bool deleteAwmOnlyConnectedComponentBlockAtomically(
            SchematicComponentBlockItem* block,
            const ConnectedComponentBlockDeleteUndoState& state,
            QString* failureReason = nullptr);
        bool rollbackAwmOnlyConnectedComponentBlockInitialDelete(
            const ConnectedComponentBlockDeleteUndoState& state,
            const QString& primaryFailureStage,
            QString* failureReason = nullptr);
        bool restoreConnectedComponentBlockDeleteForUndo(
            const ConnectedComponentBlockDeleteUndoState& state);
        bool deleteConnectedComponentBlockByCapturedIdForRedo(
            const ConnectedComponentBlockDeleteUndoState& state);
        bool validateConnectedComponentDeleteUndoDependencySet(
            const QString& componentInstanceId,
            const QList<DeletedAuthorityAwareConnectionUndoState>& connections,
            QString* reason) const;
        bool verifyConnectedComponentDeleteUndoIntentsRegistered(const ConnectedComponentBlockDeleteUndoState& state) const;
        bool verifyConnectedComponentDeleteUndoRuntimeAbsent(const ConnectedComponentBlockDeleteUndoState& state) const;
        bool recreateDeletedComponentBlockForUndoQuiet(const DeletedComponentBlockUndoState& state, bool* registryBoundByUndo);
        bool removeRestoredComponentBlockForUndoRollback(const QString& componentInstanceId, bool registryBoundByUndo);
        bool restoreAwmOnlyEndpointDerivedConnectionForUndoQuiet(const DeletedAwmOnlyConnectionUndoState& state);
        bool restoreAuthorityAwareConnectionForUndoQuiet(const DeletedAuthorityAwareConnectionUndoState& state);
        //void logPhase6JUndoRedoBoundaryGuard() const;
        //void logPhase6JComponentPlacementUndoPolicy(bool undoableCandidate) const;
        QList<SchematicPortItem*> collectEndpointPreviewCandidates(SchematicPortItem* sourcePort) const;
        void localizeSelectionOverlayLayers();
        SchematicComponentBlockItem* componentBlockForTarget(const SchematicSelectionTargetRef& target) const;
        SchematicPortItem* portForTarget(const SchematicSelectionTargetRef& target) const;
        QGraphicsItem* targetItemForAbnormalIssue(const SchematicDesignAbnormalIssue& issue,
            QString* skipReason,
            bool* unsupportedTarget) const;
        QGraphicsItem* busInterfaceTargetForIssue(const SchematicDesignAbnormalIssue& issue,
            QString* skipReason) const;
        QGraphicsItem* topIoTargetForIssue(const SchematicDesignAbnormalIssue& issue,
            QString* skipReason) const;
        const SchematicDesignAbnormalIssue* ignoredAbnormalIssueForResolvedTarget(
            const SchematicSelectionTargetRef& target) const;
        const SchematicDesignAbnormalIssue* ignoredAbnormalIssueForOverlayAt(
            const QPointF& scenePos,
            bool* overlayMatched) const;
        bool guardAbnormalDoubleClickIfNeeded(
            QGraphicsSceneMouseEvent* event,
            const SchematicTargetSummary& targetSummary);
        //void logAbnormalInteractionBoundaryGuard() const;
        int clearIgnoredAbnormalColorStates(const QString& reason);
        bool isVisibleBusInterfacePort(SchematicPortItem* port) const;
        bool beginPendingBusInterfacePreviewIfEligible(const SchematicTargetSummary& targetSummary,
            const QPointF& scenePos);
        bool updateBusInterfacePreviewDrag(const QPointF& scenePos,
            const SchematicTargetSummary& targetSummary);
        void beginBusInterfaceDragPreview(SchematicPortItem* sourcePort,
            const QPointF& scenePos);
        void clearBusInterfacePreview(const QString& reason);
        bool beginPhase6GWirePreview(SchematicPortItem* sourcePort, const QPointF& scenePos);
        bool updatePhase6GWirePreview(const QPointF& scenePos,
            const SchematicTargetSummary& targetSummary);
        void clearPhase6GWirePreview(const QString& reason);
        void rememberPhase6GCompatibleSnapTarget(SchematicPortItem* sourcePort,
            SchematicPortItem* targetPort,
            const QString& sourceModeKey,
            const QString& targetModeKey,
            const QString& busTypeKey,
            const QString& abstractionTypeKey);
        void clearPhase6GCompatibleSnapTarget(const QString& reason);
        bool hasPhase6GCompatibleSnapTarget() const;
        QString phase6GEndpointKeyForPort(SchematicPortItem* port) const;
        QString phase6GTargetKindName(const SchematicTargetSummary& targetSummary) const;
        SchematicTargetSummary phase6GReleaseTargetSummaryWithFallback(
            const SchematicTargetSummary& currentTargetSummary,
            bool* fallbackUsed);
        int updateAllPhase6GWires();
        int updatePhase6GWiresForComponent(const QString& componentInstanceId,
            const QString& reason);
        bool nameContainsAnyTokenCaseInsensitive(const QString& name,
            const QStringList& tokens,
            QString* matchedToken = nullptr) const;
        QStringList phase7EndpointVisualClassificationNames(
            const SchematicEndpointIdentity& endpoint) const;
        bool isPhase7ClockLikeEndpoint(const QString& endpointOrBusInterfaceName,
            QString* matchedToken = nullptr) const;
        bool isPhase7ClockLikeEndpoint(const SchematicEndpointIdentity& endpoint) const;
        bool isPhase7ResetLikeEndpoint(const QString& endpointOrBusInterfaceName,
            QString* matchedToken = nullptr) const;
        bool isPhase7ResetLikeEndpoint(const SchematicEndpointIdentity& endpoint) const;
        bool isPhase7ClockWire(const SchematicWireItem* wire) const;
        bool isPhase7ClockWire(const SchematicWireItem* wire,
            QString* matchedEndpointOrBusInterfaceName,
            QString* matchedToken) const;
        bool isPhase7ClockWire(const QString& connectionId) const;
        bool isPhase7ResetWire(const SchematicWireItem* wire) const;
        bool isPhase7ResetWire(const SchematicWireItem* wire,
            QString* matchedEndpointOrBusInterfaceName,
            QString* matchedToken) const;
        bool isPhase7ResetWire(const QString& connectionId) const;
        QList<SchematicWireItem*> findPhase7WiresByTag(SchematicWireTag tag) const;
        void logPhase75SW5ClassificationReady() const;

        //void logPhase75SW5WireClassified(const QString& marker,
        //    const QString& connectionId,
        //    const QString& flagName,
        //    const QString& matchedEndpointOrBusInterfaceName,
        //    const QString& matchedToken) const;
        //void logPhase75SW5VisibilityToggled(SchematicWireTag tag,
        //    int matchingWireCount,
        //    int visibleMatchingWireCount,
        //    int hiddenMatchingWireCount,
        //    const QStringList& affectedConnectionIds,
        //    bool noMatchingWire) const;
        //void logPhase75SW5HighlightApplied(SchematicWireTag tag,
        //    int matchingWireCount,
        //    int highlightedMatchingWireCount,
        //    const QStringList& affectedConnectionIds,
        //    bool noMatchingWire) const;

        void logPhase75SW5ResetFunctionsSeparated() const;
        //void logPhase75SW5BoundaryGuard() const;
        bool isSelectToolActive() const;
        bool isWireVisibilityToolActive() const;
        QString activeToolNameForLog() const;
        ConnectionDisplayState classifyConnectionDisplayState(const QString& connectionId) const;
        QString connectionDisplayStateName(ConnectionDisplayState state) const;
        bool dispatchHiddenHandleClickByToolMode(SchematicHiddenWirePointItem* hiddenHandle,
            QGraphicsSceneMouseEvent* event);
        bool dispatchHiddenPreviewWireClickByToolMode(SchematicWireItem* wire,
            QGraphicsSceneMouseEvent* event);
        bool dispatchHiddenHandleHoverByToolMode(SchematicHiddenWirePointItem* hiddenHandle);
        bool dispatchBusInterfaceClickByToolMode(const SchematicTargetSummary& targetSummary,
            QGraphicsSceneMouseEvent* event);
        bool dispatchVisibleWireClickByToolMode(const SchematicTargetSummary& targetSummary,
            QGraphicsSceneMouseEvent* event);
        QString findConnectionIdForBusInterfaceTarget(
            const SchematicTargetSummary& targetSummary) const;
        QStringList findConnectionIdsForBusInterfaceTarget(
            const SchematicTargetSummary& targetSummary) const;
        QStringList findConnectionIdsForConnectionEndpointGroup(
            const QString& connectionId,
            int endpointSide,
            QString* groupKey = nullptr) const;
        QString hiddenWireEndpointGroupKeyForConnection(const QString& connectionId,
            int endpointSide) const;
        int endpointSideForConnectionGroupKey(const QString& connectionId,
            const QString& groupKey) const;
        bool activateHiddenWireRevealPreviewGroup(const QString& clickedConnectionId,
            const QStringList& connectionIds,
            const QString& groupKey);
        int collapseOtherHiddenPreviewWiresInGroup(const QString& clickedConnectionId,
            const QStringList& connectionIds);
        int promoteHiddenRevealPreviewGroup(const QStringList& connectionIds);
        int revealHiddenWireGroup(const QStringList& connectionIds);
        bool endpointMatchesBusInterfaceTarget(const SchematicEndpointIdentity& endpoint,
            const SchematicSelectionTargetRef& target) const;
        SchematicWireItem* findWireItemByConnectionId(const QString& connectionId) const;
        void syncWireItemSelectionPolicyForActiveTool();
        void logPhase75SWWVisibilityClearsWireSelectionState(const QString& connectionId,
            const SchematicWireItem* wire) const;
        void clearNormalWireHighlightForWVisibility(const QString& connectionId,
            SchematicWireItem* wire,
            bool emitLog);
        void clearAllWirePresentationSelectionForVisibilityToggle(const QString& reason);
        void reapplyPhase75SW5ActiveHighlightFiltersAfterVisibilityRestore();
        void logPhase75SWWAVisibilityStateConfirmed() const;
        void countPhase7WireVisibility(int* visibleWireCount,
            int* hiddenWireCount) const;
        bool isHiddenWireHandleInteractivelyAvailableAt(
            SchematicHiddenWirePointItem* hiddenHandle,
            const QPointF& scenePos) const;
        HiddenHandleInteractionDecision resolveHiddenHandleInteractionAt(
            const QPointF& scenePos,
            SchematicHiddenWirePointItem* candidateHiddenHandle = nullptr) const;
        QGraphicsItem* componentCoveringHiddenHandleShape(
            SchematicHiddenWirePointItem* hiddenHandle) const;
        bool hiddenHandlePositionCoveredForEndpoint(const QString& connectionId,
            int endpointSide,
            const QPointF& scenePos) const;
        QPainterPath hiddenHandleBodyPathForEndpoint(int endpointSide,
            const QPointF& scenePos) const;
        QString componentIdentityForStackItem(QGraphicsItem* componentItem) const;
        QGraphicsItem* ownerComponentItemForHiddenHandle(
            SchematicHiddenWirePointItem* hiddenHandle,
            QString* ownerBlockId = nullptr) const;
        void setComponentInteractionOwner(SchematicComponentBlockItem* block,
            const QString& reason);
        bool clearSelectionForHiddenHandleSingleWinner(const QString& connectionId);
        bool isHiddenWireHandleCoveredByComponentAtScenePos(
            SchematicHiddenWirePointItem* hiddenHandle,
            const QPointF& scenePos,
            const QList<QGraphicsItem*>& hitItems) const;
        bool isComponentOrPortInteractiveHitItem(QGraphicsItem* item) const;
        //void logPhase75PcuxHiddenHandleLayerHitTestFixed(
        //    const QString& connectionId,
        //    bool suppressed) const;
        //void logPhase75PcuxA2HiddenHandleOcclusionPrecisionFixed(
        //    const QString& connectionId,
        //    bool coveredSuppressed,
        //    bool uncoveredPreserved,
        //    bool topComponentHandlePreserved) const;
        //void logPhase75PcuxA3HiddenHandleOwnerSidePreserved(
        //    const QString& connectionId,
        //    bool coveredNonOwnerSuppressed,
        //    bool ownerSidePreserved,
        //    bool uncoveredPreserved) const;
        //void logPhase75PcuxA4HiddenHandleSelectionIsolated(
        //    const QString& connectionId,
        //    bool visibleHiddenHandleConsumesSelection,
        //    bool coveredHiddenHandleIgnoredByHitTest,
        //    bool componentOrPortWon) const;
        //void logPhase75PcuxA5HiddenHandleSingleWinnerIsolated(
        //    const QString& connectionId,
        //    bool hiddenHandleSingleWinner,
        //    bool eventConsumedBeforeUnderlyingResolution,
        //    bool resolvePhase5TargetSkipped,
        //    bool staleSelectionOverlayClearedOrSynced,
        //    bool coveredHiddenHandleIgnored,
        //    bool componentOrPortWon) const;
        //void logPhase75PcuxA6HiddenHandleTrueSingleWinnerFixed(
        //    const QString& connectionId,
        //    bool componentWinnerForCoveredHandle,
        //    bool hiddenHandleWins,
        //    bool dragMovePresentationInvalidated,
        //    bool staleSelectionOverlayClearedOrSynced) const;
        //void logPhase75PcuxA7OwnerDerivedHiddenHandleOrderFixed(
        //    const QString& connectionId,
        //    bool lowerOwnerHandleSuppressedByHigherComponent,
        //    bool ownerTopHandlePreservedWhenUncovered,
        //    bool selectedMovingComponentTreatedAsInteractionTop) const;
        //void logPhase75PcuxA7HiddenHandleFollowsComponentOrder(
        //    const QString& connectionId,
        //    bool coveredLowerOwnerHandleSuppressed,
        //    bool dragSuppressionActive) const;
        //void logPhase75PcuxA7DragPaintInteractionSeparated(
        //    const QString& connectionId,
        //    bool hiddenHandlePaintPreservedDuringDrag) const;
        //void logPhase75PcuxA8HiddenHandleStackSourceCorrected(
        //    const QString& connectionId,
        //    bool coveredLowerOwnerHandleSuppressed,
        //    bool dragHitTestSuppressionOnly) const;
        //void logPhase75PcuxA9HiddenHandleEscapePlacementApplied(
        //    const QString& connectionId,
        //    int endpointSide,
        //    bool defaultHandleOverlappedComponent,
        //    bool escapePlacementAttempted,
        //    bool escapePlacementApplied,
        //    qreal escapeOffsetPx,
        //    bool perpendicularNudgeApplied) const;
        //void logPhase75PcuxA10EscapeCandidateApplied(
        //    const QString& connectionId,
        //    int endpointSide,
        //    bool defaultHandleOverlappedComponent,
        //    int escapeCandidateCount,
        //    bool nonZeroOutwardCandidateGenerated,
        //    bool perpendicularCandidateGenerated,
        //    bool escapePlacementApplied,
        //    qreal escapeOffsetPx,
        //    bool perpendicularNudgeApplied,
        //    const QString& escapeFailureReason,
        //    bool hiddenHandleVisibleAfterEscape,
        //    bool hiddenHandleHitTestEnabledAfterEscape) const;
        //void logPhase75PcuxA11EscapedHandleHitTestReenabled(
        //    const QString& connectionId,
        //    int endpointSide,
        //    bool escapedHandleVisible,
        //    bool escapedHandleHitTestEnabledAfterStableState,
        //    bool dragStateClearedBeforeHitTest,
        //    bool visibleEscapedHandleSingleWinner) const;
        //void logPhase75PcuxWaStateDerivedToggleFixed(
        //    int visibleWireCountBefore,
        //    int hiddenWireCountBefore,
        //    const QString& waAction,
        //    int visibleWireCountAfter,
        //    int hiddenWireCountAfter) const;
        //void logPhase75PcuxBoundaryGuard() const;

        void togglePhase7FocusedWireVisibility(const QString& connectionId);
        bool revealHiddenWireForConnection(const QString& connectionId);
        void ensureHiddenWirePointForConnection(const QString& connectionId);
        void removeHiddenWirePointForConnection(const QString& connectionId);
        void clearHiddenWirePoints();
        void removeHiddenWireStubsForConnection(const QString& connectionId);
        void clearHiddenWireStubs();
        void syncHiddenWirePointsWithWireVisibility(bool visibilityReset);
        bool activateHiddenWireRevealPreview(const QString& connectionId, int endpointSide);
        bool promoteHiddenRevealPreviewToSelectedWire(const QString& connectionId);
        void clearHiddenWireRevealPreviewState();
        int clearHiddenWirePointHighlights();
        int applyHiddenWirePointHighlightForSelectedComponent(const QString& selectedComponentInstanceId);
        bool hasHiddenWirePointForConnection(const QString& connectionId) const;
        bool isHiddenWirePointRegistered(const SchematicHiddenWirePointItem* item) const;
        int hiddenWirePointCount() const;
        bool isConnectionRelatedToComponent(const QString& connectionId, const QString& componentInstanceId) const;
        QPointF calculateHiddenWirePointPosition(const QString& connectionId) const;
        QList<QPointF> calculateHiddenWirePointEndpointAnchorPositions(const QString& connectionId) const;
        QList<QPointF> calculateHiddenWirePointEndpointPositions(const QString& connectionId) const;
        QPointF calculateHiddenWirePointPositionForEndpoint(const QString& connectionId, int endpointSide) const;
        QPointF hiddenWirePointOutwardDirection(const QRectF& componentSceneRect, const QPointF& endpointAnchorScenePos) const;
        
        void logPhase75HiddenWirePointOutwardOffsetApplied(
            const QString& connectionId,
            int endpointSide,
            bool offsetApplied,
            const QString& positionPolicy,
            const QString& reason = QString()) const;

        void syncHiddenWireHandleStubsForConnection(const QString& connectionId, bool recomputed);
        QString hiddenWireEndpointSideName(int endpointSide) const;
        void recomputeHiddenWirePointPositionsForConnection(const QString& connectionId);
        void recomputeAllHiddenWirePointPositions();
        //void logPhase75HiddenWirePointReady() const;
        //void logPhase75HiddenWirePointFailClosed(const QString& reason,
        //    const QString& connectionId = QString()) const;
        void logPhase75HiddenWirePointVisibilitySynced(bool visibilityReset) const;
        //void logPhase75HiddenWirePointHighlightSynced(
        //    const QString& selectedComponentInstanceId,
        //    int relatedHiddenPointCount,
        //    int highlightedHiddenPointCount,
        //    bool highlightReset) const;
        //void logPhase75HiddenWirePointPositionRecomputed(
        //    const QString& connectionId,
        //    const QString& positionPolicy) const;
        //void logPhase75HiddenWireRevealPreviewBoundaryGuard() const;
        //void logPhase75HiddenWirePointBoundaryGuard() const;
        //void logPhase75SWToolSemanticsReady() const;
        //void logPhase75SWBusInterfaceWireSemanticsReady() const;
        //void logPhase75SWHiddenHandlePreviewSemanticsReady() const;
        //void logPhase75SWToolBoundaryGuard() const;
        //void logPhase75SWToolFailClosed(const QString& reason,
        //    const QString& connectionId = QString()) const;
        //void logPhase7WireControlBoundaryGuard() const;
        //void logPhase7WireControlFailClosed(const QString& reason) const;
        //void logPhase7BWireControlBoundaryGuard() const;

        bool beginIpBlockPressIfEligible(const SchematicTargetSummary& targetSummary, const QPointF& scenePos, int modifierFlags);
        bool updateIpBlockMove(const QPointF& scenePos);
        bool commitIpBlockMove(const QPointF& scenePos);

        void pushComponentBlockMoveUndoCommand(const QString& componentInstanceId,
            const QPointF& beforeScenePos,
            const QPointF& afterScenePos);
        
        bool applyComponentBlockMoveForUndoRedo(const QString& componentInstanceId,
            const QPointF& expectedScenePos,
            const QPointF& targetScenePos,
            const QString& phase);
        
        void pushComponentBlockGroupMoveUndoCommand(const QStringList& componentInstanceIds,
            const QList<QPointF>& beforeScenePositions,
            const QList<QPointF>& afterScenePositions,
            const QString& draggedComponentInstanceId);
        
        bool applyComponentBlockGroupMoveForUndoRedo(const QStringList& componentInstanceIds,
            const QList<QPointF>& expectedScenePositions,
            const QList<QPointF>& targetScenePositions,
            const QString& phase);
        
        void pushTopIoMoveUndoCommand(const QString& topIoIdentity,
            const QPointF& beforeScenePos,
            const QPointF& afterScenePos);
        
        bool applyTopIoMoveForUndoRedo(const QString& topIoIdentity,
            const QPointF& expectedScenePos,
            const QPointF& targetScenePos,
            const QString& phase);

public:
    enum Phase8AConnectedTopIoDependencyClass
    {
        Phase8ADependencyPersistedAwmOnly,
        Phase8ADependencyMatchedAwmIpxact,
        Phase8ADependencyIpxactOnlyActiveHier
    };

    struct Phase8AConnectedTopIoDependency
    {
        Phase8AConnectedTopIoDependencyClass dependencyClass = Phase8ADependencyPersistedAwmOnly;
        QString connectionId;
        SchematicEndpointIdentity sourceEndpoint;
        SchematicEndpointIdentity targetEndpoint;
        QString matchedIpxactInterconnectionIdentity;
        QString matchedIpxactCanonicalEndpointPairKey;
        QString ipxactOnlyActiveHierInterconnectionIdentity;
        QString ipxactOnlyActiveHierActiveComponentRef;
        QString ipxactOnlyActiveHierActiveBusRef;
        QString ipxactOnlyActiveHierHierBusRef;
        QString ipxactOnlyActiveHierCanonicalEndpointPairKey;
    };

private:
    bool applyMixedComponentTopIoGroupMoveForUndoRedo(
        const QList<int>& targetTypes,
        const QStringList& stableIdentities,
        const QList<QPointF>& expectedScenePositions,
        const QList<QPointF>& targetScenePositions,
        const QList<Phase8AConnectedTopIoDependency>& connectedDependencies,
        const QString& phase);
        void pushMixedComponentTopIoGroupMoveUndoCommand(
        const QList<int>& targetTypes,
        const QStringList& stableIdentities,
        const QList<QPointF>& beforeScenePositions,
        const QList<QPointF>& afterScenePositions,
        const QList<Phase8AConnectedTopIoDependency>& connectedDependencies);
        SchematicTopIoBlockItem* topIoItemForIdentity(const QString& topIoIdentity) const;
        bool commitIpBlockClickSelection();
        void cancelIpBlockMove(const QString& reason);

        struct CtrlBlockToggleIntent
        {
            bool active = false;
            SchematicSelectionTargetRef target;
            SchematicSelectionTargetRef rawTarget;
            QPointF pressScenePos;
            int modifierFlags = 0;
            bool normalizedFromPort = false;
            bool movementExceeded = false;
        };

        bool beginCtrlBlockToggleIntentIfEligible(const SchematicTargetSummary& targetSummary, const QPointF& scenePos, int modifierFlags);
        SchematicSelectionTargetRef normalizedCtrlBlockToggleTarget(const SchematicSelectionTargetRef& target, bool* normalizedFromPort) const;
        bool isCtrlBlockToggleTargetCompatible(const SchematicSelectionTargetRef& target) const;
        bool commitCtrlBlockToggleIntent();
        void resetCtrlBlockToggleIntent();

        struct Phase8AGroupMoveEntry
        {
            SchematicComponentBlockItem* item;
            QString componentInstanceId;
            QPointF originalPos;
        };

        struct Phase8AMixedGroupMoveEntry
        {
            enum TargetType
            {
                ComponentBlock = 0,
                TopIoBlock = 1
            };

            TargetType targetType;
            SchematicComponentBlockItem* item;
            QString stableIdentity;
            QPointF beforePosition;
        };

        enum Phase8ATopIoConnectionAdmissionStatus
        {
            Phase8ATopIoClearlyUnconnected,
            Phase8ATopIoPersistedAwmOnlyConnected,
            Phase8ATopIoMatchedAwmIpxactConnected,
            Phase8ATopIoIpxactOnlyActiveHierConnected,
            Phase8ATopIoMixedAwmOnlyMatchedConnected,
            Phase8ATopIoMixedAuthorityConnected,
            Phase8ATopIoConnectionAmbiguous
        };

        struct Phase8AAwmConnectionAuthority
        {
            QString connectionId;
            SchematicEndpointIdentity sourceEndpoint;
            SchematicEndpointIdentity targetEndpoint;
            bool endpointsResolved = false;
        };
        struct Phase8AMatchedIpxactAuthority
        {
            QString interconnectionIdentity;
            QString canonicalEndpointPairKey;
            bool canonicalTopIoMatchedForm = false;
        };
        struct Phase8ATopIoConnectionAdmissionResult
        {
            Phase8ATopIoConnectionAdmissionStatus status;
            QString reason;
            QList<Phase8AConnectedTopIoDependency> connectedDependencies;
        };
        bool preparePhase8AGroupMoveIfEligible(const SchematicSelectionTargetRef& target,
            SchematicComponentBlockItem* pressedBlock);
        void resetPhase8AGroupMoveState();
        Phase8ATopIoConnectionAdmissionResult classifyCanonicalTopIoConnectionAdmission(
            const QString& topIoIdentity) const;
        bool validatePhase8AConnectedTopIoDependency(
            const QString& topIoIdentity,
            const Phase8AConnectedTopIoDependency& dependency,
            QString* rejectionReason) const;
        bool resolvePhase8AExactMatchedIpxactAuthority(
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            QString* matchedInterconnectionIdentity,
            QString* canonicalEndpointPairKey,
            QString* rejectionReason) const;
        bool resolvePhase8AExactIpxactOnlyActiveHierAuthority(
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            QString* interconnectionIdentity,
            QString* activeComponentRef,
            QString* activeBusRef,
            QString* hierBusRef,
            QString* canonicalEndpointPairKey,
            QString* rejectionReason) const;
        SchematicWireItem* resolvePhase8AExactProjectedWire(
            const QString& connectionId,
            const SchematicConnectionRecord& record,
            QString* rejectionReason) const;
        SchematicPortItem* resolvePhase8AEndpointPort(
            const SchematicEndpointIdentity& endpoint) const;
        bool revalidatePhase8AConnectedTopIoDependencies(
            const QString& topIoIdentity,
            const QList<Phase8AConnectedTopIoDependency>& frozenDependencies,
            QString* rejectionReason) const;
        QStringList phase8AMovedOwnerIds(const QStringList& stableIdentities) const;
        QStringList phase8AAffectedWireIdsForMovedOwners(
            const QStringList& movedOwnerIds) const;
        int refreshPhase8AWiresByConnectionId(const QStringList& connectionIds,
            const QString& reason);
        SchematicComponentBlockItem* phase8AMoveOwnerForTarget(
            const SchematicSelectionTargetRef& target,
            QString* ownerId = nullptr,
            bool* topIoOwner = nullptr) const;
        bool isPhase8ASingleMoveOwnerAllowed(const SchematicSelectionTargetRef& target) const;
        int updatePhase8AConnectedWiresForMovedOwner(const QString& ownerId, const QString& reason);
        Phase8BDeleteOwner resolvePhase8BDeleteOwner() const;
        //void logPhase8BDeleteOwnerTrace(const Phase8BDeleteOwner& owner) const;
        bool deletePhase8BVisibleWireRuntime(SchematicWireItem* wire, const QString& reason);
        bool deletePhase8BComponentBlockRuntime(
            SchematicComponentBlockItem* block,
            const QString& componentInstanceId,
            const ConnectedComponentBlockDeleteUndoState* transactionalState = nullptr,
            bool deferSuccessDirtyIntent = false,
            QStringList* appliedConnectionIds = nullptr);
        bool deleteSingleUnconnectedComponentBlockForCut(
            const QString& componentInstanceId);
        QStringList phase8BConnectionIdsForComponent(const QString& componentInstanceId) const;
        bool cleanupPhase8BConnectionRuntime(const QString& connectionId,
            const QString& reason);
        void logPhase8BDeleteCleanupSummary(const QStringList& scopedConnectionIds,
            const QString& reason) const;
        //void logPhase8AScopeReady() const;
        //void logPhase8ASelectionMoveBoundary() const;
        //void logPhase8ABoundaryGuard() const;
        //void logPhase8CSelectionOwnershipContract() const;
        void logPhase8CSelectionStateTrace(const QString& reason) const;
        void logPhase8CMixedSelectionGuard(const QString& reason,
            bool actionAllowed,
            bool moveAllowed,
            bool deleteAllowed) const;
        //void logPhase8CStaleSelectionCleanup(const QString& reason,
        //    bool staleAuthoritySelectionCleared,
        //    bool staleQtSelectionCleared,
        //    bool overlaySynced) const;
        //void logPhase8CMoveSelectionStability(const QString& reason) const;
        //void logPhase8CDeleteSelectionStability(const QString& reason) const;
        //void logPhase8CBoundaryGuard() const;
        //void logPhase8BScopeReady() const;
        //void logPhase8BDeleteBoundary(const QString& reason,
        //    const Phase8BDeleteOwner& owner) const;
        //void logPhase8BBoundaryGuard() const;
        int phase8ELiveWireItemCount() const;
        int phase8EHiddenWireStubCount() const;
        //void logPhase8EWireViewScopeReady() const;
        //void logPhase8EDiagnosticLogPolicy() const;
        void logPhase8EVisibilityState(const QString& action,
            int affectedWireCount,
            int visibleWireCountBefore,
            int hiddenWireCountBefore) const;
        void logPhase8EHighlightState(const QString& action, int affectedWireCount) const;
        void logPhase8EDeletedWireExclusion(const QString& reason, const QString& deletedConnectionId) const;

        void logPhase8EWireHideShowPerformance(const QString& action,
            int affectedWireCount,
            int hiddenPointCountBefore,
            int hiddenStubCountBefore,
            qint64 elapsedMs) const;

        //void logPhase8EBoundaryGuard() const;
        //void logPhase8FPerformanceScopeReady() const;
        //void logPhase8FWaBatchSyncReady() const;

        void logPhase8FWireHideShowOptimized(const QString& action,
            int totalLiveWireItems,
            int processedWireCount,
            int affectedWireCount,
            int hiddenPointCountBefore,
            int hiddenStubCountBefore,
            bool fullResyncSkipped,
            bool fallbackFullResyncUsed,
            qint64 elapsedMs) const;
        
        //void logPhase8FHiddenPointSyncResult(const QString& action,
        //    bool allLiveWiresProcessed,
        //    int failedHiddenSyncCount,
        //    bool staleHiddenArtifactSuspected,
        //    int deletedWireCandidateCount,
        //    bool safeToSkipFullResync,
        //    bool fullResyncSkipped) const;

        //void logPhase8FBoundaryGuard() const;
        //void logPhase9AScopeReady() const;
        void logPhase9ARuntimeEditStateSnapshot(
            const QString& reason,
            int deletedRuntimeObjectDiagnosticCount = 0,
            int connectionCleanupDiagnosticCount = 0,
            int designGraphEdgeCleanupDiagnosticCount = 0) const;

        //void logPhase9ABoundaryGuard() const;
        //void logPhase9BScopeReady() const;

        void logPhase9BSerializerDryRunResult(
            const QString& reason,
            int excludedDeleteDiagnosticCount = 0,
            int excludedConnectionCleanupDiagnosticCount = 0,
            int excludedDesignGraphEdgeCleanupDiagnosticCount = 0) const;

        //void logPhase9BBoundaryGuard() const;
        //void logPhase9C1ScopeReady() const;

        void logPhase9C1OfficialWritebackCandidateResult(
            const QString& reason,
            int excludedDeleteDiagnosticCount = 0,
            int excludedConnectionCleanupDiagnosticCount = 0,
            int excludedDesignGraphEdgeCleanupDiagnosticCount = 0) const;

        //void logPhase9C1BoundaryGuard() const;
        void logPhase9C2FileWriteSafetyBoundary(const QString& resolvedDesignXmlPath) const;
        //void logPhase9C2BoundaryGuard() const;
        bool snapshotPhase9D1F2ConnectionDeleteIntent(const QString& connectionId, SchematicConnectionDeleteIntent* intent) const;
        QString classifyPhase9D1F2DeleteTarget(
            const QString& connectionId,
            bool* awmConnectionRowExistsBeforeDelete,
            bool* matchingIpxactInterconnectionExistsBeforeDelete,
            QStringList* diagnostics) const;
        bool registerPhase9D1F2AwmOnlyDeleteIntent(
            const SchematicConnectionDeleteIntent& intent,
            bool* duplicateDeleteIntentDetected);
        bool resolvePhase9D1F3ExactIpxactInterconnectionDelete(
            SchematicConnectionDeleteIntent* intent) const;
        bool resolveAwm003C2ActiveActiveDelete(
            SchematicConnectionDeleteIntent* intent,
            bool awmConnectionRowExistsForPair) const;
        bool resolveAwm003C3ActiveHierDelete(
            SchematicConnectionDeleteIntent* intent,
            bool awmConnectionRowExistsForPair) const;
        bool resolveAwm004DependentWireDeleteIntent(
            const QString& connectionId,
            SchematicConnectionDeleteIntent* intent) const;
        bool resolveAwm004ComponentInstanceDeleteAuthority(
            const QString& componentInstanceId,
            SchematicComponentDeleteIntent* intent) const;
        void removePhase9D1F2DeleteIntent(const QString& connectionId);
        QStringList phase9D1F2AwmOnlyDeleteIntentIds() const;
        SchematicAwmWritebackCandidate collectPhase9C1OfficialWritebackCandidate() const;
        SchematicAwmWritebackCandidate collectPhase9C4RuntimeLayoutMeaningSnapshot() const;
        //void logPhase9C3ScopeReady() const;
        //void logPhase9C3ControlledWritebackResult(
        //    const SchematicIpxactControlledWritebackResult& result,
        //    const SchematicAwmWritebackCandidate& candidate) const;
        void logPhase9D1AConnectionIdentityCandidateDryRun(const QString& reason) const;
        //void logPhase9D1ABoundaryGuard() const;
        void logPhase9DPreFix2TargetPickEvidence(
            const QString& eventPhase,
            const QPointF& scenePos,
            const SchematicTargetSummary& targetSummary) const;
        void rememberPhase9DPreFix2PreviewSnapshot(
            const QPointF& scenePos,
            SchematicPortItem* targetPort,
            const QString& connectionKind,
            bool validationAccepted);
        void clearPhase9DPreFix2PreviewSnapshot();
        void logPhase9DPreFix2PreviewCommitComparison(
            const SchematicInterpretationContext& context,
            const QString& targetMissingCause) const;
        void logPhase9DPreFix2cConnectionEventLifecycle(
            const QString& eventPhase,
            const QPointF& scenePos,
            const SchematicInterpretationContext& context,
            const QString& sessionState,
            const QString& gestureActiveBefore,
            const QString& gestureActiveAfter,
            bool sessionClearObserved,
            const QString& sessionClearReason) const;
        void logPhase9DPreFix2cPreviewWireLifecycle(
            const QString& eventPhase,
            const QString& previewWireExistsBefore,
            const QString& previewWireExistsAfter,
            const QString& previewWireCreated,
            const QString& previewWireUpdated,
            const QString& previewWireCleared,
            const QString& previewWireClearReason,
            const QString& connectionId) const;
        //void logPhase9DPreFix2cBusInterfaceVisualUx(
        //    const QString& eventPhase,
        //    bool hoverTargetIsBusInterface,
        //    bool validationAcceptedForBusInterface,
        //    const QString& busInterfaceVisualStateSet,
        //    const QString& busInterfaceVisualStateCleared,
        //    const QString& sourcePortVisualStateSet,
        //    const QString& targetPortVisualStateSet,
        //    const QString& visualStateClearReason) const;
        void rememberPhase9DPreFix2cLastMove(
            const QPointF& scenePos,
            const SchematicInterpretationContext& context,
            bool acceptedDryRun);
        void clearPhase9DPreFix2cLastMoveSnapshot();
        void logPhase9DPreFix2cReleaseCommitContinuity(
            const SchematicInterpretationContext& context,
            bool releaseCreateAttempted,
            const QString& releaseCreateBlockedReason) const;
        void logPhase9C4ScopeReady() const;
        //void logPhase9C4ReloadRoundTripResult(
        //    const AwmSchematicReloadVerificationResult& result,
        //    const QString& approvedTargetPath) const;
        void logPhase9D1F2R5R1CrashFence(const QString& fenceStage,
            const QString& targetDesignPath,
            bool safePointReached) const;
        bool logPhase9D1F2R5R1PostReconstructionLifetimeAudit(
            const QString& targetDesignPath) const;
        bool logPhase9D1F2R5R1ContainerConsistencyAudit() const;
        bool logPhase9D1F2R5R1WireItemOwnershipAudit() const;
        //void logPhase9D1F2R5R1SafeAuditIteration(int wireMapKeysSnapshotCount,
        //    int recordIdsSnapshotCount,
        //    int graphIdsSnapshotCount) const;
        //void logPhase9D1F2R5R1DeferredCallbackGuard(const QString& callbackName,
        //    bool targetAliveAtCallback,
        //    bool sceneAliveAtCallback,
        //    bool viewAliveAtCallback,
        //    bool callbackExecuted,
        //    bool callbackSkippedDueToDeadTarget,
        //    const QString& callbackFailureReason) const;
        void logPhase9D1F2R5R1VerificationSafetyDecision(
            bool postReconstructionLifetimeSafe,
            bool runtimeContainersAligned,
            bool deferredCallbacksGuarded,
            bool wireItemOwnershipSafe) const;
        bool handlePhase6GConnectionCreate(const SchematicInterpretationContext& context,
            const QPointF& scenePos);
        void recordPhase6JConnectionCreateUndoCandidate(
            const SchematicConnectionSession::CreateResult& createResult,
            SchematicPortItem* sourcePort,
            SchematicPortItem* targetPort);
        //void logPhase6JConnectionCreateUndoPolicy(bool undoableCandidate) const;
        //void logPrePhase8Dl1BoundaryGuard() const;
        void recordPhase6JComponentMoveUndoCandidate(SchematicComponentBlockItem* block,
            const QPointF& beforeScenePos,
            const QPointF& afterScenePos);
        //void logPhase6JComponentMoveUndoPolicy(bool undoableCandidate) const;
        QPointF sceneCenterPoint() const;
        SchematicTargetSummary resolvePhase5TargetSummary(QGraphicsSceneMouseEvent* event) const;
        SchematicTargetSummary resolvePhase5TargetSummaryAt(const QPointF& scenePos) const;

    private:
        QRectF logicalCanvasRect_;
        SchematicGridRenderer gridRenderer_;
        SchematicSceneGraphAdapter sceneGraphAdapter_;
        SchematicTopIoBlockItem* topIoBlockItem_;
        SchematicComponentBlockItem* sampleComponentBlockItem_;
        bool dl1ReadOnlyReconstructionApplied_;
        SchematicComponentVLNVRegistry componentVLNVRegistry_;
        SchematicComponentClipboardState componentClipboardState_;
        QUndoStack undoStack_;
        quint64 nextRuntimePasteGeneration_ = 1;
        QHash<QString, RuntimePasteProvenance> runtimePasteProvenanceByComponentId_;
        SchematicInterfaceBindingModel interfaceBindingModel_;
        SchematicConnectorInterfaceMap connectorInterfaceMap_;
        SchematicInterfaceMetadataResolver interfaceMetadataResolver_;
        SchematicInterfaceVisualAnnotationResolver interfaceAnnotationResolver_;
        bool annotationRefreshCommitGateOpen_;
        SchematicTargetResolver targetResolver_;
        QString phase9C3AApprovedDesignXmlPath_;
        VLNV phase9C3AApprovedDesignVlnv_;
        QString phase9D1F2R2ReloadSourceXmlPath_;
        QString phase9D1F2R2ClassificationSourceBeforeAlignment_;
        QStringList phase9D1F2R2ReloadAwmConnectionIds_;
        QStringList phase9D1F2R2ReloadAwmOnlyConnectionIds_;
        QStringList phase9D1F2R2ReloadMatchedConnectionIds_;
        QList<Phase8AAwmConnectionAuthority> phase8AReloadAwmConnectionAuthorities_;
        QList<Phase8AMatchedIpxactAuthority> phase8AMatchedIpxactAuthorities_;
        bool phase9D1F2R2ReloadAwmConnectionsFound_;
        bool phase9D1F2R2ReloadMatchedEvidenceAvailable_;
        int phase9D1F2R2ReloadAwmConnectionRowCount_;
        bool phase9D1F2R2ClassificationLookupSourceChanged_;
        bool phase9D1F2R2SourceAlignmentFixApplied_;
        QStringList phase9D1F2R5IpxactOnlyRuntimeConnectionIds_;
        QHash<QString, QString> phase9D1F2R5RuntimeEndpointPairKeyByConnectionId_;
        QHash<QString, QString> phase9D1F3IpxactEndpointPairKeyByInterconnectionName_;
        bool phase9D1F2R5DesignOpenedOnce_;
        bool phase9D1F2R5ReloadInProgress_;
        AL_KactusAPI::LibraryInterface* phase9DPreFix3ActualReopenConsumerLibrary_;
        SchematicSelectionAuthority selectionAuthority_;
        SchematicSelectionOverlaySync selectionOverlaySync_;
        SchematicScenePhase5Bridge phase5Bridge_;
        SchematicConnectionSession phase6GConnectionSession_;
        SchematicPlacementUndoController phase6JPlacementUndoController_;
        SchematicMoveUndoController phase6JMoveUndoController_;
        SchematicConnectionUndoController phase6JConnectionUndoController_;
        SchematicToolType activeTool_;
        QList<SchematicPortItem*> endpointPreviewPorts_;
        QHash<QString, SchematicWireItem*> phase6GWireItemsByConnectionId_;
        QVector<SchematicDesignAbnormalIssue> ignoredAbnormalIssues_;
        QVector<QGraphicsItem*> abnormalOverlayItems_;
        SchematicDesignDiagramColorProfile colorProfile_;
        QHash<QString, QList<SchematicHiddenWirePointItem*> > hiddenWirePointItemsByConnectionId_;
        QHash<QString, QList<QGraphicsLineItem*> > hiddenWireStubItemsByConnectionId_;
        QHash<QString, SchematicConnectionDeleteIntent> phase9D1F2AwmOnlyDeleteIntentsByConnectionId_;
        QHash<QString, SchematicComponentDeleteIntent> awm004ComponentDeleteIntentsByComponentId_;
        QString activeInteractionComponentId_;
        QString activeHiddenRevealConnectionId_;
        SchematicSelectionTargetRef selectBusInterfaceWireSelectionGuardTarget_;
        QSet<QString> selectBusInterfaceWireSelectionGuardConnectionIds_;
        bool selectBusInterfaceClickSuppressWireItemSelection_;
        QString selectBusInterfaceClickGuardTargetId_;
        QSet<QString> selectBusInterfaceClickGuardConnectionIds_;
        mutable bool phase75SW5ClassificationReadyLogged_;
        mutable bool phase75SW5ResetFunctionsSeparatedLogged_;
        bool phase75SW5ClockHighlightFilterEnabled_;
        bool phase75SW5ResetHighlightFilterEnabled_;
        bool phase7AllWiresHidden_;
        SchematicWireItem* phase6GPreviewWire_;
        QString phase6GPreviewSnapKey_;
        bool phase6GPreviewMagnetSnapActive_;
        Phase6GLastCompatibleSnapTarget phase6GLastCompatibleSnapTarget_;
        bool phase6GReleaseFallbackActive_;
        SchematicPortItem* pendingBusInterfacePreviewSource_;
        QPointF busInterfacePreviewPressScenePos_;
        bool pendingBusInterfacePreviewActive_;
        bool busInterfacePreviewActive_;
        // PHASE9D_PRE_FIX2 diagnostic-only state. Never used to create or retarget a connection.
        bool phase9dPreFix2LastPreviewTargetAvailable_;
        bool phase9dPreFix2LastPreviewValidationAccepted_;
        bool phase9dPreFix2LastPreviewEndpointComplete_;
        bool phase9dPreFix2LastPreviewIsTopIo_;
        QString phase9dPreFix2LastPreviewOwnerBlockType_;
        QString phase9dPreFix2LastPreviewOwnerBlockId_;
        QString phase9dPreFix2LastPreviewPortId_;
        QString phase9dPreFix2LastPreviewConnectionKind_;
        QPointF phase9dPreFix2LastPreviewScenePos_;
        // PHASE9D_PRE_FIX2C diagnostic-only state. Never used to create, retain, retarget, or clear a connection.
        bool phase9dPreFix2cLastMoveAcceptedDryRun_;
        bool phase9dPreFix2cLastMoveSourceComplete_;
        bool phase9dPreFix2cLastMoveTargetComplete_;
        QString phase9dPreFix2cLastMoveSourceEndpoint_;
        QString phase9dPreFix2cLastMoveTargetEndpoint_;
        QPointF phase9dPreFix2cLastMoveScenePos_;
        bool phase9dPreFix2cLastPreviewWireExists_;
        QString phase9dPreFix2cLastPreviewWireConnectionId_;
        SchematicComponentBlockItem* movingIpBlockItem_;
        QString movingIpBlockId_;
        SchematicSelectionTargetRef movingIpBlockTarget_;
        int movingIpBlockModifierFlags_;
        QPointF movingIpBlockPressScenePos_;
        QPointF movingIpBlockOriginalPos_;
        bool pendingIpBlockPressActive_;
        bool movingIpBlockActive_;
        bool movingIpBlockTopIoOwner_;
        QList<Phase8AGroupMoveEntry> phase8AGroupMoveEntries_;
        bool phase8AGroupMoveActive_;
        QList<Phase8AMixedGroupMoveEntry> phase8AMixedGroupMoveEntries_;
        QList<Phase8AConnectedTopIoDependency> phase8AMixedConnectedTopIoDependencies_;
        bool phase8AMixedGroupMoveActive_;
        CtrlBlockToggleIntent ctrlBlockToggleIntent_;

    public:
        bool resolveComponentInstance(
            const QString& componentInstanceId,
            QSharedPointer<AL_IPXACTModels::ComponentInstance>& componentInstance,
            QSharedPointer<const AL_IPXACTModels::Component>& component) const;
        
        bool resolveConnectionRecord(const QString& connectionId, SchematicConnectionRecord& connectionRecord) const;

        SchematicComponentBlockItem* componentBlockForAutoConnector(const QString& componentInstanceId) const;

        QList<SchematicInterfaceDescriptor> interfaceDescriptorsForAutoConnector(const QString& componentInstanceId) const;
        
        bool requestOpenSchematicAutoConnector(const SchematicSelectionTargetRef& contextTarget);

        QList<SchematicInterfaceDescriptor> autoConnectorComponentInterfaces(const QString& componentInstanceId) const;
        QList<SchematicInterfaceDescriptor> autoConnectorTopIoInterfaces() const;
        QList<SchematicConnectionRecord> autoConnectorConnectionRecords() const;

        int applyAutoConnectorConnectionRequests(const QVector<SchematicConnectionCreateRequest>& requests, QStringList* failureReasons = nullptr);

    private:
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstanceForName(const QString& instanceName) const;
        QSharedPointer<const AL_IPXACTModels::Component> componentForInstance(const QSharedPointer<AL_IPXACTModels::ComponentInstance>& componentInstance) const;
        void notifyPrimaryComponentSelection();

    private:
        QSharedPointer<const AL_IPXACTModels::Design> resolvedDesignForInstanceEditor_;
        QSharedPointer<const AL_IPXACTModels::Component> resolvedDesignComponentForAutoConnector_;
        AL_KactusAPI::LibraryInterface* libraryForInstanceEditor_;
        QHash<QString, QSharedPointer<const AL_IPXACTModels::Component>> componentModelsByInstanceId_;
        QHash<QString, QSharedPointer<AL_IPXACTModels::ComponentInstance>> runtimeComponentInstancesByInstanceId_;

    signals:
        void componentInstanceSelected(const SchematicSelectionTargetRef& target);
        void componentInstanceSelectionCleared();

        void connectionSelected(const SchematicSelectionTargetRef& target);
        void connectionSelectionCleared();

        void schematicAutoConnectorRequested(SchematicAutoConnectorContext context);
    };
}



