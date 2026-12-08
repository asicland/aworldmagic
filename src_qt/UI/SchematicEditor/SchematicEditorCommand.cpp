#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEditorCommand.h>



namespace AL_UI
{
    namespace
    {
        struct SelectionSummary
        {
            SelectionSummary()
                : valid(true)
                , componentBlockCount(0)
                , topIoCount(0)
                , unsupportedCount(0)
            {

            }

            bool valid;
            int componentBlockCount;
            int topIoCount;
            int unsupportedCount;
        };

        SchematicEditorCommandAvailability unavailable(const QString& reason)
        {
            SchematicEditorCommandAvailability availability;
            availability.reason = reason;

            return availability;
        }

        SelectionSummary summarizeSelection(const QList<SchematicSelectionTargetRef>& selection)
        {
            SelectionSummary summary;

            for (const SchematicSelectionTargetRef& target : selection)
            {
                if (!target.isValid())
                {
                    summary.valid = false;

                    ++summary.unsupportedCount;

                    continue;
                }

                switch (target.kind())
                {
                case SchematicSelectableKind::ComponentBlock:
                    ++summary.componentBlockCount;
                    break;
                case SchematicSelectableKind::TopIoBlock:
                    ++summary.topIoCount;
                    break;
                case SchematicSelectableKind::Port:
                case SchematicSelectableKind::Wire:
                case SchematicSelectableKind::HiddenWirePoint:
                case SchematicSelectableKind::Invalid:
                    ++summary.unsupportedCount;
                    break;
                }
            }

            return summary;
        }

        bool targetStateFailsClosed(const SchematicEditorCommandContext& context)
        {
            return context.targetState == SchematicEditorCommandTargetState::Unknown ||
                context.targetState == SchematicEditorCommandTargetState::Ambiguous ||
                context.targetState == SchematicEditorCommandTargetState::Invalid;
        }

        bool hasResolvedTargetKind(const SchematicEditorCommandContext& context, SchematicSelectableKind kind)
        {
            return context.targetState == SchematicEditorCommandTargetState::Resolved &&
                context.target.isValid() &&
                context.target.kind() == kind;
        }

        SchematicEditorCommandAvailability connectToEligibility(const SchematicEditorCommandContext& context)
        {
            if (targetStateFailsClosed(context))
            {
                return unavailable(QStringLiteral("target-state-not-actionable"));
            }

            if (!context.target.isValid())
            {
                return unavailable(QStringLiteral("connect-to-target-required"));
            }

            const SchematicSelectableKind targetKind = context.target.kind();

            if (targetKind != SchematicSelectableKind::ComponentBlock &&
                targetKind != SchematicSelectableKind::TopIoBlock)
            {
                return unavailable(QStringLiteral("connect-to-component-or-top-io-required"));
            }

            SchematicEditorCommandAvailability availability;

            if (context.committedSelection.isEmpty())
            {
                availability.eligibleByPolicy = true;
                availability.reason = QStringLiteral("connect-to-target-eligible");

                return availability;
            }

            if (context.committedSelection.size() == 1 &&
                context.committedSelection.first().isValid() &&
                context.committedSelection.first() == context.target)
            {
                availability.eligibleByPolicy = true;
                availability.reason = QStringLiteral("connect-to-single-selection-eligible");

                return availability;
            }

            availability.reason = QStringLiteral("multi-or-mismatched-selection-not-eligible");

            return availability;
        }

        SchematicEditorCommandAvailability blockCommandEligibility(const SchematicEditorCommandContext& context)
        {
            if (targetStateFailsClosed(context))
            {
                return unavailable(QStringLiteral("target-state-not-actionable"));
            }

            const SelectionSummary summary = summarizeSelection(context.committedSelection);

            if (!summary.valid || summary.unsupportedCount > 0)
            {
                return unavailable(QStringLiteral("selection-contains-unsupported-target"));
            }

            SchematicEditorCommandAvailability availability;

            if (!context.committedSelection.isEmpty())
            {
                availability.eligibleByPolicy = summary.componentBlockCount > 0;

                if (!availability.eligibleByPolicy)
                {
                    availability.reason = QStringLiteral("top-io-only-protected");
                }
                else if (summary.topIoCount > 0)
                {
                    availability.reason = QStringLiteral("component-block-only-from-mixed-selection");
                }
                else
                {
                    availability.reason = QStringLiteral("component-block-selection-eligible");
                }

                return availability;
            }

            availability.eligibleByPolicy = hasResolvedTargetKind(context, SchematicSelectableKind::ComponentBlock);

            availability.reason =
                availability.eligibleByPolicy
                ? QStringLiteral("component-block-target-eligible")
                : QStringLiteral("component-block-target-required");

            return availability;
        }

