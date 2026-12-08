#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEditorHostView.h>

#include <UI/SchematicEditor/SchematicDialogCoordinator.h>
#include <UI/SchematicEditor/SchematicEditorCanvasView.h>
#include <UI/SchematicEditor/SchematicEditorScene.h>
#include <UI/SchematicEditor/SchematicEditorToolbarWidget.h>



namespace AL_UI
{
    SchematicEditorHostView::SchematicEditorHostView(QWidget* parent)
        : QWidget(parent)
        , rootLayout_(nullptr)
        , toolbar_(nullptr)
        , topDockToolbar_(nullptr)
        , bottomDockToolbar_(nullptr)
        , leftDockToolbar_(nullptr)
        , rightDockToolbar_(nullptr)
        , canvas_(new SchematicEditorCanvasView(this))
        , dialogCoordinator_(new SchematicDialogCoordinator(this))
        , toolStripArea_(ToolStripLeft)
        , dl1OpenContext_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
    {
        toolbar_ = new SchematicEditorToolbarWidget(canvas_->viewport());
        toolbar_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        connect(canvas_, &SchematicEditorCanvasView::shortcutToolRequested, this, &SchematicEditorHostView::handleShortcutToolRequested);
        connect(canvas_, &SchematicEditorCanvasView::requestGenerateVerilog, this, &SchematicEditorHostView::requestGenerateVerilog);
        connect(canvas_, &SchematicEditorCanvasView::requestOpenPreference, this, &SchematicEditorHostView::requestOpenPreference);

        connect(canvas_, &SchematicEditorCanvasView::viewportResized, this, &SchematicEditorHostView::handleCanvasViewportResized, Qt::UniqueConnection);

        connectToolbarSignals(toolbar_);

        if (editorScene() != nullptr)
        {
            connect(
                this,
                &SchematicEditorHostView::requestOpenAutoConnectorDialog,
                editorScene(),
                [this]()
                {
                    SchematicEditorScene* scene = editorScene();

                    if (scene == nullptr)
                    {
                        return;
                    }

                    scene->requestOpenSchematicAutoConnector(SchematicSelectionTargetRef());
                });
        }

        createDockToolbars();

        canvas_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        setDesignDiagramColorProfile(colorProfile_);

        if (editorScene() != nullptr)
        {
            toolbar_->setActiveTool(editorScene()->activeTool());
        }

        rebuildHostLayout();
    }

    void SchematicEditorHostView::setDl1OpenContext(const SchematicDl1OpenContext& context)
    {
        dl1OpenContext_ = context;

        if (canvas_ != nullptr)
        {
            canvas_->setDl1OpenContext(dl1OpenContext_);
            canvas_->setDesignDiagramColorProfile(colorProfile_);
        }
    }

    void SchematicEditorHostView::setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;

        SchematicEditorToolbarWidget* toolbars[] = {
            toolbar_,
            topDockToolbar_,
            bottomDockToolbar_,
            leftDockToolbar_,
            rightDockToolbar_
        };

        for (SchematicEditorToolbarWidget* toolbar : toolbars)
        {
            if (toolbar != nullptr)
            {
                toolbar->setDesignDiagramColorProfile(colorProfile_);
            }
        }

        if (canvas_ != nullptr)
        {
            canvas_->setDesignDiagramColorProfile(colorProfile_);
        }

