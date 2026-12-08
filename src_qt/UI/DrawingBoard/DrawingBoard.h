//-----------------------------------------------------------------------------
// File: DrawingBoard.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 28.3.2012
//
// Description:
// The drawing board for holding various IP-XACT documents.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{
    class TabDocument;

    //-----------------------------------------------------------------------------
    //! The drawing board for holding various IP-XACT documents.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT DrawingBoard : public QTabWidget
    {
        Q_OBJECT

    public:
        /*!
         *  The constructor.
         *
         *      @param [in] parent  The parent widget.
         */
        DrawingBoard(QWidget* parent = 0);

        //! The destructor.
        virtual ~DrawingBoard() = default;
       
        /*!
         *  Registers a tab document (connects common signals etc.).
         *
         *      @param [in] doc            The document to register.
         */
        void addAndOpenDocument(TabDocument* doc);
        void addAndOpenDocument_Console(TabDocument* doc);

        //! Apply program settings to all open documents.
        void applySettings();

        void gotoLineCurrentTextDocument(int lineNum);

    public slots:
    
        //! Saves the currently open document.
        void saveCurrentDocument();

        //! Saves the currently open document under a different name.
        void saveCurrentDocumentAs();

        //! Saves all open documents.
        void saveAll();

        //! Prints the currently open document.
        void printCurrentDocument();

        /*!
         *  Exports the currently open document as a screenshot.
         */
        void exportCurrentDocumentAsImage();

        //! Refreshes the currently open document.
        void refreshCurrentDocument();

        /*!
         *  Closes and removes the document at given index.
         *
         *      @param [in] index   The document index to close.
         */
        void closeAndRemoveDocument(int index);
        void closeAndRemoveDocument_Console(int index);

        //! Closes all open documents.
        // Changed: 18.09.2026 — Welcome is a normal tab; no longer skipped.
        // Changed: 09.09.2026 — Returns false if the user cancels or a tab refuses to close.
        // Changed: 15.09.2026 — Skips TabDocument::WELCOME so Project Close keeps Welcome open.
        bool CloseAll();

        /*!
         * Close TabDocuments whose identifying VLNV is in vlnvList.
         * Added: 10.09.2026
         *
         * Dirty documents are discarded (no save prompt) so G-Lib delete can
         * close editors before removing files.
         *
         * @param [in] vlnvList VLNVs whose open tabs should be closed.
         */
        void CloseDocumentsByVlnv(QList<VLNV> const& vlnvList);

    protected:
    
        /*!
         *  Filters and handles keyboard shortcut events.
         */
        virtual bool event(QEvent* event);

        /*!
         *  Filters the events for given target. Used to create context menu for closing tabs.
         *
         *      @param [in] target      The target object whose event to filter.
         *      @param [in] event       The event captured before passing to target.
         *
         *      @return True, if the event was filtered and should not be passed further, otherwise false.
         */
        virtual bool eventFilter(QObject* target, QEvent* event);

    signals:

        //! Emitted to notify the user.
        //void inputMessage(QString const& message);

        //! Emitted to notify the user.
        //void noticeMessage(QString const& message);
    
        //! Emitted to notify the user of an error.
        //void errorMessage(QString const& message);

        //! Emitted to notify the user of an error.
        //void undefinedMessage(QString const& message);
        
        //! Emitted when document content has changed.
        void documentContentChanged();
 
        //! Emitted when document modified state has changed.
        void documentModifiedChanged(bool);

        //! Emitted when document undo/redo state has changed.
        void documentEditStateChanged();

        //! Emitted when the last document has been closed.
        void lastDocumentClosed();

    private slots:

        // Changed: 14.10.2026 — Renamed from onDocumentTitleChanged. AWM slot prefix.
        //! Called when the title of a document changes.
        void slotDocumentTitleChanged(TabDocument* document, QString const& newTitle);

        // Changed: 15.10.2026 — AwmSignal2 passes QWidget*. Skip the saved document and refresh related tabs on this board.
        // Changed: 14.10.2026 — Renamed from onDocumentSaved. AWM slot prefix.
        //! Called when a document has been saved.
        void slotDocumentSaved(QWidget* document);

        void slotTabDocumentContentChanged();
        void slotTabDocumentModifiedChanged(bool);

    private:
        // Disable copying.
        DrawingBoard(DrawingBoard const& rhs);
        DrawingBoard& operator=(DrawingBoard const& rhs);
   
        /*!
         *  Checks if the current document should be saved. If the document contains errors, prompts the user.
         *
         *      @param [in] doc   The document to save.
         *
         *      @return True, if the document should be saved, otherwise false.
         */
        bool shouldSave(TabDocument* doc);

        // Changed: 06.11.2026 — Both tab kinds also offer Project Path (open project root).
        /*!
         * Append Copy to Clipboard under Close All Tabs when the tab can be copied.
         * Added: 19.10.2026
         *
         * Text-editor tabs offer path fields. Component, Bus, AbsDef, and HW
         * Design tabs offer VLNV fields. Both include Project Path, the open
         * project directory. Welcome and an empty tab bar do not.
         *
         * @param [in] contextMenu Menu already containing Close All Tabs.
         * @param [in] document    Right-clicked tab, or null.
         */
        void AddCopyToClipboardMenu(QMenu& contextMenu, TabDocument* document);

        /*!
         * Append Open XML under Copy to Clipboard for IP-XACT editor tabs.
         * Added: 30.10.2026
         *
         * Component, Bus, and AbsDef tabs offer the document .xml pair.
         * An HW Design tab offers the same six items as the Project Design tree.
         * The click emits the existing library or design Open XML signal.
         *
         * @param [in] contextMenu Menu that already contains Copy to Clipboard.
         * @param [in] document    Right-clicked tab. Caller has a valid identifying VLNV.
         */
        void AddOpenXmlMenu(QMenu& contextMenu, TabDocument* document);

    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'


