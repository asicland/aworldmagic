#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    struct SchematicAutoConnectorContext
    {
        SchematicSelectionTargetRef firstTarget;
        SchematicSelectionTargetRef secondTarget;

        SchematicAutoConnectorContext()
            : firstTarget()
            , secondTarget()
        {

        }

        SchematicAutoConnectorContext(const SchematicSelectionTargetRef& first, const SchematicSelectionTargetRef& second)
            : firstTarget(first)
            , secondTarget(second)
        {

        }

        bool hasFirstTarget() const
        {
            return firstTarget.isValid();
        }

        bool hasSecondTarget() const
        {
            return secondTarget.isValid();
        }

        bool hasTwoTargets() const
        {
            return hasFirstTarget() && hasSecondTarget();
        }
    };
}



