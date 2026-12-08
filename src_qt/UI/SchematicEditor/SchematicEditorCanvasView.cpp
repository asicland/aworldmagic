#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEditorCanvasView.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>
#include <UI/SchematicEditor/SchematicComponentClipboard.h>
#include <UI/SchematicEditor/SchematicEditorCommand.h>
#include <UI/SchematicEditor/SchematicEditorScene.h>
#include <UI/SchematicEditor/SchematicWireItem.h>



namespace AL_UI
{
    bool SchematicEditorCanvasView::globalPanActive_ = false;

    namespace
    {
        const qreal kPhase11BNavigationSceneMargin = 5000.0;

        QString phase11BRectText(const QRectF& rect)
        {
            return QStringLiteral("%1,%2,%3,%4")
                .arg(rect.x(), 0, 'f', 2)
                .arg(rect.y(), 0, 'f', 2)
                .arg(rect.width(), 0, 'f', 2)
                .arg(rect.height(), 0, 'f', 2);
        }

        QString phase11BRectText(const QRect& rect)
        {
            return QStringLiteral("%1,%2,%3,%4")
                .arg(rect.x())
                .arg(rect.y())
                .arg(rect.width())
                .arg(rect.height());
        }

        const char* phase11BBoolText(bool value)
        {
            return value ? "true" : "false";
        }

        SchematicEditorCommandTargetState contextMenuTargetState(const SchematicTargetSummary& targetSummary)
        {
            if (targetSummary.ambiguous)
            {
                return SchematicEditorCommandTargetState::Ambiguous;
            }
            
            if (!targetSummary.hasTarget)
            {
                return SchematicEditorCommandTargetState::Empty;
            }
            
            if (!targetSummary.target.isValid())
            {
                return SchematicEditorCommandTargetState::Invalid;
            }
            
            return SchematicEditorCommandTargetState::Resolved;
        }

        SchematicEditorCommandContext contextMenuCommandContext(
            SchematicEditorScene* schematicScene,
            const SchematicTargetSummary& targetSummary,
            const QPointF& scenePos)
        {
            SchematicEditorCommandContext context;
            context.trigger = SchematicEditorCommandTrigger::ContextMenu;
            context.targetState = contextMenuTargetState(targetSummary);
            context.hasScenePos = true;
            context.scenePos = scenePos;
            context.hasValidDesignContext = true;

            if (schematicScene != nullptr)
            {
                const SchematicSelectionAuthority* selectionAuthority = schematicScene->selectionAuthority();

                if (selectionAuthority != nullptr)
                {
                    context.committedSelection = selectionAuthority->committedSelection();
                }

                context.hasClipboardData = schematicScene->hasComponentClipboardData();
            }

            if (context.targetState == SchematicEditorCommandTargetState::Resolved)
            {
                context.target = targetSummary.target;
            }

            return context;
        }

        bool isSupportedContextMenuTarget(const SchematicTargetSummary& targetSummary)
        {
            if (targetSummary.ambiguous)
            {
                return false;
            }

            if (!targetSummary.hasTarget)
            {
                return true;
            }

            if (!targetSummary.target.isValid())
            {
                return false;
            }

            return targetSummary.target.kind() == SchematicSelectableKind::ComponentBlock || targetSummary.target.kind() == SchematicSelectableKind::TopIoBlock;
        }

        void phase11BApplyRuntimeNavigationSceneRect(QGraphicsView* view, const QString& reason)
        {
            if (view == nullptr || view->scene() == nullptr)
            {
                return;
            }

            QGraphicsScene* scene = view->scene();

            const QRectF sceneRectBefore = scene->sceneRect();
            const QRectF itemsRect = scene->itemsBoundingRect();

            const QRectF itemNavigationRect =
                itemsRect.adjusted(
                    -kPhase11BNavigationSceneMargin,
                    -kPhase11BNavigationSceneMargin,
                    kPhase11BNavigationSceneMargin,
                    kPhase11BNavigationSceneMargin);

            const QRectF navigationRect = sceneRectBefore.united(itemNavigationRect);

            const bool expanded =
                !qFuzzyCompare(sceneRectBefore.left(), navigationRect.left()) ||
                !qFuzzyCompare(sceneRectBefore.top(), navigationRect.top()) ||
                !qFuzzyCompare(sceneRectBefore.right(), navigationRect.right()) ||
                !qFuzzyCompare(sceneRectBefore.bottom(), navigationRect.bottom());

            if (expanded)
            {
                scene->setSceneRect(navigationRect);
            }

            //qInfo("PHASE11B_SCENE_BOUNDS "
            //    "reason=%s "
            //    "sceneRectBefore=%s "
            //    "itemsBoundingRect=%s "
            //    "navigationSceneRectAfter=%s "
            //    "marginApplied=%f "
            //    "sceneContainsItemsBoundingRect=%s "
            //    "sceneExpandedRuntimeOnly=%s",
            //    qPrintable(reason),
            //    qPrintable(phase11BRectText(sceneRectBefore)),
            //    qPrintable(phase11BRectText(itemsRect)),
            //    qPrintable(phase11BRectText(scene->sceneRect())),
            //    kPhase11BNavigationSceneMargin,
            //    phase11BBoolText(scene->sceneRect().contains(itemsRect)),
            //    phase11BBoolText(expanded));
        }
    }

