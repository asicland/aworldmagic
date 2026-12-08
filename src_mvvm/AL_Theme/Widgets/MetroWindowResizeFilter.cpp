#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/MetroWindowResizeFilter.h>

//-----
// Function: MetroWindowResizeFilter::MetroWindowResizeFilter()
// Date: 27.08.2026
// Installs hover tracking on the frameless target window.
//-----
MetroWindowResizeFilter::MetroWindowResizeFilter(QWidget* targetWindow, QObject* parent)
    : QObject(parent)
    , _TargetWindow(targetWindow)
    , _BorderWidth(6)
    , _IsUpdatingCursor(false)
{
    if (_TargetWindow)
    {
        _TargetWindow->setAttribute(Qt::WA_Hover, true);
        _TargetWindow->installEventFilter(this);
    }
}

//-----
// Function: MetroWindowResizeFilter::eventFilter()
// Date: 27.08.2026
// Changed: 27.08.2026 — Never call unsetCursor while maximized without the
// re-entrancy guard; CursorChange would re-enter and overflow the stack.
//-----
bool MetroWindowResizeFilter::eventFilter(QObject* watched, QEvent* event)
{
    if (watched != _TargetWindow || !_TargetWindow || _IsUpdatingCursor)
    {
        return QObject::eventFilter(watched, event);
    }

    if (_TargetWindow->isMaximized())
    {
        if (event->type() == QEvent::WindowStateChange)
        {
            ClearResizeCursor();
        }
        return QObject::eventFilter(watched, event);
    }

    switch (event->type())
    {
    case QEvent::HoverMove:
    {
        auto* hoverEvent = static_cast<QHoverEvent*>(event);
        UpdateCursor(HitTestEdges(hoverEvent->position().toPoint()));
        break;
    }
    case QEvent::MouseButtonPress:
    {
        auto* mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton)
        {
            Qt::Edges const edges = HitTestEdges(mouseEvent->position().toPoint());
            if (edges)
            {
                if (QWindow* handle = _TargetWindow->windowHandle())
                {
                    handle->startSystemResize(edges);
                    return true;
                }
            }
        }
        break;
    }
    case QEvent::Leave:
        ClearResizeCursor();
        break;
    default:
        break;
    }

    return QObject::eventFilter(watched, event);
}

//-----
// Function: MetroWindowResizeFilter::HitTestEdges()
// Date: 27.08.2026
//-----
Qt::Edges MetroWindowResizeFilter::HitTestEdges(QPoint const& localPos) const
{
    Qt::Edges edges;
    int const width = _TargetWindow->width();
    int const height = _TargetWindow->height();

    if (localPos.x() <= _BorderWidth)
    {
        edges |= Qt::LeftEdge;
    }
    if (localPos.x() >= width - _BorderWidth)
    {
        edges |= Qt::RightEdge;
    }
    if (localPos.y() <= _BorderWidth)
    {
        edges |= Qt::TopEdge;
    }
    if (localPos.y() >= height - _BorderWidth)
    {
        edges |= Qt::BottomEdge;
    }

    return edges;
}

//-----
// Function: MetroWindowResizeFilter::ClearResizeCursor()
// Date: 27.08.2026
//-----
void MetroWindowResizeFilter::ClearResizeCursor()
{
    if (!_TargetWindow || !_TargetWindow->testAttribute(Qt::WA_SetCursor))
    {
        return;
    }

    _IsUpdatingCursor = true;
    _TargetWindow->unsetCursor();
    _IsUpdatingCursor = false;
}

//-----
// Function: MetroWindowResizeFilter::UpdateCursor()
// Date: 27.08.2026
//-----
void MetroWindowResizeFilter::UpdateCursor(Qt::Edges edges)
{
    if (!edges)
    {
        ClearResizeCursor();
        return;
    }

    _IsUpdatingCursor = true;
    if ((edges & Qt::LeftEdge && edges & Qt::TopEdge)
        || (edges & Qt::RightEdge && edges & Qt::BottomEdge))
    {
        _TargetWindow->setCursor(Qt::SizeFDiagCursor);
    }
    else if ((edges & Qt::RightEdge && edges & Qt::TopEdge)
             || (edges & Qt::LeftEdge && edges & Qt::BottomEdge))
    {
        _TargetWindow->setCursor(Qt::SizeBDiagCursor);
    }
    else if (edges & Qt::LeftEdge || edges & Qt::RightEdge)
    {
        _TargetWindow->setCursor(Qt::SizeHorCursor);
    }
    else
    {
        _TargetWindow->setCursor(Qt::SizeVerCursor);
    }
    _IsUpdatingCursor = false;
}
