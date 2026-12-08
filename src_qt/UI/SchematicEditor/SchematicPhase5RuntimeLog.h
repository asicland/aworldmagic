#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterpretationContext.h>



namespace AL_UI
{
    Q_DECLARE_LOGGING_CATEGORY(lcPhase5Runtime)

    class SchematicPhase5RuntimeLog
    {
    public:
        static const char* inputEventName(SchematicInputEventType eventType)
        {
            switch (eventType)
            {
            case SchematicInputEventType::MousePress:
                return "MousePress";
            case SchematicInputEventType::MouseMove:
                return "MouseMove";
            case SchematicInputEventType::MouseRelease:
                return "MouseRelease";
            }

            return "Unknown";
        }

        static void logInterpretation(const char* phase, const SchematicInterpretationContext& context)
        {
            //qInfo(lcPhase5Runtime) << "[PHASE5][INTERPRET]"
            //    << "phase=" << phase
            //    << "event=" << inputEventName(context.inputEventType)
            //    << "tool=" << static_cast<int>(context.tool)
            //    << "state=" << static_cast<int>(context.state)
            //    << "hasTarget=" << context.targetSummary.hasTarget
            //    << "ambiguousTarget=" << context.targetSummary.ambiguous
            //    << "targetKind=" << static_cast<int>(context.targetSummary.target.kind())
            //    << "targetId=" << context.targetSummary.target.canonicalId()
            //    << "action=" << static_cast<int>(context.actionCandidate)
            //    << "ownerRoute=" << static_cast<int>(context.ownerRoute)
            //    << "guardPassed=" << context.guardPassed()
            //    << "guardReason=" << context.guardResult.reason
            //    << "commitRequired=" << context.commitRequired;
        }

        static void logFailClosed(const QString& reason)
        {
            //qInfo(lcPhase5Runtime) << "[PHASE5][FAIL_CLOSED]"
            //    << "reason=" << reason;
        }
    };
}



