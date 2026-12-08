#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicBlockTitleRenderer.h>



namespace AL_UI
{
    SchematicBlockTitleRenderer::SchematicBlockTitleRenderer()
        : font_()
        , titleHeight_(30.0)
        , sidePadding_(10.0)
    {
        font_.setPointSizeF(9.5);
        font_.setBold(true);
    }

    void SchematicBlockTitleRenderer::setFont(const QFont& font)
    {
        font_ = font;
    }

    QFont SchematicBlockTitleRenderer::font() const
    {
        return font_;
    }

    qreal SchematicBlockTitleRenderer::titleHeight() const
    {
        return titleHeight_;
    }

    qreal SchematicBlockTitleRenderer::sidePadding() const
    {
        return sidePadding_;
    }

    qreal SchematicBlockTitleRenderer::minimumTitleWidth(const QString& title) const
    {
        const QFontMetricsF metrics(font_);

        //return (sidePadding_ * 2.0) + metrics.width(title) + 2.0; // NOTE : Deprecated after QT5.11
        return (sidePadding_ * 2.0) + metrics.horizontalAdvance(title) + 2.0;
    }

    void SchematicBlockTitleRenderer::paintTitleBand(QPainter* painter, const QRectF& rect, const QString& title, const QColor& bandColor, const QColor& textColor) const
    {
        if (painter == nullptr)
        {
            return;
        }

        painter->save();
        painter->setPen(Qt::NoPen);
        painter->setBrush(bandColor);
        painter->drawRect(rect);

        painter->setPen(QPen(textColor));
        painter->setFont(font_);
        painter->drawText(rect.adjusted(sidePadding_, 0.0, -sidePadding_, 0.0), Qt::AlignLeft | Qt::AlignVCenter, title);
        painter->restore();
    }
}