        SchematicEditorCommandAvailability singleComponentEligibility(const SchematicEditorCommandContext& context)
        {
            if (targetStateFailsClosed(context) || !hasResolvedTargetKind(context, SchematicSelectableKind::ComponentBlock))
            {
                return unavailable(QStringLiteral("single-component-target-required"));
            }

            SchematicEditorCommandAvailability availability;

            if (context.committedSelection.isEmpty())
            {
                availability.eligibleByPolicy = true;
                availability.reason = QStringLiteral("single-component-target-eligible");

                return availability;
            }

            if (context.committedSelection.size() == 1 &&
                context.committedSelection.first().isValid() &&
                context.committedSelection.first().kind() == SchematicSelectableKind::ComponentBlock &&
                context.committedSelection.first() == context.target)
            {
                availability.eligibleByPolicy = true;
                availability.reason = QStringLiteral("single-component-selection-eligible");

                return availability;
            }

            availability.reason = QStringLiteral("multi-or-mismatched-selection-not-eligible");

            return availability;
        }
    }

    SchematicEditorCommandContext::SchematicEditorCommandContext()
        : trigger(SchematicEditorCommandTrigger::Unknown)
        , targetState(SchematicEditorCommandTargetState::Unknown)
        , target()
        , committedSelection()
        , hasScenePos(false)
        , scenePos()
        , hasClipboardData(false)
        , hasValidDesignContext(false)
        , canUndo(false)
        , canRedo(false)
    {

    }

    SchematicEditorCommandAvailability::SchematicEditorCommandAvailability()
        : visible(true)
        , eligibleByPolicy(false)
        , executionImplemented(false)
        , reason(QStringLiteral("reserved-disabled"))
    {

    }

    bool SchematicEditorCommandAvailability::enabled() const
    {
        return visible && eligibleByPolicy && executionImplemented;
    }

