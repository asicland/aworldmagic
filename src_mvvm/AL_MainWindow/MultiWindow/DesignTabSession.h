#pragma once

#include <AL_MainWindow/BuildOptionsH.h>
#include <AL_Comm/VLNV.h>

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
    class DesignTabHostWindow;
    class MainWindow;
    class TabDragController;

    class AL_MAINWINDOW_EXPORT DesignTabSession : public QObject
    {
        Q_OBJECT

    private:
        QSharedPointer<AL_Interface::ModelMain> _ModelMain;
        TabDragController* _TabDragController = nullptr;
        QList<DesignTabHostWindow*> _DetachedHosts;
        
        //! Primary DesignTab (Main Window `designTabs_`) used as drop target. Added: 19.08.2026
        AL_UI::DrawingBoard* _PrimaryBoard = nullptr;

    public:
        explicit DesignTabSession(QTabWidget* pQTabWidgetMain, QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent = nullptr);
		
    private:
        //void SetActiveBoard(QTabWidget* board);






    public:
        //void Init(MainWindow* owner, AL_UI::DrawingBoard* primaryBoard);

        
        //void ReturnAllTabsToPrimary(DesignTabHostWindow* host);

        //AL_UI::DrawingBoard* PrimaryBoard() const;
        //AL_UI::DrawingBoard* ActiveBoard() const;
        //QList<AL_UI::DrawingBoard*> AllBoards() const;
        //AL_UI::DrawingBoard* FindBoardContaining(QWidget* page) const;

        // Changed: 09.09.2026 — Also closes primary board; returns false on Cancel.
        bool CloseAllDocuments();
        void CloseAllDetachedHosts();
		// Changed: 18.09.2026 — Count every tab including Welcome.
		// Changed: 09.09.2026 — Include primary DrawingBoard tab count.
		// Changed: 15.09.2026 — Treat only non-Welcome tabs; closeAll keeps Welcome open.
		bool IsDesignTabDocumentCountZero() const;
        void UnregisterDetachedHost(DesignTabHostWindow* hostWindow);

        /*!
         * Activate an already-open Welcome tab on the primary board or a detached host.
         * Added: 18.09.2026
         *
         * @return True when a Welcome tab was found and shown.
         */
        bool ActivateExistingWelcome() const;

        DesignTabHostWindow* FindDetachedHostContainingVlnv(VLNV const& vlnv) const;

        /*!
         * Try Port Map navigation on any open CompEditor tab (primary + detached).
         * Added: 10.09.2026
         *
         * Used when log context has busIF but component VLNV is unknown/invalid.
         *
         * @return True when a matching Bus IF Port Map tab was shown.
         */
        bool TryNavigateBusInterfacePortMapOnOpenEditors(
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName);

        /*!
         * Close TabDocuments matching the VLNVs on the primary board and detached hosts.
         * Added: 10.09.2026
         *
         * @param [in] vlnvList Identifying VLNVs of documents to close.
         */
        void CloseDocumentsByVlnv(QList<VLNV> const& vlnvList);
            
    
    private:
        enum class DropTargetKind
        {
            Primary,
            ExistingHost,
            NewHost
        };

        struct DropTarget
        {
            DropTargetKind Kind = DropTargetKind::NewHost;
            QTabWidget* pTabWidget = nullptr;
        };

        //bool MoveTabByIndex(QTabWidget* from, int index, QTabWidget* to);
        //DesignTabHostWindow* CreateDetachedHost(const QPoint& globalPos);
        //void RegisterDetachedHost(DesignTabHostWindow* hostWindow);
        //void CleanupEmptyHost(QTabWidget* sourceTabWidget);
        //DesignTabHostWindow* FindHostByTabWidget(QTabWidget* tabWidget) const;
        //bool IsGlobalPosInTabWidget(const QTabWidget* tabWidget, const QPoint& globalPos) const;
        //DropTarget ResolveDropTarget(const QPoint& globalPos, QTabWidget* sourceTabWidget) const;
        //void HandleTabDrop(QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos);
        //void RegisterDrawingBoard(AL_UI::DrawingBoard* board);
        //void UpdateHostWindowTitle(DesignTabHostWindow* hostWindow);

        //MainWindow* _Owner = nullptr;
        //AL_UI::DrawingBoard* _PrimaryBoard = nullptr;
        //AL_UI::DrawingBoard* _ActiveBoard = nullptr;
        
        
    private slots:
        void slotWindowsDesignTabDragAndDropFinished(QTabWidget* sourceTabWidget, int tabIndex, const QPoint& globalPos);
        /*!
         * Close matching design tabs after G-Lib Delete this VLNV Continue.
         * Added: 10.09.2026
         *
         * @param [in] vlnvList Identifying VLNVs of documents to close.
         */
        void slotWindowsCloseDesignTabsByVlnv(QList<VLNV> const& vlnvList);

    };

} // namespace AL_MainWindow
