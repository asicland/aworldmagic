#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicSelectionHandoffPort.h>

#include <UI/SchematicEditor/SchematicEditorScene.h>
#include <UI/SchematicEditor/SchematicSelectionAuthority.h>
#include <UI/SchematicEditor/SchematicSelectionOverlaySync.h>
#include <UI/SchematicEditor/SchematicTargetResolver.h>

#include <QGraphicsScene>
#include <QLoggingCategory>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase5SelectionHandoff, "phase5.selectionhandoff")

    SchematicSelectionHandoffPort::SchematicSelectionHandoffPort()
        : authority_(nullptr)
        , overlaySync_(nullptr)
        , scene_(nullptr)
        , targetResolver_(nullptr)
    {

    }

    void SchematicSelectionHandoffPort::bind(SchematicSelectionAuthority* authority,
        SchematicSelectionOverlaySync* overlaySync,
        QGraphicsScene* scene,
        const SchematicTargetResolver* targetResolver)
    {
        authority_ = authority;
        overlaySync_ = overlaySync;
        scene_ = scene;
        targetResolver_ = targetResolver;

        //qInfo(lcPhase5SelectionHandoff) << "[PHASE5][SELECTION_HANDOFF_BIND]"
        //    << "authority=" << (authority_ != nullptr)
        //    << "overlaySync=" << (overlaySync_ != nullptr)
        //    << "scene=" << (scene_ != nullptr)
        //    << "targetResolver=" << (targetResolver_ != nullptr);
    }

    bool SchematicSelectionHandoffPort::isBound() const
    {
        return authority_ != nullptr && overlaySync_ != nullptr && scene_ != nullptr;
    }

    bool SchematicSelectionHandoffPort::handoffSelectionIntent(const SchematicInterpretationContext& context) const
    {
        if (!isBound())
        {
            //qInfo(lcPhase5SelectionHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
            //    << "owner=Group-4"
            //    << "status=not-bound";

            return false;
        }

        if (context.actionCandidate != SchematicActionCandidate::SelectionIntent || context.ownerRoute != SchematicOwnerRoute::Group4Selection)
        {
            //qInfo(lcPhase5SelectionHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
            //    << "owner=Group-4"
            //    << "status=rejected"
            //    << "reason=not-selection-intent";

            return false;
        }

        //qInfo(lcPhase5SelectionHandoff) << "[PHASE5][DISPATCH_HANDOFF]"
        //    << "owner=Group-4"
        //    << "status=sent";

        bool staged = false;

        const bool multiSelectionRequested = isMultiSelectionRequested(context.modifierFlags);

        if (context.targetSummary.ambiguous)
        {
            //qInfo(lcPhase5SelectionHandoff) << "[PHASE4][SELECTION_REQUEST_RECEIVED]"
            //    << "status=rejected"
            //    << "reason=target-ambiguity";

            return false;
        }

        SchematicSelectionTargetRef requestedTarget = context.targetSummary.target;

        SchematicEditorScene* editorScene = dynamic_cast<SchematicEditorScene*>(scene_);

        if (requestedTarget.isValid() && requestedTarget.kind() == SchematicSelectableKind::Wire)
        {
            if (editorScene != nullptr &&
                editorScene->shouldSuppressSelectBusInterfaceConnectedWireSelection(requestedTarget.connectionId()))
            {
                //qInfo() << "PHASE75_SW_SELECT_BUSINTERFACE_CONNECTED_WIRE_SELECTION_SUPPRESSED"
                //    << "toolMode=Select"
                //    << "targetId=" << editorScene->selectBusInterfaceWireSelectionGuardTargetId()
                //    << "connectionId=" << requestedTarget.connectionId()
                //    << "authorityWireSelectionSuppressed=true"
                //    << "wireHighlighted=false"
                //    << "qtSelected=false"
                //    << "selectionTarget=BusInterface"
                //    << "actualWireClick=false"
                //    << "connectionRecordMutation=false"
                //    << "designGraphEdgeMutation=false"
                //    << "wireRouteMutation=false"
                //    << "wireRoutePersistence=false";

                requestedTarget = editorScene->selectBusInterfaceWireSelectionGuardTarget();
            }
            else
            {
                //qInfo() << "PHASE75_SW_SELECT_DIRECT_WIRE_SELECTION_ALLOWED"
                //    << "toolMode=Select"
                //    << "connectionId=" << requestedTarget.connectionId()
                //    << "selectionTarget=Wire"
                //    << "actualWireClick=true"
                //    << "wireHighlighted=true"
                //    << "connectionRecordMutation=false"
                //    << "designGraphEdgeMutation=false"
                //    << "wireRouteMutation=false"
                //    << "wireRoutePersistence=false";
            }
        }

        if (context.targetSummary.hasTarget && requestedTarget.isValid())
        {
            if (requestedTarget.kind() == SchematicSelectableKind::Port && multiSelectionRequested)
            {
                //qInfo() << "AWM009S1B_PORT_HANDOFF_REJECTED"
                //    << "multiSelectionRequested=" << multiSelectionRequested
                //    << "ctrlModifier=true"
                //    << "targetKind=Port"
                //    << "targetId=" << requestedTarget.canonicalId()
                //    << "reason=port-multiselection-disabled";

                //qInfo() << "AWM009S1B_PORT_SELECTION_BLOCKED"
                //    << "rawTargetKind=Port"
                //    << "targetId=" << requestedTarget.canonicalId()
                //    << "reason=port-not-valid-block-selection-target"
                //    << "selectionAuthorityCommit=false";

                return true;
            }

            //if (requestedTarget.kind() == SchematicSelectableKind::Port)
            //{
            //    qInfo() << "AWM009S1B_PORT_HANDOFF_PRESERVED"
            //        << "multiSelectionRequested=false"
            //        << "ctrlModifier=false"
            //        << "targetKind=Port"
            //        << "targetId=" << requestedTarget.canonicalId()
            //        << "reason=non-ctrl-port-behavior-preserved";
            //}

            //qInfo(lcPhase5SelectionHandoff) << "[PHASE4][SELECTION_REQUEST_RECEIVED]"
            //    << "targetKind=" << requestedTarget.kindName()
            //    << "targetId=" << requestedTarget.canonicalId()
            //    << "multi=" << multiSelectionRequested;

            staged = authority_->requestProgrammaticSelection(requestedTarget, multiSelectionRequested);
        }
        else
        {
            //qInfo(lcPhase5SelectionHandoff) << "[PHASE4][SELECTION_REQUEST_RECEIVED]"
            //    << "targetKind=EMPTY"
            //    << "targetId="
            //    << "multi=" << multiSelectionRequested;

            if (context.inputEventType == SchematicInputEventType::MouseMove)
            {
                //qInfo(lcPhase5SelectionHandoff) << "SELECTION_EMPTY_MOUSEMOVE_IGNORED"
                //    << "reason=preserve-current-selection"
                //    << "committedSize=" << authority_->committedSelection().size();

                return false;
            }

            //qInfo(lcPhase5SelectionHandoff) << "SELECTION_EMPTY_CLICK_CLEAR_ALLOWED"
            //    << "event=" << (context.inputEventType == SchematicInputEventType::MousePress
            //        ? QStringLiteral("MousePress")
            //        : QStringLiteral("MouseRelease"))
            //    << "reason=explicit-empty-click";

            staged = authority_->requestClearSelection();
        }

        if (!context.commitRequired)
        {
            //qInfo(lcPhase5SelectionHandoff)
            //    << "[PHASE5][SELECTION_COMMIT_DEBUG]"
            //    << "commitRequired=false"
            //    << "staged=" << staged
            //    << "inputEventType="
            //    << static_cast<int>(context.inputEventType)
            //    << "targetKind="
            //    << requestedTarget.kindName()
            //    << "targetId="
            //    << requestedTarget.canonicalId()
            //    << "committedSelectionSize="
            //    << authority_->committedSelection().size();

            return staged;
        }

        //qInfo(lcPhase5SelectionHandoff)
        //    << "[PHASE5][SELECTION_COMMIT_DEBUG]"
        //    << "commitRequired=true"
        //    << "staged="
        //    << staged
        //    << "inputEventType="
        //    << static_cast<int>(context.inputEventType)
        //    << "targetKind="
        //    << requestedTarget.kindName()
        //    << "targetId="
        //    << requestedTarget.canonicalId();

        const bool committed = authority_->commitSelection();

        //qInfo(lcPhase5SelectionHandoff)
        //    << "[PHASE5][SELECTION_COMMIT_RESULT]"
        //    << "committed="
        //    << committed
        //    << "selectionSize="
        //    << authority_->committedSelection().size()
        //    << "primaryValid="
        //    << authority_->primarySelection().isValid()
        //    << "primaryKind="
        //    << authority_->primarySelection().kindName()
        //    << "primaryId="
        //    << authority_->primarySelection().canonicalId();

        if (!committed)
        {
            //qInfo(lcPhase5SelectionHandoff) << "[PHASE4][SELECTION_COMMIT_BRIDGE]"
            //    << "status=skipped";

            if (editorScene != nullptr)
            {
                editorScene->clearSelectBusInterfaceWireSelectionGuard(QStringLiteral("selection_cycle_complete"));
            }
            
            return staged;
        }

        const bool phase8BWireSelectionBridge =
            requestedTarget.isValid() &&
            requestedTarget.kind() == SchematicSelectableKind::Wire &&
            editorScene != nullptr &&
            !editorScene->shouldSuppressSelectBusInterfaceConnectedWireSelection(requestedTarget.connectionId());

        overlaySync_->syncFromAuthority(scene_, authority_->committedSelection(), targetResolver_);

        if (phase8BWireSelectionBridge)
        {
            editorScene->commitPhase8BVisibleWireQtSelectionBridge(requestedTarget.connectionId());
        }

        if (editorScene != nullptr)
        {
            editorScene->clearSelectBusInterfaceWireSelectionGuard(QStringLiteral("selection_cycle_complete"));
        }

        //qInfo(lcPhase5SelectionHandoff) << "[PHASE4][QT_SELECTION_MIRROR_SYNC]"
        //    << "selectionSize=" << authority_->committedSelection().size();

        return true;
    }

    bool SchematicSelectionHandoffPort::isMultiSelectionRequested(int modifierFlags) const
    {
        return (modifierFlags & static_cast<int>(Qt::ControlModifier)) != 0;
    }
}
