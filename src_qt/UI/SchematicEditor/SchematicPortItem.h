#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>



class QGraphicsSceneHoverEvent;
class QStyleOptionGraphicsItem;



namespace AL_UI
{
    class SchematicEndpointIdentity;

    class SchematicPortItem : public QGraphicsItem
    {
    public:
        enum Side
        {
            SideLeft,
            SideRight
        };

        enum VisualMode
        {
            ModeMaster,
            ModeSlave,
            ModeSystem
        };

        enum VisualDirection
        {
            DirectionIn,
            DirectionOut,
            DirectionInOut
        };

        enum PreviewState
        {
            NoPreview,
            PreviewSource,
            PreviewCandidateCompatible,
            PreviewCandidateIncompatible,
            PreviewCandidateSelf,
            PreviewCandidateInvalid
        };

        explicit SchematicPortItem(const QString& label,
            Side side,
            int visualIndex,
            VisualMode mode = ModeSystem,
            VisualDirection direction = DirectionInOut,
            bool reverseOrientation = false,
            QGraphicsItem* parent = nullptr);

        QRectF boundingRect() const override;
        void paint(QPainter* painter,
            const QStyleOptionGraphicsItem* option,
            QWidget* widget = nullptr) override;

        QString fullLabel() const;
        QString elidedLabel() const;
        Side side() const;
        int visualIndex() const;
        qreal preferredLabelWidth() const;
        qreal preferredRowHeight() const;
        qreal preferredTotalWidth() const;

        VisualMode visualMode() const;
        VisualDirection visualDirection() const;
        VisualDirection effectiveDisplayDirection() const;
        bool reverseOrientation() const;
        void setReverseOrientation(bool reverse);

        void setCanonicalIdentity(const QString& componentInstanceId,
            const QString& connectorId,
            const QString& interfacePath);
        QString componentInstanceId() const;
        QString connectorId() const;
        QString interfacePath() const;
        SchematicEndpointIdentity endpointIdentity() const;
        void setPreviewState(PreviewState state);
        void clearPreviewState();
        PreviewState previewState() const;
        void setPreviewDimmed(bool dimmed);
        bool isPreviewDimmed() const;
        void setAbnormalVisualState(bool enabled, const QString& errorCode = QString());
        void clearAbnormalVisualState();
        bool hasAbnormalVisualState() const;
        QString abnormalVisualErrorCode() const;
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);

        void setAvailableLabelWidth(qreal width);
        void setVisualOrigin(const QPointF& origin);
        QPointF visualOrigin() const;
        QPointF anchorScenePos() const;

    protected:
        void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
        void hoverMoveEvent(QGraphicsSceneHoverEvent* event) override;
        void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

    private:
        QRectF recomputeBoundingRect() const;
        QString buildMiddleElidedText(qreal width) const;
        QRectF anchorRect() const;
        QRectF labelRect() const;

        QColor fillColorForMode() const;
        QColor outlineColorForMode() const;
        QColor fillColorForPreview() const;
        QColor outlineColorForPreview() const;
        VisualDirection effectiveDirection() const;
        QPainterPath anchorShapePath() const;

    private:
        QString label_;
        QString cachedElidedLabel_;
        Side side_;
        int visualIndex_;
        VisualMode mode_;
        VisualDirection direction_;
        bool reverseOrientation_;
        QFont font_;
        qreal rowHeight_;
        qreal anchorWidth_;
        qreal anchorHeight_;
        qreal gap_;
        qreal availableLabelWidth_;
        QPointF visualOrigin_;
        bool hovered_;
        PreviewState previewState_;
        bool previewDimmed_;
        bool abnormalVisualState_;
        QString abnormalVisualErrorCode_;
        SchematicDesignDiagramColorProfile colorProfile_;
    };
}



