#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionSession.h>

#include <UI/SchematicEditor/SchematicConnectionCreateRequest.h>
#include <UI/SchematicEditor/SchematicConnectionPairValidator.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase6AConnectionSession, "phase6a.connectionsession")

    namespace
    {
        QString awmPhase9DPreFix2cBoolText(bool value)
        {
            return value ? QStringLiteral("true") : QStringLiteral("false");
        }

        QString awmPhase9DPreFix2cInputEventName(SchematicInputEventType eventType)
        {
            switch (eventType)
            {
            case SchematicInputEventType::MousePress:
                return QStringLiteral("press");
            case SchematicInputEventType::MouseMove:
                return QStringLiteral("move");
            case SchematicInputEventType::MouseRelease:
                return QStringLiteral("release");
            default:
                return QStringLiteral("unknown");
            }
        }

        bool awmPhase9DPreFix2cEndpointComplete(const SchematicSelectionTargetRef& ref)
        {
            return ref.kind() == SchematicSelectableKind::Port &&
                !ref.componentInstanceId().trimmed().isEmpty() &&
                !ref.connectorId().trimmed().isEmpty() &&
                !ref.interfacePath().trimmed().isEmpty();
        }

        SchematicEndpointIdentity::Mode awmValidationModeFromRef(const QString& connectorId, const QString& interfacePath)
        {
            const QString connector = connectorId.toLower();
            const QString path = interfacePath.toLower();

            if (path.contains(QStringLiteral("/businterface/")))
            {
                if (connector.contains(QStringLiteral("master")) || connector.contains(QStringLiteral("_m")) || connector.startsWith(QStringLiteral("m_")))
                {
                    return SchematicEndpointIdentity::ModeMaster;
                }

                if (connector.contains(QStringLiteral("slave")) || connector.contains(QStringLiteral("_s")) || connector.startsWith(QStringLiteral("s_")))
                {
                    return SchematicEndpointIdentity::ModeSlave;
                }
            }

            return SchematicEndpointIdentity::ModeSystem;
        }

        SchematicEndpointIdentity::Direction awmValidationDirectionFromRef(const QString& connectorId, const QString& interfacePath, SchematicEndpointIdentity::Mode mode, bool isTopIo)
        {
            const QString connector = connectorId.toLower();
            const QString path = interfacePath.toLower();

            if (path.contains(QStringLiteral("/businterface/")))
            {
                if (mode == SchematicEndpointIdentity::ModeMaster)
                {
                    return SchematicEndpointIdentity::DirectionOut;
                }

                if (mode == SchematicEndpointIdentity::ModeSlave)
                {
                    return SchematicEndpointIdentity::DirectionIn;
                }

                return SchematicEndpointIdentity::DirectionInOut;
            }

            if (isTopIo)
            {
                return SchematicEndpointIdentity::DirectionInOut;
            }

            if (connector.contains(QStringLiteral("reset")) ||
                connector.contains(QStringLiteral("rst")) ||
                connector.contains(QStringLiteral("clk")) ||
                connector.contains(QStringLiteral("clock")) ||
                connector.contains(QStringLiteral("pclk")) ||
                connector.contains(QStringLiteral("aclk")) ||
                connector.contains(QStringLiteral("preset")) ||
                connector.contains(QStringLiteral("areset")))
            {
                return SchematicEndpointIdentity::DirectionIn;
            }

            if (connector.endsWith(QStringLiteral("_out")) ||
                connector.contains(QStringLiteral("_out_")) ||
                connector.contains(QStringLiteral("output")) ||
                connector.contains(QStringLiteral("data_o")) ||
                connector.contains(QStringLiteral("txd")) ||
                connector.contains(QStringLiteral("tx")) ||
                connector.contains(QStringLiteral("tdo")))
            {
                return SchematicEndpointIdentity::DirectionOut;
            }

            if (connector.endsWith(QStringLiteral("_in")) ||
                connector.contains(QStringLiteral("_in_")) ||
                connector.contains(QStringLiteral("input")) ||
                connector.contains(QStringLiteral("data_i")) ||
                connector.contains(QStringLiteral("rxd")) ||
                connector.contains(QStringLiteral("rx")) ||
                connector.contains(QStringLiteral("tdi")) ||
                connector.contains(QStringLiteral("tms")) ||
                connector.contains(QStringLiteral("tck")))
            {
                return SchematicEndpointIdentity::DirectionIn;
            }

            return SchematicEndpointIdentity::DirectionInOut;
        }

        SchematicEndpointIdentity::Mode awmEndpointModeFromMetadataKey(const QString& modeKey)
        {
            const QString key = modeKey.trimmed();

            if (key == QStringLiteral("master") || key == QStringLiteral("mirroredMaster"))
            {
                return SchematicEndpointIdentity::ModeMaster;
            }

            if (key == QStringLiteral("slave") || key == QStringLiteral("mirroredSlave"))
            {
                return SchematicEndpointIdentity::ModeSlave;
            }

            if (key == QStringLiteral("system") || key == QStringLiteral("mirroredSystem"))
            {
                return SchematicEndpointIdentity::ModeSystem;
            }

            return SchematicEndpointIdentity::ModeUnknown;
        }

        //SchematicEndpointIdentity::Direction awmEndpointDirectionFromMetadataMode(SchematicEndpointIdentity::Mode mode)
        //{
        //    switch (mode)
        //    {
        //    case SchematicEndpointIdentity::ModeMaster:
        //        return SchematicEndpointIdentity::DirectionOut;
        //    case SchematicEndpointIdentity::ModeSlave:
        //        return SchematicEndpointIdentity::DirectionIn;
        //    case SchematicEndpointIdentity::ModeSystem:
        //        return SchematicEndpointIdentity::DirectionInOut;
        //    case SchematicEndpointIdentity::ModeUnknown:
        //    default:
        //        return SchematicEndpointIdentity::DirectionUnknown;
        //    }
        //}

        SchematicEndpointIdentity::Direction awmEndpointDirectionFromMetadataKey(const QString& directionKey)
        {
            const QString key = directionKey.trimmed().toLower();

            if (key == QStringLiteral("in"))
            {
                return SchematicEndpointIdentity::DirectionIn;
            }

            if (key == QStringLiteral("out"))
            {
                return SchematicEndpointIdentity::DirectionOut;
            }

            if (key == QStringLiteral("inout"))
            {
                return SchematicEndpointIdentity::DirectionInOut;
            }

            return SchematicEndpointIdentity::DirectionUnknown;
        }

        QString awmEndpointModeLogKey(SchematicEndpointIdentity::Mode mode)
        {
            switch (mode)
            {
            case SchematicEndpointIdentity::ModeMaster:
                return QStringLiteral("master");
            case SchematicEndpointIdentity::ModeSlave:
                return QStringLiteral("slave");
            case SchematicEndpointIdentity::ModeSystem:
                return QStringLiteral("system");
            case SchematicEndpointIdentity::ModeUnknown:
            default:
                return QStringLiteral("unknown");
            }
        }

        QString awmEndpointDirectionLogKey(SchematicEndpointIdentity::Direction direction)
        {
            switch (direction)
            {
            case SchematicEndpointIdentity::DirectionIn:
                return QStringLiteral("in");
            case SchematicEndpointIdentity::DirectionOut:
                return QStringLiteral("out");
            case SchematicEndpointIdentity::DirectionInOut:
                return QStringLiteral("inout");
            case SchematicEndpointIdentity::DirectionUnknown:
            default:
                return QStringLiteral("unknown");
            }
        }

        //void awmLogEndpointMaterializeReject(const QString& reason, const SchematicSelectionTargetRef& ref)
        //{
        //    qInfo(lcPhase6AConnectionSession) << "[PHASE6_F][ENDPOINT_MATERIALIZE_REJECT]"
        //                                      << "reason=" << reason
        //                                      << "ref=" << (ref.isValid() ? ref.canonicalId() : QStringLiteral("<invalid>"));
        //}
    }

    SchematicConnectionSession::SchematicConnectionSession()
        : state_(Idle)
        , sourcePort_()
        , targetPort_()
        , startEndpoint_()
        , endEndpoint_()
        , connectionRegistry_()
        , designGraphRegistry_()
        , createProofWireCountBefore_(0)
        , createBusInterfaceMetadataValid_(false)
        , createSourceMetadata_()
        , createTargetMetadata_()
        , topIoBusInterfaceCreateAllowance_(false)
        , topIoBusInterfaceCreateAllowanceReason_()
    {

    }

    void SchematicConnectionSession::setCreateProofWireCountBefore(int wireCountBefore)
    {
        createProofWireCountBefore_ = wireCountBefore;
    }

    bool SchematicConnectionSession::createReconstructedConnection(
        const QString& debugId,
        const SchematicEndpointIdentity& sourceEndpoint,
        const SchematicEndpointIdentity& targetEndpoint,
        const SchematicSelectionTargetRef& sourceRef,
        const SchematicSelectionTargetRef& targetRef,
        CreateResult* result)
    {
        if (result == nullptr)
        {
            return false;
        }

        *result = CreateResult();

        SchematicConnectionCreateRequest request;
        request.requestId = debugId.trimmed();
        request.sourceEndpoint = sourceEndpoint;
        request.targetEndpoint = targetEndpoint;
        request.sourceRef = sourceRef;
        request.targetRef = targetRef;
        request.sourceComponentInstanceId = sourceEndpoint.ownerBlockId();
        request.targetComponentInstanceId = targetEndpoint.ownerBlockId();
        request.sourceEndpointRole = QStringLiteral("reconstructedFromFile");
        request.targetEndpointRole = QStringLiteral("reconstructedFromFile");
        request.sourceInterfacePath = sourceRef.interfacePath();
        request.targetInterfacePath = targetRef.interfacePath();
        request.validationStatus = SchematicConnectionCreateRequest::ValidationPass;
        request.debugMetadata = QStringLiteral("dl1-active-active-reconstruction");

        result->recordCountBefore = connectionRegistry_.recordCount();
        result->edgeCountBefore = designGraphRegistry_.edgeCount();

        QString recordFailure;

        result->recordCreated = connectionRegistry_.createRecord(request, &result->record, &recordFailure);

        if (!result->recordCreated)
        {
            result->failureReason = recordFailure;
            result->recordCountAfter = connectionRegistry_.recordCount();
            result->edgeCountAfter = designGraphRegistry_.edgeCount();

            return false;
        }

        QString edgeFailure;

        result->graphEdgeCreated = designGraphRegistry_.createEdgeForConnection(result->record, &result->edge, &edgeFailure);

        if (!result->graphEdgeCreated)
        {
            connectionRegistry_.removeRecordById(result->record.connectionId);

            result->failureReason = edgeFailure;
            result->recordCountAfter = connectionRegistry_.recordCount();
            result->edgeCountAfter = designGraphRegistry_.edgeCount();

            return false;
        }

        result->connectionCreated = true;
        result->recordCountAfter = connectionRegistry_.recordCount();
        result->edgeCountAfter = designGraphRegistry_.edgeCount();

        return true;
    }

    bool SchematicConnectionSession::createReconstructedConnectionWithPersistedId(
        const QString& debugId,
        const QString& persistedConnectionId,
        const SchematicEndpointIdentity& sourceEndpoint,
        const SchematicEndpointIdentity& targetEndpoint,
        const SchematicSelectionTargetRef& sourceRef,
        const SchematicSelectionTargetRef& targetRef,
        CreateResult* result)
    {
        if (result == nullptr)
        {
            return false;
        }

        *result = CreateResult();

        const QString normalizedConnectionId = persistedConnectionId.trimmed();

        if (normalizedConnectionId.isEmpty())
        {
            result->failureReason = QStringLiteral("persisted-connection-id-empty");

            return false;
        }

        SchematicConnectionCreateRequest request;
        request.requestId = debugId.trimmed();
        request.sourceEndpoint = sourceEndpoint;
        request.targetEndpoint = targetEndpoint;
        request.sourceRef = sourceRef;
        request.targetRef = targetRef;
        request.sourceComponentInstanceId = sourceEndpoint.ownerBlockId();
        request.targetComponentInstanceId = targetEndpoint.ownerBlockId();
        request.sourceEndpointRole = QStringLiteral("reconstructedFromFile");
        request.targetEndpointRole = QStringLiteral("reconstructedFromFile");
        request.sourceInterfacePath = sourceRef.interfacePath();
        request.targetInterfacePath = targetRef.interfacePath();
        request.validationStatus = SchematicConnectionCreateRequest::ValidationPass;
        request.debugMetadata = QStringLiteral("d1e3-persisted-id-primary-reconstruction");

        result->recordCountBefore = connectionRegistry_.recordCount();
        result->edgeCountBefore = designGraphRegistry_.edgeCount();

        QString recordFailure;

        const bool recordReady = connectionRegistry_.createRecordWithPersistedConnectionId(request, normalizedConnectionId, &result->record, &recordFailure);
        
        result->recordCreated = recordReady && connectionRegistry_.recordCount() > result->recordCountBefore;
        
        if (!recordReady)
        {
            result->failureReason = recordFailure;
            result->recordCountAfter = connectionRegistry_.recordCount();
            result->edgeCountAfter = designGraphRegistry_.edgeCount();

            return false;
        }

        if (designGraphRegistry_.containsConnectionEdge(result->record.connectionId))
        {
            result->graphEdgeCreated = false;
            result->connectionCreated = true;
            result->recordCountAfter = connectionRegistry_.recordCount();
            result->edgeCountAfter = designGraphRegistry_.edgeCount();

            return true;
        }

        QString edgeFailure;

        result->graphEdgeCreated = designGraphRegistry_.createEdgeForConnection(result->record, &result->edge, &edgeFailure);

        if (!result->graphEdgeCreated)
        {
            if (result->recordCreated)
            {
                connectionRegistry_.removeRecordById(result->record.connectionId);
            }

            result->failureReason = edgeFailure;
            result->recordCountAfter = connectionRegistry_.recordCount();
            result->edgeCountAfter = designGraphRegistry_.edgeCount();

            return false;
        }

        result->connectionCreated = true;
        result->recordCountAfter = connectionRegistry_.recordCount();
        result->edgeCountAfter = designGraphRegistry_.edgeCount();

        return true;
    }

    bool SchematicConnectionSession::seedConnectionIssuerFromPersistedIds(const QStringList& persistedConnectionIds)
    {
        return connectionRegistry_.seedIssuerFromPersistedConnectionIds(persistedConnectionIds);
    }

    QString SchematicConnectionSession::nextIssuedConnectionIdPreview() const
    {
        return connectionRegistry_.nextConnectionIdPreview();
    }

    void SchematicConnectionSession::completeCreateProofWireCountAfter(CreateResult* result, int wireCountAfter) const
    {
        if (result == nullptr)
        {
            return;
        }

        result->wireCountAfter = wireCountAfter;
    }

    //void SchematicConnectionSession::setCreateBusInterfaceMetadata(
    //    const SchematicSelectionTargetRef& sourceRef,
    //    const QString& sourceModeKey,
    //    const QString& sourceBusTypeKey,
    //    const QString& sourceAbstractionTypeKey,
    //    const SchematicSelectionTargetRef& targetRef,
    //    const QString& targetModeKey,
    //    const QString& targetBusTypeKey,
    //    const QString& targetAbstractionTypeKey)
    //{
    //    createBusInterfaceMetadataValid_ = true;
    //    createSourceMetadata_.ref = sourceRef;
    //    createSourceMetadata_.modeKey = sourceModeKey.trimmed();
    //    createSourceMetadata_.busTypeKey = sourceBusTypeKey.trimmed();
    //    createSourceMetadata_.abstractionTypeKey = sourceAbstractionTypeKey.trimmed();
    //    createTargetMetadata_.ref = targetRef;
    //    createTargetMetadata_.modeKey = targetModeKey.trimmed();
    //    createTargetMetadata_.busTypeKey = targetBusTypeKey.trimmed();
    //    createTargetMetadata_.abstractionTypeKey = targetAbstractionTypeKey.trimmed();
    //}

    void SchematicConnectionSession::setCreateBusInterfaceMetadata(
        const SchematicSelectionTargetRef& sourceRef,
        const QString& sourceModeKey,
        const QString& sourceDirectionKey,
        const QString& sourceBusTypeKey,
        const QString& sourceAbstractionTypeKey,
        const SchematicSelectionTargetRef& targetRef,
        const QString& targetModeKey,
        const QString& targetDirectionKey,
        const QString& targetBusTypeKey,
        const QString& targetAbstractionTypeKey)
    {
        createBusInterfaceMetadataValid_ = true;

        createSourceMetadata_.ref = sourceRef;

        createSourceMetadata_.modeKey = sourceModeKey.trimmed();
        createSourceMetadata_.directionKey = sourceDirectionKey.trimmed();

        createSourceMetadata_.busTypeKey = sourceBusTypeKey.trimmed();
        createSourceMetadata_.abstractionTypeKey = sourceAbstractionTypeKey.trimmed();

        createTargetMetadata_.ref = targetRef;

        createTargetMetadata_.modeKey = targetModeKey.trimmed();
        createTargetMetadata_.directionKey = targetDirectionKey.trimmed();

        createTargetMetadata_.busTypeKey = targetBusTypeKey.trimmed();
        createTargetMetadata_.abstractionTypeKey = targetAbstractionTypeKey.trimmed();
    }

    void SchematicConnectionSession::clearCreateBusInterfaceMetadata()
    {
        createBusInterfaceMetadataValid_ = false;
        createSourceMetadata_ = BusInterfaceEndpointMetadata();
        createTargetMetadata_ = BusInterfaceEndpointMetadata();

        clearTopIoBusInterfaceCreateAllowance();
    }

    void SchematicConnectionSession::setTopIoBusInterfaceCreateAllowance(bool allowed, const QString& reason)
    {
        topIoBusInterfaceCreateAllowance_ = allowed;
        
        topIoBusInterfaceCreateAllowanceReason_ =
            allowed
            ? (reason.trimmed().isEmpty() 
                ? QStringLiteral("top-io-businterface-create")
                : reason.trimmed())
            : QString();
    }

    void SchematicConnectionSession::clearTopIoBusInterfaceCreateAllowance()
    {
        topIoBusInterfaceCreateAllowance_ = false;
        topIoBusInterfaceCreateAllowanceReason_.clear();
    }

    bool SchematicConnectionSession::consume(const SchematicInterpretationContext& context)
    {
        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][CONNECTION_SESSION_START]"
        //                                  << "state=" << stateName()
        //                                  << "commitRequired=" << context.commitRequired;

        const SchematicConnectCandidateContext& candidate = context.connectCandidate;

        if (!captureSource(candidate))
        {
            logPhase9DPreFix2cValidationLifecycle(
                context,
                QStringLiteral("REJECTED"),
                QStringLiteral("ValidationRejected"),
                true,
                QStringLiteral("sourceMissing"),
                true,
                false,
                true,
                false);

            return false;
        }

        state_ = candidate.dragging ? Dragging : SourceCaptured;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][CONNECTION_SESSION_UPDATE]"
        //                                  << "state=" << stateName()
        //                                  << "source=" << endpointLogValue(sourcePort_);

        if (!captureTarget(context))
        {
            const bool targetMissing = context.targetSummary.ambiguous || !candidate.hasTargetPort || !isValidPortTarget(candidate.targetPort);
            
            logPhase9DPreFix2cValidationLifecycle(
                context,
                QStringLiteral("REJECTED"),
                QStringLiteral("ValidationRejected"),
                true,
                targetMissing ? QStringLiteral("targetMissing") : QStringLiteral("unknown"),
                true,
                false,
                true,
                targetMissing);

            return false;
        }

        state_ = TargetCaptured;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][CONNECTION_SESSION_UPDATE]"
        //                                  << "state=" << stateName()
        //                                  << "target=" << endpointLogValue(targetPort_);

        if (!orderEndpoints())
        {
            logPhase9DPreFix2cValidationLifecycle(
                context,
                QStringLiteral("REJECTED"),
                QStringLiteral("ValidationRejected"),
                true,
                QStringLiteral("unknown"),
                true,
                false,
                true,
                false);

            return false;
        }

        const bool validationAccepted = requestValidationGate();

        logPhase9DPreFix2cValidationLifecycle(
            context,
            validationAccepted ? QStringLiteral("ACCEPTED_DRY_RUN") : QStringLiteral("REJECTED"),
            validationAccepted ? QStringLiteral("ValidationAcceptedDryRun") : QStringLiteral("ValidationRejected"),
            !validationAccepted,
            validationAccepted ? QStringLiteral("dryRun") : QStringLiteral("unknown"),
            !validationAccepted,
            false,
            !validationAccepted,
            false);

        return validationAccepted;
    }

    bool SchematicConnectionSession::consumeForCreate(const SchematicInterpretationContext& context, CreateResult* result)
    {
        if (result != nullptr)
        {
            *result = CreateResult();
            result->wireCountBefore = createProofWireCountBefore_;
            result->wireCountAfter = createProofWireCountBefore_;
        }

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6G][CONNECTION_CREATE_SESSION_START]"
        //                                  << "state=" << stateName()
        //                                  << "commitRequired=" << context.commitRequired;

        const SchematicConnectCandidateContext& candidate = context.connectCandidate;

        if (!candidate.hasSourcePort || !isValidPortTarget(candidate.sourcePort))
        {
            return failCreateClosed(QStringLiteral("source-missing"), result);
        }

        sourcePort_ = candidate.sourcePort;
        state_ = candidate.dragging ? Dragging : SourceCaptured;

        if (context.targetSummary.ambiguous)
        {
            return failCreateClosed(QStringLiteral("target-ambiguous"), result);
        }

        if (!candidate.hasTargetPort || !isValidPortTarget(candidate.targetPort))
        {
            return failCreateClosed(QStringLiteral("target-missing"), result);
        }

        if (candidate.sameEndpoint || candidate.sourcePort == candidate.targetPort)
        {
            return failCreateClosed(QStringLiteral("same-endpoint"), result);
        }

        targetPort_ = candidate.targetPort;
        state_ = TargetCaptured;

        if (!orderEndpoints())
        {
            return failCreateClosed(QStringLiteral("endpoint-order-failed"), result);
        }

        return requestCreateGate(result);
    }

    SchematicConnectionSession::State SchematicConnectionSession::state() const
    {
        return state_;
    }

    bool SchematicConnectionSession::containsConnectionRecord(const QString& connectionId) const
    {
        return connectionRegistry_.containsRecord(connectionId);
    }

    bool SchematicConnectionSession::containsDesignGraphEdge(const QString& connectionId) const
    {
        return designGraphRegistry_.containsConnectionEdge(connectionId);
    }

    bool SchematicConnectionSession::removeConnectionTruthForUndo(const QString& connectionId)
    {
        if (!connectionRegistry_.containsRecord(connectionId) || !designGraphRegistry_.containsConnectionEdge(connectionId))
        {
            return false;
        }

        const bool recordRemoved = connectionRegistry_.removeRecordById(connectionId);

        if (!recordRemoved)
        {
            return false;
        }

        const bool edgeRemoved = designGraphRegistry_.removeEdgeForConnection(connectionId);

        if (!edgeRemoved)
        {
            return false;
        }

        return true;
    }

    bool SchematicConnectionSession::removeConnectionTruthForRuntimeDelete(const QString& connectionId)
    {
        return removeConnectionTruthForUndo(connectionId);
    }

    QList<SchematicConnectionRecord> SchematicConnectionSession::connectionRecords() const
    {
        return connectionRegistry_.records();
    }

    QList<SchematicDesignGraphEdge> SchematicConnectionSession::designGraphEdges() const
    {
        return designGraphRegistry_.edges();
    }

    bool SchematicConnectionSession::captureSource(const SchematicConnectCandidateContext& candidate)
    {
        if (!candidate.hasSourcePort || !isValidPortTarget(candidate.sourcePort))
        {
            return failClosed(QStringLiteral("SOURCE_MISSING"));
        }

        sourcePort_ = candidate.sourcePort;
        state_ = SourceCaptured;

        return true;
    }

    bool SchematicConnectionSession::captureTarget(const SchematicInterpretationContext& context)
    {
        const SchematicConnectCandidateContext& candidate = context.connectCandidate;

        if (context.targetSummary.ambiguous)
        {
            return failClosed(QStringLiteral("TARGET_AMBIGUOUS"));
        }

        if (context.commitRequired && (!candidate.hasTargetPort || !isValidPortTarget(candidate.targetPort)))
        {
            return failClosed(QStringLiteral("TARGET_MISSING"));
        }

        if (!candidate.hasTargetPort || !isValidPortTarget(candidate.targetPort))
        {
            return failClosed(QStringLiteral("TARGET_MISSING"));
        }

        if (candidate.sameEndpoint || candidate.sourcePort == candidate.targetPort)
        {
            return failClosed(QStringLiteral("SAME_ENDPOINT"));
        }

        targetPort_ = candidate.targetPort;

        return true;
    }

    bool SchematicConnectionSession::orderEndpoints()
    {
        startEndpoint_ = sourcePort_;
        endEndpoint_ = targetPort_;
        state_ = Ordered;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][ENDPOINT_ORDERED]"
        //                                  << "state=" << stateName()
        //                                  << "startEndpoint=" << endpointLogValue(startEndpoint_)
        //                                  << "endEndpoint=" << endpointLogValue(endEndpoint_)
        //                                  << "orderingIdentityOnly=true"
        //                                  << "sourceSinkInferred=false";

        return true;
    }

    QString SchematicConnectionSession::topIoBusInterfaceCreateAllowanceRejectionReason(const SchematicEndpointIdentity& sourceEndpoint, const SchematicEndpointIdentity& targetEndpoint) const
    {
        if (!topIoBusInterfaceCreateAllowance_)
        {
            return QStringLiteral("allowance-not-present");
        }

        if (!sourceEndpoint.isComplete())
        {
            return QStringLiteral("source-incomplete");
        }

        if (!targetEndpoint.isComplete())
        {
            return QStringLiteral("target-incomplete");
        }

        if (sourceEndpoint.isSameEndpointAs(targetEndpoint) || startEndpoint_ == endEndpoint_)
        {
            return QStringLiteral("same-endpoint");
        }

        const bool sourceTopIo = sourceEndpoint.isTopIo();
        const bool targetTopIo = targetEndpoint.isTopIo();

        if (sourceTopIo == targetTopIo)
        {
            return sourceTopIo ? QStringLiteral("both-endpoints-top-io") : QStringLiteral("neither-endpoint-top-io");
        }

        const SchematicSelectionTargetRef componentRef = sourceTopIo ? endEndpoint_ : startEndpoint_;

        if (!componentRef.interfacePath().contains(QStringLiteral("/busInterface/")))
        {
            return QStringLiteral("component-side-not-businterface");
        }

        if (!createBusInterfaceMetadataValid_)
        {
            return QStringLiteral("metadata-unavailable");
        }

        const bool metadataMatchesRefs = createSourceMetadata_.ref == startEndpoint_ && createTargetMetadata_.ref == endEndpoint_;

        if (!metadataMatchesRefs)
        {
            return QStringLiteral("metadata-ref-mismatch");
        }

        return QString();
    }

    bool SchematicConnectionSession::isTopIoBusInterfaceCreateAllowanceValid(
        const SchematicEndpointIdentity& sourceEndpoint,
        const SchematicEndpointIdentity& targetEndpoint,
        QString* rejectionReason) const
    {
        const QString reason = topIoBusInterfaceCreateAllowanceRejectionReason(sourceEndpoint, targetEndpoint);

        if (rejectionReason != nullptr)
        {
            *rejectionReason = reason;
        }

        return reason.isEmpty();
    }

    bool SchematicConnectionSession::requestCreateGate(CreateResult* result)
    {
        state_ = ValidationGateRequested;

        SchematicConnectionPairValidator::ValidationContext validationContext;

        if (!materializeCompleteEndpointIdentity(startEndpoint_, &validationContext.endpointA))
        {
            return failCreateClosed(QStringLiteral("source-identity-not-materialized"), result);
        }

        if (!materializeCompleteEndpointIdentity(endEndpoint_, &validationContext.endpointB))
        {
            return failCreateClosed(QStringLiteral("target-identity-not-materialized"), result);
        }

        if (!validationContext.endpointA.isComplete())
        {
            return failCreateClosed(QStringLiteral("source-incomplete"), result);
        }

        if (!validationContext.endpointB.isComplete())
        {
            return failCreateClosed(QStringLiteral("target-incomplete"), result);
        }

        if (validationContext.endpointA.isSameEndpointAs(validationContext.endpointB))
        {
            return failCreateClosed(QStringLiteral("same-endpoint"), result);
        }

        if (validationContext.endpointA.ownerBlockId() == validationContext.endpointB.ownerBlockId())
        {
            return failCreateClosed(QStringLiteral("same-component-invalid"), result);
        }

        SchematicConnectionPairValidator validator;

        const SchematicConnectionPairValidator::ValidationResult validationResult = validator.validate(validationContext);

        if (validationResult != SchematicConnectionPairValidator::ResultValid)
        {
            QString allowanceRejectionReason;

            if (isTopIoBusInterfaceCreateAllowanceValid(validationContext.endpointA, validationContext.endpointB, &allowanceRejectionReason))
            {
                //qInfo() << "PHASE9D_PRE_FIX2D_SESSION_CREATE_VALIDATOR_ALIGNED"
                //        << "previousReason=strict-compatibility-rejected"
                //        << "allowanceReason=" << (topIoBusInterfaceCreateAllowanceReason_.isEmpty()
                //            ? QStringLiteral("top-io-businterface-create")
                //            : topIoBusInterfaceCreateAllowanceReason_)
                //        << "sourceEndpoint=" << endpointLogValue(startEndpoint_)
                //        << "targetEndpoint=" << endpointLogValue(endEndpoint_)
                //        << "sourceTopIo=" << validationContext.endpointA.isTopIo()
                //        << "targetTopIo=" << validationContext.endpointB.isTopIo()
                //        << "sourceComplete=" << validationContext.endpointA.isComplete()
                //        << "targetComplete=" << validationContext.endpointB.isComplete()
                //        << "componentSideBusInterface=true"
                //        << "duplicateGuardBypassed=false"
                //        << "result=allowed";
            }
            else
            {
                //qInfo() << "PHASE9D_PRE_FIX2D_SESSION_CREATE_VALIDATOR_ALIGNMENT_REJECTED"
                //        << "previousReason=strict-compatibility-rejected"
                //        << "allowancePresent=" << topIoBusInterfaceCreateAllowance_
                //        << "reason=" << (allowanceRejectionReason.isEmpty()
                //            ? QStringLiteral("unknown")
                //            : allowanceRejectionReason)
                //        << "duplicateGuardBypassed=false"
                //        << "result=rejected";

                return failCreateClosed(QStringLiteral("strict-compatibility-rejected"), result);
            }
        }

        //if (createBusInterfaceMetadataValid_)
        //{
        //    qInfo(lcPhase6AConnectionSession) << "CREATE_VALIDATION_METADATA"
        //                                      << "sourceComponent=" << startEndpoint_.componentInstanceId()
        //                                      << "sourceConnector=" << startEndpoint_.connectorId()
        //                                      << "sourceMode=" << awmEndpointModeLogKey(validationContext.endpointA.mode())
        //                                      << "sourceDirection=" << awmEndpointDirectionLogKey(validationContext.endpointA.direction())
        //                                      << "targetComponent=" << endEndpoint_.componentInstanceId()
        //                                      << "targetConnector=" << endEndpoint_.connectorId()
        //                                      << "targetMode=" << awmEndpointModeLogKey(validationContext.endpointB.mode())
        //                                      << "targetDirection=" << awmEndpointDirectionLogKey(validationContext.endpointB.direction())
        //                                      << "busTypeMatch=" << (createSourceMetadata_.busTypeKey == createTargetMetadata_.busTypeKey)
        //                                      << "abstractionTypeMatch=" << (createSourceMetadata_.abstractionTypeKey.isEmpty() ||
        //                                                                     createTargetMetadata_.abstractionTypeKey.isEmpty() ||
        //                                                                     createSourceMetadata_.abstractionTypeKey == createTargetMetadata_.abstractionTypeKey);
        //}

        SchematicConnectionCreateRequest request;
        request.requestId = QStringLiteral("request:%1->%2").arg(endpointLogValue(startEndpoint_), endpointLogValue(endEndpoint_));
        request.sourceEndpoint = validationContext.endpointA;
        request.targetEndpoint = validationContext.endpointB;
        request.sourceRef = startEndpoint_;
        request.targetRef = endEndpoint_;
        request.sourceComponentInstanceId = startEndpoint_.componentInstanceId();
        request.targetComponentInstanceId = endEndpoint_.componentInstanceId();
        request.sourceEndpointRole = startEndpoint_.connectorId();
        request.targetEndpointRole = endEndpoint_.connectorId();
        request.sourceInterfacePath = startEndpoint_.interfacePath();
        request.targetInterfacePath = endEndpoint_.interfacePath();
        request.validationStatus = SchematicConnectionCreateRequest::ValidationPass;
        request.debugMetadata = QStringLiteral("phase6g-mvp");

        const int recordCountBefore = connectionRegistry_.recordCount();
        const int edgeCountBefore = designGraphRegistry_.edgeCount();

        if (result != nullptr)
        {
            result->recordCountBefore = recordCountBefore;
            result->recordCountAfter = recordCountBefore;
            result->edgeCountBefore = edgeCountBefore;
            result->edgeCountAfter = edgeCountBefore;
        }

        //qInfo(lcPhase6AConnectionSession) << "CONNECTION_CREATE_REQUEST"
        //                                  << "source=" << endpointLogValue(startEndpoint_)
        //                                  << "target=" << endpointLogValue(endEndpoint_);

        //qInfo(lcPhase6AConnectionSession) << "CONNECTION_VALIDATION_PASS"
        //                                  << "reason=strict-compatibility-pass";

        SchematicConnectionRecord record;
        QString failureReason;

        if (!connectionRegistry_.createRecord(request, &record, &failureReason))
        {
            if (result != nullptr)
            {
                const SchematicConnectionRegistry::DuplicateCheckResult duplicateCheck = connectionRegistry_.duplicateCheckForRequest(request);
                result->duplicateGuardHit = failureReason == QStringLiteral("duplicate-connection");
                result->duplicateDirectionalMatch = duplicateCheck.directionalMatch;
                result->duplicateCanonicalPairMatch = duplicateCheck.canonicalPairMatch;
                result->recordCountBefore = duplicateCheck.recordCountBefore;
                result->recordCountAfter = connectionRegistry_.recordCount();
                result->edgeCountBefore = edgeCountBefore;
                result->edgeCountAfter = designGraphRegistry_.edgeCount();
            }

            //if (failureReason == QStringLiteral("duplicate-connection"))
            //{
            //    qInfo() << "PHASE9D_PRE_FIX2D_DUPLICATE_GUARD_PRESERVED"
            //            << "duplicateGuardObserved=true"
            //            << "connectionCreated=false"
            //            << "recordCreated=false"
            //            << "graphEdgeCreated=false"
            //            << "wireCreated=false";
            //}

            return failCreateClosed(failureReason, result);
        }

        if (result != nullptr)
        {
            result->connectionCreated = true;
            result->recordCreated = true;
            result->record = record;
            result->recordCountAfter = connectionRegistry_.recordCount();
        }

        //qInfo(lcPhase6AConnectionSession) << "CONNECTION_RECORD_CREATED"
        //                                  << "connectionId=" << record.connectionId;

        SchematicDesignGraphEdge edge;

        if (!designGraphRegistry_.createEdgeForConnection(record, &edge, &failureReason))
        {
            return failCreateClosed(failureReason, result);
        }

        if (result != nullptr)
        {
            result->graphEdgeCreated = true;
            result->edge = edge;
            result->edgeCountAfter = designGraphRegistry_.edgeCount();
        }

        //qInfo(lcPhase6AConnectionSession) << "DESIGN_GRAPH_EDGE_CREATED"
        //                                  << "edgeId=" << edge.edgeId
        //                                  << "connectionId=" << edge.connectionId;

        state_ = ValidationAcceptedCreate;

        clearCreateBusInterfaceMetadata();

        clear();

        return true;
    }

    bool SchematicConnectionSession::requestValidationGate()
    {
        state_ = ValidationGateRequested;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][VALIDATION_GATE_REQUESTED]"
        //                                  << "state=" << stateName()
        //                                  << "validator=Group3"
        //                                  << "startEndpoint=" << endpointLogValue(startEndpoint_)
        //                                  << "endEndpoint=" << endpointLogValue(endEndpoint_);

        SchematicConnectionPairValidator::ValidationContext validationContext;

        if (!materializeCompleteEndpointIdentity(startEndpoint_, &validationContext.endpointA)
            || !materializeCompleteEndpointIdentity(endEndpoint_, &validationContext.endpointB))
        {
            state_ = ValidationRejected;

            //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][VALIDATION_GATE_RESULT]"
            //                                  << "state=" << stateName()
            //                                  << "result=REJECTED"
            //                                  << "reason=ENDPOINT_IDENTITY_NOT_MATERIALIZED";

            return failClosed(QStringLiteral("ENDPOINT_IDENTITY_NOT_MATERIALIZED"));
        }

        SchematicConnectionPairValidator validator;

        const SchematicConnectionPairValidator::ValidationResult result = validator.validate(validationContext);

        if (result != SchematicConnectionPairValidator::ResultValid)
        {
            state_ = ValidationRejected;

            //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][VALIDATION_GATE_RESULT]"
            //                                  << "state=" << stateName()
            //                                  << "result=REJECTED"
            //                                  << "reason=GROUP3_VALIDATOR_REJECTED";

            return failClosed(QStringLiteral("GROUP3_VALIDATOR_REJECTED"));
        }

        state_ = ValidationAcceptedDryRun;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][VALIDATION_GATE_RESULT]"
        //                                  << "state=" << stateName()
        //                                  << "result=ACCEPTED_DRY_RUN";

        //qInfo() << "PHASE9D_PRE_FIX2D_ACCEPTED_DRY_RUN_SESSION_RETAINED"
        //        << "state=" << stateName()
        //        << "sourceEndpoint=" << endpointLogValue(startEndpoint_)
        //        << "targetEndpoint=" << endpointLogValue(endEndpoint_)
        //        << "sourceEndpointComplete=" << validationContext.endpointA.isComplete()
        //        << "targetEndpointComplete=" << validationContext.endpointB.isComplete()
        //        << "noCreateProofEmitted=false"
        //        << "sessionCleared=false"
        //        << "previewOnly=true";

        return true;
    }

    bool SchematicConnectionSession::failClosed(const QString& reason)
    {
        state_ = ValidationRejected;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][FAIL_CLOSED]"
        //                                  << "state=" << stateName()
        //                                  << "reason=" << reason;

        //logNoCreateProof();

        clear();

        return false;
    }

    bool SchematicConnectionSession::failCreateClosed(const QString& reason, CreateResult* result)
    {
        if (result != nullptr)
        {
            result->failureReason = reason;
        }

        state_ = ValidationRejected;

        //logCreateFailClosed(reason);

        clearCreateBusInterfaceMetadata();

        clear();

        return false;
    }

    //void SchematicConnectionSession::logCreateFailClosed(const QString& reason) const
    //{
    //    //qInfo(lcPhase6AConnectionSession) << "CONNECTION_CREATE_FAIL_CLOSED"
    //    //                                  << "reason=" << reason
    //    //                                  << "connectionCreated=false"
    //    //                                  << "recordCreated=false"
    //    //                                  << "graphEdgeCreated=false"
    //    //                                  << "wireCreated=false";

    //    //logCreateFailClosedProof();
    //}

    void SchematicConnectionSession::logPhase9DPreFix2cValidationLifecycle(
        const SchematicInterpretationContext& context,
        const QString& validationResult,
        const QString& validationResultState,
        bool noCreateProofEmitted,
        const QString& noCreateProofReason,
        bool sessionClearEmittedAfterValidation,
        bool sessionClearAfterAcceptedDryRun,
        bool sessionClearAfterRejected,
        bool targetMissing) const
    {
        const SchematicConnectCandidateContext& candidate = context.connectCandidate;

        const bool sourceComplete = candidate.hasSourcePort && awmPhase9DPreFix2cEndpointComplete(candidate.sourcePort);
        const bool targetComplete = candidate.hasTargetPort && awmPhase9DPreFix2cEndpointComplete(candidate.targetPort);

        //QStringList fields;
        //fields << QStringLiteral("PHASE9D_PRE_FIX2C_VALIDATION_LIFECYCLE")
        //       << QStringLiteral("eventPhase=%1").arg(awmPhase9DPreFix2cInputEventName(context.inputEventType))
        //       << QStringLiteral("validationRequested=%1").arg(awmPhase9DPreFix2cBoolText(validationResult != QStringLiteral("NOT_REQUESTED")))
        //       << QStringLiteral("validationResult=%1").arg(validationResult)
        //       << QStringLiteral("validationResultState=%1").arg(validationResultState)
        //       << QStringLiteral("noCreateProofEmitted=%1").arg(awmPhase9DPreFix2cBoolText(noCreateProofEmitted))
        //       << QStringLiteral("noCreateProofReason=%1").arg(noCreateProofReason.trimmed().isEmpty() ? QStringLiteral("unknown") : noCreateProofReason.trimmed())
        //       << QStringLiteral("sessionClearEmittedAfterValidation=%1").arg(awmPhase9DPreFix2cBoolText(sessionClearEmittedAfterValidation))
        //       << QStringLiteral("sessionClearAfterAcceptedDryRun=%1").arg(awmPhase9DPreFix2cBoolText(sessionClearAfterAcceptedDryRun))
        //       << QStringLiteral("sessionClearAfterRejected=%1").arg(awmPhase9DPreFix2cBoolText(sessionClearAfterRejected))
        //       << QStringLiteral("targetMissing=%1").arg(awmPhase9DPreFix2cBoolText(targetMissing))
        //       << QStringLiteral("targetEndpointComplete=%1").arg(awmPhase9DPreFix2cBoolText(targetComplete))
        //       << QStringLiteral("sourceEndpointComplete=%1").arg(awmPhase9DPreFix2cBoolText(sourceComplete));

        //qInfo("%s", qPrintable(fields.join(QLatin1Char(' '))));
    }

    //void SchematicConnectionSession::logNoCreateProof() const
    //{
    //    qInfo(lcPhase6AConnectionSession) << "[PHASE6A][NO_CREATE_PROOF]"
    //                                      << "connectionCreated=false"
    //                                      << "ipxactMutation=false"
    //                                      << "graphMutation=false"
    //                                      << "routeMutation=false"
    //                                      << "visualConnectionCreated=false";
    //}

    //void SchematicConnectionSession::logCreateFailClosedProof() const
    //{
    //    qInfo(lcPhase6AConnectionSession) << "CREATE_FAIL_CLOSED_PROOF"
    //                                      << "connectionCreated=false"
    //                                      << "recordCreated=false"
    //                                      << "graphEdgeCreated=false"
    //                                      << "wireCreated=false"
    //                                      << "previewWireCleared=true"
    //                                      << "ipxactMutation=false"
    //                                      << "routeMutation=false"
    //                                      << "saveMutation=false"
    //                                      << "reloadMutation=false"
    //                                      << "undoMutation=false";
    //}

    void SchematicConnectionSession::clear()
    {
        const QString sourceEndpoint = endpointLogValue(sourcePort_);
        const QString targetEndpoint = endpointLogValue(targetPort_);

        const bool sourceComplete = awmPhase9DPreFix2cEndpointComplete(sourcePort_);
        const bool targetComplete = awmPhase9DPreFix2cEndpointComplete(targetPort_);

        //QStringList fields;
        //fields << QStringLiteral("PHASE9D_PRE_FIX2C_CONNECTION_EVENT_LIFECYCLE")
        //       << QStringLiteral("eventPhase=clear")
        //       << QStringLiteral("scenePos=UNKNOWN")
        //       << QStringLiteral("commitRequired=false")
        //       << QStringLiteral("hasSource=%1").arg(awmPhase9DPreFix2cBoolText(sourcePort_.isValid()))
        //       << QStringLiteral("hasTarget=%1").arg(awmPhase9DPreFix2cBoolText(targetPort_.isValid()))
        //       << QStringLiteral("sourceEndpoint=%1").arg(sourceEndpoint)
        //       << QStringLiteral("targetEndpoint=%1").arg(targetEndpoint)
        //       << QStringLiteral("sourceEndpointComplete=%1").arg(awmPhase9DPreFix2cBoolText(sourceComplete))
        //       << QStringLiteral("targetEndpointComplete=%1").arg(awmPhase9DPreFix2cBoolText(targetComplete))
        //       << QStringLiteral("connectionSessionState=Cleared")
        //       << QStringLiteral("gestureActiveBefore=UNKNOWN")
        //       << QStringLiteral("gestureActiveAfter=false")
        //       << QStringLiteral("sessionClearObserved=true")
        //       << QStringLiteral("sessionClearReason=clear");

        //qInfo("%s", qPrintable(fields.join(QLatin1Char(' '))));

        sourcePort_ = SchematicSelectionTargetRef();
        targetPort_ = SchematicSelectionTargetRef();
        startEndpoint_ = SchematicSelectionTargetRef();
        endEndpoint_ = SchematicSelectionTargetRef();

        state_ = Cleared;

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6A][SESSION_CLEAR]"
        //                                  << "state=" << stateName();

        state_ = Idle;
    }

    bool SchematicConnectionSession::isValidPortTarget(const SchematicSelectionTargetRef& ref) const
    {
        return ref.isValid() && ref.kind() == SchematicSelectableKind::Port;
    }

    bool SchematicConnectionSession::materializeCompleteEndpointIdentity(const SchematicSelectionTargetRef& ref, SchematicEndpointIdentity* identity) const
    {
        if (identity == nullptr)
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("null-identity"), ref);

            return false;
        }

        if (!ref.isValid())
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("invalid-ref"), ref);

            return false;
        }

        if (ref.kind() != SchematicSelectableKind::Port)
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("not-port"), ref);

            return false;
        }

        const QString componentInstanceId = ref.componentInstanceId().trimmed();
        const QString connectorId = ref.connectorId().trimmed();
        const QString interfacePath = ref.interfacePath().trimmed();

        if (componentInstanceId.isEmpty())
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("missing-component"), ref);

            return false;
        }
        if (connectorId.isEmpty())
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("missing-connector"), ref);

            return false;
        }
        if (interfacePath.isEmpty())
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("missing-interface-path"), ref);

            return false;
        }

        const bool isTopIo = componentInstanceId == QStringLiteral("fixed-top-io") || interfacePath.startsWith(QStringLiteral("top-io/"));
        const SchematicEndpointIdentity::OwnerBlockType ownerBlockType = isTopIo ? SchematicEndpointIdentity::OwnerBlockTopIo : SchematicEndpointIdentity::OwnerBlockComponent;

        SchematicEndpointIdentity::Mode mode = SchematicEndpointIdentity::ModeUnknown;
        SchematicEndpointIdentity::Direction direction = SchematicEndpointIdentity::DirectionUnknown;

        QString metadataSource = QStringLiteral("heuristic-fallback");
        QString busTypeKey;
        QString abstractionTypeKey;

        const bool canUseCanonicalBusInterfaceMetadata = interfacePath.contains(QStringLiteral("/busInterface/")) || isTopIo;

        const BusInterfaceEndpointMetadata* canonicalMetadata = nullptr;

        if (canUseCanonicalBusInterfaceMetadata && createBusInterfaceMetadataValid_ && ref == createSourceMetadata_.ref)
        {
            canonicalMetadata = &createSourceMetadata_;
        }
        else if (canUseCanonicalBusInterfaceMetadata && createBusInterfaceMetadataValid_ && ref == createTargetMetadata_.ref)
        {
            canonicalMetadata = &createTargetMetadata_;
        }

        if (canonicalMetadata != nullptr)
        {
            //mode = awmEndpointModeFromMetadataKey(canonicalMetadata->modeKey);
            //direction = awmEndpointDirectionFromMetadataMode(mode);

            mode = awmEndpointModeFromMetadataKey(canonicalMetadata->modeKey);

            direction = awmEndpointDirectionFromMetadataKey(canonicalMetadata->directionKey);

            busTypeKey = canonicalMetadata->busTypeKey;
            abstractionTypeKey = canonicalMetadata->abstractionTypeKey;
            metadataSource = QStringLiteral("component-definition");

            if (mode == SchematicEndpointIdentity::ModeUnknown || direction == SchematicEndpointIdentity::DirectionUnknown)
            {
                //awmLogEndpointMaterializeReject(QStringLiteral("unsupported-metadata-mode"), ref);

                return false;
            }

            const SchematicEndpointIdentity::Mode heuristicMode = awmValidationModeFromRef(connectorId, interfacePath);

            if (heuristicMode != mode)
            {
                //qInfo(lcPhase6AConnectionSession) << "CREATE_VALIDATION_METADATA_DRIFT"
                //                                  << "connector=" << connectorId
                //                                  << "previewMode=" << canonicalMetadata->modeKey
                //                                  << "createMode=" << awmEndpointModeLogKey(heuristicMode)
                //                                  << "reason=name-heuristic-would-differ";
            }
        }

        if (canonicalMetadata == nullptr && (mode == SchematicEndpointIdentity::ModeUnknown || direction == SchematicEndpointIdentity::DirectionUnknown))
        {
            mode = awmValidationModeFromRef(connectorId, interfacePath);
            direction = awmValidationDirectionFromRef(connectorId, interfacePath, mode, isTopIo);
            metadataSource = QStringLiteral("heuristic-fallback");

            //qInfo(lcPhase6AConnectionSession) << "CREATE_METADATA_FALLBACK_USED"
            //                                  << "component=" << componentInstanceId
            //                                  << "connector=" << connectorId
            //                                  << "reason=metadata-unavailable";
        }

        *identity = SchematicEndpointIdentity(connectorId,
                                              componentInstanceId,
                                              ownerBlockType,
                                              mode,
                                              direction,
                                              isTopIo);

        if (!identity->isComplete())
        {
            //awmLogEndpointMaterializeReject(QStringLiteral("incomplete-identity"), ref);

            return false;
        }

        //qInfo(lcPhase6AConnectionSession) << "[PHASE6_F][ENDPOINT_MATERIALIZED_FOR_VALIDATION]"
        //                                  << "component=" << componentInstanceId
        //                                  << "connector=" << connectorId
        //                                  << "interfacePath=" << interfacePath
        //                                  << "mode=" << static_cast<int>(mode)
        //                                  << "direction=" << static_cast<int>(direction)
        //                                  << "topIo=" << isTopIo;

        //qInfo(lcPhase6AConnectionSession) << "BUSINTERFACE_METADATA_MATERIALIZED"
        //                                  << "component=" << componentInstanceId
        //                                  << "connector=" << connectorId
        //                                  << "interfacePath=" << interfacePath
        //                                  << "busType=" << busTypeKey
        //                                  << "abstractionType=" << abstractionTypeKey
        //                                  << "mode=" << awmEndpointModeLogKey(mode)
        //                                  << "direction=" << awmEndpointDirectionLogKey(direction)
        //                                  << "source=" << metadataSource;
        return true;
    }

    QString SchematicConnectionSession::endpointLogValue(const SchematicSelectionTargetRef& ref) const
    {
        if (!ref.isValid())
        {
            return QStringLiteral("<invalid>");
        }

        return ref.canonicalId();
    }

    QString SchematicConnectionSession::stateName() const
    {
        switch (state_)
        {
        case Idle:
            return QStringLiteral("Idle");
        case SourceCaptured:
            return QStringLiteral("SourceCaptured");
        case Dragging:
            return QStringLiteral("Dragging");
        case TargetCaptured:
            return QStringLiteral("TargetCaptured");
        case Ordered:
            return QStringLiteral("Ordered");
        case ValidationGateRequested:
            return QStringLiteral("ValidationGateRequested");
        case ValidationRejected:
            return QStringLiteral("ValidationRejected");
        case ValidationAcceptedDryRun:
            return QStringLiteral("ValidationAcceptedDryRun");
        case ValidationAcceptedCreate:
            return QStringLiteral("ValidationAcceptedCreate");
        case Cleared:
            return QStringLiteral("Cleared");
        default:
            return QStringLiteral("Unknown");
        }
    }

    SchematicConnectionRecord SchematicConnectionSession::connectionRecordById(const QString& connectionId) const
    {
        return connectionRegistry_.recordById(connectionId.trimmed());
    }
}
