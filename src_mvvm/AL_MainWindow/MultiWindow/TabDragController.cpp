#include <AL_MainWindow/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <UI/Widgets/TabDocument/TabDocument.h>

#include <AL_Interface/Model.h>
#include <AL_MainWindow/MultiWindow/TabDragController.h>
#include <AL_MainWindow/MultiWindow/TabDragCursor.h>

namespace AL_MainWindow
{
    namespace
    {
        constexpr int kDragThreshold = 10;
    }

    TabDragController::TabDragController(QObject* parent)
        : QObject(parent)
    {
    }

    void TabDragController::RegisterTabWidget(QTabWidget* tabWidget)
    {
        if (tabWidget == nullptr) {
            return;
        }

        UnregisterTabWidget(tabWidget);
                
        _RegisteredTabWidgets.append(tabWidget);

        tabWidget->tabBar()->installEventFilter(this);
    }

    void TabDragController::UnregisterTabWidget(QTabWidget* tabWidget)
    {
        if (tabWidget == nullptr) {
            return;
        }

        tabWidget->tabBar()->removeEventFilter(this);

        for (int i = _RegisteredTabWidgets.size() - 1; i >= 0; --i) {
            if (_RegisteredTabWidgets[i] == tabWidget) {
                _RegisteredTabWidgets.removeAt(i);
            }
        }

        if (_DragContext.SourceTabWidget == tabWidget) {
            ResetDragContext();
        }
    }

    bool TabDragController::IsTabTearOffAllowed(QTabWidget* tabWidget, int tabIndex) const
    {
        if (tabWidget == nullptr || tabIndex < 0 || tabIndex >= tabWidget->count()) {
            return false;
        }

        QWidget* page = tabWidget->widget(tabIndex);
        if (page == nullptr) {
            return false;
        }

        auto* document = dynamic_cast<AL_UI::TabDocument*>(page);
        // Changed: 18.09.2026 — Welcome may tear off like any other TabDocument.
        return document != nullptr;
    }

    void TabDragController::BeginDragCursor()
    {
        if (_DragCursorActive) {
            return;
        }

        QApplication::setOverrideCursor(TabDragCursor::RegisteredCursor());
        _DragCursorActive = true;
    }

    void TabDragController::EndDragCursor()
    {
        if (!_DragCursorActive) {
            return;
        }

        QApplication::restoreOverrideCursor();
        _DragCursorActive = false;
    }

    //-----
    // Function: TabDragController::eventFilter()
    // Changed: 10.09.2026 — Tear-off uses indexOf(TabPage) so movable-tab reorder
    // during drag does not emit a stale press-time tab index.
    //-----
    bool TabDragController::eventFilter(QObject* target, QEvent* event)
    {
        QTabWidget* tabWidget = FindTabWidgetByTabBar(target);
        if (tabWidget == nullptr) {
            return QObject::eventFilter(target, event);
        }

        //ALOGD(QStringLiteral("event->type()=%1").arg(event->type()));

        auto* tabBar = tabWidget->tabBar();

        if (event->type() == QEvent::MouseButtonPress) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() != Qt::LeftButton) {
                return QObject::eventFilter(target, event);
            }

            const int tabIndex = tabBar->tabAt(mouseEvent->pos());
            if (tabIndex < 0 || !IsTabTearOffAllowed(tabWidget, tabIndex)) {
                ResetDragContext();
                return QObject::eventFilter(target, event);
            }

            _DragContext.SourceTabWidget = tabWidget;
            // Changed: 10.09.2026 — Keep the page widget; movable tabs may change TabIndex before release.
            _DragContext.TabPage = tabWidget->widget(tabIndex);
            _DragContext.TabIndex = tabIndex;
            _DragContext.PressGlobalPos = mouseEvent->globalPosition().toPoint();
            _DragContext.DragActive = false;
            return QObject::eventFilter(target, event);
        }

        if (event->type() == QEvent::MouseMove) {
            if (_DragContext.SourceTabWidget == nullptr || _DragContext.TabPage == nullptr) {
                return QObject::eventFilter(target, event);
            }

            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if ((mouseEvent->buttons() & Qt::LeftButton) == 0) {
                return QObject::eventFilter(target, event);
            }

            const QPoint globalPos = mouseEvent->globalPosition().toPoint();
            const int distance = (globalPos - _DragContext.PressGlobalPos).manhattanLength();
            QWidget* sourceWindow = _DragContext.SourceTabWidget->window();
            if (distance > kDragThreshold && !sourceWindow->frameGeometry().contains(globalPos)) {
                if (!_DragContext.DragActive) {
                    _DragContext.DragActive = true;
                    BeginDragCursor();
                }
            }

            return QObject::eventFilter(target, event);
        }

        if (event->type() == QEvent::MouseButtonRelease) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() != Qt::LeftButton) {
                return QObject::eventFilter(target, event);
            }

            if (_DragContext.DragActive
                && _DragContext.SourceTabWidget != nullptr
                && _DragContext.TabPage != nullptr) {
                // Changed: 10.09.2026 — Resolve the live index after QTabBar reordering.
                const int tabIndex = _DragContext.SourceTabWidget->indexOf(_DragContext.TabPage);
                if (IsTabTearOffAllowed(_DragContext.SourceTabWidget, tabIndex)) {
                    emit AwmSignal2::GetInst()->signalWindowsDesignTabDragAndDropFinished(
                        _DragContext.SourceTabWidget,
                        tabIndex,
                        mouseEvent->globalPosition().toPoint());
                    ResetDragContext();
                    return true;
                }
            }

            ResetDragContext();
            return QObject::eventFilter(target, event);
        }

        return QObject::eventFilter(target, event);
    }

    QTabWidget* TabDragController::FindTabWidgetByTabBar(QObject* tabBar) const
    {
        for (auto entry : _RegisteredTabWidgets) 
        {
            if (entry->tabBar() == tabBar) {
                return entry;
            }
        }
        return nullptr;
    }

    void TabDragController::ResetDragContext()
    {
        EndDragCursor();
        _DragContext = {};
    }

} // namespace AL_MainWindow
