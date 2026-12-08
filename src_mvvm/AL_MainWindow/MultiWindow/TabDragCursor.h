#pragma once

#include <AL_MainWindow/BuildOptionsH.h>

namespace AL_MainWindow
{
    class AL_MAINWINDOW_EXPORT TabDragCursor
    {
    public:
        static const QCursor& RegisteredCursor();

    private:
        static QCursor CreateCursor();
    };

} // namespace AL_MainWindow
