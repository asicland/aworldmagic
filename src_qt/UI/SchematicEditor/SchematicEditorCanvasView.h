#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicDl1OpenContext.h>
#include <UI/SchematicEditor/SchematicInterpretationContext.h>
//#include <UI/SchematicEditor/SchematicSelectionAuthority.h>
//#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



class QGraphicsScene;
class QContextMenuEvent;
class QKeyEvent;
class QMouseEvent;
class QWheelEvent;



namespace AL_UI
{
    class SchematicEditorScene;
    //class SchematicSelectionAuthority;
    //class SchematicSelectionTargetRef;

    class SchematicEditorCanvasView : public QGraphicsView
    {
        Q_OBJECT

    public:
        explicit SchematicEditorCanvasView(QWidget* parent = nullptr);

        void setDl1OpenContext(const SchematicDl1OpenContext& context);
        void setEditorScene(QGraphicsScene* scene);
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);
        SchematicEditorScene* editorScene() const;

        void centerViewportOnScene();

        static bool isAnyViewPanning();

    protected:
        bool viewportEvent(QEvent* event) override;
        void contextMenuEvent(QContextMenuEvent* event) override;
        void keyPressEvent(QKeyEvent* event) override;
        void wheelEvent(QWheelEvent* event) override;
        void mousePressEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;
        void mouseReleaseEvent(QMouseEvent* event) override;

    private:
        SchematicEditorScene* scene_;
        bool middlePanActive_;
        QPoint lastPanViewportPos_;
        qreal currentZoomFactor_;
        qreal minimumZoomFactor_;
        qreal maximumZoomFactor_;
        SchematicDl1OpenContext dl1OpenContext_;
        SchematicDesignDiagramColorProfile colorProfile_;

        static bool globalPanActive_;

    signals:
        void shortcutToolRequested(SchematicToolType tool);
        void requestGenerateVerilog();
        void requestOpenPreference();




    // DEV TEST FEATURE
    protected:
        void resizeEvent(QResizeEvent* event) override;

    private:
        void fitInitialComponentBlocksInView();

    private:
        bool initialContentFitDone_;

    signals:
        void viewportResized(const QSize& oldViewportSize, const QSize& newViewportSize);
    };
}



