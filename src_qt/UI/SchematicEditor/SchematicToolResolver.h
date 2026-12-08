#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    struct SchematicToolResolutionResult
    {
        SchematicToolType tool;
        bool ambiguous;
        QString reason;
    };

    class SchematicToolResolver
    {
    public:
        SchematicToolResolver();

        SchematicToolResolutionResult resolve(SchematicToolType activeTool) const;
    };
}



