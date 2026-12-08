#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicPortItem.h>

#include <UI/SchematicEditor/SchematicEditorCanvasView.h>
#include <UI/SchematicEditor/SchematicEditorScene.h>
#include <UI/SchematicEditor/SchematicEndpointIdentity.h>
#include <UI/SchematicEditor/SchematicIdentityRole.h>



namespace AL_UI
{
    namespace
    {
        QString awmPhase7PortRoleName(SchematicPortItem::VisualMode mode)
        {
            switch (mode)
            {
            case SchematicPortItem::ModeMaster:
                return QStringLiteral("master");
            case SchematicPortItem::ModeSlave:
                return QStringLiteral("slave");
            case SchematicPortItem::ModeSystem:
            default:
                return QStringLiteral("system");
            }
        }
    }

    SchematicPortItem::SchematicPortItem(const QString& label,
        Side side,
        int visualIndex,
        VisualMode mode,
        VisualDirection direction,
        bool reverseOrientation,
        QGraphicsItem* parent)
        : QGraphicsItem(parent)
        , label_(label)
        , cachedElidedLabel_(label)
        , side_(side)
        , visualIndex_(visualIndex)
        , mode_(mode)
        , direction_(direction)
        , reverseOrientation_(reverseOrientation)
        , font_()
        , rowHeight_(24.0)
        , anchorWidth_(12.0)
        , anchorHeight_(10.0)
        , gap_(6.0)
        , availableLabelWidth_(120.0)
        , visualOrigin_(0.0, 0.0)
        , hovered_(false)
        , previewState_(NoPreview)
        , previewDimmed_(false)
        , abnormalVisualState_(false)
        , abnormalVisualErrorCode_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
    {
        font_.setPointSizeF(8.5);

        setAcceptHoverEvents(true);
        setToolTip(label_);
        setAcceptedMouseButtons(Qt::NoButton);
        setData(SchematicIdentityRole::KindRole, SchematicIdentityRole::Port);

        //qInfo() << "[PHASE5_1][IDENTITY_ROLE_SET]"
        //    << "kind=Port";
    }

    QRectF SchematicPortItem::boundingRect() const
    {
        return recomputeBoundingRect();
    }

    void SchematicPortItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        Q_UNUSED(option)
        Q_UNUSED(widget)

        if (painter == nullptr)
        {
            return;
        }

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const bool dimmed = previewDimmed_;

        QColor fillColor = fillColorForPreview();
        QColor outlineColor = outlineColorForPreview();

        qreal outlineWidth = (hovered_ || previewState_ != NoPreview) ? 1.7 : 1.0;

        if (dimmed)
        {
            fillColor.setAlpha(44);

            outlineColor = QColor(66, 72, 84, 128);
            outlineWidth = 1.0;
        }

        painter->setPen(QPen(outlineColor, outlineWidth));
        painter->setBrush(fillColor);
        painter->drawPath(anchorShapePath());

