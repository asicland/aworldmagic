#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicEditingHandoffPort
    {
    public:
        SchematicEditingHandoffPort();

        bool handoffEditingIntent(const SchematicInterpretationContext& context) const;
    };
}



