#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicInterpretationContext.h>

#include "QToolButton"



namespace AL_UI
{
    class SchematicEditorToolbarWidget : public QWidget
    {
        Q_OBJECT

    public:
        enum DockArea
        {
            NoDock,
            DockTop,
            DockBottom,
            DockLeft,
            DockRight
        };

        explicit SchematicEditorToolbarWidget(QWidget* parent = nullptr);

        void setToolStripOrientation(Qt::Orientation orientation);
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);
        void setActiveTool(SchematicToolType tool);
        SchematicToolType activeTool() const;
        void setDockArea(DockArea area);
        DockArea dockArea() const;
        void beginFloatingDragAtGlobalPosition(const QPoint& globalPosition);

    signals:
        void toolRequested(SchematicToolType tool);
        void requestOpenAutoConnectorDialog();
        void requestToggleAllWireVisibility();
        void requestToggleWireVisibilityByTag(SchematicWireTag tag);
        void requestSetWireHighlight(SchematicWireTag tag, bool enabled);
        //void requestHighlightSelectedComponentWires();
        void requestGenerateVerilog();
        void requestOpenPreference();
        void dockRequested(SchematicEditorToolbarWidget::DockArea area, const QPoint& anchorPosition);
        void undockRequested(SchematicEditorToolbarWidget::DockArea area, const QPoint& globalPosition);

    protected:
        bool eventFilter(QObject* watched, QEvent* event) override;
        void mousePressEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;
        void mouseReleaseEvent(QMouseEvent* event) override;

    private:
        void buildSurfaceOnlyButtons();
        void rebuildLayout(Qt::Orientation orientation);
        void applyToolbarStyleSheet();
        QString buttonStyleSheet() const;
        void clearCurrentLayout();
        QToolButton* createSurfaceButton(const QString& text,
            const QString& toolTip,
            bool toolButton = false);
        void wireToolButtons();
        void applyButtonCheckedState();
        bool isToolbarButtonAt(const QPoint& position) const;
        void beginDragFromToolbarPosition(QMouseEvent* event, const QPoint& toolbarPosition);
        void updateDragPosition(QMouseEvent* event);
        void endDrag(QMouseEvent* event);
        QPoint clampedPositionInParent(const QPoint& position) const;
        DockArea dockAreaForPosition(const QPoint& position) const;

    private:
        Qt::Orientation orientation_;
        SchematicToolType activeTool_;
        DockArea dockArea_;
        DockArea dockPendingArea_;
        bool dragging_;
        bool dockSuppressedUntilExit_;
        QPoint dragOffset_;
        QPoint dockPendingAnchorPosition_;
        SchematicDesignDiagramColorProfile colorProfile_;

        QBoxLayout* buttonLayout_;
        QFrame* handleFrame_;
        QFrame* panelFrame_;

        QToolButton* selectButton_;
        QToolButton* autoConnectorButton_;
        QToolButton* toggleWireButton_;
        QToolButton* toggleAllWireButton_;
        QToolButton* toggleClockWireButton_;
        QToolButton* toggleResetWireButton_;
        QToolButton* highlightClockWireButton_;
        QToolButton* highlightResetWireButton_;
        QToolButton* verilogGeneratorButton_;
        QToolButton* diagramPreferenceButton_;
    };
}



