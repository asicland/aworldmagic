#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicEditorScene.h>



namespace AL_UI
{
    class SchematicFunctionUndoCommand : public QUndoCommand
    {
    public:
        SchematicFunctionUndoCommand(
            const QString& text,
            std::function<void()> redoFunction,
            std::function<void()> undoFunction,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        std::function<void()> redoFunction_;
        std::function<void()> undoFunction_;

        bool skipNextRedo_;
    };



    class SchematicRuntimePastedComponentBlockDeleteUndoCommand : public QUndoCommand
    {
    public:
        using Callback = std::function<bool()>;

        SchematicRuntimePastedComponentBlockDeleteUndoCommand(
            const QString& componentInstanceId,
            quint64 generationId,
            Callback restoreCallback,
            Callback deleteCallback,
            QUndoCommand* parent = nullptr);

        void undo() override;
        void redo() override;

    private:
        QString componentInstanceId_;
        quint64 generationId_;

        Callback restoreCallback_;
        Callback deleteCallback_;

        bool skipFirstRedo_;
    };



    class SchematicComponentBlockMoveUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(const QString&, const QPointF&, const QPointF&, const QString&)> ApplyMoveFunction;

        SchematicComponentBlockMoveUndoCommand(
            const QString& componentInstanceId,
            const QPointF& beforeScenePos,
            const QPointF& afterScenePos,
            ApplyMoveFunction applyMove,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        void apply(const QString& phase, const QPointF& expectedScenePos, const QPointF& targetScenePos);

    private:
        QString componentInstanceId_;

        QPointF beforeScenePos_;
        QPointF afterScenePos_;

        ApplyMoveFunction applyMove_;

        bool skipNextRedo_;
    };



    class SchematicComponentBlockGroupMoveUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(const QStringList&, const QList<QPointF>&, const QList<QPointF>&, const QString&)> ApplyGroupMoveFunction;

        SchematicComponentBlockGroupMoveUndoCommand(
            const QStringList& componentInstanceIds,
            const QList<QPointF>& beforeScenePositions,
            const QList<QPointF>& afterScenePositions,
            ApplyGroupMoveFunction applyGroupMove,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        void apply(const QString& phase, const QList<QPointF>& expectedScenePositions, const QList<QPointF>& targetScenePositions);

    private:
        QStringList componentInstanceIds_;

        QList<QPointF> beforeScenePositions_;
        QList<QPointF> afterScenePositions_;

        ApplyGroupMoveFunction applyGroupMove_;

        bool skipNextRedo_;
    };



    class SchematicTopIoMoveUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(const QString&, const QPointF&, const QPointF&, const QString&)> ApplyMoveFunction;

        SchematicTopIoMoveUndoCommand(
            const QString& topIoIdentity,
            const QPointF& beforeScenePos,
            const QPointF& afterScenePos,
            ApplyMoveFunction applyMove,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;


    private:
        void apply(const QString& phase, const QPointF& expectedScenePos, const QPointF& targetScenePos);

    private:
        QString topIoIdentity_;

        QPointF beforeScenePos_;
        QPointF afterScenePos_;

        ApplyMoveFunction applyMove_;

        bool skipNextRedo_;
    };



    class SchematicMixedComponentTopIoGroupMoveUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(
            const QList<int>&,
            const QStringList&,
            const QList<QPointF>&,
            const QList<QPointF>&,
            const QList<SchematicEditorScene::Phase8AConnectedTopIoDependency>&,
            const QString&)> ApplyMixedMoveFunction;

        SchematicMixedComponentTopIoGroupMoveUndoCommand(
            const QList<int>& targetTypes,
            const QStringList& stableIdentities,
            const QList<QPointF>& beforeScenePositions,
            const QList<QPointF>& afterScenePositions,
            const QList<SchematicEditorScene::Phase8AConnectedTopIoDependency>& connectedDependencies, ApplyMixedMoveFunction applyMixedMove);

        void undo() override;
        void redo() override;

    private:
        QList<int> targetTypes_;

        QStringList stableIdentities_;

        QList<QPointF> beforeScenePositions_;
        QList<QPointF> afterScenePositions_;

        QList<SchematicEditorScene::Phase8AConnectedTopIoDependency> connectedDependencies_;

        ApplyMixedMoveFunction applyMixedMove_;

        bool skipNextRedo_;
    };



    class SchematicComponentBlockDeleteUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(const QString&, const QString&, const QPointF&, const QString&)> ApplyDeleteUndoFunction;

        SchematicComponentBlockDeleteUndoCommand(
            const QString& componentInstanceId,
            const QString& componentVlnvText,
            const QPointF& scenePos,
            const QString& displayLabel,
            ApplyDeleteUndoFunction undoFunction,
            ApplyDeleteUndoFunction redoFunction,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        QString componentInstanceId_;
        QString componentVlnvText_;

        QPointF scenePos_;

        QString displayLabel_;

        ApplyDeleteUndoFunction undoFunction_;
        ApplyDeleteUndoFunction redoFunction_;

        bool skipNextRedo_;
    };



    class SchematicComponentBlockMultiDeleteUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(
            const QStringList&,
            const QStringList&,
            const QList<QPointF>&,
            const QStringList&,
            const QString&,
            QString*)> ApplyMultiDeleteFunction;

        SchematicComponentBlockMultiDeleteUndoCommand(
            const QStringList& componentInstanceIds,
            const QStringList& componentVlnvTexts,
            const QList<QPointF>& scenePositions,
            const QStringList& displayLabels,
            ApplyMultiDeleteFunction undoFunction,
            ApplyMultiDeleteFunction redoFunction,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        void apply(const ApplyMultiDeleteFunction& function, const QString& phase);

    private:
        QStringList componentInstanceIds_;
        QStringList componentVlnvTexts_;

        QList<QPointF> scenePositions_;

        QStringList displayLabels_;

        ApplyMultiDeleteFunction undoFunction_;
        ApplyMultiDeleteFunction redoFunction_;

        bool skipNextRedo_;
        bool lastApplyFailed_;

        QString lastFailureReason_;
        QString lastFailedPhase_;
    };



    class SchematicAwmOnlyConnectionDeleteUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(
            const QString&,
            const SchematicEndpointIdentity&,
            const SchematicEndpointIdentity&,
            const SchematicSelectionTargetRef&,
            const SchematicSelectionTargetRef&,
            const QString&)> ApplyConnectionDeleteUndoFunction;

        SchematicAwmOnlyConnectionDeleteUndoCommand(
            const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            const QString& displayLabel,
            ApplyConnectionDeleteUndoFunction undoFunction,
            ApplyConnectionDeleteUndoFunction redoFunction,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        QString connectionId_;

        SchematicEndpointIdentity sourceEndpoint_;
        SchematicEndpointIdentity targetEndpoint_;

        SchematicSelectionTargetRef sourceRef_;
        SchematicSelectionTargetRef targetRef_;

        QString displayLabel_;

        ApplyConnectionDeleteUndoFunction undoFunction_;
        ApplyConnectionDeleteUndoFunction redoFunction_;

        bool skipNextRedo_;
    };



    class SchematicUnsavedRuntimeConnectionCreateUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool(
            const QString&,
            const SchematicEndpointIdentity&,
            const SchematicEndpointIdentity&,
            const SchematicSelectionTargetRef&,
            const SchematicSelectionTargetRef&,
            const QString&)> ApplyConnectionCreateUndoFunction;

        SchematicUnsavedRuntimeConnectionCreateUndoCommand(
            const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const SchematicSelectionTargetRef& sourceRef,
            const SchematicSelectionTargetRef& targetRef,
            const QString& displayLabel,
            ApplyConnectionCreateUndoFunction undoFunction,
            ApplyConnectionCreateUndoFunction redoFunction,
            bool skipFirstRedo = false);

        void undo() override;
        void redo() override;

    private:
        QString connectionId_;

        SchematicEndpointIdentity sourceEndpoint_;
        SchematicEndpointIdentity targetEndpoint_;

        SchematicSelectionTargetRef sourceRef_;
        SchematicSelectionTargetRef targetRef_;

        QString displayLabel_;

        ApplyConnectionCreateUndoFunction undoFunction_;
        ApplyConnectionCreateUndoFunction redoFunction_;

        bool skipNextRedo_;
    };



    class SchematicConnectedComponentBlockDeleteUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool()> ApplyConnectedDeleteUndoFunction;

        SchematicConnectedComponentBlockDeleteUndoCommand(
            const QString& displayLabel,
            ApplyConnectedDeleteUndoFunction undoFunction,
            ApplyConnectedDeleteUndoFunction redoFunction,
            bool skipFirstRedo = false);

        void undo();
        void redo();

    private:
        QString displayLabel_;

        ApplyConnectedDeleteUndoFunction undoFunction_;
        ApplyConnectedDeleteUndoFunction redoFunction_;

        bool skipNextRedo_;
    };



    class SchematicAggregateAwmOnlyComponentBlockDeleteUndoCommand : public QUndoCommand
    {
    public:
        typedef std::function<bool()> ApplyAggregateDeleteFunction;

        SchematicAggregateAwmOnlyComponentBlockDeleteUndoCommand(
            const QString& displayLabel,
            ApplyAggregateDeleteFunction undoFunction,
            ApplyAggregateDeleteFunction redoFunction,
            bool skipFirstRedo = false);

        void undo();
        void redo();

    private:
        QString displayLabel_;

        ApplyAggregateDeleteFunction undoFunction_;
        ApplyAggregateDeleteFunction redoFunction_;

        bool skipNextRedo_;
    };
}



