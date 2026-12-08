#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    struct SchematicStateResolutionResult
    {
        SchematicStateType state;
        bool ambiguous;
        QString reason;
    };

    class SchematicStateController
    {
    public:
        SchematicStateController();

        SchematicStateResolutionResult resolve(SchematicToolType tool,
            SchematicInputEventType inputEventType,
            const SchematicTargetSummary& targetSummary,
            const SchematicConnectCandidateContext& connectCandidate) const;

    private:
        bool isPortTarget(const SchematicTargetSummary& targetSummary) const;
    };
}



