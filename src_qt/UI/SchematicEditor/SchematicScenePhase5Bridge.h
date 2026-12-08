#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicExecutionDispatcher.h>
#include <UI/SchematicEditor/SchematicInputInterpreter.h>
#include <UI/SchematicEditor/SchematicInterpretationContext.h>
#include <UI/SchematicEditor/SchematicConnectionHandoffPort.h>
#include <UI/SchematicEditor/SchematicEditingHandoffPort.h>
#include <UI/SchematicEditor/SchematicSelectionHandoffPort.h>
#include <UI/SchematicEditor/SchematicVisibilityHandoffPort.h>



namespace AL_UI
{
    class SchematicSelectionAuthority;
    class SchematicSelectionOverlaySync;
    class SchematicTargetResolver;

    class SchematicScenePhase5Bridge
    {
    public:
        SchematicScenePhase5Bridge();

        void bindSelectionHandoff(SchematicSelectionAuthority* authority,
            SchematicSelectionOverlaySync* overlaySync,
            QGraphicsScene* scene,
            const SchematicTargetResolver* targetResolver);

        SchematicInterpretationContext interpretMousePress(SchematicToolType activeTool,
            const SchematicTargetSummary& targetSummary,
            int modifierFlags,
            const QPointF& scenePos);
        SchematicInterpretationContext interpretMouseMove(SchematicToolType activeTool,
            const SchematicTargetSummary& targetSummary,
            int modifierFlags,
            const QPointF& scenePos);
        SchematicInterpretationContext interpretMouseRelease(SchematicToolType activeTool,
            const SchematicTargetSummary& targetSummary,
            int modifierFlags,
            const QPointF& scenePos);

        void dispatch(const SchematicInterpretationContext& context);
        bool dispatchSelectionClick(const SchematicSelectionTargetRef& target,
            int modifierFlags);

    private:
        struct RuntimeConnectCandidate
        {
            bool active;
            bool dragging;
            SchematicSelectionTargetRef sourcePort;
            QPointF pressScenePos;
        };

        bool isPortTarget(const SchematicTargetSummary& targetSummary) const;
        bool isConnectDragThresholdPassed(const QPointF& scenePos) const;
        SchematicConnectCandidateContext connectCandidateContext(
            const SchematicTargetSummary& targetSummary) const;
        void clearConnectCandidate();

        SchematicInputInterpreter interpreter_;
        SchematicSelectionHandoffPort selectionHandoffPort_;
        SchematicConnectionHandoffPort connectionHandoffPort_;
        SchematicVisibilityHandoffPort visibilityHandoffPort_;
        SchematicEditingHandoffPort editingHandoffPort_;
        SchematicExecutionDispatcher dispatcher_;
        RuntimeConnectCandidate connectCandidate_;
    };
}



