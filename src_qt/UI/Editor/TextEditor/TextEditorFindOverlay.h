#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{

    /*!
     * Changed: 10.11.2026 — Two rows. Search, next, menu, and close are on top.
     * Aa, ab, regex, and the scope combo are on the second row.
     * Changed: 10.11.2026 — One flat row matching the VS quick-find bar. ab, regex,
     * and the scope combo are visible only; find still uses this document and Aa.
     * Changed: 10.11.2026 — VS quick-find box: history combo, next, menu, close, and Aa.
     * The replace row and match-count label are gone. Search stays in this document.
     * Added: 10.11.2026
     *
     * Ctrl+F search overlay hosted on a text editor.
     * The widget itself is the dark box previously built inline as _overBox.
     * QTextEdit is the Qt parent and the document used for highlights.
     */
    class TextEditorFindOverlay : public QWidget
    {
        Q_OBJECT

    public:
        /*!
         * Changed: 10.11.2026 — Builds the search row above Aa, ab, regex, and scope.
         * Changed: 10.11.2026 — Builds one VS-style row instead of a second option row.
         * Changed: 10.11.2026 — Builds the quick-find rows instead of the replace row.
         * Added: 10.11.2026
         *
         * Build the search rows on editor.
         *
         * @param [in] editor Text editor. Qt parent of this overlay. Not owned separately.
         */
        explicit TextEditorFindOverlay(QTextEdit* editor);

        /*!
         * Drop this overlay from the shared history refresh list.
         * Added: 10.11.2026
         */
        ~TextEditorFindOverlay() override;

        /*!
         * Changed: 10.11.2026 — Copies a non-empty editor selection into the search field.
         * Show the overlay, focus the search field, and pin it to the editor's top-right.
         * Added: 10.11.2026
         */
        void ShowFind();

        /*!
         * Changed: 10.11.2026 — Hides the box and clears highlights. No count label or replace row.
         * Added: 10.11.2026
         *
         * Hide the overlay and clear highlights.
         */
        void HideFind();

        /*!
         * Size the box to its contents and move it to the editor's top-right.
         * Added: 10.11.2026
         */
        void RecalcLayout();

    protected:
        /*!
         * Changed: 10.11.2026 — Paints the blue focus line and handles Esc on the scope combo.
         * Changed: 10.11.2026 — Also handles Esc, F3, and Shift+F3 on the combo and the editor.
         * Added: 10.11.2026
         *
         * Enter finds the next match, Shift+Enter the previous. Tab inserts a tab.
         * F3 and Shift+F3 walk matches from the editor or the search combo.
         *
         * @param [in] obj Watched object. The search combo, its line edit, or the editor.
         * @param [in] event Event delivered to obj.
         * @return True when the key was consumed.
         */
        bool eventFilter(QObject* obj, QEvent* event) override;

        /*!
         * Paint the opaque bar. The editor style sheet would otherwise show through.
         * Added: 10.11.2026
         *
         * @param [in] event Paint event for this overlay.
         */
        void paintEvent(QPaintEvent* event) override;

    private:
        /*!
         * Changed: 10.11.2026 — Whole-word, regex, and scope controls are not read.
         * Case-sensitive find when Aa is checked. Empty flags match without case.
         * Added: 10.11.2026
         *
         * @return Flags passed to QTextDocument::find.
         */
        QTextDocument::FindFlags FindFlags() const;

        /*!
         * Text currently shown in the search combo.
         * Added: 10.11.2026
         *
         * @return Search string, possibly empty.
         */
        QString SearchText() const;

        /*!
         * Push a non-empty query to the front of the shared history, at most 20 entries.
         * Added: 10.11.2026
         */
        void RememberSearchText();

        /*!
         * Copy the shared history into this combo without changing the edited text.
         * Added: 10.11.2026
         */
        void RefreshHistoryItems();

        /*!
         * True when obj is the search combo or its line edit.
         * Added: 10.11.2026
         *
         * @param [in] obj Event target.
         * @return True for the combo and its line edit.
         */
        bool IsSearchField(QObject* obj) const;

        // Changed: 10.11.2026 — No longer used as a replace target.
        //! Document used for find and extra selections. Added: 10.11.2026
        QTextEdit* _EditorText;

        // Changed: 10.11.2026 — Stacks the search row over the Aa / scope row.
        // Changed: 10.11.2026 — Single row. The second option row is gone.
        //! Vertical stack of the search row and the option row. Added: 10.11.2026
        QVBoxLayout* _BarLayout;

        //! Editable search field with the shared history dropdown. Added: 10.11.2026
        QComboBox* _SearchCombo;
        //! Gray host that keeps the search field and its blue line together. Added: 10.11.2026
        QWidget* _SearchHost;
        //! Blue line under the search field while that field has focus. Added: 10.11.2026
        QWidget* _SearchFocusLine;
        //! Case-sensitive find when checked. Unchecked matches any case. Added: 10.11.2026
        QPushButton* _CaseButton;
        //! Whole-word toggle. Checked state is not used by find. Added: 10.11.2026
        QPushButton* _WholeWordButton;
        //! Regular-expression toggle. Checked state is not used by find. Added: 10.11.2026
        QPushButton* _RegexButton;
        //! Scope label. The selection does not change the search. Added: 10.11.2026
        QComboBox* _ScopeCombo;
        //! Hides the overlay and clears highlights. Added: 10.11.2026
        QPushButton* _CloseButton;
        //! Find Next. Added: 10.11.2026
        QPushButton* _SearchNext;
        //! Opens Find Next / Find Previous. Added: 10.11.2026
        QPushButton* _FindMenuButton;

        //! Cursors covering the current search hits. Added: 10.11.2026
        QList<QTextCursor> _SearchMatches;
        //! Index into _SearchMatches. -1 when there is no current hit. Added: 10.11.2026
        int _SearchMatchIndex;

        //! Shared find strings, newest first, at most 20. Added: 10.11.2026
        static QStringList _SearchHistory;
        //! Live overlays refreshed when the shared history changes. Added: 10.11.2026
        static QList<TextEditorFindOverlay*> _Instances;

    private slots:
        /*!
         * Changed: 10.11.2026 — Applies Aa as QTextDocument::FindCaseSensitively. No count label.
         * Added: 10.11.2026
         *
         * Collect matches for text and paint them on the editor.
         *
         * @param [in] text Search string. Empty clears highlights.
         */
        void slotSearchHighlight(const QString& text);

        /*!
         * Changed: 10.11.2026 — Records the query in the shared history before moving.
         * Added: 10.11.2026
         *
         * Move to the next match, wrapping to the first.
         */
        void slotSearchNext();

        /*!
         * Changed: 10.11.2026 — Records the query in the shared history before moving.
         * Added: 10.11.2026
         *
         * Move to the previous match, wrapping to the last.
         */
        void slotSearchPrev();

        /*!
         * Popup with Find Next (F3) and Find Previous (Shift+F3).
         * Added: 10.11.2026
         */
        void slotShowFindMenu();

        /*!
         * Re-run the current query after Aa is toggled.
         * Added: 10.11.2026
         */
        void slotCaseSensitivityChanged();

        /*!
         * Paint the current match in a stronger color and select it.
         * Added: 10.11.2026
         */
        void slotSearchUpdateHighlight();

        /*!
         * Re-run the search after the document changes, on the next event-loop turn.
         * Added: 10.11.2026
         */
        void slotDocumentContentsChanged();
    };

}
