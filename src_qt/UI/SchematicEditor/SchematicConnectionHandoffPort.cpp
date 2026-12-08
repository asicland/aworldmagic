#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicConnectionHandoffPort.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase5ConnectionHandoff, "phase5.connectionhandoff")

    SchematicConnectionHandoffPort::SchematicConnectionHandoffPort()
        : connectionSession_()
    {

    }

    bool SchematicConnectionHandoffPort::handoffConnectIntent(const SchematicInterpretationContext& context) const
    {
        if (context.ownerRoute != SchematicOwnerRoute::Group6Connect)
        {
            //qInfo(lcPhase5ConnectionHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
            //    << "owner=GROUP6_CONNECT"
            //    << "status=rejected"
            //    << "reason=not-connect-route";

            return false;
        }

        //qInfo(lcPhase5ConnectionHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
        //    << "owner=GROUP6_CONNECT"
        //    << "status=sent";

        return connectionSession_.consume(context);
    }
}
