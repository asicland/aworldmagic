#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicVisibilityHandoffPort
    {
    public:
        SchematicVisibilityHandoffPort();

        bool handoffVisibilityIntent(const SchematicInterpretationContext& context) const;
    };
}