        if (dimmed)
        {
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor(8, 10, 14, 188));
            painter->drawPath(anchorShapePath());
        }

        if (abnormalVisualState_)
        {
            QColor errorFill = colorProfile_.errorIoBackground;
            errorFill.setAlpha(qMin(errorFill.alpha(), 72));

            painter->setPen(Qt::NoPen);
            painter->setBrush(errorFill);
            painter->drawPath(anchorShapePath());

            QPen abnormalPen(colorProfile_.errorIoBackground,
                dimmed ? 1.6 : 2.2,
                Qt::DashLine,
                Qt::RoundCap,
                Qt::RoundJoin);

            abnormalPen.setCosmetic(true);

            painter->setPen(abnormalPen);
            painter->setBrush(Qt::NoBrush);
            painter->drawPath(anchorShapePath());
        }

        if (previewState_ != NoPreview)
        {
            const QColor ringColor = dimmed ? QColor(96, 104, 118, 172) : outlineColorForPreview();

            QPen ringPen(ringColor, dimmed ? 1.6 : 2.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            ringPen.setCosmetic(true);

            painter->setPen(ringPen);
            painter->setBrush(Qt::NoBrush);
            painter->drawPath(anchorShapePath());
        }

        QColor labelColor = colorProfile_.ioLabel;

        if (dimmed)
        {
            labelColor.setAlpha(148);
        }

        painter->setPen(QPen(labelColor));
        painter->setFont(font_);

        painter->drawText(
            labelRect(),
            (side_ == SideLeft ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter,
            cachedElidedLabel_);

        painter->restore();
    }

    QString SchematicPortItem::fullLabel() const
    {
        return label_;
    }

    QString SchematicPortItem::elidedLabel() const
    {
        return cachedElidedLabel_;
    }

    SchematicPortItem::Side SchematicPortItem::side() const
    {
        return side_;
    }

    int SchematicPortItem::visualIndex() const
    {
        return visualIndex_;
    }

    qreal SchematicPortItem::preferredLabelWidth() const
    {
        const QFontMetricsF metrics(font_);

        //return metrics.width(label_); // NOTE : Deprecated after QT6
        return metrics.horizontalAdvance(label_);
    }

    qreal SchematicPortItem::preferredRowHeight() const
    {
        return rowHeight_;
    }

    qreal SchematicPortItem::preferredTotalWidth() const
    {
        return anchorWidth_ + gap_ + preferredLabelWidth();
    }

    SchematicPortItem::VisualMode SchematicPortItem::visualMode() const
    {
        return mode_;
    }

    SchematicPortItem::VisualDirection SchematicPortItem::visualDirection() const
    {
        return direction_;
    }

    SchematicPortItem::VisualDirection SchematicPortItem::effectiveDisplayDirection() const
    {
        return effectiveDirection();
    }

    bool SchematicPortItem::reverseOrientation() const
    {
        return reverseOrientation_;
    }

    void SchematicPortItem::setReverseOrientation(bool reverse)
    {
        if (reverseOrientation_ == reverse)
        {
            return;
        }

        reverseOrientation_ = reverse;

        update();
    }

    void SchematicPortItem::setCanonicalIdentity(const QString& componentInstanceId, const QString& connectorId, const QString& interfacePath)
    {
        const QString normalizedComponent = componentInstanceId.trimmed();
        const QString normalizedConnector = connectorId.trimmed();
        const QString normalizedInterfacePath = interfacePath.trimmed();

        setData(SchematicIdentityRole::KindRole, SchematicIdentityRole::Port);
        setData(SchematicIdentityRole::ComponentInstanceIdRole, normalizedComponent);
        setData(SchematicIdentityRole::ConnectorIdRole, normalizedConnector);
        setData(SchematicIdentityRole::InterfacePathRole, normalizedInterfacePath);

        //qInfo() << "[PHASE5_1][IDENTITY_ROLE_SET]"
        //    << "kind=Port"
        //    << "componentInstanceId=" << normalizedComponent
        //    << "connectorId=" << normalizedConnector
        //    << "interfacePath=" << normalizedInterfacePath;
    }

    QString SchematicPortItem::componentInstanceId() const
    {
        return data(SchematicIdentityRole::ComponentInstanceIdRole).toString().trimmed();
    }

    QString SchematicPortItem::connectorId() const
    {
        return data(SchematicIdentityRole::ConnectorIdRole).toString().trimmed();
    }

    QString SchematicPortItem::interfacePath() const
    {
        return data(SchematicIdentityRole::InterfacePathRole).toString().trimmed();
    }

    SchematicEndpointIdentity SchematicPortItem::endpointIdentity() const
    {
        SchematicEndpointIdentity::Mode endpointMode = SchematicEndpointIdentity::ModeUnknown;

        switch (visualMode())
        {
        case ModeMaster:
            endpointMode = SchematicEndpointIdentity::ModeMaster;
            break;
        case ModeSlave:
            endpointMode = SchematicEndpointIdentity::ModeSlave;
            break;
        case ModeSystem:
            endpointMode = SchematicEndpointIdentity::ModeSystem;
            break;
        }

        SchematicEndpointIdentity::Direction endpointDirection = SchematicEndpointIdentity::DirectionUnknown;

        switch (visualDirection())
        {
        case DirectionIn:
            endpointDirection = SchematicEndpointIdentity::DirectionIn;
            break;
        case DirectionOut:
            endpointDirection = SchematicEndpointIdentity::DirectionOut;
            break;
        case DirectionInOut:
            endpointDirection = SchematicEndpointIdentity::DirectionInOut;
            break;
        }

        const QString ownerId = componentInstanceId();
        const QString endpointPath = interfacePath();

        const bool topIoEndpoint = endpointPath.startsWith(QStringLiteral("top-io/"));

        const SchematicEndpointIdentity identity(
            connectorId(),
            ownerId,
            topIoEndpoint ? SchematicEndpointIdentity::OwnerBlockTopIo : SchematicEndpointIdentity::OwnerBlockComponent,
            endpointMode,
            endpointDirection,
            topIoEndpoint);

        //qInfo() << "PHASE6_CDE_ENDPOINT_IDENTITY_READY"
        //    << "ownerBlockId=" << ownerId
        //    << "portId=" << connectorId()
        //    << "interfacePath=" << endpointPath
        //    << "complete=" << identity.isComplete();

        return identity;
    }

    void SchematicPortItem::setPreviewState(PreviewState state)
    {
        if (previewState_ == state)
        {
            return;
        }

        previewState_ = state;

        //if (previewState_ != NoPreview)
        //{
        //    qInfo() << "PHASE7_ENDPOINT_PREVIEW_ROLE_COLOR_PRESERVED"
        //        << "sourceEndpointRole=" << awmPhase7PortRoleName(mode_)
        //        << "sourceEndpointColorPreserved=true"
        //        << "candidateEndpointColorPreserved=true"
        //        << "connectionRecordMutation=false"
        //        << "designGraphEdgeMutation=false"
        //        << "endpointIdentityMutation=false";
        //}

        update();
    }

    void SchematicPortItem::clearPreviewState()
    {
        setPreviewState(NoPreview);
    }

    SchematicPortItem::PreviewState SchematicPortItem::previewState() const
    {
        return previewState_;
    }

    void SchematicPortItem::setPreviewDimmed(bool dimmed)
    {
        if (previewDimmed_ == dimmed)
        {
            return;
        }

        previewDimmed_ = dimmed;

        update();
    }

    bool SchematicPortItem::isPreviewDimmed() const
    {
        return previewDimmed_;
    }

    void SchematicPortItem::setAbnormalVisualState(bool enabled, const QString& errorCode)
    {
        const QString normalizedErrorCode = errorCode.trimmed();

        if (abnormalVisualState_ == enabled && abnormalVisualErrorCode_ == normalizedErrorCode)
        {
            return;
        }

        abnormalVisualState_ = enabled;
        abnormalVisualErrorCode_ = enabled ? normalizedErrorCode : QString();

        update();
    }

    void SchematicPortItem::clearAbnormalVisualState()
    {
        setAbnormalVisualState(false);
    }

    bool SchematicPortItem::hasAbnormalVisualState() const
    {
        return abnormalVisualState_;
    }

    QString SchematicPortItem::abnormalVisualErrorCode() const
    {
        return abnormalVisualErrorCode_;
    }

    void SchematicPortItem::setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;

        update();
    }

    void SchematicPortItem::setAvailableLabelWidth(qreal width)
    {
        const qreal normalized = qMax<qreal>(24.0, width);

        if (qFuzzyCompare(availableLabelWidth_, normalized))
        {
            return;
        }

        prepareGeometryChange();

        availableLabelWidth_ = normalized;
        cachedElidedLabel_ = buildMiddleElidedText(availableLabelWidth_);

        update();
    }

    void SchematicPortItem::setVisualOrigin(const QPointF& origin)
    {
        prepareGeometryChange();

        visualOrigin_ = origin;

        setPos(origin);
    }

    QPointF SchematicPortItem::visualOrigin() const
    {
        return visualOrigin_;
    }

    QPointF SchematicPortItem::anchorScenePos() const
    {
        return mapToScene(anchorRect().center());
    }

    void SchematicPortItem::hoverEnterEvent(QGraphicsSceneHoverEvent* event)
    {
        hovered_ = true;

        const Qt::MouseButtons buttons = QApplication::mouseButtons();

        const bool blockTooltip =
            SchematicEditorCanvasView::isAnyViewPanning() ||
            (buttons & Qt::MiddleButton) ||
            (buttons & Qt::LeftButton) ||
            (buttons & Qt::RightButton);

        if (!blockTooltip && event != nullptr)
        {
            QToolTip::showText(event->screenPos(), label_);
        }

        SchematicEditorScene* editorScene = qobject_cast<SchematicEditorScene*>(scene());

        if (editorScene != nullptr)
        {
            editorScene->beginEndpointPreview(this);
        }

        update();

        QGraphicsItem::hoverEnterEvent(event);
    }

    void SchematicPortItem::hoverMoveEvent(QGraphicsSceneHoverEvent* event)
    {
        const Qt::MouseButtons buttons = QApplication::mouseButtons();

        const bool blockTooltip =
            SchematicEditorCanvasView::isAnyViewPanning() ||
            (buttons & Qt::MiddleButton) ||
            (buttons & Qt::LeftButton) ||
            (buttons & Qt::RightButton);

        if (blockTooltip)
        {
            QToolTip::hideText();
        }
        else if (event != nullptr)
        {
            QToolTip::showText(event->screenPos(), label_);
        }

        QGraphicsItem::hoverMoveEvent(event);
    }

    void SchematicPortItem::hoverLeaveEvent(QGraphicsSceneHoverEvent* event)
    {
        hovered_ = false;

        QToolTip::hideText();

        SchematicEditorScene* editorScene = qobject_cast<SchematicEditorScene*>(scene());

        if (editorScene != nullptr)
        {
            editorScene->clearEndpointPreview(QStringLiteral("hover-leave"));
        }

        update();

        QGraphicsItem::hoverLeaveEvent(event);
    }

    QRectF SchematicPortItem::recomputeBoundingRect() const
    {
        return QRectF(0.0, 0.0, anchorWidth_ + gap_ + availableLabelWidth_, rowHeight_);
    }

    QString SchematicPortItem::buildMiddleElidedText(qreal width) const
    {
        const QFontMetricsF metrics(font_);

        return metrics.elidedText(label_, Qt::ElideMiddle, static_cast<int>(width));
    }

    QRectF SchematicPortItem::anchorRect() const
    {
        const qreal y = (rowHeight_ - anchorHeight_) * 0.5;

        if (side_ == SideLeft)
        {
            return QRectF(0.0, y, anchorWidth_, anchorHeight_);
        }

        return QRectF(availableLabelWidth_ + gap_, y, anchorWidth_, anchorHeight_);
    }

    QRectF SchematicPortItem::labelRect() const
    {
        if (side_ == SideLeft)
        {
            return QRectF(anchorWidth_ + gap_, 0.0, availableLabelWidth_, rowHeight_);
        }

        return QRectF(0.0, 0.0, availableLabelWidth_, rowHeight_);
    }

    QColor SchematicPortItem::fillColorForMode() const
    {
        switch (mode_)
        {
        case ModeMaster:
            return colorProfile_.ioMasterBackground;
        case ModeSlave:
            return colorProfile_.ioSlaveBackground;
        case ModeSystem:
        default:
            return colorProfile_.ioSystemBackground;
        }
    }

    QColor SchematicPortItem::outlineColorForMode() const
    {
        switch (mode_)
        {
        case ModeMaster:
            return colorProfile_.ioOutline;
        case ModeSlave:
            return colorProfile_.ioSlaveOutline;
        case ModeSystem:
        default:
            return colorProfile_.ioSystemOutline;
        }
    }

    QColor SchematicPortItem::fillColorForPreview() const
    {
        return fillColorForMode();
    }

    QColor SchematicPortItem::outlineColorForPreview() const
    {
        switch (previewState_)
        {
        case PreviewSource:
            return colorProfile_.ioHighlightOutline;
        case PreviewCandidateCompatible:
            return QColor(28, 150, 82);
        case PreviewCandidateIncompatible:
            return QColor(154, 118, 128);
        case PreviewCandidateSelf:
            return QColor(207, 112, 39);
        case PreviewCandidateInvalid:
            return QColor(52, 56, 66);
        case NoPreview:
        default:
            return outlineColorForMode();
        }
    }

    SchematicPortItem::VisualDirection SchematicPortItem::effectiveDirection() const
    {
        if (!reverseOrientation_)
        {
            return direction_;
        }

        if (direction_ == DirectionIn)
        {
            return DirectionOut;
        }

        if (direction_ == DirectionOut)
        {
            return DirectionIn;
        }

        return DirectionInOut;
    }

    QPainterPath SchematicPortItem::anchorShapePath() const
    {
        const QRectF r = anchorRect();

        const qreal l = r.left();
        const qreal t = r.top();
        const qreal w = r.width();
        const qreal h = r.height();
        const qreal cx = r.center().x();
        const qreal cy = r.center().y();

        const bool onLeft = (side_ == SideLeft);

        const VisualDirection dir = effectiveDirection();

        const bool outward = (dir == DirectionOut);
        const bool inward = (dir == DirectionIn);

        QPolygonF polygon;

        if (dir == DirectionInOut)
        {
            polygon
                << QPointF(l + w * 0.25, t)
                << QPointF(l + w * 0.75, t)
                << QPointF(l + w, cy)
                << QPointF(l + w * 0.75, t + h)
                << QPointF(l + w * 0.25, t + h)
                << QPointF(l, cy);
        }
        else
        {
            const bool tipLeft = (onLeft && outward) || (!onLeft && inward);

            if (tipLeft)
            {
                polygon
                    << QPointF(l, cy)
                    << QPointF(l + w * 0.35, t)
                    << QPointF(l + w, t)
                    << QPointF(l + w, t + h)
                    << QPointF(l + w * 0.35, t + h);
            }
            else
            {
                polygon
                    << QPointF(l, t)
                    << QPointF(l + w * 0.65, t)
                    << QPointF(l + w, cy)
                    << QPointF(l + w * 0.65, t + h)
                    << QPointF(l, t + h);
            }
        }

        QPainterPath path;
        path.addPolygon(polygon);
        path.closeSubpath();

        return path;
    }
}