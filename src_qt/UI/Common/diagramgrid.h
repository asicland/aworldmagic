#pragma once

#include <QPointF>

namespace AL_UI
{

    static const int GridSize = 10;

    /*! \brief Snaps the given QPointF to the diagram grid
     *
     */
    inline QPointF snapPointToGrid(const QPointF &point)
    {
            return QPointF((point/GridSize).toPoint() * GridSize);
    }

    /*! \brief Snaps the given coordinates to the diagram grid
     *
     */
    inline QPointF snapPointToGrid(qreal x, qreal y)
    {
            return snapPointToGrid(QPointF(x, y));
    }

}; // end of 'namespace AL_UI'

