#pragma once

#include <AL_Comm/VLNV.h>

namespace AL_UI
{
	class DrawingBoard;
	class TabDocument;
}

namespace AL_MainWindow
{
    struct TabDocumentLookupResult
    {
        int TabIndex = -1;
        AL_UI::TabDocument* Document = nullptr;
    };

    class Utility : public QObject
    {
        Q_OBJECT

    public:
        Utility();

        static void createSingleDirectory(const QString& path);
        static bool copyDirectoryContents(const QString& sourcePath, const QString& destinationPath);
        static bool copyFile(QObject* parent, const QString& sourcePath, const QString& destinationPath);

        static TabDocumentLookupResult FindTabDocumentByVlnv(
            AL_UI::DrawingBoard* board, VLNV const& vlnv);
        static bool ActivateTabDocumentByVlnv(
            AL_UI::DrawingBoard* board, VLNV const& vlnv);

        /*!
         * DrawingBoard hosted by the toolbar window that sent a design click.
         * Added: 02.11.2026
         *
         * toolBarHostId 0, or a host that is the primary board's window, returns
         * primaryBoard. Any other host returns the child DrawingBoard whose
         * window() is that host.
         *
         * @param [in] toolBarHostId QMainWindow pointer, or 0 for the primary board.
         * @param [in] primaryBoard  Main window DrawingBoard.
         * @return The board for the click, or primaryBoard when the host has none.
         */
        static AL_UI::DrawingBoard* DrawingBoardForToolBarHost(
            quintptr toolBarHostId, AL_UI::DrawingBoard* primaryBoard);

        // Changed: 15.10.2026 — isSenderMainWindow is forwarded on signalWindowsDesignTabDocumentChanged.
        static bool slotDelegateDrawingBoardCurrentDocumentChanged(AL_UI::DrawingBoard* board, int index, bool isSenderMainWindow);
        static bool slotDelegateDrawingBoardDocumentContentChanged(AL_UI::DrawingBoard* board);
        static void UpdateZoomTools(AL_UI::DrawingBoard* board);
    };

}
