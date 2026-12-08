#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <UI/SchematicEditor/SchematicEditorUndoCommands.h>



namespace AL_UI
{
    SchematicFunctionUndoCommand::SchematicFunctionUndoCommand(
        const QString& text,
        std::function<void()> redoFunction,
        std::function<void()> undoFunction,
        bool skipFirstRedo)
        : QUndoCommand(text)
        , redoFunction_(redoFunction)
        , undoFunction_(undoFunction)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicFunctionUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        if (redoFunction_)
        {
            redoFunction_();
        }
    }

    void SchematicFunctionUndoCommand::undo()
    {
        if (undoFunction_)
        {
            undoFunction_();
        }
    }



    SchematicRuntimePastedComponentBlockDeleteUndoCommand::SchematicRuntimePastedComponentBlockDeleteUndoCommand(
        const QString& componentInstanceId,
        quint64 generationId,
        Callback restoreCallback,
        Callback deleteCallback,
        QUndoCommand* parent)
        : QUndoCommand(QStringLiteral("Delete Runtime-Pasted ComponentBlock"), parent)
        , componentInstanceId_(componentInstanceId)
        , generationId_(generationId)
        , restoreCallback_(std::move(restoreCallback))
        , deleteCallback_(std::move(deleteCallback))
        , skipFirstRedo_(true)
    {

    }

    void SchematicRuntimePastedComponentBlockDeleteUndoCommand::undo()
    {
        if (!restoreCallback_())
        {
            //qCritical("AWM_RUNTIME_PASTE_DELETE_FATAL_TRANSITION "
            //    "operation=undo componentInstanceId=%s generationId=%llu",
            //    qPrintable(componentInstanceId_),
            //    static_cast<unsigned long long>(generationId_));

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Exception,
                QStringLiteral("Fatal failure while applying undo on deletion of Instance. Runtime paste delete fatal transition. Deleted Instance (%1) with ID (%2) cannot be restored.").arg(componentInstanceId_).arg(generationId_)); // DEV FEATURE
        }
    }

    void SchematicRuntimePastedComponentBlockDeleteUndoCommand::redo()
    {
        if (skipFirstRedo_)
        {
            skipFirstRedo_ = false;

            return;
        }

        if (!deleteCallback_())
        {
            //qCritical("AWM_RUNTIME_PASTE_DELETE_FATAL_TRANSITION "
            //    "operation=redo componentInstanceId=%s generationId=%llu",
            //    qPrintable(componentInstanceId_),
            //        static_cast<unsigned long long>(generationId_));

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Exception,
                QStringLiteral("Fatal failure while applying redo on deletion of Instance. Runtime paste delete fatal transition. Instance (%1) with ID (%2) cannot be deleted.").arg(componentInstanceId_).arg(generationId_)); // DEV FEATURE
        }
    }



    SchematicComponentBlockMoveUndoCommand::SchematicComponentBlockMoveUndoCommand(
        const QString& componentInstanceId,
        const QPointF& beforeScenePos,
        const QPointF& afterScenePos,
        ApplyMoveFunction applyMove,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Move ComponentBlock"))
        , componentInstanceId_(componentInstanceId.trimmed())
        , beforeScenePos_(beforeScenePos)
        , afterScenePos_(afterScenePos)
        , applyMove_(applyMove)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicComponentBlockMoveUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        apply(QStringLiteral("redo"), beforeScenePos_, afterScenePos_);
    }

    void SchematicComponentBlockMoveUndoCommand::undo()
    {
        apply(QStringLiteral("undo"), afterScenePos_, beforeScenePos_);
    }

    void SchematicComponentBlockMoveUndoCommand::apply(const QString& phase, const QPointF& expectedScenePos, const QPointF& targetScenePos)
    {
        if (applyMove_)
        {
            applyMove_(componentInstanceId_, expectedScenePos, targetScenePos, phase);
        }
    }



    SchematicComponentBlockGroupMoveUndoCommand::SchematicComponentBlockGroupMoveUndoCommand(
        const QStringList& componentInstanceIds,
        const QList<QPointF>& beforeScenePositions,
        const QList<QPointF>& afterScenePositions,
        ApplyGroupMoveFunction applyGroupMove,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Move ComponentBlocks"))
        , componentInstanceIds_(componentInstanceIds)
        , beforeScenePositions_(beforeScenePositions)
        , afterScenePositions_(afterScenePositions)
        , applyGroupMove_(applyGroupMove)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicComponentBlockGroupMoveUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        apply(QStringLiteral("redo"), beforeScenePositions_, afterScenePositions_);
    }

    void SchematicComponentBlockGroupMoveUndoCommand::undo()
    {
        apply(QStringLiteral("undo"), afterScenePositions_, beforeScenePositions_);
    }

    void SchematicComponentBlockGroupMoveUndoCommand::apply(const QString& phase, const QList<QPointF>& expectedScenePositions, const QList<QPointF>& targetScenePositions)
    {
        if (applyGroupMove_)
        {
            applyGroupMove_(componentInstanceIds_, expectedScenePositions, targetScenePositions, phase);
        }
    }



    SchematicTopIoMoveUndoCommand::SchematicTopIoMoveUndoCommand(
        const QString& topIoIdentity,
        const QPointF& beforeScenePos,
        const QPointF& afterScenePos,
        ApplyMoveFunction applyMove,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Move Top I/O"))
        , topIoIdentity_(topIoIdentity.trimmed())
        , beforeScenePos_(beforeScenePos)
        , afterScenePos_(afterScenePos)
        , applyMove_(applyMove)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicTopIoMoveUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        apply(QStringLiteral("redo"), beforeScenePos_, afterScenePos_);
    }

    void SchematicTopIoMoveUndoCommand::undo()
    {
        apply(QStringLiteral("undo"), afterScenePos_, beforeScenePos_);
    }

    void SchematicTopIoMoveUndoCommand::apply(const QString& phase, const QPointF& expectedScenePos, const QPointF& targetScenePos)
    {
        if (applyMove_)
        {
            applyMove_(topIoIdentity_, expectedScenePos, targetScenePos, phase);
        }
    }
    


    SchematicMixedComponentTopIoGroupMoveUndoCommand::SchematicMixedComponentTopIoGroupMoveUndoCommand(
        const QList<int>& targetTypes,
        const QStringList& stableIdentities,
        const QList<QPointF>& beforeScenePositions,
        const QList<QPointF>& afterScenePositions,
        const QList<SchematicEditorScene::Phase8AConnectedTopIoDependency>& connectedDependencies,
        ApplyMixedMoveFunction applyMixedMove)
        : QUndoCommand(QStringLiteral("Move ComponentBlocks and Top I/O"))
        , targetTypes_(targetTypes)
        , stableIdentities_(stableIdentities)
        , beforeScenePositions_(beforeScenePositions)
        , afterScenePositions_(afterScenePositions)
        , connectedDependencies_(connectedDependencies)
        , applyMixedMove_(applyMixedMove)
        , skipNextRedo_(true)
    {

    }

    void SchematicMixedComponentTopIoGroupMoveUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        applyMixedMove_(targetTypes_, stableIdentities_, beforeScenePositions_, afterScenePositions_, connectedDependencies_, QStringLiteral("redo"));
    }

    void SchematicMixedComponentTopIoGroupMoveUndoCommand::undo()
    {
        applyMixedMove_(targetTypes_, stableIdentities_, afterScenePositions_, beforeScenePositions_, connectedDependencies_, QStringLiteral("undo"));
    }



    SchematicComponentBlockDeleteUndoCommand::SchematicComponentBlockDeleteUndoCommand(
        const QString& componentInstanceId,
        const QString& componentVlnvText,
        const QPointF& scenePos,
        const QString& displayLabel,
        ApplyDeleteUndoFunction undoFunction,
        ApplyDeleteUndoFunction redoFunction,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Delete ComponentBlock"))
        , componentInstanceId_(componentInstanceId.trimmed())
        , componentVlnvText_(componentVlnvText.trimmed())
        , scenePos_(scenePos)
        , displayLabel_(displayLabel.trimmed())
        , undoFunction_(undoFunction)
        , redoFunction_(redoFunction)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicComponentBlockDeleteUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        if (redoFunction_)
        {
            redoFunction_(componentInstanceId_, componentVlnvText_, scenePos_, displayLabel_);
        }
    }

    void SchematicComponentBlockDeleteUndoCommand::undo()
    {
        if (undoFunction_)
        {
            undoFunction_(componentInstanceId_, componentVlnvText_, scenePos_, displayLabel_);
        }
    }



    SchematicComponentBlockMultiDeleteUndoCommand::SchematicComponentBlockMultiDeleteUndoCommand(
        const QStringList& componentInstanceIds,
        const QStringList& componentVlnvTexts,
        const QList<QPointF>& scenePositions,
        const QStringList& displayLabels,
        ApplyMultiDeleteFunction undoFunction,
        ApplyMultiDeleteFunction redoFunction,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Delete ComponentBlocks"))
        , componentInstanceIds_(componentInstanceIds)
        , componentVlnvTexts_(componentVlnvTexts)
        , scenePositions_(scenePositions)
        , displayLabels_(displayLabels)
        , undoFunction_(undoFunction)
        , redoFunction_(redoFunction)
        , skipNextRedo_(skipFirstRedo)
        , lastApplyFailed_(false)
    {

    }

    void SchematicComponentBlockMultiDeleteUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        apply(redoFunction_, QStringLiteral("redo"));
    }

    void SchematicComponentBlockMultiDeleteUndoCommand::undo()
    {
        apply(undoFunction_, QStringLiteral("undo"));
    }

    void SchematicComponentBlockMultiDeleteUndoCommand::apply(const ApplyMultiDeleteFunction& function, const QString& phase)
    {
        lastApplyFailed_ = false;
        lastFailureReason_.clear();
        lastFailedPhase_.clear();

        if (!function)
        {
            lastApplyFailed_ = true;
            lastFailedPhase_ = phase;
            lastFailureReason_ = QStringLiteral("callback_missing");

            //qCritical("AWM-014-B2 aggregate %s apply failure "
            //    "reason=callback_missing componentInstanceIds=%s",
            //    qPrintable(phase),
            //    qPrintable(componentInstanceIds_.join(QLatin1Char(','))));

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Exception,
                QStringLiteral("Fatal failure while applying multiple deletion of Instance Block. Callback Missing. Instances (%1) cannot be deleted.").arg(componentInstanceIds_.join(QLatin1Char(',')))); // DEV FEATURE

            return;
        }

        QString failureReason;

        const bool applied = function(componentInstanceIds_, componentVlnvTexts_, scenePositions_, displayLabels_, phase, &failureReason);

        if (!applied)
        {
            lastApplyFailed_ = true;
            lastFailedPhase_ = phase;
            lastFailureReason_ = failureReason.trimmed().isEmpty()
                ? QStringLiteral("callback_failed") : failureReason.trimmed();

            //qCritical("AWM-014-B2 aggregate %s apply failure "
            //    "reason=%s componentInstanceIds=%s",
            //    qPrintable(phase),
            //    qPrintable(lastFailureReason_),
            //    qPrintable(componentInstanceIds_.join(QLatin1Char(','))));

            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::DesignDiagram_General,
                ELogType::Exception,
                QStringLiteral("Fatal failure while applying multiple deletion of Instance Block. Callback Failed (%1). Instances (%2) cannot be deleted.").arg(lastFailureReason_).arg(componentInstanceIds_.join(QLatin1Char(',')))); // DEV FEATURE
        }
    }



    SchematicAwmOnlyConnectionDeleteUndoCommand::SchematicAwmOnlyConnectionDeleteUndoCommand(
        const QString& connectionId,
        const SchematicEndpointIdentity& sourceEndpoint,
        const SchematicEndpointIdentity& targetEndpoint,
        const SchematicSelectionTargetRef& sourceRef,
        const SchematicSelectionTargetRef& targetRef,
        const QString& displayLabel,
        ApplyConnectionDeleteUndoFunction undoFunction,
        ApplyConnectionDeleteUndoFunction redoFunction,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Delete AWM Connection"))
        , connectionId_(connectionId.trimmed())
        , sourceEndpoint_(sourceEndpoint)
        , targetEndpoint_(targetEndpoint)
        , sourceRef_(sourceRef)
        , targetRef_(targetRef)
        , displayLabel_(displayLabel.trimmed())
        , undoFunction_(undoFunction)
        , redoFunction_(redoFunction)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicAwmOnlyConnectionDeleteUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        if (redoFunction_)
        {
            redoFunction_(connectionId_, sourceEndpoint_, targetEndpoint_, sourceRef_, targetRef_, displayLabel_);
        }
    }

    void SchematicAwmOnlyConnectionDeleteUndoCommand::undo()
    {
        if (undoFunction_)
        {
            undoFunction_(connectionId_, sourceEndpoint_, targetEndpoint_, sourceRef_, targetRef_, displayLabel_);
        }
    }



    SchematicUnsavedRuntimeConnectionCreateUndoCommand::SchematicUnsavedRuntimeConnectionCreateUndoCommand(
        const QString& connectionId,
        const SchematicEndpointIdentity& sourceEndpoint,
        const SchematicEndpointIdentity& targetEndpoint,
        const SchematicSelectionTargetRef& sourceRef,
        const SchematicSelectionTargetRef& targetRef,
        const QString& displayLabel,
        ApplyConnectionCreateUndoFunction undoFunction,
        ApplyConnectionCreateUndoFunction redoFunction,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Create Runtime Connection"))
        , connectionId_(connectionId.trimmed())
        , sourceEndpoint_(sourceEndpoint)
        , targetEndpoint_(targetEndpoint)
        , sourceRef_(sourceRef)
        , targetRef_(targetRef)
        , displayLabel_(displayLabel.trimmed())
        , undoFunction_(undoFunction)
        , redoFunction_(redoFunction)
        , skipNextRedo_(skipFirstRedo)
    {

    }

    void SchematicUnsavedRuntimeConnectionCreateUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        if (redoFunction_)
        {
            redoFunction_(connectionId_, sourceEndpoint_, targetEndpoint_, sourceRef_, targetRef_, displayLabel_);
        }
    }

    void SchematicUnsavedRuntimeConnectionCreateUndoCommand::undo()
    {
        if (undoFunction_)
        {
            undoFunction_(connectionId_, sourceEndpoint_, targetEndpoint_, sourceRef_, targetRef_, displayLabel_);
        }
    }



    SchematicConnectedComponentBlockDeleteUndoCommand::SchematicConnectedComponentBlockDeleteUndoCommand(
        const QString& displayLabel,
        ApplyConnectedDeleteUndoFunction undoFunction,
        ApplyConnectedDeleteUndoFunction redoFunction,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Delete Connected ComponentBlock"))
        , displayLabel_(displayLabel.trimmed())
        , undoFunction_(undoFunction)
        , redoFunction_(redoFunction)
        , skipNextRedo_(skipFirstRedo)
    {
        Q_UNUSED(displayLabel_);
    }

    void SchematicConnectedComponentBlockDeleteUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }

        if (redoFunction_)
        {
            redoFunction_();
        }
    }

    void SchematicConnectedComponentBlockDeleteUndoCommand::undo()
    {
        if (undoFunction_)
        {
            undoFunction_();
        }
    }



    SchematicAggregateAwmOnlyComponentBlockDeleteUndoCommand::SchematicAggregateAwmOnlyComponentBlockDeleteUndoCommand(
        const QString& displayLabel,
        ApplyAggregateDeleteFunction undoFunction,
        ApplyAggregateDeleteFunction redoFunction,
        bool skipFirstRedo)
        : QUndoCommand(QStringLiteral("Delete ComponentBlocks"))
        , displayLabel_(displayLabel.trimmed())
        , undoFunction_(undoFunction)
        , redoFunction_(redoFunction)
        , skipNextRedo_(skipFirstRedo)
    {
        Q_UNUSED(displayLabel_);
    }

    void SchematicAggregateAwmOnlyComponentBlockDeleteUndoCommand::redo()
    {
        if (skipNextRedo_)
        {
            skipNextRedo_ = false;

            return;
        }
        if (redoFunction_)
        {
            redoFunction_();
        }
    }

    void SchematicAggregateAwmOnlyComponentBlockDeleteUndoCommand::undo()
    {
        if (undoFunction_)
        {
            undoFunction_();
        }
    }
}
