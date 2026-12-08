#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicScenePhase5Bridge.h>

#include <UI/SchematicEditor/SchematicPhase5RuntimeLog.h>



namespace AL_UI
{
    namespace
    {
        const qreal kConnectDragThreshold = 4.0;
    }

    SchematicScenePhase5Bridge::SchematicScenePhase5Bridge()
        : interpreter_()
        , selectionHandoffPort_()
        , connectionHandoffPort_()
        , visibilityHandoffPort_()
        , editingHandoffPort_()
        , dispatcher_()
        , connectCandidate_()
    {
        dispatcher_.setConnectionHandoffPort(&connectionHandoffPort_);
        dispatcher_.setVisibilityHandoffPort(&visibilityHandoffPort_);
        dispatcher_.setEditingHandoffPort(&editingHandoffPort_);

        connectCandidate_.active = false;
        connectCandidate_.dragging = false;
        connectCandidate_.pressScenePos = QPointF();
    }

    void SchematicScenePhase5Bridge::bindSelectionHandoff(
        SchematicSelectionAuthority* authority,
        SchematicSelectionOverlaySync* overlaySync,
        QGraphicsScene* scene,
        const SchematicTargetResolver* targetResolver)
    {
        selectionHandoffPort_.bind(authority, overlaySync, scene, targetResolver);

        dispatcher_.setSelectionHandoffPort(&selectionHandoffPort_);
    }

    SchematicInterpretationContext SchematicScenePhase5Bridge::interpretMousePress(
        SchematicToolType activeTool,
        const SchematicTargetSummary& targetSummary,
        int modifierFlags,
        const QPointF& scenePos)
    {
        clearConnectCandidate();

        if (activeTool == SchematicToolType::Select && isPortTarget(targetSummary))
        {
            connectCandidate_.active = true;
            connectCandidate_.dragging = false;
            connectCandidate_.sourcePort = targetSummary.target;
            connectCandidate_.pressScenePos = scenePos;

            //qInfo() << "[PHASE5][CONNECT_CANDIDATE_START]"
            //    << "source=" << connectCandidate_.sourcePort.canonicalId();
        }

        const SchematicInterpretationContext context =
            interpreter_.interpret(
                activeTool,
                SchematicInputEventType::MousePress,
                targetSummary,
                modifierFlags,
                connectCandidateContext(targetSummary));

        SchematicPhase5RuntimeLog::logInterpretation("mousePress", context);

        if (!context.guardPassed())
        {
            SchematicPhase5RuntimeLog::logFailClosed(context.guardResult.reason);
        }

        return context;
    }

    SchematicInterpretationContext SchematicScenePhase5Bridge::interpretMouseMove(
        SchematicToolType activeTool,
        const SchematicTargetSummary& targetSummary,
        int modifierFlags,
        const QPointF& scenePos)
    {
        if (connectCandidate_.active && !connectCandidate_.dragging && isConnectDragThresholdPassed(scenePos))
        {
            connectCandidate_.dragging = true;

            //qInfo() << "[PHASE5][CONNECT_CANDIDATE_DRAG_STARTED]"
            //    << "source=" << connectCandidate_.sourcePort.canonicalId();
        }

        const SchematicInterpretationContext context =
            interpreter_.interpret(
                activeTool,
                SchematicInputEventType::MouseMove,
                targetSummary,
                modifierFlags,
                connectCandidateContext(targetSummary));

        SchematicPhase5RuntimeLog::logInterpretation("mouseMove", context);

        if (!context.guardPassed())
        {
            SchematicPhase5RuntimeLog::logFailClosed(context.guardResult.reason);
        }

        return context;
    }

    SchematicInterpretationContext SchematicScenePhase5Bridge::interpretMouseRelease(
        SchematicToolType activeTool,
        const SchematicTargetSummary& targetSummary,
        int modifierFlags,
        const QPointF& scenePos)
    {
        Q_UNUSED(scenePos)

        const SchematicInterpretationContext context =
            interpreter_.interpret(
                activeTool,
                SchematicInputEventType::MouseRelease,
                targetSummary,
                modifierFlags,
                connectCandidateContext(targetSummary));

        SchematicPhase5RuntimeLog::logInterpretation("mouseRelease", context);

        if (!context.guardPassed())
        {
            SchematicPhase5RuntimeLog::logFailClosed(context.guardResult.reason);
        }

        return context;
    }

