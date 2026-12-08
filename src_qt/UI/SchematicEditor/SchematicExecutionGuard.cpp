#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicExecutionGuard.h>



namespace AL_UI
{
    SchematicExecutionGuard::SchematicExecutionGuard()
    {

    }

    SchematicGuardResult SchematicExecutionGuard::evaluate(
        SchematicToolType tool,
        SchematicStateType state,
        const SchematicTargetSummary& targetSummary,
        SchematicOwnerRoute ownerRoute) const
    {
        if (tool == SchematicToolType::None)
        {
            //qInfo() << "[PHASE5][GUARD_RESULT]"
            //    << "allowed=false"
            //    << "reason=TOOL_UNRESOLVED";

            return SchematicGuardResult::failClosed(QStringLiteral("TOOL_UNRESOLVED"));
        }

        if (state == SchematicStateType::Ambiguous)
        {
            //qInfo() << "[PHASE5][GUARD_RESULT]"
            //    << "allowed=false"
            //    << "reason=STATE_AMBIGUITY";

            return SchematicGuardResult::failClosed(QStringLiteral("STATE_AMBIGUITY"));
        }

        if (targetSummary.ambiguous)
        {
            //qInfo() << "[PHASE5][GUARD_RESULT]"
            //    << "allowed=false"
            //    << "reason=TARGET_AMBIGUITY";

            return SchematicGuardResult::failClosed(QStringLiteral("TARGET_AMBIGUITY"));
        }

        if (ownerRoute == SchematicOwnerRoute::None)
        {
            //qInfo() << "[PHASE5][GUARD_RESULT]"
            //    << "allowed=false"
            //    << "reason=OWNER_UNRESOLVED";

            return SchematicGuardResult::failClosed(QStringLiteral("OWNER_UNRESOLVED"));
        }

        if ((tool == SchematicToolType::Connect || tool == SchematicToolType::Replace)
            && !targetSummary.hasTarget)
        {
            //qInfo() << "[PHASE5][GUARD_RESULT]"
            //    << "allowed=false"
            //    << "reason=TARGET_REQUIRED";

            return SchematicGuardResult::failClosed(QStringLiteral("TARGET_REQUIRED"));
        }

        //qInfo() << "[PHASE5][GUARD_RESULT]"
        //    << "allowed=true"
        //    << "reason=PASS";

        return SchematicGuardResult::pass();
    }
}