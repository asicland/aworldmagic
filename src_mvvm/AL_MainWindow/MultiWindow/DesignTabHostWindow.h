#pragma once

#include <AL_MainWindow/BuildOptionsH.h>
#include <AL_Comm/VLNV.h>
#include <AL_Interface/View.h>

namespace AL_UI
{
    class DrawingBoard;
}

namespace AL_Interface
{
    class ModelMain;
}

namespace AL_MainWindow
{
    class DesignTabSession;
    class TabDragController;

    class AL_MAINWINDOW_EXPORT DesignTabHostWindow : public QMainWindow
    {
        Q_OBJECT

    private:
        QSharedPointer<AL_Interface::View> _MainToolBar;

    public:
        explicit DesignTabHostWindow(
            QSharedPointer<AL_Interface::ModelMain> modelMain,
            TabDragController* pTabDragController,
            DesignTabSession* session,
            QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos,
            QWidget* parent);
        ~DesignTabHostWindow() override = default;

        AL_UI::DrawingBoard* DrawingBoard() const;

        bool NavigateComponentBusInterfacePortMap(
            VLNV const& componentVlnv,
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName);

        /*!
         * Try Port Map navigation on each open tab without requiring a component VLNV.
         * Added: 10.09.2026
         */
        bool TryNavigateBusInterfacePortMapOnOpenTabs(
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName);

        //AL_UI::DrawingBoard* DrawingBoard() const;
        //DesignTabSession* Session() const;

    protected:
        void closeEvent(QCloseEvent* event) override;
        void changeEvent(QEvent* event) override;

    private:
        DesignTabSession* _Session = nullptr;
        TabDragController* _pTabDragController;
        AL_UI::DrawingBoard* _DrawingBoard = nullptr;

    public:
        bool IsGlobalPosInDesignTabl(const QPoint globalPos);
		int GetDesignTabDocumentCount() const;
		// Changed: 09.09.2026 — Returns false if closeAll was cancelled.
		bool CloseAllDesignTabDocuments();
		//! Close this host if the drawing board has no remaining tabs. Added: 10.09.2026
		void CloseIfNoTabsRemain();

    private slots:
        void slotWindowsDesignTabDragAndDropFinished(QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos);
        void slotWindowsDesignTabMoveCompleted(QTabWidget* sourceTabWidget, int tabIndex, QTabWidget* destTabWidget);

        void slotDrawingBoardCurrentDocumentChanged(int index);
        void slotDrawingBoardDocumentContentChanged();
        void slotDrawingBoardLastDocumentClosed();
    };

} // namespace AL_MainWindow
