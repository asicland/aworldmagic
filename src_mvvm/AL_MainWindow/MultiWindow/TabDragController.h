#pragma once

#include <AL_MainWindow/BuildOptionsH.h>

namespace AL_MainWindow
{
    class DesignTabHostWindow;

    class AL_MAINWINDOW_EXPORT TabDragController : public QObject
    {
        Q_OBJECT

    public:
        explicit TabDragController(QObject* parent = nullptr);

        void RegisterTabWidget(QTabWidget* tabWidget);
        void UnregisterTabWidget(QTabWidget* tabWidget);
    
    protected:
        // Changed: 10.09.2026 — Tear-off emits indexOf(TabPage) after movable-tab reorder.
        bool eventFilter(QObject* target, QEvent* event) override;

    private:
        struct TabDragContext
        {
            QTabWidget* SourceTabWidget = nullptr;
            // Press-time page; index is resolved on release after movable tabs reorder. Added: 10.09.2026
            QWidget* TabPage = nullptr;
            int TabIndex = -1;
            QPoint PressGlobalPos;
            bool DragActive = false;
        };

        QTabWidget* FindTabWidgetByTabBar(QObject* tabBar) const;
        void ResetDragContext();
        bool IsTabTearOffAllowed(QTabWidget* tabWidget, int tabIndex) const;
        void BeginDragCursor();
        void EndDragCursor();

        QList<QTabWidget*> _RegisteredTabWidgets;
        TabDragContext _DragContext;
        bool _DragCursorActive = false;
    };

} // namespace AL_MainWindow