    void SchematicScenePhase5Bridge::dispatch(const SchematicInterpretationContext& context)
    {
        dispatcher_.dispatch(context);

        if (context.inputEventType == SchematicInputEventType::MouseRelease)
        {
            clearConnectCandidate();
        }
    }

    bool SchematicScenePhase5Bridge::dispatchSelectionClick(const SchematicSelectionTargetRef& target, int modifierFlags)
    {
        if (!target.isValid())
        {
            return false;
        }

        SchematicInterpretationContext context;
        context.tool = SchematicToolType::Select;
        context.state = SchematicStateType::Select;
        context.inputEventType = SchematicInputEventType::MouseRelease;
        context.modifierFlags = modifierFlags;
        context.modifierResolution = SchematicModifierResolutionResult::none();
        context.targetSummary = SchematicTargetSummary::fromTarget(target);
        context.connectCandidate = SchematicConnectCandidateContext::none();
        context.actionCandidate = SchematicActionCandidate::SelectionIntent;
        context.ownerRoute = SchematicOwnerRoute::Group4Selection;
        context.guardResult = SchematicGuardResult::pass();
        context.commitRequired = true;

        //qInfo() << "[PHASE5][CLICK_SELECTION_ROUTE]"
        //    << "targetKind=" << target.kindName()
        //    << "targetId=" << target.canonicalId();

        dispatch(context);

        return true;
    }

    bool SchematicScenePhase5Bridge::isPortTarget(const SchematicTargetSummary& targetSummary) const
    {
        return targetSummary.hasTarget &&
            targetSummary.target.isValid() &&
            targetSummary.target.kind() == SchematicSelectableKind::Port;
    }

    bool SchematicScenePhase5Bridge::isConnectDragThresholdPassed(const QPointF& scenePos) const
    {
        if (!connectCandidate_.active)
        {
            return false;
        }

        return QLineF(connectCandidate_.pressScenePos, scenePos).length() >= kConnectDragThreshold;
    }

    SchematicConnectCandidateContext SchematicScenePhase5Bridge::connectCandidateContext(const SchematicTargetSummary& targetSummary) const
    {
        SchematicConnectCandidateContext context = SchematicConnectCandidateContext::none();

        if (!connectCandidate_.active || !connectCandidate_.dragging || !connectCandidate_.sourcePort.isValid())
        {
            return context;
        }

        context.hasSourcePort = true;
        context.dragging = connectCandidate_.dragging;
        context.sourcePort = connectCandidate_.sourcePort;
        context.reason = QStringLiteral("connect-candidate-active");

        if (targetSummary.hasTarget &&
            targetSummary.target.isValid() &&
            targetSummary.target.kind() == SchematicSelectableKind::Wire)
        {
            //qInfo() << "WIRE_IGNORED_AS_CONNECTION_TARGET"
            //    << "connectionId=" << targetSummary.target.connectionId()
            //    << "reason=wire-is-not-port-target";

            return context;
        }

        if (isPortTarget(targetSummary))
        {
            context.hasTargetPort = true;
            context.targetPort = targetSummary.target;
            context.sameEndpoint = (context.sourcePort == context.targetPort);

            context.reason =
                context.sameEndpoint
                ? QStringLiteral("connect-candidate-same-endpoint")
                : QStringLiteral("connect-candidate-source-target");
        }

        //qInfo() << "[PHASE5][CONNECT_CANDIDATE_CONTEXT]"
        //    << "hasSource=" << context.hasSourcePort
        //    << "hasTarget=" << context.hasTargetPort
        //    << "sameEndpoint=" << context.sameEndpoint
        //    << "reason=" << context.reason;

        return context;
    }

    void SchematicScenePhase5Bridge::clearConnectCandidate()
    {
        if (!connectCandidate_.active)
        {
            return;
        }

        //qInfo() << "[PHASE5][CONNECT_CANDIDATE_CLEAR]";

        connectCandidate_.active = false;
        connectCandidate_.dragging = false;
        connectCandidate_.sourcePort = SchematicSelectionTargetRef();
        connectCandidate_.pressScenePos = QPointF();
    }
}
