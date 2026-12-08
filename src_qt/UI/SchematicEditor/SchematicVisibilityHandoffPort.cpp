#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicVisibilityHandoffPort.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase5VisibilityHandoff, "phase5.visibilityhandoff")

    SchematicVisibilityHandoffPort::SchematicVisibilityHandoffPort()
    {

    }

    bool SchematicVisibilityHandoffPort::handoffVisibilityIntent(const SchematicInterpretationContext& context) const
    {
        if (context.ownerRoute != SchematicOwnerRoute::Group7Visibility)
        {
            //qInfo(lcPhase5VisibilityHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
            //    << "owner=GROUP7_VISIBILITY"
            //    << "status=rejected"
            //    << "reason=not-visibility-route";

            return false;
        }

        //qInfo(lcPhase5VisibilityHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
        //    << "owner=GROUP7_VISIBILITY"
        //    << "status=sent";

        return true;
    }
}
