#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicWireItem.h>

#include <UI/SchematicEditor/SchematicEditorScene.h>
#include <UI/SchematicEditor/SchematicIdentityRole.h>
#include <UI/SchematicEditor/SchematicPortItem.h>



namespace AL_UI
{
    namespace
    {
        enum class WireRoutePhase
        {
            FreePreview,
            HintPreview,
            MagnetPreview,
            FinalAttached
        };

        enum class WireRouteSide
        {
            Unknown,
            Left,
            Right
        };

        const qreal kPreviewWireHitWidth = 6.0;
        const qreal kFinalWireHitWidth = 12.0;
        const qreal kMinimumExitStubLength = 24.0;
        const qreal kDefaultCornerRadius = 14.0;
        const qreal kMinimumCornerRadius = 2.0;
        const qreal kNearZeroSegmentLength = 1.0;
        const qreal kExteriorChannelMargin = 32.0;
        const qreal kCloseDistanceRouteThreshold = 72.0;

        const int kPhase8ERouteDiagnosticSampleLimit = 10;
        const int kPhase8ERouteDiagnosticSummaryInterval = 100;

        QHash<QString, SchematicWireItem::PaintAuditSnapshot>& awmWirePaintAuditRegistry()
        {
            static QHash<QString, SchematicWireItem::PaintAuditSnapshot> registry;

            return registry;
        }

        int& awmWirePaintAuditSequence()
        {
            static int sequence = 0;

            return sequence;
        }

        struct Phase8ERouteDiagnosticRollup
        {
            int totalRouteUpdated = 0;
            int closeDistanceRouteCount = 0;
            int bodyIntersectionDetourCount = 0;
            int sameSideRouteCount = 0;
            int mixedSideRouteCount = 0;
            int sampleCount = 0;
        };

        Phase8ERouteDiagnosticRollup& phase8ERouteDiagnosticRollup()
        {
            static Phase8ERouteDiagnosticRollup rollup;

            return rollup;
        }

        bool awmPointsNear(const QPointF& a, const QPointF& b, qreal tolerance = kNearZeroSegmentLength)
        {
            return qAbs(a.x() - b.x()) <= tolerance && qAbs(a.y() - b.y()) <= tolerance;
        }

        qreal awmManhattanDistance(const QPointF& a, const QPointF& b)
        {
            return qAbs(a.x() - b.x()) + qAbs(a.y() - b.y());
        }

        bool awmSameHorizontal(const QPointF& a, const QPointF& b)
        {
            return qAbs(a.y() - b.y()) <= kNearZeroSegmentLength;
        }

        bool awmSameVertical(const QPointF& a, const QPointF& b)
        {
            return qAbs(a.x() - b.x()) <= kNearZeroSegmentLength;
        }

        bool awmBetween(qreal value, qreal a, qreal b)
        {
            return value >= qMin(a, b) - kNearZeroSegmentLength && value <= qMax(a, b) + kNearZeroSegmentLength;
        }

        QPointF awmPointToward(const QPointF& from, const QPointF& to, qreal distance)
        {
            const qreal dx = to.x() - from.x();
            const qreal dy = to.y() - from.y();
            const qreal length = awmManhattanDistance(from, to);

            if (length <= kNearZeroSegmentLength)
            {
                return from;
            }

            const qreal step = qMin(distance, length);

            if (qAbs(dx) >= qAbs(dy))
            {
                return QPointF(from.x() + (dx > 0.0 ? step : -step), from.y());
            }

            return QPointF(from.x(), from.y() + (dy > 0.0 ? step : -step));
        }

        QRectF awmComponentSceneRectForPort(const SchematicPortItem* port)
        {
            if (port == nullptr || port->parentItem() == nullptr)
            {
                return QRectF();
            }

            QGraphicsItem* parent = port->parentItem();

            return parent->mapRectToScene(parent->boundingRect());
        }

        bool awmUsableSceneRect(const QRectF& rect)
        {
            return rect.isValid() && rect.width() > kNearZeroSegmentLength && rect.height() > kNearZeroSegmentLength;
        }

        QRectF awmRouteBodyTestRect(const QRectF& rect)
        {
            if (!awmUsableSceneRect(rect))
            {
                return QRectF();
            }

            const qreal inset = 3.0;

            QRectF body = rect.adjusted(inset, inset, -inset, -inset);

            return awmUsableSceneRect(body) ? body : rect;
        }

        bool awmOrthogonalSegmentIntersectsRectBody(const QPointF& a, const QPointF& b, const QRectF& rect)
        {
            const QRectF body = awmRouteBodyTestRect(rect);

            if (!awmUsableSceneRect(body))
            {
                return false;
            }

            if (awmSameHorizontal(a, b))
            {
                if (a.y() <= body.top() || a.y() >= body.bottom())
                {
                    return false;
                }

                return qMax(qMin(a.x(), b.x()), body.left()) < qMin(qMax(a.x(), b.x()), body.right());
            }

            if (awmSameVertical(a, b))
            {
                if (a.x() <= body.left() || a.x() >= body.right())
                {
                    return false;
                }

                return qMax(qMin(a.y(), b.y()), body.top()) < qMin(qMax(a.y(), b.y()), body.bottom());
            }

            return false;
        }

        bool awmRouteIntersectsBlockBody(const QVector<QPointF>& routePoints, const QRectF& sourceRect, const QRectF& targetRect)
        {
            if (routePoints.size() < 2)
            {
                return false;
            }

            for (int index = 1; index < routePoints.size(); ++index)
            {
                const QPointF a = routePoints.at(index - 1);
                const QPointF b = routePoints.at(index);

                const bool sourceEscapeSegment = index == 1;
                const bool targetEntrySegment = index == routePoints.size() - 1;

                const bool crossesSourceBody = !sourceEscapeSegment && awmOrthogonalSegmentIntersectsRectBody(a, b, sourceRect);
                const bool crossesTargetBody = !targetEntrySegment && awmOrthogonalSegmentIntersectsRectBody(a, b, targetRect);

                if (crossesSourceBody || crossesTargetBody)
                {
                    return true;
                }
            }

            return false;
        }

        qreal awmRectGap(const QRectF& a, const QRectF& b)
        {
            if (!awmUsableSceneRect(a) || !awmUsableSceneRect(b))
            {
                return 0.0;
            }

            const qreal horizontalGap = qMax<qreal>(0.0, qMax(a.left(), b.left()) - qMin(a.right(), b.right()));
            const qreal verticalGap = qMax<qreal>(0.0, qMax(a.top(), b.top()) - qMin(a.bottom(), b.bottom()));

            return horizontalGap + verticalGap;
        }

        QVector<QPointF> awmShortOrthogonalRoute(const QPointF& sourcePoint, const QPointF& targetPoint)
        {
            QVector<QPointF> points;
            points.reserve(4);
            points << sourcePoint;

            if (!awmSameHorizontal(sourcePoint, targetPoint) && !awmSameVertical(sourcePoint, targetPoint))
            {
                const QPointF corner(targetPoint.x(), sourcePoint.y());

                if (!awmPointsNear(sourcePoint, corner) && !awmPointsNear(corner, targetPoint))
                {
                    points << corner;
                }
            }

            points << targetPoint;

            return points;
        }

        QString awmRoutePhaseString(WireRoutePhase phase)
        {
            switch (phase)
            {
            case WireRoutePhase::FinalAttached:
                return QStringLiteral("final");
            case WireRoutePhase::MagnetPreview:
                return QStringLiteral("magnet-preview");
            case WireRoutePhase::HintPreview:
                return QStringLiteral("hint-preview");
            case WireRoutePhase::FreePreview:
            default:
                return QStringLiteral("free-preview");
            }
        }

        QString awmRouteSideString(WireRouteSide side)
        {
            switch (side)
            {
            case WireRouteSide::Left:
                return QStringLiteral("left");
            case WireRouteSide::Right:
                return QStringLiteral("right");
            case WireRouteSide::Unknown:
            default:
                return QStringLiteral("unknown");
            }
        }

