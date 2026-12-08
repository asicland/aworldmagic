#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicAbnormalOverlayItem.h>



namespace AL_UI
{
    SchematicAbnormalOverlayItem::SchematicAbnormalOverlayItem(QGraphicsItem* parent)
        : QGraphicsItem(parent)
        , errorCode_()
        , targetKind_()
        , targetId_()
    {
        setAcceptedMouseButtons(Qt::NoButton);
        setAcceptHoverEvents(false);
        setFlag(QGraphicsItem::ItemIsSelectable, false);
        setFlag(QGraphicsItem::ItemIsMovable, false);
        setFlag(QGraphicsItem::ItemIsFocusable, false);
        setFlag(QGraphicsItem::ItemIgnoresTransformations, true);
        setZValue(10000.0);
    }

    QRectF SchematicAbnormalOverlayItem::boundingRect() const
    {
        return QRectF(-8.0, -8.0, 16.0, 16.0);
    }

    void SchematicAbnormalOverlayItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        Q_UNUSED(option)
        Q_UNUSED(widget)
        
        if (painter == nullptr)
        {
            return;
        }

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setPen(QPen(QColor(145, 38, 20), 1.5));
        painter->setBrush(QBrush(QColor(255, 154, 47)));
        painter->drawEllipse(boundingRect().adjusted(1.0, 1.0, -1.0, -1.0));

        QFont badgeFont = painter->font();
        badgeFont.setBold(true);
        badgeFont.setPixelSize(12);

        painter->setFont(badgeFont);
        painter->setPen(Qt::white);
        painter->drawText(boundingRect(), Qt::AlignCenter, QStringLiteral("!"));
        painter->restore();
    }

    void SchematicAbnormalOverlayItem::setIssueSummary(const QString& errorCode, const QString& targetKind, const QString& targetId)
    {
        errorCode_ = errorCode.trimmed();
        targetKind_ = targetKind.trimmed();
        targetId_ = targetId.trimmed();

        setToolTip(
            QStringLiteral("%1\n%2 / %3")
            .arg(errorCode_.isEmpty() ? QStringLiteral("Abnormal issue") : errorCode_)
            .arg(targetKind_.isEmpty() ? QStringLiteral("Unknown") : targetKind_)
            .arg(targetId_.isEmpty() ? QStringLiteral("NONE") : targetId_));
    }

    QString SchematicAbnormalOverlayItem::errorCode() const
    {
        return errorCode_;
    }

    QString SchematicAbnormalOverlayItem::targetKind() const
    {
        return targetKind_;
    }

    QString SchematicAbnormalOverlayItem::targetId() const
    {
        return targetId_;
    }
}
