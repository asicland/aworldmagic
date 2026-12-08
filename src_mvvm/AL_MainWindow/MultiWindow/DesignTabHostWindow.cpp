#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/Utils/AL_QWidget.h>
#include <AL_Signal2/AwmSignal2.h>

#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Widgets/TabDocument/TabDocument.h>

#include <AL_Interface/Model.h>
#include <AL_Factory/Mvvm.h>

#include <AL_MainWindow/MultiWindow/TabDragController.h>
#include <AL_MainWindow/MultiWindow/DesignTabSession.h>
#include <AL_MainWindow/MultiWindow/DesignTabHostWindow.h>

#include <AL_MainWindow/utility.h>

#include <UI/Editor/ComponentEditorEx/ComponentEditorShellContext.h>

namespace AL_MainWindow
{
    namespace
    {
        constexpr int kDefaultWidth = 1200;
        constexpr int kDefaultHeight = 800;
        constexpr int kDropOffsetX = 100;
        constexpr int kDropOffsetY = 20;
    }

    DesignTabHostWindow::DesignTabHostWindow(
        QSharedPointer<AL_Interface::ModelMain> modelMain,
        TabDragController* pTabDragController,
        DesignTabSession* session,
        QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos,
        QWidget* parent)
        : QMainWindow(parent)
        , _MainToolBar(AL_Factory::Mvvm::MainToolBar(modelMain, this))
        , _Session(session)
        , _pTabDragController(pTabDragController)
    {
        Q_ASSERT(_pTabDragController);
        Q_ASSERT(_Session != nullptr);

        resize(kDefaultWidth, kDefaultHeight);
        setWindowTitle(QStringLiteral("Detached Design Tab"));

        if (!globalPos.isNull()) {
            move(globalPos - QPoint(kDropOffsetX, kDropOffsetY));
        }

        auto* centralContainer = new QWidget(this);
        setCentralWidget(centralContainer);

        auto* mainLayout = new QVBoxLayout(centralContainer);
        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);

        _DrawingBoard = new AL_UI::DrawingBoard(centralContainer);
        _DrawingBoard->setMovable(true);
        _DrawingBoard->setTabsClosable(true);
        mainLayout->addWidget(_DrawingBoard);

        //Register
        _pTabDragController->RegisterTabWidget(_DrawingBoard);