        void awmLogPhase8ERouteQualityDiagnostic(
            const QString& connectionId,
            
            int routePointCount,

            const QString& routeDecision,

            bool closeDistanceRoute,
            bool bodyIntersectionDetour,
            bool sameSideRoute,
            bool mixedSideRoute)
        {
            Phase8ERouteDiagnosticRollup& rollup = phase8ERouteDiagnosticRollup();
            ++rollup.totalRouteUpdated;

            if (closeDistanceRoute)
            {
                ++rollup.closeDistanceRouteCount;
            }

            if (bodyIntersectionDetour)
            {
                ++rollup.bodyIntersectionDetourCount;
            }

            if (sameSideRoute)
            {
                ++rollup.sameSideRouteCount;
            }

            if (mixedSideRoute)
            {
                ++rollup.mixedSideRouteCount;
            }

            if (rollup.sampleCount < kPhase8ERouteDiagnosticSampleLimit)
            {
                ++rollup.sampleCount;

                //qInfo() << "PHASE8E_ROUTE_QUALITY_DIAGNOSTIC"
                //        << "connectionId=" << connectionId
                //        << "routePointCount=" << routePointCount
                //        << "routeDecision=" << routeDecision
                //        << "closeDistanceRoute=" << closeDistanceRoute
                //        << "bodyIntersectionDetour=" << bodyIntersectionDetour
                //        << "sameSideRoute=" << sameSideRoute
                //        << "mixedSideRoute=" << mixedSideRoute
                //        << "roundedPath=true"
                //        << "diagnosticSample=true"
                //        << "sampleIndex=" << rollup.sampleCount
                //        << "sampleLimit=" << kPhase8ERouteDiagnosticSampleLimit
                //        << "routePersistence=false"
                //        << "manualRouteEdit=false";
            }

            //if (rollup.totalRouteUpdated == kPhase8ERouteDiagnosticSampleLimit ||
            //    rollup.totalRouteUpdated % kPhase8ERouteDiagnosticSummaryInterval == 0)
            //{
            //    qInfo() << "PHASE8E_ROUTE_QUALITY_SUMMARY"
            //            << "reason=manual-check"
            //            << "totalRouteUpdated=" << rollup.totalRouteUpdated
            //            << "closeDistanceRouteCount=" << rollup.closeDistanceRouteCount
            //            << "bodyIntersectionDetourCount=" << rollup.bodyIntersectionDetourCount
            //            << "sameSideRouteCount=" << rollup.sameSideRouteCount
            //            << "mixedSideRouteCount=" << rollup.mixedSideRouteCount
            //            << "manualRouteEdit=false"
            //            << "routePersistence=false"
            //            << "behaviorChanged=false";
            //}
        }

        WireRouteSide awmVisualRouteSideForPort(const SchematicPortItem* port, const QRectF& componentRect)
        {
            if (port == nullptr)
            {
                return WireRouteSide::Unknown;
            }

            if (awmUsableSceneRect(componentRect))
            {
                return port->anchorScenePos().x() >= componentRect.center().x()
                    ? WireRouteSide::Right
                    : WireRouteSide::Left;
            }

            return port->side() == SchematicPortItem::SideRight
                ? WireRouteSide::Right
                : WireRouteSide::Left;
        }

        qreal awmDirectionForRouteSide(WireRouteSide side, qreal fallbackDirection)
        {
            if (side == WireRouteSide::Right)
            {
                return 1.0;
            }

            if (side == WireRouteSide::Left)
            {
                return -1.0;
            }

            return fallbackDirection;
        }

        QString awmPortDebugLabel(const SchematicPortItem* port)
        {
            if (port == nullptr)
            {
                return QStringLiteral("<none>");
            }

            return port->componentInstanceId() +
                QStringLiteral("/") +
                port->connectorId() +
                QStringLiteral("/") +
                port->interfacePath();
        }
    }

    SchematicWireItem::SchematicWireItem(
        const QString& connectionId,
        const SchematicEndpointIdentity& sourceEndpoint,
        const SchematicEndpointIdentity& targetEndpoint,
        const QPointF& sourcePoint,
        const QPointF& targetPoint,
        QGraphicsItem* parent)
        : QGraphicsPathItem(parent)
        , connectionId_(connectionId)
        , sourceEndpoint_(sourceEndpoint)
        , targetEndpoint_(targetEndpoint)
        , sourcePort_(nullptr)
        , targetPort_(nullptr)
        , previewTargetPort_(nullptr)
        , previewRouteHintPort_(nullptr)
        , previewRouteHintClearReason_(QStringLiteral("none"))
        , sourcePoint_(sourcePoint)
        , targetPoint_(targetPoint)
        , previewMode_(false)
        , authoritySelected_(false)
        , hiddenRevealPreviewDotted_(false)
        , hiddenRevealSelectedSolid_(false)
        , toolModeWireSelectionAllowed_(true)
        , routeLane_(0)
        , laneOffset_(0.0)
        , lastRouteKind_(QStringLiteral("unrouted"))
        , lastPreviewPathPoints_()
        , presentationState_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
        , lastLoggedSelected_(false)
    {
        setBrush(Qt::NoBrush);
        setData(SchematicIdentityRole::ConnectionIdRole, connectionId_);
        
        applyInteractionPolicy();
        
        updatePath();

        //logStyleApplied(QStringLiteral("normal"));

        //qInfo() << "WIRE_HITBOX_CONFIG"
        //        << "connectionId=" << connectionId_
        //        << "finalHitWidth=" << kFinalWireHitWidth
        //        << "previewHitWidth=" << kPreviewWireHitWidth;
    }

    QString SchematicWireItem::connectionId() const
    {
        return connectionId_;
    }

    SchematicEndpointIdentity SchematicWireItem::sourceEndpoint() const
    {
        return sourceEndpoint_;
    }

    SchematicEndpointIdentity SchematicWireItem::targetEndpoint() const
    {
        return targetEndpoint_;
    }

    bool SchematicWireItem::isPreviewWire() const
    {
        return previewMode_;
    }

    void SchematicWireItem::setAuthoritySelected(bool selected)
    {
        if (authoritySelected_ == selected)
        {
            return;
        }

        authoritySelected_ = selected;

        //qInfo() << "WIRE_AUTHORITY_SELECTION_STATE"
        //        << "connectionId=" << connectionId_
        //        << "selected=" << authoritySelected_;

        setZValue((authoritySelected_ || isSelected()) ? -1.0 : -3.0);

        update();
    }

    bool SchematicWireItem::isAuthoritySelected() const
    {
        return authoritySelected_;
    }

    void SchematicWireItem::setPresentationVisible(bool visible)
    {
        if (presentationState_.visible == visible && isVisible() == visible)
        {
            return;
        }

        presentationState_.visible = visible;

        if (visible)
        {
            hiddenRevealPreviewDotted_ = false;
            hiddenRevealSelectedSolid_ = false;
        }

        setVisible(visible || hiddenRevealPreviewDotted_ || hiddenRevealSelectedSolid_);

        applyInteractionPolicy();

        //qInfo() << "WIRE_PRESENTATION_VISIBILITY_CHANGED"
        //        << "connectionId=" << connectionId_
        //        << "visible=" << presentationState_.visible
        //        << "connectionRecordMutation=false"
        //        << "designGraphEdgeMutation=false";
    }

    bool SchematicWireItem::isPresentationVisible() const
    {
        return presentationState_.visible;
    }

    void SchematicWireItem::setPresentationHighlighted(bool highlighted)
    {
        if (presentationState_.highlighted == highlighted)
        {
            return;
        }

        presentationState_.highlighted = highlighted;

        //if (presentationState_.highlighted)
        //{
        //    qInfo() << "PHASE75_SW_FIX7D_PRESENTATION_HIGHLIGHT_SET"
        //            << "connectionId=" << connectionId_
        //            << "presentationHighlighted=true"
        //            << "authoritySelected=" << authoritySelected_
        //            << "qtSelected=" << isSelected()
        //            << "source=SchematicWireItem::setPresentationHighlighted"
        //            << "connectionRecordMutation=false"
        //            << "designGraphEdgeMutation=false"
        //            << "wireRouteMutation=false"
        //            << "wireRoutePersistence=false";
        //}

        update();
    }

