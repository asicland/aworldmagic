#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    enum class SchematicEditorCommandId
    {
        SelectAll,

        Copy,
        Cut,
        Paste,
        Delete,

        OpenDetail,
        ConnectTo,

        GenerateVerilog,
        AutoConnector,

        ToggleSelectTool,
        ToggleWireTool,

        Undo,
        Redo
    };

    enum class SchematicEditorCommandTrigger
    {
        Unknown,
        Shortcut,
        ContextMenu,
        Toolbar,
        MouseInteraction,
        ExternalSignal
    };

    enum class SchematicEditorCommandTargetState
    {
        Unknown,
        Empty,
        Resolved,
        Ambiguous,
        Invalid
    };

    struct SchematicEditorCommandContext
    {
        SchematicEditorCommandContext();

        SchematicEditorCommandTrigger trigger;
        SchematicEditorCommandTargetState targetState;

        SchematicSelectionTargetRef target;
        QList<SchematicSelectionTargetRef> committedSelection;

        bool hasScenePos;
        QPointF scenePos;

        bool hasClipboardData;
        bool hasValidDesignContext;
        bool canUndo;
        bool canRedo;
    };

    struct SchematicEditorCommandAvailability
    {
        SchematicEditorCommandAvailability();

        bool enabled() const;

        bool visible;
        bool eligibleByPolicy;
        bool executionImplemented;
        QString reason;
    };

    class SchematicEditorCommandPolicy
    {
    public:
        static SchematicEditorCommandAvailability canExecute(
            SchematicEditorCommandId command,
            const SchematicEditorCommandContext& context);
    };

    QString commandName(SchematicEditorCommandId command);
    QString triggerName(SchematicEditorCommandTrigger trigger);
}



