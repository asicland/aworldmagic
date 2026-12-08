#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEditingHandoffPort.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase5EditingHandoff, "phase5.editinghandoff")

    SchematicEditingHandoffPort::SchematicEditingHandoffPort()
    {

    }

    bool SchematicEditingHandoffPort::handoffEditingIntent(const SchematicInterpretationContext& context) const
    {
        if (context.ownerRoute != SchematicOwnerRoute::Group8Edit)
        {
            //qInfo(lcPhase5EditingHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
            //    << "owner=GROUP8_EDIT"
            //    << "status=rejected"
            //    << "reason=not-editing-route";

            return false;
        }

        //qInfo(lcPhase5EditingHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
        //    << "owner=GROUP8_EDIT"
        //    << "status=sent";

        return true;
    }
}
