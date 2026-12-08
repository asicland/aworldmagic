#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicExecutionGuard.h>
#include <UI/SchematicEditor/SchematicStateController.h>
#include <UI/SchematicEditor/SchematicToolResolver.h>



namespace AL_UI
{
    class SchematicInputInterpreter
    {
    public:
        SchematicInputInterpreter();

        SchematicInterpretationContext interpret(SchematicToolType activeTool,
            SchematicInputEventType inputEventType,
            const SchematicTargetSummary& targetSummary,
            int modifierFlags,
            const SchematicConnectCandidateContext& connectCandidate = SchematicConnectCandidateContext::none()) const;

    private:
        SchematicActionCandidate resolveAction(SchematicToolType tool,
            SchematicStateType state,
            SchematicInputEventType inputEventType,
            const SchematicConnectCandidateContext& connectCandidate) const;
        SchematicModifierResolutionResult resolveModifier(SchematicToolType tool,
            SchematicActionCandidate actionCandidate,
            int modifierFlags) const;
        SchematicOwnerRoute resolveOwnerRoute(SchematicActionCandidate actionCandidate) const;

    private:
        SchematicToolResolver toolResolver_;
        SchematicStateController stateController_;
        SchematicExecutionGuard executionGuard_;
    };
}