    void SchematicWireItem::setClockHighlighted(bool highlighted)
    {
        if (presentationState_.clockHighlighted == highlighted)
        {
            return;
        }

        presentationState_.clockHighlighted = highlighted;

        update();
    }

    void SchematicWireItem::setResetHighlighted(bool highlighted)
    {
        if (presentationState_.resetHighlighted == highlighted)
        {
            return;
        }

        presentationState_.resetHighlighted = highlighted;

        update();
    }

    void SchematicWireItem::setRelatedHighlighted(bool highlighted)
    {
        if (presentationState_.relatedHighlighted == highlighted)
        {
            return;
        }

        presentationState_.relatedHighlighted = highlighted;

        update();
    }

    void SchematicWireItem::clearPresentationHighlight()
    {
        presentationState_.highlighted = false;
        presentationState_.clockHighlighted = false;
        presentationState_.resetHighlighted = false;
        presentationState_.relatedHighlighted = false;

        setPen(effectivePen());
        update();

        if (scene() != nullptr)
        {
            scene()->update(mapRectToScene(boundingRect()));
        }
    }

    bool SchematicWireItem::isPresentationHighlighted() const
    {
        return presentationState_.highlighted ||
            presentationState_.clockHighlighted ||
            presentationState_.resetHighlighted ||
            presentationState_.relatedHighlighted;
    }

    bool SchematicWireItem::isClockHighlighted() const
    {
        return presentationState_.clockHighlighted;
    }

    bool SchematicWireItem::isResetHighlighted() const
    {
        return presentationState_.resetHighlighted;
    }

    bool SchematicWireItem::isRelatedHighlighted() const
    {
        return presentationState_.relatedHighlighted;
    }

    void SchematicWireItem::setHiddenRevealPreviewDotted(bool enabled)
    {
        if (hiddenRevealPreviewDotted_ == enabled && isVisible() == (presentationState_.visible || enabled || hiddenRevealSelectedSolid_))
        {
            return;
        }

        hiddenRevealPreviewDotted_ = enabled;

        if (enabled)
        {
            hiddenRevealSelectedSolid_ = false;
        }

        setVisible(presentationState_.visible || hiddenRevealPreviewDotted_ || hiddenRevealSelectedSolid_);

        applyInteractionPolicy();

        update();
    }

    bool SchematicWireItem::isHiddenRevealPreviewDotted() const
    {
        return hiddenRevealPreviewDotted_;
    }

    void SchematicWireItem::setHiddenRevealSelectedSolid(bool enabled)
    {
        if (hiddenRevealSelectedSolid_ == enabled && isVisible() == (presentationState_.visible || hiddenRevealPreviewDotted_ || enabled))
        {
            return;
        }

        hiddenRevealSelectedSolid_ = enabled;

        if (enabled)
        {
            hiddenRevealPreviewDotted_ = false;
        }

        setVisible(presentationState_.visible || hiddenRevealPreviewDotted_ || hiddenRevealSelectedSolid_);

        applyInteractionPolicy();

        update();
    }

    bool SchematicWireItem::isHiddenRevealSelectedSolid() const
    {
        return hiddenRevealSelectedSolid_;
    }

    void SchematicWireItem::clearHiddenRevealPresentation()
    {
        if (!hiddenRevealPreviewDotted_ && !hiddenRevealSelectedSolid_)
        {
            return;
        }

        hiddenRevealPreviewDotted_ = false;
        hiddenRevealSelectedSolid_ = false;

        setVisible(presentationState_.visible);

        applyInteractionPolicy();

        update();
    }

    void SchematicWireItem::setToolModeWireSelectionAllowed(bool allowed)
    {
        if (toolModeWireSelectionAllowed_ == allowed)
        {
            return;
        }

        toolModeWireSelectionAllowed_ = allowed;

        if (!toolModeWireSelectionAllowed_)
        {
            setSelected(false);
        }

        applyInteractionPolicy();
    }

    bool SchematicWireItem::isToolModeWireSelectionAllowed() const
    {
        return toolModeWireSelectionAllowed_;
    }

    void SchematicWireItem::setPreviewMode(bool previewMode)
    {
        previewMode_ = previewMode;

        applyInteractionPolicy();

        updatePath();

        //logStyleApplied(previewMode_ ? QStringLiteral("preview") : QStringLiteral("normal"));
    }

    bool SchematicWireItem::hasAttachedPorts() const
    {
        return sourcePort_ != nullptr && targetPort_ != nullptr;
    }

    void SchematicWireItem::attachPorts(SchematicPortItem* sourcePort, SchematicPortItem* targetPort)
    {
        sourcePort_ = sourcePort;
        targetPort_ = targetPort;
        previewTargetPort_ = nullptr;

        clearPreviewRouteHintPort(QStringLiteral("final-attach"));

        updateFromPorts();
    }

    void SchematicWireItem::setPreviewTargetPoint(const QPointF& scenePoint)
    {
        previewTargetPort_ = nullptr;
        targetPoint_ = scenePoint;

        updatePath();
    }

    void SchematicWireItem::setPreviewTargetPort(SchematicPortItem* targetPort)
    {
        previewTargetPort_ = targetPort;

        clearPreviewRouteHintPort(QStringLiteral("compatible-target"));

        updatePath();
    }

    void SchematicWireItem::clearPreviewTargetPort()
    {
        previewTargetPort_ = nullptr;

        updatePath();
    }

    void SchematicWireItem::setPreviewRouteHintPort(SchematicPortItem* targetPort)
    {
        if (previewRouteHintPort_ == targetPort)
        {
            return;
        }

        previewRouteHintPort_ = targetPort;
        previewRouteHintClearReason_ = QStringLiteral("none");

        //qInfo() << "WIRE_PREVIEW_ROUTE_HINT_SET"
        //        << "connectionId=" << connectionId_
        //        << "hintPort=" << awmPortDebugLabel(previewRouteHintPort_)
        //        << "reason=incompatible-hover-geometry-only";

        updatePath();
    }

    void SchematicWireItem::clearPreviewRouteHintPort(const QString& reason)
    {
        if (previewRouteHintPort_ == nullptr)
        {
            return;
        }

        previewRouteHintClearReason_ = reason.isEmpty() ? QStringLiteral("clear") : reason;

        //qInfo() << "WIRE_PREVIEW_ROUTE_HINT_CLEAR"
        //        << "connectionId=" << connectionId_
        //        << "reason=" << previewRouteHintClearReason_;

        previewRouteHintPort_ = nullptr;

        updatePath();
    }

    SchematicPortItem* SchematicWireItem::previewRouteHintPort() const
    {
        return previewRouteHintPort_;
    }

    void SchematicWireItem::updateFromPorts()
    {
        if (sourcePort_ != nullptr)
        {
            sourcePoint_ = sourcePort_->anchorScenePos();
        }

        if (targetPort_ != nullptr)
        {
            targetPoint_ = targetPort_->anchorScenePos();
        }
        else if (previewTargetPort_ != nullptr)
        {
            targetPoint_ = previewTargetPort_->anchorScenePos();
        }

        updatePath();
    }

    void SchematicWireItem::setEndpointPoints(const QPointF& sourcePoint, const QPointF& targetPoint)
    {
        sourcePoint_ = sourcePoint;
        targetPoint_ = targetPoint;

        updatePath();
    }

    void SchematicWireItem::setRouteLane(int laneIndex)
    {
        routeLane_ = qMax(0, laneIndex);

        const int centeredLane = (routeLane_ % 7) - 3;

        laneOffset_ = static_cast<qreal>(centeredLane) * 8.0;

        updatePath();

        //qInfo() << "WIRE_ROUTE_LANE_ASSIGNED"
        //        << "connectionId=" << connectionId_
        //        << "laneIndex=" << routeLane_
        //        << "laneOffset=" << laneOffset_;
    }

