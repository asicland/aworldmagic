#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicEndpointIdentity.h>
#include <UI/SchematicEditor/SchematicWirePresentationState.h>



namespace AL_UI
{
    class SchematicPortItem;

    class SchematicWireItem : public QGraphicsPathItem
    {
    public:
        struct PaintAuditSnapshot
        {
            int paintCount = 0;
            int lastPaintSeq = 0;
            bool paintPathNonEmpty = false;
            bool boundingRectNonEmpty = false;
            bool shapeNonEmpty = false;
            QRectF sceneBoundingRect;
            int penAlpha = -1;
            qreal penWidth = -1.0;
            qreal opacity = -1.0;
            qreal zValue = 0.0;
            int cacheMode = -1;
        };

        SchematicWireItem(const QString& connectionId,
            const SchematicEndpointIdentity& sourceEndpoint,
            const SchematicEndpointIdentity& targetEndpoint,
            const QPointF& sourcePoint,
            const QPointF& targetPoint,
            QGraphicsItem* parent = nullptr);

        QString connectionId() const;
        SchematicEndpointIdentity sourceEndpoint() const;
        SchematicEndpointIdentity targetEndpoint() const;
        bool isPreviewWire() const;
        void setAuthoritySelected(bool selected);
        bool isAuthoritySelected() const;
        void setPresentationVisible(bool visible);
        bool isPresentationVisible() const;
        void setPresentationHighlighted(bool highlighted);
        void setClockHighlighted(bool highlighted);
        void setResetHighlighted(bool highlighted);
        void setRelatedHighlighted(bool highlighted);
        void clearPresentationHighlight();
        bool isPresentationHighlighted() const;
        bool isClockHighlighted() const;
        bool isResetHighlighted() const;
        bool isRelatedHighlighted() const;
        void setHiddenRevealPreviewDotted(bool enabled);
        bool isHiddenRevealPreviewDotted() const;
        void setHiddenRevealSelectedSolid(bool enabled);
        bool isHiddenRevealSelectedSolid() const;
        void clearHiddenRevealPresentation();
        void setToolModeWireSelectionAllowed(bool allowed);
        bool isToolModeWireSelectionAllowed() const;
        void setPreviewMode(bool previewMode);
        bool hasAttachedPorts() const;
        void attachPorts(SchematicPortItem* sourcePort, SchematicPortItem* targetPort);
        void setPreviewTargetPoint(const QPointF& scenePoint);
        void setPreviewTargetPort(SchematicPortItem* targetPort);
        void clearPreviewTargetPort();
        void setPreviewRouteHintPort(SchematicPortItem* targetPort);
        void clearPreviewRouteHintPort(const QString& reason = QString());
        SchematicPortItem* previewRouteHintPort() const;
        void updateFromPorts();
        void setEndpointPoints(const QPointF& sourcePoint, const QPointF& targetPoint);
        void setRouteLane(int laneIndex);
        int routeLane() const;
        qreal laneOffset() const;
        QString routeKind() const;
        QPointF sourceAnchorScenePos() const;
        QPointF targetAnchorScenePos() const;
        QVector<QPointF> previewPathPoints() const;
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);

        static PaintAuditSnapshot paintAuditSnapshot(const QString& connectionId);
        static QStringList paintAuditObservedConnectionIds();
        static int paintAuditObservedCountTotal();
        static void resetPaintAudit();

        QPainterPath shape() const override;
        void paint(QPainter* painter,
            const QStyleOptionGraphicsItem* option,
            QWidget* widget = nullptr) override;

    protected:
        QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;
        void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
        void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

    private:
        QPen normalFinalPen() const;
        QPen selectedFinalPen() const;
        QPen previewPen() const;
        QPen effectivePen() const;
        void applyInteractionPolicy();
        //void logStyleApplied(const QString& state) const;
        QPointF sourceProjectionPoint() const;
        QPointF targetProjectionPoint() const;
        qreal sourceStubDirection(const QPointF& sourcePoint, const QPointF& targetPoint) const;
        qreal targetStubDirection(const QPointF& sourcePoint, const QPointF& targetPoint) const;
        qreal routeChannelX(const QPointF& sourceStub, const QPointF& targetStub) const;
        QVector<QPointF> normalizeOrthogonalRoutePoints(const QVector<QPointF>& points,
            int* removedDuplicate,
            int* removedCollinear,
            bool* hairpinMitigated) const;
        QPainterPath buildRoundedOrthogonalPath(const QVector<QPointF>& points,
            qreal radius,
            int* cornerCount,
            int* roundedCornerCount) const;
        void updatePath();

    private:
        QString connectionId_;
        SchematicEndpointIdentity sourceEndpoint_;
        SchematicEndpointIdentity targetEndpoint_;
        SchematicPortItem* sourcePort_;
        SchematicPortItem* targetPort_;
        SchematicPortItem* previewTargetPort_;
        SchematicPortItem* previewRouteHintPort_;
        QString previewRouteHintClearReason_;
        QPointF sourcePoint_;
        QPointF targetPoint_;
        bool previewMode_;
        bool authoritySelected_;
        bool hiddenRevealPreviewDotted_;
        bool hiddenRevealSelectedSolid_;
        bool toolModeWireSelectionAllowed_;
        int routeLane_;
        qreal laneOffset_;
        QString lastRouteKind_;
        QVector<QPointF> lastPreviewPathPoints_;
        SchematicWirePresentationState presentationState_;
        SchematicDesignDiagramColorProfile colorProfile_;
        mutable bool lastLoggedSelected_;
    };
}