    SchematicEditorCanvasView::SchematicEditorCanvasView(QWidget* parent)
        : QGraphicsView(parent)
        , scene_(new SchematicEditorScene(this))
        , middlePanActive_(false)
        , lastPanViewportPos_()
        , currentZoomFactor_(1.0)
        , minimumZoomFactor_(0.35)
        , maximumZoomFactor_(2.5)
        , dl1OpenContext_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
        , initialContentFitDone_(false)
    {
        setObjectName(QStringLiteral("schematicGraphicsView"));
        setScene(scene_);
        setRenderHint(QPainter::Antialiasing);
        setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
        setDragMode(QGraphicsView::NoDrag);
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        setResizeAnchor(QGraphicsView::AnchorViewCenter);
        setBackgroundBrush(colorProfile_.editorBackground);
        setFrameShape(QFrame::NoFrame);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setFocusPolicy(Qt::StrongFocus);
        setAcceptDrops(true);
        viewport()->setAcceptDrops(true);

        phase11BApplyRuntimeNavigationSceneRect(this, QStringLiteral("constructor"));
        centerViewportOnScene();

        //qInfo("PHASE11B_VIEWPORT_CONFIG "
        //    "viewportUpdateMode=%d "
        //    "renderHints=%d "
        //    "optimizationFlags=%d "
        //    "cacheMode=%d "
        //    "dragMode=%d "
        //    "transformationAnchor=%d "
        //    "resizeAnchor=%d",
        //    static_cast<int>(viewportUpdateMode()),
        //    static_cast<int>(renderHints()),
        //    static_cast<int>(optimizationFlags()),
        //    static_cast<int>(cacheMode()),
        //    static_cast<int>(dragMode()),
        //    static_cast<int>(transformationAnchor()),
        //    static_cast<int>(resizeAnchor()));

        //qInfo("PHASE11B_REPAINT_CONFIG "
        //    "viewportUpdateMode=%d "
        //    "renderHints=%d "
        //    "cacheMode=%d "
        //    "optimizationFlags=%d "
        //    "antialiasingEnabled=%s",
        //    static_cast<int>(viewportUpdateMode()),
        //    static_cast<int>(renderHints()),
        //    static_cast<int>(cacheMode()),
        //    static_cast<int>(optimizationFlags()),
        //    phase11BBoolText(renderHints().testFlag(QPainter::Antialiasing)));
    }

    void SchematicEditorCanvasView::setDl1OpenContext(const SchematicDl1OpenContext& context)
    {
        dl1OpenContext_ = context;

        if (scene_ != nullptr && dl1OpenContext_.isValid())
        {
            scene_->reconstructDl1ReadOnlyFromComponentView(dl1OpenContext_);

            QTimer::singleShot(0, this, [this]()
                {
                    fitInitialComponentBlocksInView();
                });
        }
    }

    bool SchematicEditorCanvasView::isAnyViewPanning()
    {
        return globalPanActive_;
    }

    void SchematicEditorCanvasView::setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;

        setBackgroundBrush(colorProfile_.editorBackground);

        if (scene_ != nullptr)
        {
            scene_->setDesignDiagramColorProfile(colorProfile_);
        }

