#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>

#include <UI/SchematicEditor/SchematicConnectionHandoffPort.h>
#include <UI/SchematicEditor/SchematicEditingHandoffPort.h>
#include <UI/SchematicEditor/SchematicExecutionDispatcher.h>



namespace AL_UI
{
    static SchematicInterpretationContext makeContext(SchematicToolType tool,
        SchematicStateType state,
        SchematicActionCandidate actionCandidate,
        SchematicOwnerRoute ownerRoute)
    {
        SchematicInterpretationContext context;
        context.tool = tool;
        context.state = state;
        context.inputEventType = SchematicInputEventType::MouseRelease;
        context.modifierFlags = 0;
        context.modifierResolution = SchematicModifierResolutionResult::none();
        context.targetSummary = SchematicTargetSummary::empty();
        context.actionCandidate = actionCandidate;
        context.ownerRoute = ownerRoute;
        context.guardResult = SchematicGuardResult::pass();
        context.commitRequired = true;

        return context;
    }

    int main(int argc, char** argv)
    {
        QCoreApplication app(argc, argv);

        SchematicExecutionDispatcher dispatcher;
        SchematicConnectionHandoffPort connectionHandoffPort;
        SchematicEditingHandoffPort editingHandoffPort;

        dispatcher.setConnectionHandoffPort(&connectionHandoffPort);
        dispatcher.setEditingHandoffPort(&editingHandoffPort);

        const SchematicInterpretationContext connectContext =
            makeContext(SchematicToolType::Connect,
                SchematicStateType::Connect,
                SchematicActionCandidate::ConnectIntent,
                SchematicOwnerRoute::Group6Connect);

        const SchematicInterpretationContext editContext =
            makeContext(SchematicToolType::Replace,
                SchematicStateType::Replace,
                SchematicActionCandidate::ReplaceIntent,
                SchematicOwnerRoute::Group8Edit);

        qInfo() << "[PHASE5][ROUTE_PROOF] begin=GROUP6_CONNECT";
        dispatcher.dispatch(connectContext);

        qInfo() << "[PHASE5][ROUTE_PROOF] begin=GROUP8_EDIT";
        dispatcher.dispatch(editContext);

        return 0;
    }
}
