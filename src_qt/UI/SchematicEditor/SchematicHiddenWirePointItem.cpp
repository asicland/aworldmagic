#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicHiddenWirePointItem.h>

#include <UI/SchematicEditor/SchematicEditorScene.h>



namespace AL_UI
{
    namespace
    {
        QRectF hiddenWirePointBodyRect()
        {
            return QRectF(-5.0, -5.0, 10.0, 10.0);
        }

        QColor hiddenWirePointFillColor(SchematicEndpointIdentity::Mode mode)
        {
            switch (mode)
            {
            case SchematicEndpointIdentity::ModeMaster:
                return QColor(86, 170, 255);
            case SchematicEndpointIdentity::ModeSlave:
                return QColor(89, 184, 115);
            case SchematicEndpointIdentity::ModeSystem:
                return QColor(163, 118, 255);
            case SchematicEndpointIdentity::ModeUnknown:
            default:
                return QColor(72, 148, 214);
            }
        }

        QColor hiddenWirePointStrokeColor(SchematicEndpointIdentity::Mode mode)
        {
            switch (mode)
            {
            case SchematicEndpointIdentity::ModeMaster:
                return QColor(42, 108, 178);
            case SchematicEndpointIdentity::ModeSlave:
                return QColor(45, 121, 67);
            case SchematicEndpointIdentity::ModeSystem:
                return QColor(97, 65, 168);
            case SchematicEndpointIdentity::ModeUnknown:
            default:
                return QColor(42, 108, 178);
            }
        }
    }

    SchematicHiddenWirePointItem::SchematicHiddenWirePointItem(
        const QString& connectionId,
        EndpointSide endpointSide,
        QGraphicsItem* parent,
        SchematicEndpointIdentity::Mode endpointMode)
        : QGraphicsItem(parent)
        , connectionId_(connectionId)
        , endpointSide_(endpointSide)
        , endpointMode_(endpointMode)
        , highlighted_(false)
        , revealPreviewSelected_(false)
    {
        setFlag(QGraphicsItem::ItemIsMovable, false);
        setFlag(QGraphicsItem::ItemIsSelectable, false);
        setAcceptedMouseButtons(Qt::LeftButton);
        setAcceptHoverEvents(true);
        setZValue(1.25);
    }

    QString SchematicHiddenWirePointItem::connectionId() const
    {
        return connectionId_;
    }

    SchematicHiddenWirePointItem::EndpointSide SchematicHiddenWirePointItem::endpointSide() const
    {
        return endpointSide_;
    }

    SchematicEndpointIdentity::Mode SchematicHiddenWirePointItem::endpointMode() const
    {
        return endpointMode_;
    }

    void SchematicHiddenWirePointItem::setEndpointMode(SchematicEndpointIdentity::Mode mode)
    {
        if (endpointMode_ == mode)
        {
            return;
        }

        endpointMode_ = mode;

        update();
    }

    QRectF SchematicHiddenWirePointItem::boundingRect() const
    {
        return QRectF(-10.5, -8.5, 21.0, 17.0);
    }

    QPainterPath SchematicHiddenWirePointItem::shape() const
    {
        QPainterPath path;
        path.addRect(hiddenWirePointBodyRect());

        QPainterPathStroker stroker;
        stroker.setWidth(5.0);
        stroker.setJoinStyle(Qt::RoundJoin);
        stroker.setCapStyle(Qt::RoundCap);

        return path.united(stroker.createStroke(path));
    }

    void SchematicHiddenWirePointItem::paint(QPainter* painter,
        const QStyleOptionGraphicsItem* option,
        QWidget* widget)
    {
        Q_UNUSED(option);
        Q_UNUSED(widget);

        if (painter == nullptr)
        {
            return;
        }

        const SchematicEditorScene* editorScene = dynamic_cast<const SchematicEditorScene*>(scene());

        if (editorScene != nullptr && !editorScene->shouldPaintHiddenWireHandle(const_cast<SchematicHiddenWirePointItem*>(this)))
        {
            return;
        }

        painter->setRenderHint(QPainter::Antialiasing, true);

        QPainterPath path;
        path.addRect(hiddenWirePointBodyRect());

        const QColor fill = hiddenWirePointFillColor(endpointMode_);
        const QColor stroke = hiddenWirePointStrokeColor(endpointMode_);

        QPen pen(stroke,
            highlighted_ ? 1.8 : 1.3,
            Qt::SolidLine,
            Qt::RoundCap,
            Qt::RoundJoin);

        pen.setCosmetic(true);

        painter->setPen(pen);
        painter->setBrush(QBrush(fill));
        painter->drawPath(path);

        if (revealPreviewSelected_)
        {
            QPen selectionPen(QColor(245, 252, 255), 1.2, Qt::CustomDashLine, Qt::RoundCap, Qt::RoundJoin);
            selectionPen.setDashPattern(QVector<qreal>() << 2.0 << 2.0);
            selectionPen.setCosmetic(true);

            painter->setPen(selectionPen);
            painter->setBrush(Qt::NoBrush);

            const QRectF outlineRect = path.boundingRect().adjusted(-3.0, -3.0, 3.0, 3.0);

            painter->drawRoundedRect(outlineRect, 2.0, 2.0);
        }
    }

    void SchematicHiddenWirePointItem::setHighlighted(bool highlighted)
    {
        if (highlighted_ == highlighted)
        {
            return;
        }

        highlighted_ = highlighted;

        update();
    }

    bool SchematicHiddenWirePointItem::isHighlighted() const
    {
        return highlighted_;
    }

    void SchematicHiddenWirePointItem::setRevealPreviewSelected(bool selected)
    {
        if (revealPreviewSelected_ == selected)
        {
            return;
        }

        revealPreviewSelected_ = selected;

        update();
    }

    bool SchematicHiddenWirePointItem::isRevealPreviewSelected() const
    {
        return revealPreviewSelected_;
    }

    void SchematicHiddenWirePointItem::hoverEnterEvent(QGraphicsSceneHoverEvent* event)
    {
        if (dispatchHoverPreview(event))
        {
            return;
        }

        QGraphicsItem::hoverEnterEvent(event);
    }

    void SchematicHiddenWirePointItem::hoverMoveEvent(QGraphicsSceneHoverEvent* event)
    {
        if (dispatchHoverPreview(event))
        {
            return;
        }

        QGraphicsItem::hoverMoveEvent(event);
    }

    bool SchematicHiddenWirePointItem::dispatchHoverPreview(QGraphicsSceneHoverEvent* event)
    {
        SchematicEditorScene* editorScene = dynamic_cast<SchematicEditorScene*>(scene());

        if (editorScene != nullptr && editorScene->handleHiddenWirePointHover(this))
        {
            if (event != nullptr)
            {
                event->accept();
            }

            return true;
        }

        return false;
    }
}