    int SchematicWireItem::routeLane() const
    {
        return routeLane_;
    }

    qreal SchematicWireItem::laneOffset() const
    {
        return laneOffset_;
    }

    QString SchematicWireItem::routeKind() const
    {
        return lastRouteKind_;
    }

    QPointF SchematicWireItem::sourceAnchorScenePos() const
    {
        return sourcePoint_;
    }

    QPointF SchematicWireItem::targetAnchorScenePos() const
    {
        return targetPoint_;
    }

    QVector<QPointF> SchematicWireItem::previewPathPoints() const
    {
        return lastPreviewPathPoints_;
    }

    SchematicWireItem::PaintAuditSnapshot SchematicWireItem::paintAuditSnapshot(const QString& connectionId)
    {
        return awmWirePaintAuditRegistry().value(connectionId.trimmed());
    }

    QStringList SchematicWireItem::paintAuditObservedConnectionIds()
    {
        QStringList ids = awmWirePaintAuditRegistry().keys();
        ids.sort();

        return ids;
    }

    int SchematicWireItem::paintAuditObservedCountTotal()
    {
        int total = 0;

        const QHash<QString, PaintAuditSnapshot>& registry = awmWirePaintAuditRegistry();

        for (auto it = registry.constBegin(); it != registry.constEnd(); ++it)
        {
            total += it.value().paintCount;
        }

        return total;
    }

    void SchematicWireItem::resetPaintAudit()
    {
        awmWirePaintAuditRegistry().clear();
        awmWirePaintAuditSequence() = 0;
    }

    QPainterPath SchematicWireItem::shape() const
    {
        QPainterPathStroker stroker;
        stroker.setWidth(previewMode_ ? kPreviewWireHitWidth : kFinalWireHitWidth);
        stroker.setCapStyle(Qt::RoundCap);
        stroker.setJoinStyle(Qt::RoundJoin);

        return stroker.createStroke(path());
    }

    void SchematicWireItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        Q_UNUSED(option)
        Q_UNUSED(widget)

        if (painter == nullptr)
        {
            return;
        }

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        if (!previewMode_ && isPresentationHighlighted())
        {
            QColor glowColor(255, 210, 94, 96);

            if (presentationState_.relatedHighlighted)
            {
                glowColor = colorProfile_.wireHighlightOutline;
                glowColor.setAlpha(92);
            }

            if (presentationState_.clockHighlighted)
            {
                glowColor = colorProfile_.wireClockHighlightOutline;
                glowColor.setAlpha(112);
            }

            if (presentationState_.resetHighlighted)
            {
                glowColor = colorProfile_.wireResetHighlightOutline;
                glowColor.setAlpha(104);
            }

            QPen glowPen(glowColor, 6.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            glowPen.setCosmetic(true);

            painter->setPen(glowPen);
            painter->setBrush(Qt::NoBrush);
            painter->drawPath(path());
        }

        const QPen drawPen = effectivePen();

        painter->setPen(drawPen);
        painter->setBrush(Qt::NoBrush);

        if (!connectionId_.trimmed().isEmpty())
        {
            PaintAuditSnapshot& snapshot = awmWirePaintAuditRegistry()[connectionId_.trimmed()];

            ++snapshot.paintCount;

            snapshot.lastPaintSeq = ++awmWirePaintAuditSequence();
            snapshot.paintPathNonEmpty = !path().isEmpty();
            snapshot.boundingRectNonEmpty = !boundingRect().isEmpty();
            snapshot.shapeNonEmpty = !shape().isEmpty();
            snapshot.sceneBoundingRect = sceneBoundingRect();
            snapshot.penAlpha = drawPen.color().alpha();
            snapshot.penWidth = drawPen.widthF() > 0.0 ? drawPen.widthF() : static_cast<qreal>(drawPen.width());
            snapshot.opacity = effectiveOpacity();
            snapshot.zValue = zValue();
            snapshot.cacheMode = static_cast<int>(cacheMode());
        }

        painter->drawPath(path());
        painter->restore();
    }

    QVariant SchematicWireItem::itemChange(GraphicsItemChange change, const QVariant& value)
    {
        if (!previewMode_ && change == QGraphicsItem::ItemSelectedHasChanged)
        {
            const bool selected = value.toBool() || authoritySelected_;

            if (lastLoggedSelected_ != selected)
            {
                //qInfo() << "WIRE_SELECTION_STATE"
                //        << "connectionId=" << connectionId_
                //        << "selected=" << selected;

                //qInfo() << "WIRE_VISUAL_STATE_CHANGED"
                //        << "connectionId=" << connectionId_
                //        << "state=" << (selected ? QStringLiteral("selected")
                //                                  : QStringLiteral("normal"));

                //logStyleApplied(selected ? QStringLiteral("selected") : QStringLiteral("normal"));

                lastLoggedSelected_ = selected;
            }

            setZValue(selected ? -1.0 : -3.0);

            update();

            //qInfo() << "PHASE75_SW_FIX7D_WIRE_ITEM_SELECTION_CHANGED"
            //        << "connectionId=" << connectionId_
            //        << "qtSelectedAfter=" << value.toBool()
            //        << "authoritySelected=" << authoritySelected_
            //        << "presentationHighlighted=" << isPresentationHighlighted()
            //        << "toolModeWireSelectionAllowed=" << toolModeWireSelectionAllowed_
            //        << "source=itemChange_ItemSelectedHasChanged"
            //        << "connectionRecordMutation=false"
            //        << "designGraphEdgeMutation=false"
            //        << "wireRouteMutation=false"
            //        << "wireRoutePersistence=false";
        }

        return QGraphicsPathItem::itemChange(change, value);
    }