    SchematicEditorCommandAvailability SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId command, const SchematicEditorCommandContext& context)
    {
        switch (command)
        {
        case SchematicEditorCommandId::SelectAll:
        {
            if (targetStateFailsClosed(context))
            {
                return unavailable(QStringLiteral("target-state-not-actionable"));
            }

            SchematicEditorCommandAvailability availability;
            availability.eligibleByPolicy =
                context.targetState == SchematicEditorCommandTargetState::Empty ||
                hasResolvedTargetKind(context, SchematicSelectableKind::ComponentBlock) ||
                hasResolvedTargetKind(context, SchematicSelectableKind::TopIoBlock);

            availability.executionImplemented = true;

            availability.reason =
                availability.eligibleByPolicy
                ? QStringLiteral("block-family-context-eligible")
                : QStringLiteral("block-family-context-required");

            return availability;
        }
        case SchematicEditorCommandId::Copy:
        {
            SchematicEditorCommandAvailability availability = blockCommandEligibility(context);
            availability.executionImplemented = true;

            return availability;
        }
        case SchematicEditorCommandId::Cut:
        {
            if (targetStateFailsClosed(context))
            {
                return unavailable(QStringLiteral("target-state-not-actionable"));
            }

            const SelectionSummary summary = summarizeSelection(context.committedSelection);

            SchematicEditorCommandAvailability availability;

            if (!summary.valid || summary.unsupportedCount > 0)
            {
                availability.reason = QStringLiteral("selection-contains-unsupported-target");

                return availability;
            }

            availability.eligibleByPolicy =
                !context.committedSelection.isEmpty() &&
                summary.componentBlockCount == context.committedSelection.size() &&
                summary.topIoCount == 0;

            if (availability.eligibleByPolicy)
            {
                availability.reason =
                    context.committedSelection.size() == 1
                    ? QStringLiteral("single-component-cut-policy-eligible")
                    : QStringLiteral("multi-component-cut-policy-eligible");
            }
            else if (context.committedSelection.isEmpty())
            {
                availability.reason = QStringLiteral("cut-requires-component-block-selection");
            }
            else if (summary.topIoCount > 0)
            {
                availability.reason = QStringLiteral("cut-mixed-selection-not-supported");
            }
            else
            {
                availability.reason = QStringLiteral("cut-requires-component-block-selection");
            }

            availability.executionImplemented = true;

            return availability;
        }
        case SchematicEditorCommandId::Paste:
        {
            if (targetStateFailsClosed(context))
            {
                return unavailable(QStringLiteral("target-state-not-actionable"));
            }

            if (!context.hasClipboardData)
            {
                return unavailable(QStringLiteral("clipboard-data-unavailable"));
            }

            SchematicEditorCommandAvailability availability;
            availability.eligibleByPolicy =
                context.targetState == SchematicEditorCommandTargetState::Empty ||
                hasResolvedTargetKind(context, SchematicSelectableKind::ComponentBlock);

            availability.executionImplemented = true;
            
            availability.reason = availability.eligibleByPolicy
                ? QStringLiteral("paste-target-policy-eligible")
                : QStringLiteral("paste-requires-empty-or-component-target");

            return availability;
        }
        case SchematicEditorCommandId::Delete:
        {
            SchematicEditorCommandAvailability availability = blockCommandEligibility(context);

            if (!availability.eligibleByPolicy && hasResolvedTargetKind(context, SchematicSelectableKind::Wire))
            {
                availability.reason = QStringLiteral("wire-delete-is-separate-policy");
            }

            availability.executionImplemented = availability.eligibleByPolicy;

            return availability;
        }
        case SchematicEditorCommandId::OpenDetail:
        {
            SchematicEditorCommandAvailability availability = singleComponentEligibility(context);
            availability.executionImplemented = availability.eligibleByPolicy;

            return availability;
        }
        case SchematicEditorCommandId::ConnectTo:
        {
            SchematicEditorCommandAvailability availability = connectToEligibility(context);

            if (availability.eligibleByPolicy)
            {
                availability.executionImplemented = true;
                availability.reason = QStringLiteral("connect-to-auto-connector-eligible");
            }

            return availability;
        }
        case SchematicEditorCommandId::GenerateVerilog:
        {
            SchematicEditorCommandAvailability availability;
            availability.eligibleByPolicy = context.hasValidDesignContext;
            availability.executionImplemented = availability.eligibleByPolicy;
            availability.reason = availability.eligibleByPolicy
                ? QStringLiteral("valid-design-context-eligible")
                : QStringLiteral("valid-design-context-required");

            return availability;
        }
        case SchematicEditorCommandId::AutoConnector:
            return unavailable(QStringLiteral("auto-connector-reserved-disabled"));
        case SchematicEditorCommandId::ToggleSelectTool:
        case SchematicEditorCommandId::ToggleWireTool:
        {
            SchematicEditorCommandAvailability availability;
            availability.eligibleByPolicy = context.hasValidDesignContext;
            availability.executionImplemented = true;
            availability.reason = availability.eligibleByPolicy
                ? QStringLiteral("valid-editor-context-eligible")
                : QStringLiteral("valid-editor-context-required");

            return availability;
        }
        case SchematicEditorCommandId::Undo:
        {
            SchematicEditorCommandAvailability availability;
            availability.eligibleByPolicy = context.canUndo;
            availability.executionImplemented = true;
            availability.reason = context.canUndo
                ? QStringLiteral("undo-stack-available")
                : QStringLiteral("undo-stack-empty");

            return availability;
        }
        case SchematicEditorCommandId::Redo:
        {
            SchematicEditorCommandAvailability availability;
            availability.eligibleByPolicy = context.canRedo;
            availability.executionImplemented = true;
            availability.reason = context.canRedo
                ? QStringLiteral("redo-stack-available")
                : QStringLiteral("redo-stack-empty");

            return availability;
        }
        }

        return unavailable(QStringLiteral("unknown-command"));
    }

    QString commandName(SchematicEditorCommandId command)
    {
        switch (command)
        {
        case SchematicEditorCommandId::SelectAll:
            return QStringLiteral("SelectAll");
        case SchematicEditorCommandId::Copy:
            return QStringLiteral("Copy");
        case SchematicEditorCommandId::Cut:
            return QStringLiteral("Cut");
        case SchematicEditorCommandId::Paste:
            return QStringLiteral("Paste");
        case SchematicEditorCommandId::Delete:
            return QStringLiteral("Delete");
        case SchematicEditorCommandId::OpenDetail:
            return QStringLiteral("OpenDetail");
        case SchematicEditorCommandId::ConnectTo:
            return QStringLiteral("ConnectTo");
        case SchematicEditorCommandId::GenerateVerilog:
            return QStringLiteral("GenerateVerilog");
        case SchematicEditorCommandId::AutoConnector:
            return QStringLiteral("AutoConnector");
        case SchematicEditorCommandId::ToggleSelectTool:
            return QStringLiteral("ToggleSelectTool");
        case SchematicEditorCommandId::ToggleWireTool:
            return QStringLiteral("ToggleWireTool");
        case SchematicEditorCommandId::Undo:
            return QStringLiteral("Undo");
        case SchematicEditorCommandId::Redo:
            return QStringLiteral("Redo");
        }

        return QStringLiteral("Unknown");
    }

    QString triggerName(SchematicEditorCommandTrigger trigger)
    {
        switch (trigger)
        {
        case SchematicEditorCommandTrigger::Unknown:
            return QStringLiteral("Unknown");
        case SchematicEditorCommandTrigger::Shortcut:
            return QStringLiteral("Shortcut");
        case SchematicEditorCommandTrigger::ContextMenu:
            return QStringLiteral("ContextMenu");
        case SchematicEditorCommandTrigger::Toolbar:
            return QStringLiteral("Toolbar");
        case SchematicEditorCommandTrigger::MouseInteraction:
            return QStringLiteral("MouseInteraction");
        case SchematicEditorCommandTrigger::ExternalSignal:
            return QStringLiteral("ExternalSignal");
        }

        return QStringLiteral("Unknown");
    }
}