        viewport()->update();
    }

    void SchematicEditorCanvasView::setEditorScene(QGraphicsScene* scene)
    {
        setScene(scene);

        scene_ = qobject_cast<SchematicEditorScene*>(scene);

        if (scene_ != nullptr)
        {
            scene_->setDesignDiagramColorProfile(colorProfile_);
        }

        if (scene_ != nullptr && dl1OpenContext_.isValid())
        {
            scene_->reconstructDl1ReadOnlyFromComponentView(dl1OpenContext_);
        }

        phase11BApplyRuntimeNavigationSceneRect(this, QStringLiteral("set-editor-scene"));
        centerViewportOnScene();
    }

    SchematicEditorScene* SchematicEditorCanvasView::editorScene() const
    {
        return scene_;
    }

    void SchematicEditorCanvasView::centerViewportOnScene()
    {
        if (scene_ == nullptr)
        {
            return;
        }

        centerOn(scene_->logicalCanvasRect().center());
    }

    bool SchematicEditorCanvasView::viewportEvent(QEvent* event)
    {
        if (event != nullptr &&
            (event->type() == QEvent::MouseButtonPress ||
                event->type() == QEvent::MouseButtonRelease ||
                event->type() == QEvent::MouseButtonDblClick))
        {
            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

            if (mouseEvent != nullptr && mouseEvent->button() == Qt::RightButton)
            {
                mouseEvent->accept();
            
                return true;
            }
        }

        return QGraphicsView::viewportEvent(event);
    }

    void SchematicEditorCanvasView::contextMenuEvent(QContextMenuEvent* event)
    {
        SchematicEditorScene* schematicScene = editorScene();

        if (event == nullptr || schematicScene == nullptr)
        {
            QGraphicsView::contextMenuEvent(event);

            return;
        }

        const QPointF scenePos = mapToScene(event->pos());

        const SchematicTargetSummary targetSummary = schematicScene->contextMenuTargetSummaryAt(scenePos);

        if (!isSupportedContextMenuTarget(targetSummary))
        {
            event->accept();
        
            return;
        }

        if (targetSummary.hasTarget &&
            (targetSummary.target.kind() == SchematicSelectableKind::ComponentBlock || targetSummary.target.kind() == SchematicSelectableKind::TopIoBlock) &&
            !schematicScene->prepareContextMenuSelection(targetSummary))
        {
            event->accept();

            return;
        }

        const SchematicEditorCommandContext context = contextMenuCommandContext(schematicScene, targetSummary, scenePos);

        const bool isBackground = !targetSummary.hasTarget;
        const bool isComponentBlock = targetSummary.hasTarget && targetSummary.target.kind() == SchematicSelectableKind::ComponentBlock;
        const bool isTopIo = targetSummary.hasTarget && targetSummary.target.kind() == SchematicSelectableKind::TopIoBlock;

        QMenu menu(this);
        QAction* openDetailAction = nullptr;
        QAction* cutAction = nullptr;
        QAction* copyAction = nullptr;
        QAction* pasteAction = nullptr;
        QAction* deleteAction = nullptr;
        QAction* selectAllAction = nullptr;
        QAction* connectToAction = nullptr;

        if (isComponentBlock || isTopIo)
        {
            openDetailAction = menu.addAction(tr("Open Detail"));

            const SchematicEditorCommandAvailability openDetailAvailability = SchematicEditorCommandPolicy::canExecute( SchematicEditorCommandId::OpenDetail, context);
            openDetailAction->setEnabled(isComponentBlock && openDetailAvailability.enabled());
        }

        cutAction = menu.addAction(tr("Cut"));

        const bool contextTargetInSelection = targetSummary.hasTarget && context.committedSelection.contains(targetSummary.target);

        const bool singleCutEligible =
            isComponentBlock &&
            context.committedSelection.size() == 1 &&
            context.committedSelection.first() == targetSummary.target &&
            schematicScene->canCutSingleUnconnectedComponentBlock();

        const bool singleConnectedCutEligible =
            isComponentBlock &&
            context.committedSelection.size() == 1 &&
            context.committedSelection.first() == targetSummary.target &&
            schematicScene->canCutSingleAwmOnlyConnectedComponentBlock();

        const bool multiCutEligible =
            isComponentBlock &&
            context.committedSelection.size() >= 2 &&
            contextTargetInSelection &&
            schematicScene->canCutMultipleUnconnectedComponentBlocks();

        const bool aggregateAwmOnlyCutEligible =
            isComponentBlock &&
            context.committedSelection.size() >= 2 &&
            contextTargetInSelection &&
            !multiCutEligible &&
            schematicScene->canCutAggregateAwmOnlyComponentBlocks();

        if (singleCutEligible || singleConnectedCutEligible || multiCutEligible || aggregateAwmOnlyCutEligible)
        {
            const SchematicEditorCommandAvailability cutAvailability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Cut, context);
            cutAction->setEnabled(cutAvailability.enabled());
        }
        else
        {
            cutAction->setEnabled(false);
        }

        copyAction = menu.addAction(tr("Copy"));

        if (isComponentBlock)
        {
            const SchematicEditorCommandAvailability copyAvailability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Copy, context);
            copyAction->setEnabled(copyAvailability.enabled());
        }
        else
        {
            copyAction->setEnabled(false);
        }

        pasteAction = menu.addAction(tr("Paste"));

        if (isBackground || isComponentBlock)
        {
            const SchematicEditorCommandAvailability pasteAvailability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Paste, context);
            pasteAction->setEnabled(pasteAvailability.enabled());
        }
        else
        {
            pasteAction->setEnabled(false);
        }

        deleteAction = menu.addAction(tr("Delete"));

        if (isComponentBlock)
        {
            const SchematicEditorCommandAvailability deleteAvailability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Delete, context);
            deleteAction->setEnabled(deleteAvailability.enabled());
        }
        else
        {
            deleteAction->setEnabled(false);
        }

        if (isBackground)
        {
            selectAllAction = menu.addAction(tr("Select All"));

            const SchematicEditorCommandAvailability selectAllAvailability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::SelectAll, context);
            selectAllAction->setEnabled(selectAllAvailability.enabled());
        }

        connectToAction = menu.addAction(tr("Connect To"));

        if (isComponentBlock || isTopIo)
        {
            SchematicEditorCommandContext connectToContext = context;
            connectToContext.committedSelection.clear();

            const SchematicEditorCommandAvailability connectToAvailability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::ConnectTo, connectToContext);

            connectToAction->setEnabled(connectToAvailability.enabled());
        }
        else
        {
            connectToAction->setEnabled(false);
        }

        QAction* selectedAction = menu.exec(event->globalPos());

        if (selectedAction == nullptr)
        {
            event->accept();

            return;
        }

        if (selectedAction == openDetailAction && openDetailAction != nullptr && openDetailAction->isEnabled())
        {
            schematicScene->openDetailForTarget(targetSummary.target);
        }
        else if (selectedAction == copyAction && copyAction != nullptr && copyAction->isEnabled())
        {
            QStringList copiedInstanceIds;
            schematicScene->copySelectedComponentsToClipboard(&copiedInstanceIds);
        }
        else if (selectedAction == cutAction && cutAction != nullptr && cutAction->isEnabled())
        {
            QStringList cutInstanceIds;

            if (schematicScene->canCutSingleUnconnectedComponentBlock())
            {
                schematicScene->cutSingleUnconnectedComponentBlockToClipboard(&cutInstanceIds);
            }
            else if (schematicScene->canCutSingleAwmOnlyConnectedComponentBlock())
            {
                schematicScene->cutSingleAwmOnlyConnectedComponentBlockToClipboard(&cutInstanceIds);
            }
            else if (schematicScene->canCutMultipleUnconnectedComponentBlocks())
            {
                schematicScene->cutMultipleUnconnectedComponentBlocksToClipboard(&cutInstanceIds);
            }
            else
            {
                schematicScene->cutAggregateAwmOnlyComponentBlocksToClipboard(&cutInstanceIds);
            }
        }
        else if (selectedAction == pasteAction && pasteAction != nullptr && pasteAction->isEnabled())
        {
            const SchematicComponentClipboardPayload payload = schematicScene->componentClipboardPayload();

            const QPointF destinationAnchor = payload.sourceAnchorPos() + QPointF(20.0, 20.0);

            QStringList createdInstanceIds;

            schematicScene->pasteComponentPayloadUndoable(payload, destinationAnchor, &createdInstanceIds);
        }
        else if (selectedAction == deleteAction && deleteAction != nullptr && deleteAction->isEnabled())
        {
            schematicScene->handlePhase8BRuntimeDeleteKey();
        }
        else if (selectedAction == selectAllAction && selectAllAction != nullptr && selectAllAction->isEnabled())
        {
            schematicScene->selectAllBlockFamilyItems();
        }
        else if (selectedAction == connectToAction && connectToAction != nullptr && connectToAction->isEnabled())
        {
            //schematicScene->emitConnectToAutoConnectorFailClosedProbe(targetSummary.target);

            schematicScene->requestOpenSchematicAutoConnector(targetSummary.target);
        }

        event->accept();
    }

    void SchematicEditorCanvasView::keyPressEvent(QKeyEvent* event)
    {
        if (event != nullptr && event->key() == Qt::Key_Z && event->modifiers() == Qt::ControlModifier)
        {
            SchematicEditorScene* schematicScene = editorScene();

            if (schematicScene != nullptr)
            {
                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.targetState = SchematicEditorCommandTargetState::Empty;
                context.hasValidDesignContext = true;
                context.canUndo = schematicScene->canUndo();
                context.canRedo = schematicScene->canRedo();

                const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Undo, context);

                if (availability.enabled())
                {
                    schematicScene->undo();

                    event->accept();

                    return;
                }
            }
        }

        if (event != nullptr && event->key() == Qt::Key_Y && event->modifiers() == Qt::ControlModifier)
        {
            SchematicEditorScene* schematicScene = editorScene();

            if (schematicScene != nullptr)
            {
                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.targetState = SchematicEditorCommandTargetState::Empty;
                context.hasValidDesignContext = true;
                context.canUndo = schematicScene->canUndo();
                context.canRedo = schematicScene->canRedo();

                const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Redo, context);

                if (availability.enabled())
                {
                    schematicScene->redo();

                    event->accept();

                    return;
                }
            }
        }

        if (event != nullptr && event->key() == Qt::Key_A && event->modifiers() == Qt::ControlModifier)
        {
            SchematicEditorScene* schematicScene = editorScene();

            if (schematicScene != nullptr)
            {
                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.targetState = SchematicEditorCommandTargetState::Empty;
                context.hasValidDesignContext = true;

                const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::SelectAll, context);

                if (availability.enabled() && schematicScene->selectAllBlockFamilyItems())
                {
                    event->accept();

                    return;
                }
            }
        }

        if (event != nullptr && (event->key() == Qt::Key_S || event->key() == Qt::Key_W) && event->modifiers() == Qt::NoModifier)
        {
            SchematicEditorScene* schematicScene = editorScene();

            if (schematicScene != nullptr)
            {
                const bool selectShortcut = event->key() == Qt::Key_S;

                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.targetState = SchematicEditorCommandTargetState::Empty;
                context.hasValidDesignContext = true;

                const SchematicEditorCommandAvailability availability =
                    SchematicEditorCommandPolicy::canExecute(
                        selectShortcut ? SchematicEditorCommandId::ToggleSelectTool : SchematicEditorCommandId::ToggleWireTool,
                        context);

                if (availability.enabled())
                {
                    emit shortcutToolRequested(selectShortcut ? SchematicToolType::Select : SchematicToolType::ToggleWire);

                    event->accept();

                    return;
                }
            }
        }

        if (event != nullptr && event->key() == Qt::Key_G && event->modifiers() == Qt::ControlModifier)
        {
            SchematicEditorCommandContext context;
            context.trigger = SchematicEditorCommandTrigger::Shortcut;
            context.targetState = SchematicEditorCommandTargetState::Empty;
            context.hasValidDesignContext = true;

            const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::GenerateVerilog, context);

            if (availability.enabled())
            {
                emit requestGenerateVerilog();

                event->accept();

                return;
            }
        }

        if (event != nullptr && event->key() == Qt::Key_C && event->modifiers() == Qt::ControlModifier)
        {
            SchematicEditorScene* schematicScene = editorScene();

            const SchematicSelectionAuthority* selectionAuthority = schematicScene != nullptr ? schematicScene->selectionAuthority() : nullptr;

            if (schematicScene != nullptr && selectionAuthority != nullptr)
            {
                const QList<SchematicSelectionTargetRef> committedSelection = selectionAuthority->committedSelection();

                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.committedSelection = committedSelection;
                context.hasScenePos = false;
                context.hasClipboardData = schematicScene->hasComponentClipboardData();
                context.hasValidDesignContext = true;

                if (committedSelection.isEmpty())
                {
                    context.targetState = SchematicEditorCommandTargetState::Empty;
                }
                else if (committedSelection.first().isValid())
                {
                    context.targetState = SchematicEditorCommandTargetState::Resolved;
                    context.target = committedSelection.first();
                }
                else
                {
                    context.targetState = SchematicEditorCommandTargetState::Invalid;
                }

                const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Copy, context);

                QStringList copiedInstanceIds;

                if (availability.enabled() && schematicScene->copySelectedComponentsToClipboard(&copiedInstanceIds))
                {
                    event->accept();

                    return;
                }
            }
        }

        if (event != nullptr && event->key() == Qt::Key_X && event->modifiers() == Qt::ControlModifier)
        {
            if (event->isAutoRepeat())
            {
                event->accept();

                return;
            }

            SchematicEditorScene* schematicScene = editorScene();

            const SchematicSelectionAuthority* selectionAuthority = schematicScene != nullptr ? schematicScene->selectionAuthority() : nullptr;

            if (schematicScene != nullptr && selectionAuthority != nullptr)
            {
                const QList<SchematicSelectionTargetRef> committedSelection = selectionAuthority->committedSelection();

                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.committedSelection = committedSelection;
                context.hasScenePos = false;
                context.hasClipboardData = schematicScene->hasComponentClipboardData();
                context.hasValidDesignContext = true;

                if (committedSelection.isEmpty())
                {
                    context.targetState = SchematicEditorCommandTargetState::Empty;
                }
                else if (committedSelection.first().isValid())
                {
                    context.targetState = SchematicEditorCommandTargetState::Resolved;
                    context.target = committedSelection.first();
                }
                else
                {
                    context.targetState = SchematicEditorCommandTargetState::Invalid;
                }

                const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute(SchematicEditorCommandId::Cut, context);
                
                QStringList cutInstanceIds;

                bool cutApplied = false;

                if (availability.enabled())
                {
                    if (committedSelection.size() == 1 && schematicScene->canCutSingleUnconnectedComponentBlock())
                    {
                        cutApplied = schematicScene->cutSingleUnconnectedComponentBlockToClipboard(&cutInstanceIds);
                    }
                    else if (committedSelection.size() == 1 && schematicScene->canCutSingleAwmOnlyConnectedComponentBlock())
                    {
                        cutApplied = schematicScene->cutSingleAwmOnlyConnectedComponentBlockToClipboard(&cutInstanceIds);
                    }
                    else if (committedSelection.size() >= 2)
                    {
                        if (schematicScene->canCutMultipleUnconnectedComponentBlocks())
                        {
                            cutApplied = schematicScene->cutMultipleUnconnectedComponentBlocksToClipboard(&cutInstanceIds);
                        }
                        else if (schematicScene->canCutAggregateAwmOnlyComponentBlocks())
                        {
                            cutApplied = schematicScene->cutAggregateAwmOnlyComponentBlocksToClipboard(&cutInstanceIds);
                        }
                    }
                }

                if (cutApplied)
                {
                    event->accept();
                
                    return;
                }
            }

            event->accept();

            return;
        }

        if (event != nullptr && event->key() == Qt::Key_V && event->modifiers() == Qt::ControlModifier)
        {
            SchematicEditorScene* schematicScene = editorScene();

            if (schematicScene != nullptr)
            {
                SchematicEditorCommandContext context;
                context.trigger = SchematicEditorCommandTrigger::Shortcut;
                context.targetState = SchematicEditorCommandTargetState::Empty;
                context.hasScenePos = false;
                context.hasClipboardData = schematicScene->hasComponentClipboardData();
                context.hasValidDesignContext = true;

                const SchematicEditorCommandAvailability availability = SchematicEditorCommandPolicy::canExecute( SchematicEditorCommandId::Paste, context);

                if (availability.enabled())
                {
                    const SchematicComponentClipboardPayload payload = schematicScene->componentClipboardPayload();
                    const QPointF destinationAnchor = payload.sourceAnchorPos() + QPointF(20.0, 20.0);

                    QStringList createdInstanceIds;

                    if (schematicScene->pasteComponentPayloadUndoable(payload, destinationAnchor, &createdInstanceIds))
                    {
                        event->accept();

                        return;
                    }
                }
            }
        }

        if (event != nullptr && event->key() == Qt::Key_Delete && event->modifiers() == Qt::NoModifier)
        {
            //qInfo("PHASE9D1F1_DELETE_ENTRY_AUDIT "
            //    "deleteKeyPressed=true "
            //    "deleteOwnerResolved=UNKNOWN "
            //    "selectedConnectionId=NONE "
            //    "selectedConnectionClassification=NOT_CLASSIFIED "
            //    "directWireDeleteEntryConfirmed=false "
            //    "componentCascadeDeleteOpened=false "
            //    "multiSelectComplexDeleteOpened=false "
            //    "routePointDeleteOpened=false "
            //    "runtimeOnlyDelete=true");

            if (scene_ != nullptr && scene_->handlePhase8BRuntimeDeleteKey())
            {
                event->accept();

                return;
            }
        }

        if (event != nullptr && event->key() == Qt::Key_Backspace && event->modifiers() == (Qt::ControlModifier | Qt::ShiftModifier))
        {
            //qInfo("PHASE6J_J1A_COMPONENT_PLACEMENT_UNDO_TRIGGER "
            //    "trigger=Ctrl+Shift+Backspace "
            //    "phase6jOnly=true "
            //    "undoFramework=false "
            //    "undoMenu=false "
            //    "redoMenu=false "
            //    "qUndoStack=false "
            //    "qUndoCommand=false "
            //    "officialSave=false "
            //    "productReload=false "
            //    "filePersistence=false");

            if (scene_ != nullptr)
            {
                scene_->tryUndoLatestComponentPlacementCandidateForPhase6JProof();
            }

            event->accept();

            return;
        }

        if (event != nullptr && event->key() == Qt::Key_M && event->modifiers() == (Qt::ControlModifier | Qt::ShiftModifier))
        {
            //qInfo("PHASE6J_J2_COMPONENT_MOVE_UNDO_TRIGGER "
            //    "trigger=Ctrl+Shift+M "
            //    "phase6jOnly=true "
            //    "undoFramework=false "
            //    "undoMenu=false "
            //    "redoMenu=false "
            //    "qUndoStack=false "
            //    "qUndoCommand=false "
            //    "officialSave=false "
            //    "productReload=false "
            //    "filePersistence=false");

            if (scene_ != nullptr)
            {
                scene_->tryUndoLatestComponentMoveCandidateForPhase6JProof();
            }

            event->accept();

            return;
        }

        if (event != nullptr && event->key() == Qt::Key_X && event->modifiers() == (Qt::ControlModifier | Qt::ShiftModifier))
        {
            //qInfo("PHASE6J_J3_CONNECTION_CREATE_UNDO_TRIGGER "
            //    "trigger=Ctrl+Shift+X "
            //    "phase6jOnly=true "
            //    "undoFramework=false "
            //    "undoMenu=false "
            //    "redoMenu=false "
            //    "qUndoStack=false "
            //    "qUndoCommand=false "
            //    "officialSave=false "
            //    "productReload=false "
            //    "filePersistence=false");

            if (scene_ != nullptr)
            {
                scene_->tryUndoLatestConnectionCreateCandidateForPhase6JProof();
            }

            event->accept();

            return;
        }

        QGraphicsView::keyPressEvent(event);
    }

    void SchematicEditorCanvasView::wheelEvent(QWheelEvent* event)
    {
        if (event == nullptr)
        {
            return;
        }

        QToolTip::hideText();

        const int delta = event->angleDelta().y();

        if (delta == 0)
        {
            event->ignore();

            return;
        }

        const qreal requestedStep = (delta > 0) ? 1.15 : (1.0 / 1.15);

        qreal requestedZoom = currentZoomFactor_ * requestedStep;

        if (requestedZoom < minimumZoomFactor_)
        {
            requestedZoom = minimumZoomFactor_;
        }
        else if (requestedZoom > maximumZoomFactor_)
        {
            requestedZoom = maximumZoomFactor_;
        }

        if (qFuzzyCompare(requestedZoom, currentZoomFactor_))
        {
            event->accept();

            return;
        }

        const qreal relativeScale = requestedZoom / currentZoomFactor_;

        scale(relativeScale, relativeScale);

        currentZoomFactor_ = requestedZoom;

        phase11BApplyRuntimeNavigationSceneRect(this, QStringLiteral("wheel-zoom"));

        //qInfo("PHASE11A_WHEEL_ZOOM "
        //    "angleDelta=%d "
        //    "scaleFactor=%f "
        //    "transformM11=%f "
        //    "transformM22=%f "
        //    "anchorUnderMouseOrViewCenter=AnchorUnderMouse "
        //    "viewportUpdateMode=FullViewportUpdate",
        //    delta,
        //    relativeScale,
        //    transform().m11(),
        //    transform().m22());

        const QRectF sceneBounds = scene() != nullptr ? scene()->sceneRect() : QRectF();
        const QRectF itemBounds = scene() != nullptr ? scene()->itemsBoundingRect() : QRectF();

        //qInfo("PHASE11B_WHEEL_ZOOM_STATE "
        //    "angleDelta=%d "
        //    "scaleFactor=%f "
        //    "transformM11=%f "
        //    "transformM22=%f "
        //    "viewportRect=%s "
        //    "sceneRect=%s "
        //    "itemsBoundingRect=%s",
        //    delta,
        //    relativeScale,
        //    transform().m11(),
        //    transform().m22(),
        //    qPrintable(phase11BRectText(viewport()->rect())),
        //    qPrintable(phase11BRectText(sceneBounds)),
        //    qPrintable(phase11BRectText(itemBounds)));

        viewport()->update();

        event->accept();
    }

    void SchematicEditorCanvasView::mousePressEvent(QMouseEvent* event)
    {
        if (event != nullptr && event->button() == Qt::RightButton)
        {
            event->accept();

            return;
        }

        if (event != nullptr && event->button() == Qt::MiddleButton)
        {
            const bool middlePanActiveBefore = middlePanActive_;
            const bool globalPanActiveBefore = globalPanActive_;

            phase11BApplyRuntimeNavigationSceneRect(this, QStringLiteral("middle-pan-press"));

            middlePanActive_ = true;
            globalPanActive_ = true;
            lastPanViewportPos_ = event->pos();

            QToolTip::hideText();

            setInteractive(false);
            setCursor(Qt::ClosedHandCursor);
            viewport()->update();

            event->accept();

            int itemCount = 0;
            int wireItemCount = 0;
            int componentItemCount = 0;

            QRectF sceneBounds;
            QRectF itemBounds;

            if (scene() != nullptr)
            {
                sceneBounds = scene()->sceneRect();
                itemBounds = scene()->itemsBoundingRect();

                const QList<QGraphicsItem*> sceneItems = scene()->items();

                itemCount = sceneItems.size();

                for (QGraphicsItem* item : sceneItems)
                {
                    if (dynamic_cast<SchematicWireItem*>(item) != nullptr)
                    {
                        ++wireItemCount;
                    }

                    if (dynamic_cast<SchematicComponentBlockItem*>(item) != nullptr)
                    {
                        ++componentItemCount;
                    }
                }
            }
            const bool sceneContainsItems = sceneBounds.contains(itemBounds);

            //qInfo("PHASE11B_REPAINT_CONFIG "
            //    "reason=middle-pan-press "
            //    "viewportUpdateMode=%d "
            //    "renderHints=%d "
            //    "cacheMode=%d "
            //    "optimizationFlags=%d "
            //    "antialiasingEnabled=%s "
            //    "sceneRect=%s "
            //    "itemsBoundingRect=%s "
            //    "sceneContainsItemsBoundingRect=%s "
            //    "itemCount=%d "
            //    "wireItemCount=%d "
            //    "componentItemCount=%d",
            //    static_cast<int>(viewportUpdateMode()),
            //    static_cast<int>(renderHints()),
            //    static_cast<int>(cacheMode()),
            //    static_cast<int>(optimizationFlags()),
            //    phase11BBoolText(renderHints().testFlag(QPainter::Antialiasing)),
            //    qPrintable(phase11BRectText(sceneBounds)),
            //    qPrintable(phase11BRectText(itemBounds)),
            //    phase11BBoolText(sceneContainsItems),
            //    itemCount,
            //    wireItemCount,
            //    componentItemCount);

            //qInfo("PHASE11A_MIDDLE_PAN_PRESS "
            //    "button=%d "
            //    "buttons=%d "
            //    "middlePanActiveBefore=%s "
            //    "middlePanActiveAfter=%s "
            //    "globalPanActiveBefore=%s "
            //    "globalPanActiveAfter=%s "
            //    "eventAccepted=%s "
            //    "callsBaseViewEvent=false",
            //    static_cast<int>(event->button()),
            //    static_cast<int>(event->buttons()),
            //    middlePanActiveBefore ? "true" : "false",
            //    middlePanActive_ ? "true" : "false",
            //    globalPanActiveBefore ? "true" : "false",
            //    globalPanActive_ ? "true" : "false",
            //    event->isAccepted() ? "true" : "false");

            return;
        }

        QGraphicsView::mousePressEvent(event);
    }

    void SchematicEditorCanvasView::mouseMoveEvent(QMouseEvent* event)
    {
        if (middlePanActive_ && event != nullptr)
        {
            QToolTip::hideText();

            const QPoint delta = event->pos() - lastPanViewportPos_;

            lastPanViewportPos_ = event->pos();

            const int horizontalMinimum = horizontalScrollBar()->minimum();
            const int horizontalMaximum = horizontalScrollBar()->maximum();
            const int horizontalScrollBefore = horizontalScrollBar()->value();
            const int verticalMinimum = verticalScrollBar()->minimum();
            const int verticalMaximum = verticalScrollBar()->maximum();
            const int verticalScrollBefore = verticalScrollBar()->value();

            horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
            verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());

            const int horizontalScrollAfter = horizontalScrollBar()->value();
            const int verticalScrollAfter = verticalScrollBar()->value();

            const bool horizontalClampedAfter =
                horizontalScrollAfter <= horizontalMinimum ||
                horizontalScrollAfter >= horizontalMaximum;

            const bool verticalClampedAfter =
                verticalScrollAfter <= verticalMinimum ||
                verticalScrollAfter >= verticalMaximum;

            const bool horizontalValueChanged = horizontalScrollBefore != horizontalScrollAfter;
            const bool verticalValueChanged = verticalScrollBefore != verticalScrollAfter;

            viewport()->update();

            event->accept();

            //if ((!horizontalValueChanged && delta.x() != 0) || (!verticalValueChanged && delta.y() != 0))
            //{
            //    qInfo("PHASE11B_MIDDLE_PAN_CLAMP "
            //        "deltaX=%d "
            //        "deltaY=%d "
            //        "hMin=%d "
            //        "hMax=%d "
            //        "hBefore=%d "
            //        "hAfter=%d "
            //        "hClampedAfter=%s "
            //        "vMin=%d "
            //        "vMax=%d "
            //        "vBefore=%d "
            //        "vAfter=%d "
            //        "vClampedAfter=%s",
            //        delta.x(),
            //        delta.y(),
            //        horizontalMinimum,
            //        horizontalMaximum,
            //        horizontalScrollBefore,
            //        horizontalScrollAfter,
            //        phase11BBoolText(horizontalClampedAfter),
            //        verticalMinimum,
            //        verticalMaximum,
            //        verticalScrollBefore,
            //        verticalScrollAfter,
            //        phase11BBoolText(verticalClampedAfter));
            //}

            return;
        }

        QGraphicsView::mouseMoveEvent(event);
    }

    void SchematicEditorCanvasView::mouseReleaseEvent(QMouseEvent* event)
    {
        if (middlePanActive_ && event != nullptr && event->button() == Qt::MiddleButton)
        {
            const bool middlePanActiveBefore = middlePanActive_;
            const bool globalPanActiveBefore = globalPanActive_;

            middlePanActive_ = false;
            globalPanActive_ = false;

            QToolTip::hideText();

            setInteractive(true);
            unsetCursor();
            viewport()->update();

            event->accept();

            //qInfo("PHASE11A_MIDDLE_PAN_RELEASE "
            //    "button=%d "
            //    "buttons=%d "
            //    "middlePanActiveBefore=%s "
            //    "middlePanActiveAfter=%s "
            //    "globalPanActiveBefore=%s "
            //    "globalPanActiveAfter=%s "
            //    "eventAccepted=%s "
            //    "callsBaseViewEvent=false",
            //    static_cast<int>(event->button()),
            //    static_cast<int>(event->buttons()),
            //    middlePanActiveBefore ? "true" : "false",
            //    middlePanActive_ ? "true" : "false",
            //    globalPanActiveBefore ? "true" : "false",
            //    globalPanActive_ ? "true" : "false",
            //    event->isAccepted() ? "true" : "false");

            return;
        }

        QGraphicsView::mouseReleaseEvent(event);
    }



    // DEV TEST FEATURE
    void SchematicEditorCanvasView::resizeEvent(QResizeEvent* event)
    {
        if (event == nullptr)
        {
            QGraphicsView::resizeEvent(event);

            return;
        }

        const QSize oldViewportSize = viewport() != nullptr ? viewport()->size() : QSize();

        QPointF sceneCenter;
        bool preserveSceneCenter = false;

        if (scene() != nullptr && viewport() != nullptr && !viewport()->rect().isEmpty())
        {
            const QPoint viewportCenter = viewport()->rect().center();

            sceneCenter = mapToScene(viewportCenter);

            preserveSceneCenter = true;
        }

        QGraphicsView::resizeEvent(event);

        if (preserveSceneCenter && scene() != nullptr && viewport() != nullptr && !viewport()->rect().isEmpty())
        {
            centerOn(sceneCenter);
        }

        const QSize newViewportSize = viewport() != nullptr ? viewport()->size() : QSize();

        emit viewportResized(oldViewportSize, newViewportSize);
    }

    void SchematicEditorCanvasView::fitInitialComponentBlocksInView()
    {
        if (initialContentFitDone_ || scene_ == nullptr || viewport() == nullptr || viewport()->size().isEmpty())
        {
            return;
        }

        QRectF blocksRect;

        const QList<QGraphicsItem*> items = scene_->items();

        for (QGraphicsItem* item : items)
        {
            SchematicComponentBlockItem* block = dynamic_cast<SchematicComponentBlockItem*>(item);

            if (block == nullptr)
            {
                continue;
            }

            const QRectF blockRect = block->mapToScene(block->boundingRect()).boundingRect();

            if (!blockRect.isValid() || blockRect.isEmpty())
            {
                continue;
            }

            if (!blocksRect.isValid() || blocksRect.isEmpty())
            {
                blocksRect = blockRect;
            }
            else
            {
                blocksRect = blocksRect.united(blockRect);
            }
        }

        if (!blocksRect.isValid() || blocksRect.isEmpty())
        {
            return;
        }

        constexpr qreal kInitialFitMargin = 80.0;

        const QRectF fitRect = blocksRect.adjusted(-kInitialFitMargin, -kInitialFitMargin, kInitialFitMargin, kInitialFitMargin);

        resetTransform();

        fitInView(fitRect, Qt::KeepAspectRatio);

        currentZoomFactor_ = transform().m11();

        initialContentFitDone_ = true;

        //qInfo("SCHEMATIC_INITIAL_BLOCK_FIT "
        //    "blocksRect=%s "
        //    "fitRect=%s "
        //    "transformM11=%f "
        //    "transformM22=%f",
        //    qPrintable(phase11BRectText(blocksRect)),
        //    qPrintable(phase11BRectText(fitRect)),
        //    transform().m11(),
        //    transform().m22());
    }
}
