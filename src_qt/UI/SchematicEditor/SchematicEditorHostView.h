#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicDl1OpenContext.h>
#include <UI/SchematicEditor/SchematicEditorToolbarWidget.h>



class QBoxLayout;
class QResizeEvent;
class QWidget;



namespace AL_UI
{
    class SchematicDialogCoordinator;
    class SchematicEditorCanvasView;
    class SchematicEditorScene;
    class SchematicEditorToolbarWidget;

    class SchematicEditorHostView : public QWidget
    {
        Q_OBJECT

    public:
        enum ToolStripArea
        {
            ToolStripLeft,
            ToolStripRight,
            ToolStripTop,
            ToolStripBottom
        };

        explicit SchematicEditorHostView(QWidget* parent = nullptr);

        void setDl1OpenContext(const SchematicDl1OpenContext& context);
        void setToolStripArea(ToolStripArea area);
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);

        SchematicEditorCanvasView* canvasView() const;
        SchematicEditorToolbarWidget* toolbarWidget() const;
        SchematicDialogCoordinator* dialogCoordinator() const;
        SchematicEditorScene* editorScene() const;
        bool hasSceneAttached() const;

    signals:
        void requestOpenAutoConnectorDialog();
        void requestToggleAllWireVisibility();
        void requestToggleWireVisibilityByTag(SchematicWireTag tag);
        void requestSetWireHighlight(SchematicWireTag tag, bool enabled);
        //void requestHighlightSelectedComponentWires();
        void requestGenerateVerilog();
        void requestOpenPreference();

    protected:
        void resizeEvent(QResizeEvent* event) override;

    private:
        void rebuildHostLayout();
        void createDockToolbars();
        void connectToolbarSignals(SchematicEditorToolbarWidget* toolbar);
        void showDockToolbar(SchematicEditorToolbarWidget::DockArea area, const QPoint& anchorPosition);
        void restoreFloatingToolbarFromDock(SchematicEditorToolbarWidget::DockArea area, const QPoint& globalPosition);
        void positionDockToolbar(SchematicEditorToolbarWidget* toolbar, const QPoint& anchorPosition);
        void syncToolbarActiveTool(SchematicToolType tool);
        void handleShortcutToolRequested(SchematicToolType tool);

    private:
        QBoxLayout* rootLayout_;
        SchematicEditorToolbarWidget* toolbar_;
        SchematicEditorToolbarWidget* topDockToolbar_;
        SchematicEditorToolbarWidget* bottomDockToolbar_;
        SchematicEditorToolbarWidget* leftDockToolbar_;
        SchematicEditorToolbarWidget* rightDockToolbar_;
        SchematicEditorCanvasView* canvas_;
        SchematicDialogCoordinator* dialogCoordinator_;
        ToolStripArea toolStripArea_;
        SchematicDl1OpenContext dl1OpenContext_;
        SchematicDesignDiagramColorProfile colorProfile_;



    // DEV TEST FEATURE
    private:
        void handleCanvasViewportResized(const QSize& oldViewportSize, const QSize& newViewportSize);
        void adjustFloatingToolbarAfterViewportResize(const QSize& oldViewportSize, const QSize& newViewportSize);
    };
}



