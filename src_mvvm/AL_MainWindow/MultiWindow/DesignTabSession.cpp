#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/Utils/AL_QWidget.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Interface/Model.h>

#include <AL_MainWindow/MultiWindow/DesignTabSession.h>
#include <AL_MainWindow/MultiWindow/DesignTabHostWindow.h>
#include <AL_MainWindow/MultiWindow/TabDragController.h>
#include <AL_MainWindow/utility.h>

#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorShellContext.h>
#include <UI/Widgets/TabDocument/TabDocument.h>

namespace AL_MainWindow
{
    DesignTabSession::DesignTabSession(QTabWidget* pQTabWidgetMain, QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent)
        : QObject(parent)
        , _TabDragController(new TabDragController(this))
        , _ModelMain(modelMain)
    {
		Q_ASSERT(pQTabWidgetMain != nullptr);
        _TabDragController->RegisterTabWidget(pQTabWidgetMain);

        // Changed: 19.08.2026 — Cache the primary DrawingBoard for drag&drop target detection.
        _PrimaryBoard = dynamic_cast<AL_UI::DrawingBoard*>(pQTabWidgetMain);
        Q_ASSERT(_PrimaryBoard != nullptr);

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDragAndDropFinished, this, &DesignTabSession::slotWindowsDesignTabDragAndDropFinished);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsCloseDesignTabsByVlnv, this, &DesignTabSession::slotWindowsCloseDesignTabsByVlnv);
    }

    void DesignTabSession::slotWindowsDesignTabDragAndDropFinished(QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos)
    {
        // Validate parameters
        Q_ASSERT(sourceTabWidget != nullptr);
        Q_ASSERT(tabIndex >= 0);
        Q_ASSERT(tabIndex < sourceTabWidget->count());

        // Check if the global position is still within the source tab widget (i.e., the tab was not actually dragged out)
        if (AL_Comm::Utils::AL_QWidget::IsGlobalPosIn(sourceTabWidget, globalPos)) {
            return;
        }
        
		// Check if the global position is within any of the detached host windows (i.e., the tab was dropped into an existing host)
        for (DesignTabHostWindow* hostWindow : _DetachedHosts) {
            if (!hostWindow->isVisible()) {
                continue;
            }
            if (hostWindow->IsGlobalPosInDesignTabl(globalPos)) {
                return;
            }
        }

        // Changed: 19.08.2026 — Support dropping a detached tab back onto the primary (main) designTabs_.
        if (_PrimaryBoard != nullptr && AL_Comm::Utils::AL_QWidget::IsGlobalPosIn(_PrimaryBoard, globalPos)) {
            if (sourceTabWidget != _PrimaryBoard) {
                AL_Comm::Utils::AL_QWidget::MoveTabByIndex(sourceTabWidget, tabIndex, _PrimaryBoard);

                // Changed: 02.11.2026 — The source board blocks signals during the move, so
                // refresh its toolbar enable state before an empty host closes.
                if (AL_UI::DrawingBoard* sourceBoard = dynamic_cast<AL_UI::DrawingBoard*>(sourceTabWidget))
                {
                    Utility::slotDelegateDrawingBoardDocumentContentChanged(sourceBoard);
                }

                // Close the source detached host if it becomes empty.
                // Changed: 19.08.2026 — Pick the host first, then close it to avoid mutating _DetachedHosts during iteration.
                DesignTabHostWindow* hostToClose = nullptr;
                for (DesignTabHostWindow* hostWindow : _DetachedHosts) {
                    if (hostWindow == nullptr) {
                        continue;
                    }

                    if (hostWindow->DrawingBoard() == sourceTabWidget && hostWindow->GetDesignTabDocumentCount() == 0) {
                        hostToClose = hostWindow;
                        break;
                    }
                }

                if (hostToClose != nullptr) {
                    hostToClose->close();
                }
            }

            return;
        }

        auto* hostWindow = new DesignTabHostWindow(
            _ModelMain, _TabDragController, this,
            sourceTabWidget, tabIndex, globalPos, nullptr);
        _DetachedHosts.append(hostWindow);
        hostWindow->show();
    }

    void DesignTabSession::UnregisterDetachedHost(DesignTabHostWindow* hostWindow)
    {
        if (hostWindow == nullptr) {
            return;
        }

        _DetachedHosts.removeAll(hostWindow);
              
    }
        
    // Changed: 18.09.2026 — Count Welcome as a normal document.
    // Changed: 09.09.2026 — Include primary DrawingBoard tab count.
    // Changed: 15.09.2026 — Ignore Welcome tabs (closeAll keeps them open).
    bool DesignTabSession::IsDesignTabDocumentCountZero() const
    {
        int docCount = (_PrimaryBoard != nullptr) ? _PrimaryBoard->count() : 0;

        for (auto* window : _DetachedHosts)
        {
            if (window == nullptr)
            {
                continue;
            }
            AL_UI::DrawingBoard* board = window->DrawingBoard();
            if (board != nullptr)
            {
                docCount += board->count();
            }
        }

        return (docCount == 0);
    }

    //-----
    // Function: DesignTabSession::ActivateExistingWelcome()
    // Date: 18.09.2026
    // Show an already-open Welcome tab instead of creating a second one.
    //-----
    bool DesignTabSession::ActivateExistingWelcome() const
    {
        auto tryActivateWelcome = [](AL_UI::DrawingBoard* board) -> bool
        {
            if (board == nullptr)
            {
                return false;
            }

            for (int i = 0; i < board->count(); ++i)
            {
                auto* document = dynamic_cast<AL_UI::TabDocument*>(board->widget(i));
                if (document == nullptr || document->getWhatWindowIsThis() != AL_UI::TabDocument::WELCOME)
                {
                    continue;
                }

                board->setCurrentIndex(i);
                if (QWidget* hostWindow = board->window())
                {
                    hostWindow->raise();
                    hostWindow->activateWindow();
                }
                return true;
            }

            return false;
        };

        if (tryActivateWelcome(_PrimaryBoard))
        {
            return true;
        }

        for (auto* window : _DetachedHosts)
        {
            if (window != nullptr && tryActivateWelcome(window->DrawingBoard()))
            {
                return true;
            }
        }

        return false;
    }

    //-----
    // Function: DesignTabSession::CloseAllDocuments()
    // Changed: 09.09.2026 — Close primary board first, then detached hosts; return false on Cancel.
    //-----
    bool DesignTabSession::CloseAllDocuments()
    {
        if (_PrimaryBoard != nullptr && !_PrimaryBoard->CloseAll())
        {
            return false;
        }

        for (auto* window : _DetachedHosts)
        {
            if (window != nullptr && !window->CloseAllDesignTabDocuments())
            {
                return false;
            }
        }

        return true;
    }

    void DesignTabSession::CloseAllDetachedHosts()
    {
        const QList<DesignTabHostWindow*> hosts = _DetachedHosts;
        for (DesignTabHostWindow* hostWindow : hosts) {
            if (hostWindow == nullptr) {
                continue;
            }

            UnregisterDetachedHost(hostWindow);
            hostWindow->hide();
            hostWindow->close();
            hostWindow->deleteLater();
        }
    }

    DesignTabHostWindow* DesignTabSession::FindDetachedHostContainingVlnv(VLNV const& vlnv) const
    {
        if (!vlnv.isValid()) {
            return nullptr;
        }

        for (DesignTabHostWindow* hostWindow : _DetachedHosts) {
            if (hostWindow == nullptr || !hostWindow->isVisible()) {
                continue;
            }

            AL_UI::DrawingBoard* board = hostWindow->DrawingBoard();
            if (board && Utility::FindTabDocumentByVlnv(board, vlnv).Document != nullptr) {
                return hostWindow;
            }
        }

        return nullptr;
    }

    //-----
    // Function: DesignTabSession::TryNavigateBusInterfacePortMapOnOpenEditors()
    // Date: 10.09.2026
    // Primary board first, then visible detached hosts (comp=[unknown] log fallback).
    //-----
    bool DesignTabSession::TryNavigateBusInterfacePortMapOnOpenEditors(
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (busInterfaceName.isEmpty()) {
            return false;
        }

        if (_PrimaryBoard != nullptr) {
            for (int i = 0; i < _PrimaryBoard->count(); ++i) {
                QWidget* editorTab = _PrimaryBoard->widget(i);
                if (!AL_UI::NavigateToBusInterfacePortMap(
                        editorTab, busInterfaceName, abstractionVlnv, logicalPortName)) {
                    continue;
                }
                _PrimaryBoard->setCurrentIndex(i);
                return true;
            }
        }

        for (DesignTabHostWindow* hostWindow : _DetachedHosts) {
            if (hostWindow == nullptr || !hostWindow->isVisible()) {
                continue;
            }
            if (hostWindow->TryNavigateBusInterfacePortMapOnOpenTabs(
                    busInterfaceName, abstractionVlnv, logicalPortName)) {
                return true;
            }
        }

        return false;
    }

    //-----
    // Function: DesignTabSession::CloseDocumentsByVlnv()
    // Date: 10.09.2026
    // Close matching tabs on the primary board and every detached host, then
    // close empty host windows.
    //-----
    void DesignTabSession::CloseDocumentsByVlnv(QList<VLNV> const& vlnvList)
    {
        if (_PrimaryBoard != nullptr)
        {
            _PrimaryBoard->CloseDocumentsByVlnv(vlnvList);
        }

        const QList<DesignTabHostWindow*> hosts = _DetachedHosts;
        for (DesignTabHostWindow* hostWindow : hosts)
        {
            if (hostWindow == nullptr)
            {
                continue;
            }

            AL_UI::DrawingBoard* board = hostWindow->DrawingBoard();
            if (board != nullptr)
            {
                board->CloseDocumentsByVlnv(vlnvList);
            }

            hostWindow->CloseIfNoTabsRemain();
        }
    }

    //-----
    // Function: DesignTabSession::slotWindowsCloseDesignTabsByVlnv()
    // Date: 10.09.2026
    // Handle G-Lib delete Continue: close editors for the VLNVs about to be removed.
    //-----
    void DesignTabSession::slotWindowsCloseDesignTabsByVlnv(QList<VLNV> const& vlnvList)
    {
        CloseDocumentsByVlnv(vlnvList);
    }

    /*bool DesignTabSession::MoveTabByIndex(QTabWidget* from, int index, QTabWidget* to)
    {
        if (from == nullptr || to == nullptr || from == to) {
            return false;
        }

        if (index < 0 || index >= from->count()) {
            return false;
        }

        QWidget* tabPage = from->widget(index);
        const QString label = from->tabText(index);
        from->removeTab(index);
        const int newIndex = to->addTab(tabPage, label);
        to->setCurrentIndex(newIndex);

        if (AL_UI::DrawingBoard* toBoard = dynamic_cast<AL_UI::DrawingBoard*>(to)) {
            SetActiveBoard(toBoard);
        }

        if (DesignTabHostWindow* host = FindHostByTabWidget(to)) {
            UpdateHostWindowTitle(host);
        }

        return true;
    }*/

    /*DesignTabHostWindow* DesignTabSession::CreateDetachedHost(const QPoint& globalPos)
    {
        auto* hostWindow = new DesignTabHostWindow(_ModelMain, _TabDragController, globalPos, this);
        _DetachedHosts.append(hostWindow);
        hostWindow->show();
        return hostWindow;
    }*/

    /*void DesignTabSession::RegisterDetachedHost(DesignTabHostWindow* hostWindow)
    {
        if (hostWindow == nullptr || _DetachedHosts.contains(hostWindow)) {
            return;
        }

        _DetachedHosts.append(hostWindow);
        RegisterDrawingBoard(hostWindow->DrawingBoard());
        _TabDragController->RegisterTabWidget(hostWindow->DrawingBoard(), hostWindow);
        UpdateHostWindowTitle(hostWindow);
    }*/

    /*void DesignTabSession::UnregisterDetachedHost(DesignTabHostWindow* hostWindow)
    {
        if (hostWindow == nullptr) {
            return;
        }

        _DetachedHosts.removeAll(hostWindow);

        AL_UI::DrawingBoard* board = hostWindow->DrawingBoard();
        _AllBoards.removeAll(board);
        _TabDragController->UnregisterTabWidget(board);

        if (_ActiveBoard == board) {
            SetActiveBoard(_PrimaryBoard);
        }
    }*/

    /*void DesignTabSession::CleanupEmptyHost(QTabWidget* sourceTabWidget)
    {
        DesignTabHostWindow* hostWindow = FindHostByTabWidget(sourceTabWidget);
        if (hostWindow == nullptr) {
            return;
        }

        if (hostWindow->DrawingBoard()->count() == 0) {
            UnregisterDetachedHost(hostWindow);
            hostWindow->close();
        }
    }*/

    /*DesignTabHostWindow* DesignTabSession::FindHostByTabWidget(QTabWidget* tabWidget) const
    {
        for (DesignTabHostWindow* hostWindow : _DetachedHosts) {
            if (hostWindow->DrawingBoard() == tabWidget) {
                return hostWindow;
            }
        }
        return nullptr;
    }*/

    /*bool DesignTabSession::IsGlobalPosInTabWidget(const QTabWidget* tabWidget, const QPoint& globalPos) const
    {
        if (tabWidget == nullptr) {
            return false;
        }

        const QRect tabAreaRect = tabWidget->rect();
        const QPoint topLeft = tabWidget->mapToGlobal(tabAreaRect.topLeft());
        const QRect globalRect(topLeft, tabAreaRect.size());
        return globalRect.contains(globalPos);
    }*/

    /*DesignTabSession::DropTarget DesignTabSession::ResolveDropTarget(
        const QPoint& globalPos,
        QTabWidget* sourceTabWidget) const
    {
        DropTarget dropTarget;

        if (IsGlobalPosInTabWidget(_PrimaryBoard, globalPos)) {
            dropTarget.Kind = DropTargetKind::Primary;
            return dropTarget;
        }

        for (QTabWidget* pTabWidget : _AllBoards) {
            if (pTabWidget == sourceTabWidget) {
                continue;
            }

            if (IsGlobalPosInTabWidget(pTabWidget, globalPos)) {
                dropTarget.Kind = DropTargetKind::ExistingHost;
                dropTarget.pTabWidget = pTabWidget;
                return dropTarget;
            }
        }

        dropTarget.Kind = DropTargetKind::NewHost;
        return dropTarget;
    }*/

    /*void DesignTabSession::HandleTabDrop(
        QTabWidget* sourceTabWidget,
        int tabIndex,
        const QPoint& globalPos)
    {
        if (sourceTabWidget == nullptr || tabIndex < 0 || tabIndex >= sourceTabWidget->count()) {
            return;
        }

        if (IsGlobalPosInTabWidget(sourceTabWidget, globalPos)) {
            return;
        }

        const DropTarget dropTarget = ResolveDropTarget(globalPos, sourceTabWidget);

        switch (dropTarget.Kind) {
        case DropTargetKind::Primary:
            if (sourceTabWidget == _PrimaryBoard) {
                return;
            }
            MoveTabByIndex(sourceTabWidget, tabIndex, _PrimaryBoard);
            CleanupEmptyHost(sourceTabWidget);
            break;
        case DropTargetKind::ExistingHost:
            if (dropTarget.HostWindow == nullptr) {
                return;
            }
            MoveTabByIndex(sourceTabWidget, tabIndex, dropTarget.HostWindow->DrawingBoard());
            CleanupEmptyHost(sourceTabWidget);
            break;
        case DropTargetKind::NewHost:
        {
            DesignTabHostWindow* hostWindow = CreateDetachedHost(globalPos);
            MoveTabByIndex(sourceTabWidget, tabIndex, hostWindow->DrawingBoard());
            CleanupEmptyHost(sourceTabWidget);
            break;
        }
        }
    }*/

    /*void DesignTabSession::ReturnAllTabsToPrimary(DesignTabHostWindow* host)
    {
        if (host == nullptr || _PrimaryBoard == nullptr) {
            return;
        }

        AL_UI::DrawingBoard* hostBoard = host->DrawingBoard();
        while (hostBoard->count() > 0) {
            MoveTabByIndex(hostBoard, 0, _PrimaryBoard);
        }

        UnregisterDetachedHost(host);
    }
*/
    /*void DesignTabSession::UpdateHostWindowTitle(DesignTabHostWindow* hostWindow)
    {
        if (hostWindow == nullptr) {
            return;
        }

        AL_UI::DrawingBoard* board = hostWindow->DrawingBoard();
        if (board == nullptr || board->count() == 0) {
            hostWindow->setWindowTitle(QStringLiteral("Detached Design Tab"));
            return;
        }

        if (auto* doc = dynamic_cast<AL_UI::TabDocument*>(board->currentWidget())) {
            hostWindow->setWindowTitle(doc->getTitle());
        }
        else if (auto* doc = dynamic_cast<AL_UI::TabDocument*>(board->widget(0))) {
            hostWindow->setWindowTitle(doc->getTitle());
        }
    }*/

} // namespace AL_MainWindow
