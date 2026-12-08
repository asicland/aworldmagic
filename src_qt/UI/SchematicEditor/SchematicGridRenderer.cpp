#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicGridRenderer.h>



namespace AL_UI
{
    SchematicGridRenderer::SchematicGridRenderer()
        : enabled_(true)
        , gridSize_(20)
        , minorLineColor_(QColor(56, 60, 68))
    {

    }

    void SchematicGridRenderer::setEnabled(bool enabled)
    {
        enabled_ = enabled;
    }

    bool SchematicGridRenderer::isEnabled() const
    {
        return enabled_;
    }

    int SchematicGridRenderer::gridSize() const
    {
        return gridSize_;
    }

    void SchematicGridRenderer::setGridSize(int size)
    {
        if (size > 0)
        {
            gridSize_ = size;
        }
    }

    void SchematicGridRenderer::draw(QPainter* painter, const QRectF& rect) const
    {
        if (painter == nullptr || !enabled_ || gridSize_ <= 0)
        {
            return;
        }

        painter->save();
        painter->setPen(QPen(minorLineColor_, 0.0));

        const qreal left = qFloor(rect.left() / gridSize_) * gridSize_;
        const qreal top = qFloor(rect.top() / gridSize_) * gridSize_;

        for (qreal x = left; x <= rect.right(); x += gridSize_)
        {
            painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
        }

        for (qreal y = top; y <= rect.bottom(); y += gridSize_)
        {
            painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
        }

        painter->restore();
    }
}