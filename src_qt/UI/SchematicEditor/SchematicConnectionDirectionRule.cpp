#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionDirectionRule.h>



namespace AL_UI
{
    SchematicConnectionDirectionRule::SchematicConnectionDirectionRule()
    {

    }

    bool SchematicConnectionDirectionRule::isDirectionPairValid(const SchematicEndpointIdentity& endpointA, const SchematicEndpointIdentity& endpointB) const
    {
        const SchematicEndpointIdentity::Direction directionA = endpointA.normalizedDirectionForValidation();
        const SchematicEndpointIdentity::Direction directionB = endpointB.normalizedDirectionForValidation();

        if (directionA == SchematicEndpointIdentity::DirectionUnknown || directionB == SchematicEndpointIdentity::DirectionUnknown)
        {
            return false;
        }

        if (directionA == SchematicEndpointIdentity::DirectionInOut || directionB == SchematicEndpointIdentity::DirectionInOut)
        {
            return true;
        }

        if ((directionA == SchematicEndpointIdentity::DirectionOut && directionB == SchematicEndpointIdentity::DirectionIn)
            || (directionA == SchematicEndpointIdentity::DirectionIn && directionB == SchematicEndpointIdentity::DirectionOut))
        {
            return true;
        }

        return false;
    }
}
