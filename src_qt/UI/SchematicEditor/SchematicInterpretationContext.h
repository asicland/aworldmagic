#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    enum class SchematicToolType
    {
        Select = 0,
        ToggleWire,
        Connect,
        Replace,
        None
    };

    enum class SchematicWireTag
    {
        Clock = 0,
        Reset
    };

    enum class SchematicStateType
    {
        Replace = 0,
        Association,
        Connect,
        DragBlock,
        Select,
        Idle,
        Ambiguous
    };

    enum class SchematicInputEventType
    {
        MousePress = 0,
        MouseMove,
        MouseRelease
    };

    enum class SchematicActionCandidate
    {
        None = 0,
        SelectionIntent,
        ToggleWireIntent,
        ConnectIntent,
        ReplaceIntent,
        DragIntent,
        DropIntent,
        DeleteIntent
    };

    enum class SchematicOwnerRoute
    {
        None = 0,
        Group4Selection,
        Group6Connect,
        Group7Visibility,
        Group8Edit
    };

    enum class SchematicGuardStatus
    {
        Pass = 0,
        FailClosed
    };

    struct SchematicGuardResult
    {
        SchematicGuardStatus status;
        QString reason;

        static SchematicGuardResult pass()
        {
            SchematicGuardResult result;
            result.status = SchematicGuardStatus::Pass;
            result.reason = QStringLiteral("PASS");

            return result;
        }

        static SchematicGuardResult failClosed(const QString& reason)
        {
            SchematicGuardResult result;
            result.status = SchematicGuardStatus::FailClosed;
            result.reason = reason;

            return result;
        }

        bool passed() const
        {
            return status == SchematicGuardStatus::Pass;
        }
    };

    struct SchematicTargetSummary
    {
        bool hasTarget;
        bool ambiguous;
        SchematicSelectionTargetRef target;
        QString reason;

        static SchematicTargetSummary empty()
        {
            SchematicTargetSummary summary;
            summary.hasTarget = false;
            summary.ambiguous = false;
            summary.target = SchematicSelectionTargetRef();
            summary.reason = QStringLiteral("empty-target");

            return summary;
        }

        static SchematicTargetSummary ambiguousTarget(const QString& reason)
        {
            SchematicTargetSummary summary;
            summary.hasTarget = false;
            summary.ambiguous = true;
            summary.target = SchematicSelectionTargetRef();
            summary.reason = reason;

            return summary;
        }

        static SchematicTargetSummary fromTarget(const SchematicSelectionTargetRef& target)
        {
            SchematicTargetSummary summary;
            summary.hasTarget = target.isValid();
            summary.ambiguous = false;
            summary.target = target;
            summary.reason = target.isValid() ? QStringLiteral("resolved") : QStringLiteral("invalid-target");

            return summary;
        }
    };

    struct SchematicModifierResolutionResult
    {
        bool ctrlPressed;
        bool shiftPressed;
        bool altPressed;
        bool selectionModifierAllowed;
        bool selectionModifierIgnored;
        QString reason;

        static SchematicModifierResolutionResult none()
        {
            SchematicModifierResolutionResult result;
            result.ctrlPressed = false;
            result.shiftPressed = false;
            result.altPressed = false;
            result.selectionModifierAllowed = false;
            result.selectionModifierIgnored = false;
            result.reason = QStringLiteral("no-modifier");

            return result;
        }
    };

    struct SchematicConnectCandidateContext
    {
        bool hasSourcePort;
        bool hasTargetPort;
        bool dragging;
        bool sameEndpoint;
        SchematicSelectionTargetRef sourcePort;
        SchematicSelectionTargetRef targetPort;
        QString reason;

        static SchematicConnectCandidateContext none()
        {
            SchematicConnectCandidateContext context;
            context.hasSourcePort = false;
            context.hasTargetPort = false;
            context.dragging = false;
            context.sameEndpoint = false;
            context.sourcePort = SchematicSelectionTargetRef();
            context.targetPort = SchematicSelectionTargetRef();
            context.reason = QStringLiteral("no-connect-candidate");

            return context;
        }
    };

    struct SchematicInterpretationContext
    {
        SchematicToolType tool;
        SchematicStateType state;
        SchematicInputEventType inputEventType;
        int modifierFlags;
        SchematicModifierResolutionResult modifierResolution;
        SchematicTargetSummary targetSummary;
        SchematicConnectCandidateContext connectCandidate;
        SchematicActionCandidate actionCandidate;
        SchematicOwnerRoute ownerRoute;
        SchematicGuardResult guardResult;
        bool commitRequired;

        bool guardPassed() const
        {
            return guardResult.passed();
        }
    };
}



