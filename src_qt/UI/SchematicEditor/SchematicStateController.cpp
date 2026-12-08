#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicStateController.h>



namespace AL_UI
{
    SchematicStateController::SchematicStateController()
    {

    }

    SchematicStateResolutionResult SchematicStateController::resolve(
        SchematicToolType tool,
        SchematicInputEventType inputEventType,
        const SchematicTargetSummary& targetSummary,
        const SchematicConnectCandidateContext& connectCandidate) const
    {
        SchematicStateResolutionResult result;
        result.state = SchematicStateType::Idle;
        result.ambiguous = false;
        result.reason = QStringLiteral("idle-default");

        //qInfo() << "[PHASE5][STATE_RESOLVE_RESULT]"
        //    << "state=" << static_cast<int>(result.state)
        //    << "ambiguous=" << result.ambiguous
        //    << "reason=" << result.reason;

        if (targetSummary.ambiguous)
        {
            result.state = SchematicStateType::Ambiguous;
            result.ambiguous = true;
            result.reason = QStringLiteral("STATE_AMBIGUITY_TARGET");

            //qInfo() << "[PHASE5][STATE_RESOLVE]"
            //    << "tool=" << static_cast<int>(tool)
            //    << "input=" << static_cast<int>(inputEventType)
            //    << "hasTarget=" << targetSummary.hasTarget
            //    << "ambiguousTarget=" << targetSummary.ambiguous;

            return result;
        }

        if (tool == SchematicToolType::Replace)
        {
            result.state = SchematicStateType::Replace;
            result.reason = QStringLiteral("replace-tool");

            //qInfo() << "[PHASE5][STATE_RESOLVE]"
            //    << "tool=" << static_cast<int>(tool)
            //    << "input=" << static_cast<int>(inputEventType)
            //    << "hasTarget=" << targetSummary.hasTarget
            //    << "ambiguousTarget=" << targetSummary.ambiguous;

            return result;
        }

        if (tool == SchematicToolType::Connect)
        {
            result.state = SchematicStateType::Connect;
            result.reason = QStringLiteral("connect-tool");

            //qInfo() << "[PHASE5][STATE_RESOLVE]"
            //    << "tool=" << static_cast<int>(tool)
            //    << "input=" << static_cast<int>(inputEventType)
            //    << "hasTarget=" << targetSummary.hasTarget
            //    << "ambiguousTarget=" << targetSummary.ambiguous;

            return result;
        }

        if (tool == SchematicToolType::Select && connectCandidate.hasSourcePort)
        {
            if (inputEventType == SchematicInputEventType::MouseMove && connectCandidate.dragging)
            {
                result.state = SchematicStateType::Connect;
                result.reason = QStringLiteral("select-port-drag-connect-candidate");

                //qInfo() << "[PHASE5][STATE_RESOLVE]"
                //    << "tool=" << static_cast<int>(tool)
                //    << "input=" << static_cast<int>(inputEventType)
                //    << "hasTarget=" << targetSummary.hasTarget
                //    << "source=" << connectCandidate.sourcePort.canonicalId()
                //    << "ambiguousTarget=" << targetSummary.ambiguous;

                return result;
            }

            if (inputEventType == SchematicInputEventType::MouseRelease && connectCandidate.dragging)
            {
                result.state = SchematicStateType::Connect;
                result.reason = !connectCandidate.hasTargetPort
                    ? QStringLiteral("select-port-release-target-missing")
                    : connectCandidate.sameEndpoint
                        ? QStringLiteral("select-port-release-same-endpoint-rejected")
                        : QStringLiteral("select-port-release-connect-candidate");

                //qInfo() << "[PHASE5][STATE_RESOLVE]"
                //    << "tool=" << static_cast<int>(tool)
                //    << "input=" << static_cast<int>(inputEventType)
                //    << "hasTarget=" << targetSummary.hasTarget
                //    << "source=" << connectCandidate.sourcePort.canonicalId()
                //    << "target=" << connectCandidate.targetPort.canonicalId()
                //    << "ambiguousTarget=" << targetSummary.ambiguous;

                return result;
            }
        }

        if (tool == SchematicToolType::Select && targetSummary.hasTarget)
        {
            if (isPortTarget(targetSummary))
            {
                result.state = SchematicStateType::Select;
                result.reason = QStringLiteral("select-port-press-candidate");

                //qInfo() << "[PHASE5][STATE_RESOLVE]"
                //    << "tool=" << static_cast<int>(tool)
                //    << "input=" << static_cast<int>(inputEventType)
                //    << "hasTarget=" << targetSummary.hasTarget
                //    << "targetKind=" << targetSummary.target.kindName()
                //    << "ambiguousTarget=" << targetSummary.ambiguous;

                return result;
            }

            if (inputEventType == SchematicInputEventType::MouseMove)
            {
                result.state = SchematicStateType::DragBlock;
                result.reason = QStringLiteral("drag-candidate");

                //qInfo() << "[PHASE5][STATE_RESOLVE]"
                //    << "tool=" << static_cast<int>(tool)
                //    << "input=" << static_cast<int>(inputEventType)
                //    << "hasTarget=" << targetSummary.hasTarget
                //    << "ambiguousTarget=" << targetSummary.ambiguous;

                return result;
            }

            result.state = SchematicStateType::Select;
            result.reason = QStringLiteral("select-target");

            //qInfo() << "[PHASE5][STATE_RESOLVE]"
            //    << "tool=" << static_cast<int>(tool)
            //    << "input=" << static_cast<int>(inputEventType)
            //    << "hasTarget=" << targetSummary.hasTarget
            //    << "ambiguousTarget=" << targetSummary.ambiguous;

            return result;
        }

        result.state = SchematicStateType::Idle;

        return result;
    }

    bool SchematicStateController::isPortTarget(const SchematicTargetSummary& targetSummary) const
    {
        return targetSummary.hasTarget &&
            targetSummary.target.isValid() &&
            targetSummary.target.kind() == SchematicSelectableKind::Port;
    }
}
