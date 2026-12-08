#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInputInterpreter.h>



namespace AL_UI
{
    SchematicInputInterpreter::SchematicInputInterpreter()
        : toolResolver_()
        , stateController_()
        , executionGuard_()
    {

    }

    SchematicInterpretationContext SchematicInputInterpreter::interpret(
        SchematicToolType activeTool,
        SchematicInputEventType inputEventType,
        const SchematicTargetSummary& targetSummary,
        int modifierFlags,
        const SchematicConnectCandidateContext& connectCandidate) const
    {
        const SchematicToolResolutionResult toolResult = toolResolver_.resolve(activeTool);

        const SchematicStateResolutionResult stateResult = stateController_.resolve(toolResult.tool,
            inputEventType,
            targetSummary,
            connectCandidate);

        const SchematicActionCandidate actionCandidate = resolveAction(toolResult.tool,
            stateResult.state,
            inputEventType,
            connectCandidate);

        const SchematicModifierResolutionResult modifierResolution = resolveModifier(toolResult.tool, actionCandidate, modifierFlags);
        
        const SchematicOwnerRoute ownerRoute = resolveOwnerRoute(actionCandidate);

        const SchematicGuardResult guardResult = executionGuard_.evaluate(toolResult.tool,
            stateResult.state,
            targetSummary,
            ownerRoute);

        SchematicInterpretationContext context;
        context.tool = toolResult.tool;
        context.state = stateResult.state;
        context.inputEventType = inputEventType;
        context.modifierFlags = modifierFlags;
        context.modifierResolution = modifierResolution;
        context.targetSummary = targetSummary;
        context.connectCandidate = connectCandidate;
        context.actionCandidate = actionCandidate;
        context.ownerRoute = ownerRoute;
        context.guardResult = guardResult;
        context.commitRequired = (inputEventType == SchematicInputEventType::MouseRelease);

        //qInfo() << "[PHASE5][INPUT_INTERPRET]"
        //    << "event=" << static_cast<int>(inputEventType)
        //    << "tool=" << static_cast<int>(toolResult.tool)
        //    << "state=" << static_cast<int>(stateResult.state)
        //    << "hasTarget=" << targetSummary.hasTarget
        //    << "targetKind=" << targetSummary.target.kindName()
        //    << "targetId=" << targetSummary.target.canonicalId();

        //qInfo() << "[PHASE5][ACTION_CANDIDATE]"
        //    << "action=" << static_cast<int>(actionCandidate)
        //    << "ownerRoute=" << static_cast<int>(ownerRoute);

        //qInfo() << "[PHASE5][MODIFIER_RESOLVE]"
        //    << "ctrl=" << modifierResolution.ctrlPressed
        //    << "shift=" << modifierResolution.shiftPressed
        //    << "alt=" << modifierResolution.altPressed
        //    << "selectionAllowed=" << modifierResolution.selectionModifierAllowed
        //    << "selectionIgnored=" << modifierResolution.selectionModifierIgnored
        //    << "reason=" << modifierResolution.reason;

        return context;
    }

    SchematicActionCandidate SchematicInputInterpreter::resolveAction(
        SchematicToolType tool,
        SchematicStateType state,
        SchematicInputEventType inputEventType,
        const SchematicConnectCandidateContext& connectCandidate) const
    {
        if (tool == SchematicToolType::Connect)
        {
            return SchematicActionCandidate::ConnectIntent;
        }

        if (tool == SchematicToolType::Replace)
        {
            return SchematicActionCandidate::ReplaceIntent;
        }

        if (tool == SchematicToolType::Select)
        {
            const bool hasValidSourcePort =
                connectCandidate.hasSourcePort &&
                connectCandidate.sourcePort.isValid() &&
                connectCandidate.sourcePort.kind() == SchematicSelectableKind::Port;

            if (connectCandidate.hasSourcePort && !hasValidSourcePort)
            {
                return SchematicActionCandidate::None;
            }

            if (state == SchematicStateType::Connect)
            {
                if (inputEventType == SchematicInputEventType::MouseRelease && !hasValidSourcePort)
                {
                    return SchematicActionCandidate::None;
                }

                return SchematicActionCandidate::ConnectIntent;
            }

            if (state == SchematicStateType::DragBlock)
            {
                return SchematicActionCandidate::DragIntent;
            }

            return SchematicActionCandidate::SelectionIntent;
        }

        if (tool == SchematicToolType::ToggleWire)
        {
            return SchematicActionCandidate::ToggleWireIntent;
        }

        return SchematicActionCandidate::None;
    }

    SchematicModifierResolutionResult SchematicInputInterpreter::resolveModifier(
        SchematicToolType tool,
        SchematicActionCandidate actionCandidate,
        int modifierFlags) const
    {
        SchematicModifierResolutionResult result = SchematicModifierResolutionResult::none();
        result.ctrlPressed = (modifierFlags & Qt::ControlModifier) != 0;
        result.shiftPressed = (modifierFlags & Qt::ShiftModifier) != 0;
        result.altPressed = (modifierFlags & Qt::AltModifier) != 0;

        if (!result.ctrlPressed && !result.shiftPressed && !result.altPressed)
        {
            return result;
        }

        if (tool == SchematicToolType::Select && actionCandidate == SchematicActionCandidate::SelectionIntent && result.ctrlPressed)
        {
            result.selectionModifierAllowed = true;
            result.reason = QStringLiteral("select-ctrl-selection-modifier");

            return result;
        }

        if (result.ctrlPressed)
        {
            result.selectionModifierIgnored = true;
            result.reason = QStringLiteral("selection-modifier-ignored-for-tool");

            return result;
        }

        result.reason = QStringLiteral("non-selection-modifier-observed");

        return result;
    }

    SchematicOwnerRoute SchematicInputInterpreter::resolveOwnerRoute(SchematicActionCandidate actionCandidate) const
    {
        switch (actionCandidate)
        {
        case SchematicActionCandidate::SelectionIntent:
            return SchematicOwnerRoute::Group4Selection;
        case SchematicActionCandidate::ToggleWireIntent:
            return SchematicOwnerRoute::Group7Visibility;
        case SchematicActionCandidate::ConnectIntent:
            return SchematicOwnerRoute::Group6Connect;
        case SchematicActionCandidate::ReplaceIntent:
        case SchematicActionCandidate::DragIntent:
        case SchematicActionCandidate::DropIntent:
        case SchematicActionCandidate::DeleteIntent:
            return SchematicOwnerRoute::Group8Edit;
        case SchematicActionCandidate::None:
        default:
            return SchematicOwnerRoute::None;
        }
    }
}