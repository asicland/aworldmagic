#pragma once


#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicGridRenderer
    {
    public:
        SchematicGridRenderer();

        void setEnabled(bool enabled);
        bool isEnabled() const;
        int gridSize() const;
        void setGridSize(int size);
        void draw(QPainter* painter, const QRectF& rect) const;

    private:
        bool enabled_;
        int gridSize_;
        QColor minorLineColor_;
    };
}



