#include <AL_MainWindow/BuildOptions.h>

#include <AL_MainWindow/MultiWindow/TabDragCursor.h>

namespace AL_MainWindow
{
    namespace
    {
        constexpr int kCursorWidth = 28;
        constexpr int kCursorHeight = 28;
        constexpr int kHotspotX = 10;
        constexpr int kHotspotY = 12;
    }

    const QCursor& TabDragCursor::RegisteredCursor()
    {
        static const QCursor registeredCursor = CreateCursor();
        return registeredCursor;
    }

    QCursor TabDragCursor::CreateCursor()
    {
        QPixmap pixmap(kCursorWidth, kCursorHeight);
        pixmap.fill(Qt::transparent);

        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing, true);

        const QRectF tabRect(4.0, 4.0, 18.0, 13.0);
        painter.setPen(QPen(QColor(0x22, 0x22, 0x22), 1.2));
        painter.setBrush(QColor(0xff, 0xff, 0xff));
        painter.drawRoundedRect(tabRect, 3.0, 3.0);

        painter.setPen(QColor(0x66, 0x66, 0x66));
        painter.drawLine(QPointF(7.0, 10.0), QPointF(19.0, 10.0));
        painter.drawLine(QPointF(7.0, 13.0), QPointF(15.0, 13.0));

        painter.setPen(QPen(QColor(0x00, 0x66, 0xcc), 1.8));
        const QPointF moveCenter(14.0, 22.0);
        painter.drawLine(moveCenter + QPointF(-5.0, 0.0), moveCenter + QPointF(5.0, 0.0));
        painter.drawLine(moveCenter + QPointF(-5.0, 0.0), moveCenter + QPointF(-2.0, -2.5));
        painter.drawLine(moveCenter + QPointF(5.0, 0.0), moveCenter + QPointF(2.0, -2.5));

        painter.end();
        return QCursor(pixmap, kHotspotX, kHotspotY);
    }

} // namespace AL_MainWindow