    void SchematicWireItem::mousePressEvent(QGraphicsSceneMouseEvent* event)
    {
        SchematicEditorScene* editorScene = dynamic_cast<SchematicEditorScene*>(scene());

        const bool selectBusInterfaceGuardActive =
            editorScene != nullptr &&
            editorScene->shouldSuppressWireItemQtSelectionForSelectBusInterfaceClick(connectionId_);

        const bool calledBaseMousePress = toolModeWireSelectionAllowed_ && !selectBusInterfaceGuardActive;

        //qInfo() << "WIRE_MOUSE_PRESS"
        //        << "connectionId=" << connectionId_
        //        << "preview=" << previewMode_
        //        << "selectedBefore=" << isSelected()
        //        << "scenePos=" << (event != nullptr ? event->scenePos() : QPointF());

        //qInfo() << "PHASE75_SW_FIX7D_WIRE_ITEM_MOUSE_PRESS"
        //        << "toolMode=" << (toolModeWireSelectionAllowed_ ? QStringLiteral("Select") : QStringLiteral("ToggleWire"))
        //        << "connectionId=" << connectionId_
        //        << "qtSelectedBefore=" << isSelected()
        //        << "authoritySelected=" << authoritySelected_
        //        << "presentationHighlighted=" << isPresentationHighlighted()
        //        << "toolModeWireSelectionAllowed=" << toolModeWireSelectionAllowed_
        //        << "eventAcceptedBefore=" << (event != nullptr && event->isAccepted())
        //        << "button=" << (event != nullptr ? static_cast<int>(event->button()) : -1)
        //        << "source=SchematicWireItem::mousePressEvent"
        //        << "connectionRecordMutation=false"
        //        << "designGraphEdgeMutation=false"
        //        << "wireRouteMutation=false"
        //        << "wireRoutePersistence=false"
        //        << "calledBaseMousePress=" << calledBaseMousePress;

        if (selectBusInterfaceGuardActive)
        {
            const bool qtSelectedBefore = isSelected();

            const bool connectionIdInGuardSet =
                editorScene != nullptr &&
                editorScene->isSelectBusInterfaceWireItemGuardConnection(connectionId_);

            setSelected(false);

            //qInfo() << "PHASE75_SW_SELECT_BUSINTERFACE_WIRE_ITEM_QT_SELECTION_SUPPRESSED"
            //        << "toolMode=Select"
            //        << "connectionId=" << connectionId_
            //        << "guardActive=true"
            //        << "connectionIdInGuardSet=" << connectionIdInGuardSet
            //        << "qtSelectedBefore=" << qtSelectedBefore
            //        << "qtSelectedAfter=" << isSelected()
            //        << "calledBaseMousePress=false"
            //        << "eventHandlingPolicy=ignore_preserve_scene_handling"
            //        << "suppressionReason=select_businterface_click_cycle"
            //        << "connectionRecordMutation=false"
            //        << "designGraphEdgeMutation=false"
            //        << "wireRouteMutation=false"
            //        << "wireRoutePersistence=false";

            if (event != nullptr)
            {
                event->ignore();
            }

            return;
        }

        if (!toolModeWireSelectionAllowed_)
        {
            setSelected(false);

            //qInfo() << "PHASE75_SW_WIRE_ITEM_QT_SELECTION_BLOCKED_IN_W_MODE"
            //        << "connectionId=" << connectionId_
            //        << "toolMode=ToggleWire"
            //        << "itemMouseEvent=mousePress"
            //        << "qtSelectionAllowed=false"
            //        << "sceneVisibilityHandlingPreserved=true"
            //        << "connectionRecordMutation=false"
            //        << "designGraphEdgeMutation=false"
            //        << "wireRouteMutation=false"
            //        << "wireRoutePersistence=false";

            if (event != nullptr)
            {
                event->ignore();
            }

            return;
        }

        //qInfo() << "PHASE75_SW_SELECT_DIRECT_WIRE_ITEM_QT_SELECTION_ALLOWED"
        //        << "toolMode=Select"
        //        << "connectionId=" << connectionId_
        //        << "guardActive=false"
        //        << "calledBaseMousePress=true"
        //        << "qtSelectionAllowed=true"
        //        << "actualWireClick=true"
        //        << "connectionRecordMutation=false"
        //        << "designGraphEdgeMutation=false"
        //        << "wireRouteMutation=false"
        //        << "wireRoutePersistence=false";

        QGraphicsPathItem::mousePressEvent(event);
    }

    void SchematicWireItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        const bool qtSelectedBefore = isSelected();

        //qInfo() << "WIRE_MOUSE_RELEASE"
        //        << "connectionId=" << connectionId_
        //        << "preview=" << previewMode_
        //        << "selectedAfter=" << isSelected()
        //        << "scenePos=" << (event != nullptr ? event->scenePos() : QPointF());

        //qInfo() << "PHASE75_SW_FIX7D_WIRE_ITEM_MOUSE_RELEASE"
        //        << "toolMode=" << (toolModeWireSelectionAllowed_ ? QStringLiteral("Select") : QStringLiteral("ToggleWire"))
        //        << "connectionId=" << connectionId_
        //        << "qtSelectedBefore=" << qtSelectedBefore
        //        << "authoritySelected=" << authoritySelected_
        //        << "presentationHighlighted=" << isPresentationHighlighted()
        //        << "toolModeWireSelectionAllowed=" << toolModeWireSelectionAllowed_
        //        << "eventAcceptedBefore=" << (event != nullptr && event->isAccepted())
        //        << "button=" << (event != nullptr ? static_cast<int>(event->button()) : -1)
        //        << "source=SchematicWireItem::mouseReleaseEvent"
        //        << "connectionRecordMutation=false"
        //        << "designGraphEdgeMutation=false"
        //        << "wireRouteMutation=false"
        //        << "wireRoutePersistence=false";

        if (!toolModeWireSelectionAllowed_)
        {
            setSelected(false);

            if (event != nullptr)
            {
                event->ignore();
            }

            return;
        }

        QGraphicsPathItem::mouseReleaseEvent(event);