        //Set Titel
        this->setWindowTitle(QStringLiteral("Detached Design Tab"));

        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDragAndDropFinished, this, &DesignTabHostWindow::slotWindowsDesignTabDragAndDropFinished);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabMoveCompleted, this, &DesignTabHostWindow::slotWindowsDesignTabMoveCompleted);

        connect(_DrawingBoard, &AL_UI::DrawingBoard::lastDocumentClosed, this, &DesignTabHostWindow::slotDrawingBoardLastDocumentClosed, Qt::UniqueConnection);
        connect(_DrawingBoard, &AL_UI::DrawingBoard::currentChanged,this, &DesignTabHostWindow::slotDrawingBoardCurrentDocumentChanged, Qt::UniqueConnection);
        connect(_DrawingBoard, &AL_UI::DrawingBoard::documentContentChanged, this, &DesignTabHostWindow::slotDrawingBoardDocumentContentChanged, Qt::UniqueConnection);
        connect(_DrawingBoard, &AL_UI::DrawingBoard::documentEditStateChanged,this, &DesignTabHostWindow::slotDrawingBoardDocumentContentChanged, Qt::UniqueConnection);

        // Changed: 14.10.2026 — Ctrl+S / Ctrl+Shift+S while this host is active.
        // Main File menu shortcuts are WindowShortcut on the primary window only.
        QShortcut* saveShortcut = new QShortcut(QKeySequence(Qt::ControlModifier | Qt::Key_S), this);
        saveShortcut->setContext(Qt::WindowShortcut);
        connect(saveShortcut, &QShortcut::activated, this, []() {
            emit AwmSignal2::GetInst()->signalWindowFileSaveCurrent();
        });

        QShortcut* saveAllShortcut = new QShortcut(
            QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_S), this);
        saveAllShortcut->setContext(Qt::WindowShortcut);
        connect(saveAllShortcut, &QShortcut::activated, this, []() {
            emit AwmSignal2::GetInst()->signalWindowFileSaveAll();
        });

        // Move the tab to this host window's drawing board

        Q_ASSERT(sourceTabWidget != nullptr);
        Q_ASSERT(tabIndex >= 0);
        Q_ASSERT(tabIndex < sourceTabWidget->count());

        AL_Comm::Utils::AL_QWidget::MoveTabByIndex(sourceTabWidget, tabIndex, this->_DrawingBoard);

        // Changed: 02.11.2026 — The source board blocks signals during the move, so
        // refresh its toolbar enable state. Do not emit the dock document signal.
        if (AL_UI::DrawingBoard* sourceBoard = dynamic_cast<AL_UI::DrawingBoard*>(sourceTabWidget))
        {
            Utility::slotDelegateDrawingBoardDocumentContentChanged(sourceBoard);
        }

        Utility::slotDelegateDrawingBoardDocumentContentChanged(_DrawingBoard);

        // Notify the session about the completed tab move
        AwmSignal2::GetInst()->signalWindowsDesignTabMoveCompleted(sourceTabWidget, tabIndex, this->_DrawingBoard);
    }

    AL_UI::DrawingBoard* DesignTabHostWindow::DrawingBoard() const
    {
        return _DrawingBoard;
    }

    bool DesignTabHostWindow::NavigateComponentBusInterfacePortMap(
        VLNV const& componentVlnv,
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (!_DrawingBoard || !Utility::ActivateTabDocumentByVlnv(_DrawingBoard, componentVlnv)) {
            return false;
        }

        QWidget* editorTab = _DrawingBoard->currentWidget();
        if (!AL_UI::NavigateToBusInterfacePortMap(
                editorTab, busInterfaceName, abstractionVlnv, logicalPortName)) {
            return false;
        }

        raise();
        activateWindow();
        return true;
    }

    //-----
    // Function: DesignTabHostWindow::TryNavigateBusInterfacePortMapOnOpenTabs()
    // Date: 10.09.2026
    // Walk open tabs and open Port Map when busIF name matches (no VLNV required).
    //-----
    bool DesignTabHostWindow::TryNavigateBusInterfacePortMapOnOpenTabs(
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (!_DrawingBoard || busInterfaceName.isEmpty()) {
            return false;
        }

        for (int i = 0; i < _DrawingBoard->count(); ++i) {
            QWidget* editorTab = _DrawingBoard->widget(i);
            if (!AL_UI::NavigateToBusInterfacePortMap(
                    editorTab, busInterfaceName, abstractionVlnv, logicalPortName)) {
                continue;
            }
            _DrawingBoard->setCurrentIndex(i);
            raise();
            activateWindow();
            return true;
        }
        return false;
    }

    /*DesignTabSession* DesignTabHostWindow::Session() const
    {
        return _Session;
    }*/

    int DesignTabHostWindow::GetDesignTabDocumentCount() const
    {
        return _DrawingBoard->count();
    }

    //-----
    // Function: DesignTabHostWindow::CloseAllDesignTabDocuments()
    // Changed: 09.09.2026 — Propagate DrawingBoard::closeAll() cancel result.
    //-----
    bool DesignTabHostWindow::CloseAllDesignTabDocuments()
    {
        return _DrawingBoard->CloseAll();
    }

    bool DesignTabHostWindow::IsGlobalPosInDesignTabl(const QPoint globalPos)
    {
        return AL_Comm::Utils::AL_QWidget::IsGlobalPosIn(this->_DrawingBoard, globalPos);
    }

    //-----
    // Function: DesignTabHostWindow::CloseIfNoTabsRemain()
    // Changed: 10.09.2026 — Public so DesignTabSession can close empty hosts after VLNV delete.
    //-----
    void DesignTabHostWindow::CloseIfNoTabsRemain()
    {
        if (_DrawingBoard == nullptr || !isVisible()) {
            return;
        }

        if (_DrawingBoard->count() == 0) {
            close();
        }
    }

    void DesignTabHostWindow::closeEvent(QCloseEvent* event)
    {
        Q_ASSERT(_Session != nullptr);
        
        _Session->UnregisterDetachedHost(this);

        disconnect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDragAndDropFinished, this, &DesignTabHostWindow::slotWindowsDesignTabDragAndDropFinished);
        disconnect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabMoveCompleted, this, &DesignTabHostWindow::slotWindowsDesignTabMoveCompleted);

        disconnect(_DrawingBoard, &AL_UI::DrawingBoard::lastDocumentClosed, this, &DesignTabHostWindow::slotDrawingBoardLastDocumentClosed);
        disconnect(_DrawingBoard, &AL_UI::DrawingBoard::currentChanged, this, &DesignTabHostWindow::slotDrawingBoardCurrentDocumentChanged);
        disconnect(_DrawingBoard, &AL_UI::DrawingBoard::documentContentChanged, this, &DesignTabHostWindow::slotDrawingBoardDocumentContentChanged);
        disconnect(_DrawingBoard, &AL_UI::DrawingBoard::documentEditStateChanged, this, &DesignTabHostWindow::slotDrawingBoardDocumentContentChanged);


        _pTabDragController->UnregisterTabWidget(_DrawingBoard);
        _DrawingBoard->CloseAll();

        QMainWindow::closeEvent(event);
        deleteLater();
    }

    void DesignTabHostWindow::changeEvent(QEvent* event)
    {
        if (event->type() == QEvent::ActivationChange 
            && isActiveWindow()) 
        {
            //_Session->SetActiveBoard(_DrawingBoard);
        }

        QMainWindow::changeEvent(event);
    }

    void DesignTabHostWindow::slotWindowsDesignTabDragAndDropFinished(QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos)
    {
        if (!isVisible()) {
            return;
        }
        
        Q_ASSERT(sourceTabWidget != nullptr);

		// Check if the global position is still within the source tab widget (i.e., the tab was not actually dragged out)
        if (AL_Comm::Utils::AL_QWidget::IsGlobalPosIn(sourceTabWidget, globalPos)) {
            return;
        }

		// Check if the global position is within this host window's drawing board
        if (!AL_Comm::Utils::AL_QWidget::IsGlobalPosIn(this->_DrawingBoard, globalPos)) {
            return;
        }

		// Move the tab to this host window's drawing board
        // Validate parameters
        Q_ASSERT(tabIndex >= 0);
        Q_ASSERT(tabIndex < sourceTabWidget->count());
        AL_Comm::Utils::AL_QWidget::MoveTabByIndex(sourceTabWidget, tabIndex, this->_DrawingBoard);

        // Changed: 02.11.2026 — The source board blocks signals during the move, so
        // refresh its toolbar enable state. Do not emit the dock document signal.
        if (AL_UI::DrawingBoard* sourceBoard = dynamic_cast<AL_UI::DrawingBoard*>(sourceTabWidget))
        {
            Utility::slotDelegateDrawingBoardDocumentContentChanged(sourceBoard);
        }

		// Notify the session about the completed tab move
		AwmSignal2::GetInst()->signalWindowsDesignTabMoveCompleted(sourceTabWidget, tabIndex, this->_DrawingBoard);
    }

    void DesignTabHostWindow::slotWindowsDesignTabMoveCompleted(QTabWidget* sourceTabWidget, int tabIndex, QTabWidget* destTabWidget)
    {
		// Validate parameters
        Q_ASSERT(sourceTabWidget != destTabWidget);
        Q_ASSERT(tabIndex >= 0);
		Q_ASSERT(tabIndex <= sourceTabWidget->count());  // Note: tabIndex can be equal to count() if the tab was moved from the end

        if(sourceTabWidget == this->_DrawingBoard) 
		{
            if (this->_DrawingBoard->count() == 0) 
            {
                CloseIfNoTabsRemain();
            }
            else
            {
                const int currentIndex = this->_DrawingBoard->currentIndex();
                if (currentIndex >= 0)
                {
                    QString tabText = this->_DrawingBoard->tabText(currentIndex);
                    this->setWindowTitle(tabText);
                }
            }
		}
    }

    void DesignTabHostWindow::slotDrawingBoardCurrentDocumentChanged(int index)
    {
		// Changed: 15.10.2026 — Tear-off tab change. isSenderMainWindow is false so docks repaint.
		Utility::slotDelegateDrawingBoardCurrentDocumentChanged(_DrawingBoard, index, false);
    }

    void DesignTabHostWindow::slotDrawingBoardDocumentContentChanged()
    {
		Utility::slotDelegateDrawingBoardDocumentContentChanged(_DrawingBoard);
    }

    void DesignTabHostWindow::slotDrawingBoardLastDocumentClosed()
    {
        CloseIfNoTabsRemain();
    }

} // namespace AL_MainWindow
