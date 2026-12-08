#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicExecutionGuard
    {
    public:
        SchematicExecutionGuard();

        SchematicGuardResult evaluate(SchematicToolType tool,
            SchematicStateType state,
            const SchematicTargetSummary& targetSummary,
            SchematicOwnerRoute ownerRoute) const;
    };
}



