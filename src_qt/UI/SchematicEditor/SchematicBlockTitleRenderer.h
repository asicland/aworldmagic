#pragma once



#include <UI/BuildOptionsH.h>



class QPainter;



namespace AL_UI
{
    class SchematicBlockTitleRenderer
    {
    public:
        SchematicBlockTitleRenderer();

        void setFont(const QFont& font);
        QFont font() const;

        qreal titleHeight() const;
        qreal sidePadding() const;
        qreal minimumTitleWidth(const QString& title) const;

        void paintTitleBand(QPainter* painter,
            const QRectF& rect,
            const QString& title,
            const QColor& bandColor,
            const QColor& textColor) const;

    private:
        QFont font_;
        qreal titleHeight_;
        qreal sidePadding_;
    };
}