        //qInfo() << "PHASE75_SW_FIX7D_WIRE_ITEM_MOUSE_RELEASE_AFTER_BASE"
        //        << "connectionId=" << connectionId_
        //        << "qtSelectedBefore=" << qtSelectedBefore
        //        << "qtSelectedAfter=" << isSelected()
        //        << "eventAcceptedAfter=" << (event != nullptr && event->isAccepted());
    }

    QPen SchematicWireItem::normalFinalPen() const
    {
        QPen pen(colorProfile_.wireOutline, 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        pen.setCosmetic(true);

        return pen;
    }

    QPen SchematicWireItem::selectedFinalPen() const
    {
        QPen pen(colorProfile_.wireHighlightOutline, 2.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        pen.setCosmetic(true);

        return pen;
    }

    QPen SchematicWireItem::previewPen() const
    {
        QPen pen(QColor(126, 203, 255, 190), 1.5, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin);
        pen.setCosmetic(true);

        return pen;
    }

    QPen SchematicWireItem::effectivePen() const
    {
        if (previewMode_)
        {
            return previewPen();
        }

        if (presentationState_.clockHighlighted)
        {
            QPen pen(colorProfile_.wireClockHighlightOutline, 3.1, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setCosmetic(true);

            return pen;
        }

        if (presentationState_.resetHighlighted)
        {
            QPen pen(colorProfile_.wireResetHighlightOutline, 3.1, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setCosmetic(true);

            return pen;
        }

        if (presentationState_.relatedHighlighted)
        {
            QPen pen(colorProfile_.wireHighlightOutline, 3.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setCosmetic(true);

            return pen;
        }

        if (presentationState_.highlighted)
        {
            QPen pen(colorProfile_.wireHighlightOutline, 2.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setCosmetic(true);

            return pen;
        }

        if (hiddenRevealSelectedSolid_)
        {
            QPen pen(QColor(184, 124, 255), 3.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setCosmetic(true);

            return pen;
        }

        if (hiddenRevealPreviewDotted_)
        {
            QPen pen(QColor(150, 150, 150, 210), 2.0, Qt::CustomDashLine, Qt::RoundCap, Qt::RoundJoin);
            pen.setDashPattern(QVector<qreal>() << 2.0 << 2.0);
            pen.setCosmetic(true);

            return pen;
        }

        return (isSelected() || authoritySelected_) ? selectedFinalPen() : normalFinalPen();
    }

    void SchematicWireItem::setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;

        setPen(effectivePen());

        update();
    }

    void SchematicWireItem::applyInteractionPolicy()
    {
        setPen(effectivePen());

        if (previewMode_)
        {
            setZValue(-2.0);
            setFlag(QGraphicsItem::ItemIsSelectable, false);
            setAcceptedMouseButtons(Qt::NoButton);
            setSelected(false);

            return;
        }

        setZValue((isSelected() || hiddenRevealPreviewDotted_ || hiddenRevealSelectedSolid_) ? -1.0 : -3.0);
        setFlag(QGraphicsItem::ItemIsSelectable, toolModeWireSelectionAllowed_);
        setAcceptedMouseButtons(Qt::LeftButton);

        if (!toolModeWireSelectionAllowed_)
        {
            setSelected(false);
        }
    }

    //void SchematicWireItem::logStyleApplied(const QString& state) const
    //{
    //    qInfo() << "WIRE_STYLE_APPLIED"
    //            << "connectionId=" << connectionId_
    //            << "role=" << (previewMode_ ? QStringLiteral("preview") : QStringLiteral("final"))
    //            << "state=" << state;
    //}

    QPointF SchematicWireItem::sourceProjectionPoint() const
    {
        if (sourcePort_ != nullptr)
        {
            return sourcePort_->anchorScenePos();
        }

        return sourcePoint_;
    }

    QPointF SchematicWireItem::targetProjectionPoint() const
    {
        if (targetPort_ != nullptr)
        {
            return targetPort_->anchorScenePos();
        }

        if (previewTargetPort_ != nullptr)
        {
            return previewTargetPort_->anchorScenePos();
        }

        return targetPoint_;
    }

    qreal SchematicWireItem::sourceStubDirection(const QPointF& sourcePoint, const QPointF& targetPoint) const
    {
        if (sourcePort_ != nullptr)
        {
            return sourcePort_->side() == SchematicPortItem::SideLeft ? -1.0 : 1.0;
        }

        return targetPoint.x() >= sourcePoint.x() ? 1.0 : -1.0;
    }

    qreal SchematicWireItem::targetStubDirection(const QPointF& sourcePoint, const QPointF& targetPoint) const
    {
        SchematicPortItem* effectiveTarget = targetPort_ != nullptr ? targetPort_ : previewTargetPort_;

        if (effectiveTarget != nullptr)
        {
            return effectiveTarget->side() == SchematicPortItem::SideLeft ? -1.0 : 1.0;
        }

        return targetPoint.x() >= sourcePoint.x() ? -1.0 : 1.0;
    }

    qreal SchematicWireItem::routeChannelX(const QPointF& sourceStub, const QPointF& targetStub) const
    {
        const bool bothRight =
            sourceStubDirection(sourcePoint_, targetPoint_) > 0.0 &&
            targetStubDirection(sourcePoint_, targetPoint_) > 0.0;

        const bool bothLeft =
            sourceStubDirection(sourcePoint_, targetPoint_) < 0.0 &&
            targetStubDirection(sourcePoint_, targetPoint_) < 0.0;

        const qreal outsideMargin = 42.0 + qAbs(laneOffset_);

        if (bothRight)
        {
            return qMax(sourceStub.x(), targetStub.x()) + outsideMargin;
        }

        if (bothLeft)
        {
            return qMin(sourceStub.x(), targetStub.x()) - outsideMargin;
        }

        return ((sourceStub.x() + targetStub.x()) * 0.5) + laneOffset_;
    }

    QVector<QPointF> SchematicWireItem::normalizeOrthogonalRoutePoints(
        const QVector<QPointF>& points,
        int* removedDuplicate,
        int* removedCollinear,
        bool* hairpinMitigated) const
    {
        if (removedDuplicate != nullptr)
        {
            *removedDuplicate = 0;
        }

        if (removedCollinear != nullptr)
        {
            *removedCollinear = 0;
        }

        if (hairpinMitigated != nullptr)
        {
            *hairpinMitigated = false;
        }

        QVector<QPointF> filtered;
        filtered.reserve(points.size());

        for (const QPointF& point : points)
        {
            if (!filtered.isEmpty() && awmPointsNear(filtered.last(), point))
            {
                if (removedDuplicate != nullptr)
                {
                    ++(*removedDuplicate);
                }

                continue;
            }

            filtered.append(point);
        }

        if (filtered.size() < 3)
        {
            return filtered;
        }

        QVector<QPointF> normalized = filtered;

        bool changed = true;

        while (changed && normalized.size() >= 3)
        {
            changed = false;

            for (int i = 1; i < normalized.size() - 1; ++i)
            {
                const QPointF previous = normalized.at(i - 1);
                const QPointF current = normalized.at(i);
                const QPointF next = normalized.at(i + 1);

                const bool sameHorizontal = awmSameHorizontal(previous, current) && awmSameHorizontal(current, next);
                const bool sameVertical = awmSameVertical(previous, current) && awmSameVertical(current, next);

                if (!sameHorizontal && !sameVertical)
                {
                    continue;
                }

                const bool currentBetween =
                    sameHorizontal
                    ? awmBetween(current.x(), previous.x(), next.x())
                    : awmBetween(current.y(), previous.y(), next.y());

                const qreal previousLength = awmManhattanDistance(previous, current);
                const qreal nextLength = awmManhattanDistance(current, next);

                const bool tinyBacktrack = !currentBetween && qMin(previousLength, nextLength) < kMinimumExitStubLength;

                if (currentBetween || tinyBacktrack)
                {
                    if (tinyBacktrack && hairpinMitigated != nullptr)
                    {
                        *hairpinMitigated = true;
                    }

                    if (removedCollinear != nullptr)
                    {
                        ++(*removedCollinear);
                    }

                    normalized.removeAt(i);

                    changed = true;

                    break;
                }
            }
        }

        return normalized;
    }

    QPainterPath SchematicWireItem::buildRoundedOrthogonalPath(
        const QVector<QPointF>& points,
        qreal radius,
        int* cornerCount,
        int* roundedCornerCount) const
    {
        if (cornerCount != nullptr)
        {
            *cornerCount = 0;
        }

        if (roundedCornerCount != nullptr)
        {
            *roundedCornerCount = 0;
        }

        QPainterPath roundedPath;

        if (points.isEmpty())
        {
            return roundedPath;
        }

        roundedPath.moveTo(points.first());

        if (points.size() == 1)
        {
            return roundedPath;
        }

        for (int i = 1; i < points.size() - 1; ++i)
        {
            const QPointF previous = points.at(i - 1);
            const QPointF corner = points.at(i);
            const QPointF next = points.at(i + 1);

            const bool collinear =
                (awmSameHorizontal(previous, corner) && awmSameHorizontal(corner, next)) ||
                (awmSameVertical(previous, corner) && awmSameVertical(corner, next));

            if (collinear)
            {
                roundedPath.lineTo(corner);

                continue;
            }

            if (cornerCount != nullptr)
            {
                ++(*cornerCount);
            }

            const qreal previousLength = awmManhattanDistance(previous, corner);
            const qreal nextLength = awmManhattanDistance(corner, next);

            const qreal effectiveRadius = qMin(radius, qMin(previousLength * 0.5, nextLength * 0.5));

            if (effectiveRadius < kMinimumCornerRadius)
            {
                roundedPath.lineTo(corner);

                continue;
            }

            const QPointF beforeCorner = awmPointToward(corner, previous, effectiveRadius);
            const QPointF afterCorner = awmPointToward(corner, next, effectiveRadius);

            roundedPath.lineTo(beforeCorner);
            roundedPath.quadTo(corner, afterCorner);

            if (roundedCornerCount != nullptr)
            {
                ++(*roundedCornerCount);
            }
        }

        roundedPath.lineTo(points.last());

        return roundedPath;
    }

    void SchematicWireItem::updatePath()
    {
        const QPointF sourcePoint = sourceProjectionPoint();
        const QPointF targetPoint = targetProjectionPoint();

        sourcePoint_ = sourcePoint;
        targetPoint_ = targetPoint;

        SchematicPortItem* effectiveSourcePort = sourcePort_;
        SchematicPortItem* effectiveTargetPort =
            targetPort_ != nullptr
                ? targetPort_
                : (previewTargetPort_ != nullptr
                    ? previewTargetPort_
                    : previewRouteHintPort_);

        const QString routeGeometryTargetSource =
            targetPort_ != nullptr
                ? QStringLiteral("targetPort")
                : (previewTargetPort_ != nullptr
                       ? QStringLiteral("previewTargetPort")
                       : (previewRouteHintPort_ != nullptr
                              ? QStringLiteral("previewRouteHintPort")
                              : (targetPoint_.isNull()
                                  ? QStringLiteral("none")
                                  : QStringLiteral("mousePoint"))));

        const WireRoutePhase routePhase =
            (sourcePort_ != nullptr && targetPort_ != nullptr)
                ? WireRoutePhase::FinalAttached
                : ((sourcePort_ != nullptr && previewTargetPort_ != nullptr)
                       ? WireRoutePhase::MagnetPreview
                       : ((sourcePort_ != nullptr && previewRouteHintPort_ != nullptr)
                              ? WireRoutePhase::HintPreview
                              : WireRoutePhase::FreePreview));

        const QRectF sourceRect = awmComponentSceneRectForPort(effectiveSourcePort);
        const QRectF targetRect = awmComponentSceneRectForPort(effectiveTargetPort);

        const WireRouteSide sourceSide = awmVisualRouteSideForPort(effectiveSourcePort, sourceRect);
        const WireRouteSide targetSide = awmVisualRouteSideForPort(effectiveTargetPort, targetRect);

        const qreal sourceDirection = awmDirectionForRouteSide(sourceSide, sourceStubDirection(sourcePoint, targetPoint));
        const qreal targetDirection = awmDirectionForRouteSide(targetSide, targetStubDirection(sourcePoint, targetPoint));

        const qreal stubLength = qMax(kMinimumExitStubLength, 32.0 + qAbs(laneOffset_) * 0.25);

        const QPointF sourceStub(sourcePoint.x() + sourceDirection * stubLength, sourcePoint.y());
        const QPointF targetStub(targetPoint.x() + targetDirection * stubLength, targetPoint.y());

        const qreal channelX = routeChannelX(sourceStub, targetStub);

        const bool sameSide = sourceSide != WireRouteSide::Unknown && sourceSide == targetSide;

        const bool hasExteriorRects = awmUsableSceneRect(sourceRect) && awmUsableSceneRect(targetRect);

        const qreal compactDetourMargin = qMax<qreal>(18.0, kExteriorChannelMargin * 0.625);

        const bool verticallySeparated =
            hasExteriorRects &&
            (sourceRect.bottom() + compactDetourMargin < targetRect.top() ||
             targetRect.bottom() + compactDetourMargin < sourceRect.top());

        QVector<QPointF> directRoutePoints;
        directRoutePoints.reserve(6);
        
        directRoutePoints
            << sourcePoint
            << sourceStub
            << QPointF(channelX, sourceStub.y())
            << QPointF(channelX, targetStub.y())
            << targetStub
            << targetPoint;

        const bool directRouteCandidate = routePhase != WireRoutePhase::FreePreview;

        const bool actualBlockIntersection =
            directRouteCandidate &&
            hasExteriorRects &&
            awmRouteIntersectsBlockBody(directRoutePoints, sourceRect, targetRect);

        const bool closeDistanceDirectRoute =
            directRouteCandidate &&
            hasExteriorRects &&
            !actualBlockIntersection &&
            !sameSide &&
            qAbs(targetPoint.x() - sourcePoint.x()) <= qMax<qreal>(sourceRect.width(), targetRect.width()) + (kMinimumExitStubLength * 3.0);

        const bool closeDistanceShortRoute =
            directRouteCandidate &&
            hasExteriorRects &&
            awmRectGap(sourceRect, targetRect) <= kCloseDistanceRouteThreshold &&
            awmManhattanDistance(sourcePoint, targetPoint) <=
                (qMax<qreal>(sourceRect.width(), targetRect.width()) +
                 qMax<qreal>(sourceRect.height(), targetRect.height()) +
                 kCloseDistanceRouteThreshold);

        const bool useExteriorChannel = sameSide && hasExteriorRects && actualBlockIntersection;

        const bool useMixedExteriorDetour =
            !sameSide &&
            hasExteriorRects &&
            actualBlockIntersection &&
            sourceSide != WireRouteSide::Unknown &&
            targetSide != WireRouteSide::Unknown &&
            routePhase != WireRoutePhase::FreePreview;

        const bool detourSelected = !closeDistanceShortRoute && (useExteriorChannel || useMixedExteriorDetour);

        const QString detourReason =
            useExteriorChannel
            ? QStringLiteral("same-side-actual-block-intersection")
            : (useMixedExteriorDetour
                ? QStringLiteral("mixed-side-actual-block-intersection")
                : (closeDistanceDirectRoute
                    ? QStringLiteral("close-distance-direct-route")
                    : (actualBlockIntersection
                        ? QStringLiteral("intersection-without-safe-detour")
                        : QStringLiteral("no-actual-block-intersection"))));

        const bool routeHintRetained = previewRouteHintPort_ != nullptr && previewTargetPort_ == nullptr && targetPort_ == nullptr;

        QVector<QPointF> routePoints;
        routePoints.reserve(6);

        QString routeMode =
            routePhase == WireRoutePhase::FreePreview
            ? QStringLiteral("free-preview-existing")
            : QStringLiteral("opposite-side-existing");

        qreal effectiveChannel = channelX;

        if (closeDistanceShortRoute)
        {
            routeMode = QStringLiteral("close-distance-short-orthogonal");
            routePoints = awmShortOrthogonalRoute(sourcePoint, targetPoint);

            effectiveChannel = sourcePoint.x();

            //qInfo() << "PHASE75_PCUX_CLOSE_DISTANCE_ROUTE_FIXED"
            //        << "connectionId=" << connectionId_
            //        << "closeDistanceRouteApplied=true"
            //        << "loopRouteSuppressed=true"
            //        << "largeDetourSuppressed=true"
            //        << "endpointAttachmentPreserved=true"
            //        << "wireRoutePersistence=false"
            //        << "manualRouteEdit=false"
            //        << "connectionRecordMutation=false"
            //        << "designGraphEdgeMutation=false"
            //        << "endpointIdentityMutation=false";
        }
        else if (useExteriorChannel)
        {
            routeMode =
                routePhase == WireRoutePhase::HintPreview
                ? QStringLiteral("hint-side-exterior")
                : QStringLiteral("same-side-exterior");

            const qreal exteriorDistance = kExteriorChannelMargin + qAbs(laneOffset_);

            if (sourceDirection > 0.0)
            {
                const qreal sourceExteriorX = sourceRect.right() + kExteriorChannelMargin;
                const qreal targetExteriorX = targetRect.right() + kExteriorChannelMargin;

                effectiveChannel = qMax(sourceRect.right(), targetRect.right()) + exteriorDistance;

                routePoints
                    << sourcePoint
                    << QPointF(sourceExteriorX, sourcePoint.y())
                    << QPointF(effectiveChannel, sourcePoint.y())
                    << QPointF(effectiveChannel, targetPoint.y())
                    << QPointF(targetExteriorX, targetPoint.y())
                    << targetPoint;
            }
            else
            {
                const qreal sourceExteriorX = sourceRect.left() - kExteriorChannelMargin;
                const qreal targetExteriorX = targetRect.left() - kExteriorChannelMargin;

                effectiveChannel = qMin(sourceRect.left(), targetRect.left()) - exteriorDistance;

                routePoints
                    << sourcePoint
                    << QPointF(sourceExteriorX, sourcePoint.y())
                    << QPointF(effectiveChannel, sourcePoint.y())
                    << QPointF(effectiveChannel, targetPoint.y())
                    << QPointF(targetExteriorX, targetPoint.y())
                    << targetPoint;
            }

            //qInfo() << "WIRE_EXTERIOR_CHANNEL_ROUTE"
            //        << "connectionId=" << connectionId_
            //        << "sourceSide=" << (sourceDirection < 0.0 ? QStringLiteral("left") : QStringLiteral("right"))
            //        << "targetSide=" << (targetDirection < 0.0 ? QStringLiteral("left") : QStringLiteral("right"))
            //        << "sourceRect=" << sourceRect
            //        << "targetRect=" << targetRect
            //        << "channel=" << effectiveChannel
            //        << "margin=" << kExteriorChannelMargin
            //        << "reason=same-side-component-exterior-channel";
        }
        else if (useMixedExteriorDetour)
        {
            routeMode = QStringLiteral("mixed-side-exterior-detour");

            const qreal detourDistance = compactDetourMargin + qAbs(laneOffset_);
            
            const qreal channelY =
                targetPoint.y() < sourcePoint.y()
                ? qMin(sourceRect.top(), targetRect.top()) - detourDistance
                : qMax(sourceRect.bottom(), targetRect.bottom()) + detourDistance;
            
            const qreal sourceExitX =
                sourceSide == WireRouteSide::Left
                ? sourceRect.left() - compactDetourMargin
                : sourceRect.right() + compactDetourMargin;
            
            const qreal targetEntryX =
                targetSide == WireRouteSide::Left
                ? targetRect.left() - compactDetourMargin
                : targetRect.right() + compactDetourMargin;

            routePoints
                << sourcePoint
                << QPointF(sourceExitX, sourcePoint.y())
                << QPointF(sourceExitX, channelY)
                << QPointF(targetEntryX, channelY)
                << QPointF(targetEntryX, targetPoint.y())
                << targetPoint;

            //qInfo() << "WIRE_MIXED_SIDE_EXTERIOR_DETOUR"
            //        << "connectionId=" << connectionId_
            //        << "phase=" << awmRoutePhaseString(routePhase)
            //        << "sourceSide=" << awmRouteSideString(sourceSide)
            //        << "targetSide=" << awmRouteSideString(targetSide)
            //        << "sourceRect=" << sourceRect
            //        << "targetRect=" << targetRect
            //        << "channelY=" << channelY
            //        << "margin=" << kExteriorChannelMargin
            //        << "laneOffset=" << laneOffset_
            //        << "reason=mixed-side-component-exterior-detour";
        }
        else
        {
            if (sameSide)
            {
                routeMode = QStringLiteral("same-side-existing");
            }
            else if (closeDistanceDirectRoute)
            {
                routeMode = QStringLiteral("close-distance-direct");
            }
            else if (routePhase != WireRoutePhase::FreePreview)
            {
                routeMode = QStringLiteral("mixed-side-existing");
            }

            routePoints
                << sourcePoint
                << sourceStub
                << QPointF(channelX, sourceStub.y())
                << QPointF(channelX, targetStub.y())
                << targetStub
                << targetPoint;
        }

        //qInfo() << "WIRE_ROUTE_DECISION"
        //        << "connectionId=" << connectionId_
        //        << "phase=" << awmRoutePhaseString(routePhase)
        //        << "sourcePortAttached=" << (sourcePort_ != nullptr)
        //        << "targetPortAttached=" << (targetPort_ != nullptr)
        //        << "previewTargetPortAttached=" << (previewTargetPort_ != nullptr)
        //        << "previewRouteHintPortAttached=" << (previewRouteHintPort_ != nullptr)
        //        << "routeGeometryTargetSource=" << routeGeometryTargetSource
        //        << "sourceSide=" << awmRouteSideString(sourceSide)
        //        << "targetSide=" << awmRouteSideString(targetSide)
        //        << "sourceRectValid=" << awmUsableSceneRect(sourceRect)
        //        << "targetRectValid=" << awmUsableSceneRect(targetRect)
        //        << "sameSide=" << sameSide
        //        << "hasExteriorRects=" << hasExteriorRects
        //        << "verticallySeparated=" << verticallySeparated
        //        << "actualBlockIntersection=" << actualBlockIntersection
        //        << "directRouteCandidate=" << directRouteCandidate
        //        << "closeDistanceDirectRoute=" << closeDistanceDirectRoute
        //        << "closeDistanceShortRoute=" << closeDistanceShortRoute
        //        << "detourSelected=" << detourSelected
        //        << "detourReason=" << detourReason
        //        << "useExteriorChannel=" << useExteriorChannel
        //        << "useMixedExteriorDetour=" << useMixedExteriorDetour
        //        << "routeHintRetained=" << routeHintRetained
        //        << "routeHintClearReason=" << previewRouteHintClearReason_
        //        << "routeMode=" << routeMode;

        awmLogPhase8ERouteQualityDiagnostic(
            connectionId_,
            routePoints.size(),
            routeMode,
            closeDistanceShortRoute || closeDistanceDirectRoute,
            useExteriorChannel || useMixedExteriorDetour,
            sameSide,
            !sameSide && routePhase != WireRoutePhase::FreePreview);

        //qInfo() << "WIRE_ROUTE_POINTS_UPDATED"
        //        << "connectionId=" << connectionId_
        //        << "routeMode=" << routeMode
        //        << "pointCount=" << routePoints.size();

        int removedDuplicate = 0;
        int removedCollinear = 0;

        bool hairpinMitigated = useExteriorChannel || useMixedExteriorDetour;

        const int inputPointCount = routePoints.size();

        routePoints = normalizeOrthogonalRoutePoints(routePoints, &removedDuplicate, &removedCollinear, &hairpinMitigated);

        hairpinMitigated = hairpinMitigated || useExteriorChannel || useMixedExteriorDetour;

        lastRouteKind_ = routeMode;
        lastPreviewPathPoints_ = routePoints;

        int cornerCount = 0;
        int roundedCornerCount = 0;

        setPath(buildRoundedOrthogonalPath(routePoints, kDefaultCornerRadius, &cornerCount, &roundedCornerCount));

        //if (sameSide)
        //{
        //    qInfo() << "WIRE_ROUTE_CHANNEL_SELECTED"
        //            << "connectionId=" << connectionId_
        //            << "sourceSide=" << (sourceDirection < 0.0 ? QStringLiteral("left") : QStringLiteral("right"))
        //            << "targetSide=" << (targetDirection < 0.0 ? QStringLiteral("left") : QStringLiteral("right"))
        //            << "channelOffset=" << qAbs(effectiveChannel - ((sourceStub.x() + targetStub.x()) * 0.5))
        //            << "reason=" << (useExteriorChannel ? QStringLiteral("same-side-component-exterior-channel") : QStringLiteral("same-side-hairpin-mitigation"));

        //    qInfo() << "WIRE_HAIRPIN_MITIGATED"
        //            << "connectionId=" << connectionId_
        //            << "reason=" << (useExteriorChannel ? QStringLiteral("same-side-exterior-channel") : QStringLiteral("min-stub-expanded"))
        //            << "sourceSide=" << (sourceDirection < 0.0 ? QStringLiteral("left") : QStringLiteral("right"))
        //            << "targetSide=" << (targetDirection < 0.0 ? QStringLiteral("left") : QStringLiteral("right"));
        //}
        //else if (useMixedExteriorDetour)
        //{
        //    qInfo() << "WIRE_HAIRPIN_MITIGATED"
        //            << "connectionId=" << connectionId_
        //            << "reason=mixed-side-exterior-detour"
        //            << "sourceSide=" << awmRouteSideString(sourceSide)
        //            << "targetSide=" << awmRouteSideString(targetSide);
        //}

        //qInfo() << "WIRE_ROUTE_NORMALIZED"
        //        << "connectionId=" << connectionId_
        //        << "inputPointCount=" << inputPointCount
        //        << "normalizedPointCount=" << routePoints.size()
        //        << "removedDuplicate=" << removedDuplicate
        //        << "removedCollinear=" << removedCollinear
        //        << "hairpinMitigated=" << hairpinMitigated;

        //qInfo() << "WIRE_ROUNDED_PATH_UPDATED"
        //        << "connectionId=" << connectionId_
        //        << "cornerRadius=" << kDefaultCornerRadius
        //        << "cornerCount=" << cornerCount
        //        << "effectiveRoundedCornerCount=" << roundedCornerCount;

        //qInfo() << "PHASE7_WIRE_NATURAL_ROUTE_HEURISTIC_APPLIED"
        //        << "connectionId=" << connectionId_
        //        << "blockCrossingAvoided=" << (detourSelected && actualBlockIntersection)
        //        << "actualBlockIntersection=" << actualBlockIntersection
        //        << "directRouteCandidate=" << directRouteCandidate
        //        << "detourSelected=" << detourSelected
        //        << "detourReason=" << detourReason
        //        << "bendCount=" << cornerCount
        //        << "routeKind=" << routeMode
        //        << "manualRouteEdit=false"
        //        << "wireRoutePersistence=false"
        //        << "connectionRecordMutation=false"
        //        << "designGraphEdgeMutation=false";

        //if (!previewMode_)
        //{
        //    qInfo() << "WIRE_ROUTE_UPDATED"
        //            << "connectionId=" << connectionId_
        //            << "route=manhattan"
        //            << "laneOffset=" << laneOffset_;
        //    qInfo() << "WIRE_RENDERING_ONLY_PATCH"
        //            << "connectionTruthChanged=false"
        //            << "designGraphChanged=false"
        //            << "ipxactMutation=false"
        //            << "routePersistence=false";
        //}
    }
}