        update();
    }

    void SchematicEditorHostView::setToolStripArea(ToolStripArea area)
    {
        if (toolStripArea_ == area)
        {
            return;
        }

        toolStripArea_ = area;

        rebuildHostLayout();
    }

    void SchematicEditorHostView::rebuildHostLayout()
    {
        // Host 자신의 기존 layout 제거
        if (rootLayout_ != nullptr)
        {
            delete rootLayout_;

            rootLayout_ = nullptr;
        }

        // Tool strip container 내부 기존 layout 제거
        rootLayout_ = new QBoxLayout(QBoxLayout::LeftToRight, this);
        toolbar_->setToolStripOrientation(Qt::Vertical);

        rootLayout_->setContentsMargins(0, 0, 0, 0);
        rootLayout_->setSpacing(0);

        rootLayout_->addWidget(canvas_, 1);

        setLayout(rootLayout_);

        toolbar_->move(12, 12);
        toolbar_->raise();
        toolbar_->show();

        positionDockToolbar(topDockToolbar_, topDockToolbar_->pos());
        positionDockToolbar(bottomDockToolbar_, bottomDockToolbar_->pos());
        positionDockToolbar(leftDockToolbar_, leftDockToolbar_->pos());
        positionDockToolbar(rightDockToolbar_, rightDockToolbar_->pos());

        updateGeometry();
        update();
    }

    void SchematicEditorHostView::createDockToolbars()
    {
        topDockToolbar_ = new SchematicEditorToolbarWidget(canvas_->viewport());
        topDockToolbar_->setDockArea(SchematicEditorToolbarWidget::DockTop);
        topDockToolbar_->setToolStripOrientation(Qt::Horizontal);

        bottomDockToolbar_ = new SchematicEditorToolbarWidget(canvas_->viewport());
        bottomDockToolbar_->setDockArea(SchematicEditorToolbarWidget::DockBottom);
        bottomDockToolbar_->setToolStripOrientation(Qt::Horizontal);

        leftDockToolbar_ = new SchematicEditorToolbarWidget(canvas_->viewport());
        leftDockToolbar_->setDockArea(SchematicEditorToolbarWidget::DockLeft);
        leftDockToolbar_->setToolStripOrientation(Qt::Vertical);

        rightDockToolbar_ = new SchematicEditorToolbarWidget(canvas_->viewport());
        rightDockToolbar_->setDockArea(SchematicEditorToolbarWidget::DockRight);
        rightDockToolbar_->setToolStripOrientation(Qt::Vertical);

        SchematicEditorToolbarWidget* dockToolbars[] = {
            topDockToolbar_,
            bottomDockToolbar_,
            leftDockToolbar_,
            rightDockToolbar_
        };

        for (SchematicEditorToolbarWidget* dockToolbar : dockToolbars)
        {
            dockToolbar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
            dockToolbar->hide();
            connectToolbarSignals(dockToolbar);
        }
    }

    void SchematicEditorHostView::connectToolbarSignals(SchematicEditorToolbarWidget* toolbar)
    {
        if (toolbar == nullptr)
        {
            return;
        }

        if (editorScene() != nullptr)
        {
            connect(toolbar, &SchematicEditorToolbarWidget::toolRequested, editorScene(), &SchematicEditorScene::setActiveTool);
        }

        connect(toolbar, &SchematicEditorToolbarWidget::toolRequested, this, &SchematicEditorHostView::syncToolbarActiveTool);

        //connect(toolbar, &SchematicEditorToolbarWidget::requestOpenAutoConnectorDialog,
        //    this, &SchematicEditorHostView::requestOpenAutoConnectorDialog);

        connect(toolbar, &SchematicEditorToolbarWidget::requestOpenAutoConnectorDialog, this, &SchematicEditorHostView::requestOpenAutoConnectorDialog);
        connect(toolbar, &SchematicEditorToolbarWidget::requestToggleAllWireVisibility, this, &SchematicEditorHostView::requestToggleAllWireVisibility);

        if (editorScene() != nullptr)
        {
            connect(toolbar, &SchematicEditorToolbarWidget::requestToggleAllWireVisibility, editorScene(), &SchematicEditorScene::toggleAllPhase7WireVisibility);
        }

        connect(toolbar, &SchematicEditorToolbarWidget::requestToggleWireVisibilityByTag, this, &SchematicEditorHostView::requestToggleWireVisibilityByTag);

        if (editorScene() != nullptr)
        {
            connect(toolbar, &SchematicEditorToolbarWidget::requestToggleWireVisibilityByTag, editorScene(), &SchematicEditorScene::togglePhase7WireVisibilityByTag);
        }

        connect(toolbar, &SchematicEditorToolbarWidget::requestSetWireHighlight, this, &SchematicEditorHostView::requestSetWireHighlight);

        if (editorScene() != nullptr)
        {
            connect(toolbar, &SchematicEditorToolbarWidget::requestSetWireHighlight, editorScene(), &SchematicEditorScene::setPhase7WireHighlightByTag);
        }

        //connect(toolbar, &SchematicEditorToolbarWidget::requestHighlightSelectedComponentWires,
        //    this, &SchematicEditorHostView::requestHighlightSelectedComponentWires);

        //if (editorScene() != nullptr)
        //{
        //    connect(toolbar, &SchematicEditorToolbarWidget::requestHighlightSelectedComponentWires,
        //        editorScene(), &SchematicEditorScene::applyPhase7SelectedComponentWireHighlight);
        //}

        connect(toolbar, &SchematicEditorToolbarWidget::requestGenerateVerilog, this, &SchematicEditorHostView::requestGenerateVerilog);
        connect(toolbar, &SchematicEditorToolbarWidget::requestOpenPreference, this, &SchematicEditorHostView::requestOpenPreference);

        connect(toolbar, &SchematicEditorToolbarWidget::dockRequested, this, &SchematicEditorHostView::showDockToolbar);
        connect(toolbar, &SchematicEditorToolbarWidget::undockRequested, this, &SchematicEditorHostView::restoreFloatingToolbarFromDock);
    }

    void SchematicEditorHostView::syncToolbarActiveTool(SchematicToolType tool)
    {
        SchematicEditorToolbarWidget* allToolbars[] =
        {
            toolbar_,
            topDockToolbar_,
            bottomDockToolbar_,
            leftDockToolbar_,
            rightDockToolbar_
        };

        for (SchematicEditorToolbarWidget* toolbar : allToolbars)
        {
            if (toolbar != nullptr)
            {
                toolbar->setActiveTool(tool);
            }
        }
    }

    void SchematicEditorHostView::handleShortcutToolRequested(SchematicToolType tool)
    {
        if (editorScene() == nullptr)
        {
            return;
        }

        editorScene()->setActiveTool(tool);
        syncToolbarActiveTool(tool);
    }

    void SchematicEditorHostView::showDockToolbar(SchematicEditorToolbarWidget::DockArea area, const QPoint& anchorPosition)
    {
        SchematicEditorToolbarWidget* targetToolbar = nullptr;

        SchematicEditorToolbarWidget* dockToolbars[] =
        {
            topDockToolbar_,
            bottomDockToolbar_,
            leftDockToolbar_,
            rightDockToolbar_
        };

        for (SchematicEditorToolbarWidget* dockToolbar : dockToolbars)
        {
            if (dockToolbar != nullptr)
            {
                dockToolbar->hide();
            }
        }

        if (area == SchematicEditorToolbarWidget::DockTop)
        {
            targetToolbar = topDockToolbar_;
        }
        else if (area == SchematicEditorToolbarWidget::DockBottom)
        {
            targetToolbar = bottomDockToolbar_;
        }
        else if (area == SchematicEditorToolbarWidget::DockLeft)
        {
            targetToolbar = leftDockToolbar_;
        }
        else if (area == SchematicEditorToolbarWidget::DockRight)
        {
            targetToolbar = rightDockToolbar_;
        }

        if (targetToolbar == nullptr || toolbar_ == nullptr)
        {
            return;
        }

        targetToolbar->setActiveTool(toolbar_->activeTool());

        toolbar_->hide();

        positionDockToolbar(targetToolbar, anchorPosition);

        targetToolbar->raise();
        targetToolbar->show();
    }

    void SchematicEditorHostView::restoreFloatingToolbarFromDock(SchematicEditorToolbarWidget::DockArea area, const QPoint& globalPosition)
    {
        SchematicEditorToolbarWidget* dockToolbars[] =
        {
            topDockToolbar_,
            bottomDockToolbar_,
            leftDockToolbar_,
            rightDockToolbar_
        };

        for (SchematicEditorToolbarWidget* dockToolbar : dockToolbars)
        {
            if (dockToolbar != nullptr && dockToolbar->dockArea() == area)
            {
                dockToolbar->hide();

                break;
            }
        }

        if (toolbar_ == nullptr)
        {
            return;
        }

        toolbar_->setActiveTool(editorScene() != nullptr ? editorScene()->activeTool() : toolbar_->activeTool());
        toolbar_->show();
        toolbar_->beginFloatingDragAtGlobalPosition(globalPosition);
    }

    void SchematicEditorHostView::positionDockToolbar(SchematicEditorToolbarWidget* toolbar, const QPoint& anchorPosition)
    {
        if (toolbar == nullptr || canvas_ == nullptr || canvas_->viewport() == nullptr)
        {
            return;
        }

        const QRect bounds = canvas_->viewport()->rect();

        const int dockWidth = qMin(44, bounds.width());
        const int dockHeight = qMin(44, bounds.height());

        Q_UNUSED(anchorPosition);

        if (toolbar->dockArea() == SchematicEditorToolbarWidget::DockTop)
        {
            toolbar->setToolStripOrientation(Qt::Horizontal);
            toolbar->setGeometry(bounds.left(), bounds.top(), bounds.width(), dockHeight);
        }
        else if (toolbar->dockArea() == SchematicEditorToolbarWidget::DockBottom)
        {
            toolbar->setToolStripOrientation(Qt::Horizontal);
            toolbar->setGeometry(bounds.left(), bounds.bottom() - dockHeight + 1, bounds.width(), dockHeight);
        }
        else if (toolbar->dockArea() == SchematicEditorToolbarWidget::DockLeft)
        {
            toolbar->setToolStripOrientation(Qt::Vertical);
            toolbar->setGeometry(bounds.left(), bounds.top(), dockWidth, bounds.height());
        }
        else if (toolbar->dockArea() == SchematicEditorToolbarWidget::DockRight)
        {
            toolbar->setToolStripOrientation(Qt::Vertical);
            toolbar->setGeometry(bounds.right() - dockWidth + 1, bounds.top(), dockWidth, bounds.height());
        }
    }

    void SchematicEditorHostView::resizeEvent(QResizeEvent* event)
    {
        QWidget::resizeEvent(event);

        positionDockToolbar(topDockToolbar_, topDockToolbar_ != nullptr ? topDockToolbar_->pos() : QPoint());
        positionDockToolbar(bottomDockToolbar_, bottomDockToolbar_ != nullptr ? bottomDockToolbar_->pos() : QPoint());
        positionDockToolbar(leftDockToolbar_, leftDockToolbar_ != nullptr ? leftDockToolbar_->pos() : QPoint());
        positionDockToolbar(rightDockToolbar_, rightDockToolbar_ != nullptr ? rightDockToolbar_->pos() : QPoint());
    }

    SchematicEditorCanvasView* SchematicEditorHostView::canvasView() const
    {
        return canvas_;
    }

    SchematicEditorToolbarWidget* SchematicEditorHostView::toolbarWidget() const
    {
        return toolbar_;
    }

    SchematicDialogCoordinator* SchematicEditorHostView::dialogCoordinator() const
    {
        return dialogCoordinator_;
    }

    SchematicEditorScene* SchematicEditorHostView::editorScene() const
    {
        return canvas_ != nullptr ? canvas_->editorScene() : nullptr;
    }

    bool SchematicEditorHostView::hasSceneAttached() const
    {
        return editorScene() != nullptr;
    }

    void SchematicEditorHostView::handleCanvasViewportResized(const QSize& oldViewportSize, const QSize& newViewportSize)
    {
        Q_UNUSED(oldViewportSize);
        Q_UNUSED(newViewportSize);

        positionDockToolbar(
            topDockToolbar_,
            topDockToolbar_ != nullptr ? topDockToolbar_->pos() : QPoint());

        positionDockToolbar(
            bottomDockToolbar_,
            bottomDockToolbar_ != nullptr ? bottomDockToolbar_->pos() : QPoint());

        positionDockToolbar(
            leftDockToolbar_,
            leftDockToolbar_ != nullptr ? leftDockToolbar_->pos() : QPoint());

        positionDockToolbar(
            rightDockToolbar_,
            rightDockToolbar_ != nullptr ? rightDockToolbar_->pos() : QPoint());

        adjustFloatingToolbarAfterViewportResize(oldViewportSize, newViewportSize);
    }

    void SchematicEditorHostView::adjustFloatingToolbarAfterViewportResize(const QSize& oldViewportSize, const QSize& newViewportSize)
    {
        if (toolbar_ == nullptr || canvas_ == nullptr || canvas_->viewport() == nullptr)
        {
            return;
        }

        if (toolbar_->dockArea() != SchematicEditorToolbarWidget::NoDock)
        {
            return;
        }

        if (!toolbar_->isVisible())
        {
            return;
        }

        if (oldViewportSize.isEmpty() || newViewportSize.isEmpty())
        {
            return;
        }

        const QPoint oldPosition = toolbar_->pos();

        const QSize toolbarSize = toolbar_->size();

        constexpr int edgeThreshold = 24;

        const int oldTopMargin = oldPosition.y();
        const int oldBottomMargin = oldViewportSize.height() - (oldPosition.y() + toolbarSize.height());
        const int oldLeftMargin = oldPosition.x();
        const int oldRightMargin = oldViewportSize.width() - (oldPosition.x() + toolbarSize.width());

        QPoint newPosition = oldPosition;

        if (oldTopMargin >= 0 && oldTopMargin <= edgeThreshold)
        {
            newPosition.setY(oldTopMargin);
        }
        else if (oldBottomMargin >= 0 && oldBottomMargin <= edgeThreshold)
        {
            newPosition.setY(newViewportSize.height() - toolbarSize.height() - oldBottomMargin);
        }

        if (oldLeftMargin >= 0 && oldLeftMargin <= edgeThreshold)
        {
            newPosition.setX(oldLeftMargin);
        }
        else if (oldRightMargin >= 0 && oldRightMargin <= edgeThreshold)
        {
            newPosition.setX(newViewportSize.width() - toolbarSize.width() - oldRightMargin);
        }

        const int maxX = qMax(0, newViewportSize.width() - toolbarSize.width());
        const int maxY = qMax(0, newViewportSize.height() - toolbarSize.height());

        newPosition.setX(qBound(0, newPosition.x(), maxX));
        newPosition.setY(qBound(0, newPosition.y(), maxY));

        if (newPosition != oldPosition)
        {
            toolbar_->move(newPosition);
        }
    }
}