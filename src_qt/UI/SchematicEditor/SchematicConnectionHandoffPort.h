#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionSession.h>
#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    class SchematicConnectionSession;

    class SchematicConnectionHandoffPort
    {
    public:
        SchematicConnectionHandoffPort();

        bool handoffConnectIntent(const SchematicInterpretationContext& context) const;

    private:
        mutable SchematicConnectionSession connectionSession_;
    };
}



