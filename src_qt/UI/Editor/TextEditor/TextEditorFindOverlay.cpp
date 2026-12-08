#include <UI/BuildOptions.h>

#include "TextEditorFindOverlay.h"

namespace AL_UI
{

    QStringList TextEditorFindOverlay::_SearchHistory;
    QList<TextEditorFindOverlay*> TextEditorFindOverlay::_Instances;

    // Changed: 10.11.2026 — Row 1 is search, next, menu, close. Row 2 is Aa, ab, regex, scope.
    //-----
    // Function: TextEditorFindOverlay::TextEditorFindOverlay()
    // Changed: 10.11.2026 — Quick-find rows: history combo, next, menu, close, and Aa.
    // Date: 10.11.2026
    // Builds the Ctrl+F overlay on editor: search row, hidden replace row, and
    // the connections that used to live on TextEditorSyntaxHighlighter.
    //-----
    TextEditorFindOverlay::TextEditorFindOverlay(QTextEdit* editor)
        : QWidget(editor)
        , _EditorText(editor)
        , _BarLayout(nullptr)
        , _SearchCombo(nullptr)
        , _SearchHost(nullptr)
        , _SearchFocusLine(nullptr)
        , _CaseButton(nullptr)
        , _WholeWordButton(nullptr)
        , _RegexButton(nullptr)
        , _ScopeCombo(nullptr)
        , _CloseButton(nullptr)
        , _SearchNext(nullptr)
        , _FindMenuButton(nullptr)
        , _SearchMatchIndex(-1)
    {
        // Changed: 10.11.2026 — Opaque VS bar. A borderless QWidget does not paint a style-sheet fill.
        setObjectName(QStringLiteral("TextEditorFindOverlay"));
        setAttribute(Qt::WA_StyledBackground, true);
        setAutoFillBackground(true);
        // Window color used when the style sheet does not fill this QWidget. Added: 10.11.2026
        QPalette barPalette = palette();
        barPalette.setColor(QPalette::Window, QColor(0x25, 0x25, 0x26));
        setPalette(barPalette);
        setFont(QFont(QStringLiteral("Segoe UI"), 9));
        setStyleSheet(QStringLiteral("#TextEditorFindOverlay { background-color: #252526; border: none; }"));
        // Changed: 10.11.2026 — Sit on the viewport so the document paint cannot cover the bar.
        setParent(editor->viewport());
        raise();

        // Flat 22px icon button for the find bar. Added: 10.11.2026
        auto flatButton = [](QString const& text, int width) {
            QPushButton* button = new QPushButton(text);
            button->setFlat(true);
            button->setFocusPolicy(Qt::NoFocus);
            button->setFixedSize(width, 22);
            button->setCursor(Qt::ArrowCursor);
            button->setAttribute(Qt::WA_StyledBackground, true);
            // Changed: 10.11.2026 — Theme QPushButton min-width is 100px and stretches this bar.
            button->setStyleSheet(QString(
                "QPushButton { background-color: transparent; color: #cccccc; border: none;"
                " padding: 0px; margin: 0px;"
                " min-width: %1px; max-width: %1px; min-height: 22px; max-height: 22px; }"
                "QPushButton:hover { background-color: #3e3e42; }"
                "QPushButton:checked { background-color: #3e3e42; }").arg(width));
            return button;
        };

        // Chevron drawn on top of a combo. The editor style sheet hides the native arrow. Added: 10.11.2026
        auto comboArrow = [](QComboBox* combo) {
            QLabel* arrow = new QLabel(QStringLiteral("\u25BE"), combo);
            arrow->setAttribute(Qt::WA_TransparentForMouseEvents);
            arrow->setAlignment(Qt::AlignCenter);
            arrow->setStyleSheet(QStringLiteral("color: #cccccc; background: transparent; border: none;"));
            arrow->setObjectName(QStringLiteral("findArrow"));
            arrow->setGeometry(combo->width() - 16, 0, 14, combo->height());
            return arrow;
        };

        _SearchCombo = new QComboBox();
        _SearchCombo->setObjectName(QStringLiteral("findSearch"));
        _SearchCombo->setEditable(true);
        _SearchCombo->setInsertPolicy(QComboBox::NoInsert);
        _SearchCombo->setAttribute(Qt::WA_StyledBackground, true);
        _SearchCombo->setFixedHeight(20);
        _SearchCombo->setStyleSheet(QStringLiteral(
            "QComboBox { background-color: #3c3c3c; color: #cccccc; border: none;"
            " min-width: 0px; min-height: 18px; max-height: 20px; padding: 0px 16px 0px 4px; }"
            "QComboBox QLineEdit { background-color: #3c3c3c; color: #cccccc; border: none;"
            " selection-background-color: #264f78; selection-color: #ffffff; }"
            "QComboBox::drop-down { border: none; width: 16px; background-color: #3c3c3c; }"
            "QComboBox QAbstractItemView { background-color: #252526; color: #cccccc;"
            " selection-background-color: #094771; border: 1px solid #3c3c3c; }"));

        _CaseButton = flatButton(QStringLiteral("Aa"), 28);
        _CaseButton->setCheckable(true);
        _CaseButton->setChecked(false);
        _CaseButton->setToolTip(QStringLiteral("Match Case"));

        // Whole word and regex are drawn so the bar matches VS. FindFlags() ignores them.
        _WholeWordButton = flatButton(QStringLiteral("ab"), 28);
        _WholeWordButton->setCheckable(true);
        _WholeWordButton->setChecked(false);
        _WholeWordButton->setToolTip(QStringLiteral("Match Whole Word"));

        _RegexButton = flatButton(QStringLiteral(".*"), 28);
        _RegexButton->setCheckable(true);
        _RegexButton->setChecked(false);
        _RegexButton->setToolTip(QStringLiteral("Use Regular Expressions"));

        _SearchHost = new QWidget(this);
        _SearchHost->setObjectName(QStringLiteral("findSearchHost"));
        _SearchHost->setAttribute(Qt::WA_StyledBackground, true);
        _SearchHost->setStyleSheet(QStringLiteral("#findSearchHost { background-color: #3c3c3c; border: none; }"));
        _SearchHost->setFixedWidth(220);
        QVBoxLayout* searchLay = new QVBoxLayout(_SearchHost);
        searchLay->setContentsMargins(0, 0, 0, 0);
        searchLay->setSpacing(0);
        searchLay->addWidget(_SearchCombo);
        comboArrow(_SearchCombo);
        _SearchFocusLine = new QWidget(this);
        _SearchFocusLine->setObjectName(QStringLiteral("findFocusLine"));
        _SearchFocusLine->setAttribute(Qt::WA_StyledBackground, true);
        _SearchFocusLine->setFixedHeight(2);
        _SearchFocusLine->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        _SearchFocusLine->setStyleSheet(QStringLiteral("#findFocusLine { background-color: #007acc; border: none; }"));
        if (_SearchCombo->lineEdit() != nullptr)
        {
            _SearchCombo->lineEdit()->setTextMargins(4, 0, 16, 0);
            _SearchCombo->lineEdit()->setStyleSheet(QStringLiteral(
                "background-color: #3c3c3c; color: #cccccc; border: none;"
                "selection-background-color: #264f78; selection-color: #ffffff;"));
        }

        _ScopeCombo = new QComboBox();
        _ScopeCombo->setObjectName(QStringLiteral("findScope"));
        _ScopeCombo->setEditable(false);
        _ScopeCombo->setFocusPolicy(Qt::ClickFocus);
        _ScopeCombo->setAttribute(Qt::WA_StyledBackground, true);
        _ScopeCombo->setFixedHeight(22);
        _ScopeCombo->setStyleSheet(QStringLiteral(
            "QComboBox { background-color: #252526; color: #cccccc; border: none;"
            " min-width: 0px; min-height: 20px; max-height: 22px; padding: 0px 18px 0px 6px; }"
            "QComboBox::drop-down { border: none; width: 16px; background-color: #252526; }"
            "QComboBox QAbstractItemView { background-color: #252526; color: #cccccc;"
            " selection-background-color: #094771; border: 1px solid #3c3c3c; }"));
        _ScopeCombo->addItem(QStringLiteral("Current Document"));
        _ScopeCombo->addItem(QStringLiteral("All Open Documents"));
        _ScopeCombo->addItem(QStringLiteral("Current Project"));
        _ScopeCombo->addItem(QStringLiteral("Entire Solution"));
        _ScopeCombo->setCurrentIndex(0);
        _ScopeCombo->setToolTip(QStringLiteral("Look in"));
        // Width of the longest label, not the theme combo minimum. Added: 10.11.2026
        const int scopeTextWidth = _ScopeCombo->fontMetrics().horizontalAdvance(QStringLiteral("All Open Documents"));
        _ScopeCombo->setFixedWidth(scopeTextWidth + 28);
        comboArrow(_ScopeCombo);

        _CloseButton = flatButton(QStringLiteral("\u00D7"), 22);
        _CloseButton->setToolTip(QStringLiteral("Close"));

        _SearchNext = flatButton(QStringLiteral("\u2192"), 22);
        _SearchNext->setToolTip(QStringLiteral("Find Next"));

        _FindMenuButton = flatButton(QStringLiteral("\u25BE"), 22);
        _FindMenuButton->setToolTip(QStringLiteral("Find options"));

        _BarLayout = new QVBoxLayout(this);
        _BarLayout->setContentsMargins(4, 3, 2, 2);
        _BarLayout->setSpacing(0);

        // Search field, Find Next, find menu, Close. Added: 10.11.2026
        QHBoxLayout* searchRow = new QHBoxLayout();
        searchRow->setContentsMargins(0, 0, 0, 0);
        searchRow->setSpacing(0);
        searchRow->addWidget(_SearchHost);
        searchRow->addWidget(_SearchNext);
        searchRow->addWidget(_FindMenuButton);
        searchRow->addWidget(_CloseButton);

        // Aa, whole word, regex, and scope. These do not widen the search row. Added: 10.11.2026
        QHBoxLayout* optionRow = new QHBoxLayout();
        optionRow->setContentsMargins(0, 0, 0, 0);
        optionRow->setSpacing(2);
        optionRow->addWidget(_CaseButton);
        optionRow->addWidget(_WholeWordButton);
        optionRow->addWidget(_RegexButton);
        optionRow->addWidget(_ScopeCombo);
        optionRow->addStretch(1);

        _BarLayout->addLayout(searchRow);
        _BarLayout->addLayout(optionRow);
        _BarLayout->addWidget(_SearchFocusLine);

        RecalcLayout();
        hide();

        _Instances.append(this);
        RefreshHistoryItems();

        _SearchCombo->installEventFilter(this);
        if (_SearchCombo->lineEdit() != nullptr)
        {
            _SearchCombo->lineEdit()->installEventFilter(this);
        }
        _ScopeCombo->installEventFilter(this);
        _EditorText->installEventFilter(this);

        connect(_SearchNext, &QPushButton::clicked, this, &TextEditorFindOverlay::slotSearchNext);
        connect(_FindMenuButton, &QPushButton::clicked, this, &TextEditorFindOverlay::slotShowFindMenu);
        connect(_CloseButton, &QPushButton::clicked, this, &TextEditorFindOverlay::HideFind);
        connect(_CaseButton, &QPushButton::toggled, this, &TextEditorFindOverlay::slotCaseSensitivityChanged);
        if (_SearchCombo->lineEdit() != nullptr)
        {
            connect(_SearchCombo->lineEdit(), &QLineEdit::textChanged, this, &TextEditorFindOverlay::slotSearchHighlight);
        }
        connect(_EditorText->document(), &QTextDocument::contentsChanged, this, &TextEditorFindOverlay::slotDocumentContentsChanged);
    }

    //-----
    // Function: TextEditorFindOverlay::~TextEditorFindOverlay()
    // Date: 10.11.2026
    // Removes this box from the list that receives shared history updates.
    //-----
    TextEditorFindOverlay::~TextEditorFindOverlay()
    {
        _Instances.removeAll(this);
    }

    //-----
    // Function: TextEditorFindOverlay::paintEvent()
    // Date: 10.11.2026
    // Fills the bar. A borderless child of the black editor does not paint its style sheet.
    //-----
    void TextEditorFindOverlay::paintEvent(QPaintEvent* event)
    {
        QPainter painter(this);
        painter.fillRect(rect(), QColor(0x25, 0x25, 0x26));
        QWidget::paintEvent(event);
    }

    // Changed: 10.11.2026 — Copy the editor selection into the search field before focus moves.
    //-----
    // Function: TextEditorFindOverlay::ShowFind()
    // Date: 10.11.2026
    // Ctrl+F entry: show the box, focus the search field, and place it top-right.
    //-----
    void TextEditorFindOverlay::ShowFind()
    {
        // Changed: 10.11.2026 — A mouse drag such as "hello" becomes the find text.
        // A multi-line selection contributes its first line. An empty selection keeps
        // the text already in the field.
        QString selected = _EditorText->textCursor().selectedText();
        selected.replace(QChar::ParagraphSeparator, QLatin1Char('\n'));
        const int lineBreak = selected.indexOf(QLatin1Char('\n'));
        if (lineBreak >= 0)
        {
            selected = selected.left(lineBreak);
        }

        RefreshHistoryItems();
        if (!selected.isEmpty())
        {
            _SearchCombo->setEditText(selected);
        }

        show();
        raise();
        if (_SearchCombo->lineEdit() != nullptr)
        {
            _SearchCombo->lineEdit()->setFocus();
            _SearchCombo->lineEdit()->selectAll();
        }
        else
        {
            _SearchCombo->setFocus();
        }
        RecalcLayout();
    }

    //-----
    // Function: TextEditorFindOverlay::HideFind()
    // Changed: 10.11.2026 — Drop the match-count label and replace row.
    // Date: 10.11.2026
    // Escape entry: reset the count, hide replace and the box, and clear highlights.
    //-----
    void TextEditorFindOverlay::HideFind()
    {
        hide();
        _EditorText->setExtraSelections({});
        RecalcLayout();
    }

    // Changed: 10.11.2026 — Size both rows and keep the box at the editor's top-right.
    //-----
    // Function: TextEditorFindOverlay::RecalcLayout()
    // Changed: 10.11.2026 — Size the search row and the Aa row. The replace row is gone.
    // Date: 10.11.2026
    // Sizes the rows to their hints and pins the box to the editor's top-right.
    //-----
    void TextEditorFindOverlay::RecalcLayout()
    {
        _BarLayout->activate();
        const QSize hint = _BarLayout->sizeHint();
        resize(hint.width(), hint.height());
        const QWidget* view = _EditorText->viewport();
        move(view->width() - width() - 8, 4);
        // Changed: 10.11.2026 — Keep the chevrons above each combo's line edit.
        const QList<QLabel*> arrows = findChildren<QLabel*>(QStringLiteral("findArrow"));
        for (QLabel* arrow : arrows)
        {
            QWidget* combo = arrow->parentWidget();
            if (combo == nullptr)
            {
                continue;
            }
            arrow->setGeometry(combo->width() - 16, 0, 14, combo->height());
            arrow->raise();
        }
        raise();
    }

    // Changed: 10.11.2026 — ab, .*, and the scope combo do not change these flags.
    //-----
    // Function: TextEditorFindOverlay::FindFlags()
    // Date: 10.11.2026
    // Aa checked means QTextDocument::FindCaseSensitively. Unchecked matches any case.
    //-----
    QTextDocument::FindFlags TextEditorFindOverlay::FindFlags() const
    {
        QTextDocument::FindFlags flags;
        if (_CaseButton->isChecked())
        {
            flags |= QTextDocument::FindCaseSensitively;
        }
        return flags;
    }

    //-----
    // Function: TextEditorFindOverlay::SearchText()
    // Date: 10.11.2026
    // Returns the combo's edited text, including a string that is not in the history yet.
    //-----
    QString TextEditorFindOverlay::SearchText() const
    {
        return _SearchCombo->currentText();
    }

    //-----
    // Function: TextEditorFindOverlay::RememberSearchText()
    // Date: 10.11.2026
    // Stores a non-empty query at the front of the shared list and refreshes open combos.
    //-----
    void TextEditorFindOverlay::RememberSearchText()
    {
        QString text = SearchText();
        if (text.isEmpty())
        {
            return;
        }

        _SearchHistory.removeAll(text);
        _SearchHistory.prepend(text);
        while (_SearchHistory.size() > 20)
        {
            _SearchHistory.removeLast();
        }

        for (TextEditorFindOverlay* overlay : _Instances)
        {
            if (overlay != nullptr)
            {
                overlay->RefreshHistoryItems();
            }
        }
    }

    //-----
    // Function: TextEditorFindOverlay::RefreshHistoryItems()
    // Date: 10.11.2026
    // Reloads the dropdown from the shared history and keeps the text being edited.
    //-----
    void TextEditorFindOverlay::RefreshHistoryItems()
    {
        if (_SearchCombo == nullptr)
        {
            return;
        }

        QString current = _SearchCombo->currentText();
        _SearchCombo->blockSignals(true);
        if (_SearchCombo->lineEdit() != nullptr)
        {
            _SearchCombo->lineEdit()->blockSignals(true);
        }

        _SearchCombo->clear();
        _SearchCombo->addItems(_SearchHistory);
        _SearchCombo->setEditText(current);

        if (_SearchCombo->lineEdit() != nullptr)
        {
            _SearchCombo->lineEdit()->blockSignals(false);
        }
        _SearchCombo->blockSignals(false);
    }

    //-----
    // Function: TextEditorFindOverlay::IsSearchField()
    // Date: 10.11.2026
    // The editable combo delivers keys to its line edit, so both objects count.
    //-----
    bool TextEditorFindOverlay::IsSearchField(QObject* obj) const
    {
        if (obj == _SearchCombo)
        {
            return true;
        }
        return _SearchCombo->lineEdit() != nullptr && obj == _SearchCombo->lineEdit();
    }

    // Changed: 10.11.2026 — Focus line on the search field and scope combo. Esc on bar controls.
    //-----
    // Function: TextEditorFindOverlay::eventFilter()
    // Changed: 10.11.2026 — Esc hides the box. F3 and Shift+F3 walk matches from the
    // combo and from the editor. Enter still walks matches inside the combo only.
    // Date: 10.11.2026
    // Search-field keys: Enter/Shift+Enter walk matches, Tab inserts a tab.
    //-----
    bool TextEditorFindOverlay::eventFilter(QObject* obj, QEvent* event)
    {
        // Changed: 10.11.2026 — Draw the blue focus line on the search field and the scope combo.
        if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        {
            QComboBox* field = nullptr;
            if (IsSearchField(obj))
            {
                field = _SearchCombo;
            }
            else if (obj == _ScopeCombo)
            {
                field = _ScopeCombo;
            }

            if (field != nullptr)
            {
                const bool focused = event->type() == QEvent::FocusIn;
                field->setProperty("awmFocus", focused);
                if (field == _SearchCombo)
                {
                    _SearchFocusLine->setStyleSheet(focused
                        ? QStringLiteral("#findFocusLine { background-color: #007acc; border: none; }")
                        : QStringLiteral("#findFocusLine { background-color: #3c3c3c; border: none; }"));
                }
            }
            return QWidget::eventFilter(obj, event);
        }

        if (event->type() != QEvent::KeyPress)
        {
            return QWidget::eventFilter(obj, event);
        }

        QKeyEvent* key = static_cast<QKeyEvent*>(event);
        bool searchField = IsSearchField(obj);
        bool editorField = obj == _EditorText;
        QWidget* widget = qobject_cast<QWidget*>(obj);
        // Changed: 10.11.2026 — F3 and Esc also apply while a bar control has focus.
        bool barControl = widget != nullptr && widget->parentWidget() == this;

        if (!searchField && !editorField && !barControl)
        {
            return QWidget::eventFilter(obj, event);
        }

        if (key->key() == Qt::Key_F3
            && (key->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier)) == 0)
        {
            if (key->modifiers() & Qt::ShiftModifier)
            {
                slotSearchPrev();
            }
            else
            {
                slotSearchNext();
            }
            return true;
        }

        if (!searchField)
        {
            if (barControl && key->key() == Qt::Key_Escape)
            {
                HideFind();
                return true;
            }
            return QWidget::eventFilter(obj, event);
        }

        if (key->key() == Qt::Key_Escape)
        {
            HideFind();
            return true;
        }

        if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)
        {
            if (key->modifiers() & Qt::ShiftModifier)
            {
                slotSearchPrev();
            }
            else
            {
                slotSearchNext();
            }
            return true;
        }

        if (key->key() == Qt::Key_Tab)
        {
            if (_SearchCombo->lineEdit() != nullptr)
            {
                _SearchCombo->lineEdit()->insert(QStringLiteral("\t"));
            }
            return true;
        }

        if (key->key() == Qt::Key_Backtab)
        {
            return true;
        }

        return QWidget::eventFilter(obj, event);
    }

    //-----
    // Function: TextEditorFindOverlay::slotSearchHighlight()
    // Changed: 10.11.2026 — Pass FindFlags() into QTextDocument::find. Drop the count label.
    // Date: 10.11.2026
    // Finds every occurrence of text and stores the cursors for next/previous.
    //-----
    void TextEditorFindOverlay::slotSearchHighlight(const QString& text)
    {
        _SearchMatches.clear();
        _SearchMatchIndex = -1;

        QList<QTextEdit::ExtraSelection> selections;

        if (text.isEmpty())
        {
            _EditorText->setExtraSelections(selections);
            return;
        }

        QTextDocument* doc = _EditorText->document();
        QTextCursor cursor(doc);
        QTextDocument::FindFlags flags = FindFlags();

        QTextCharFormat format;
        format.setBackground(QColor(QStringLiteral("#000000")));

        while (!cursor.isNull() && !cursor.atEnd())
        {
            cursor = doc->find(text, cursor, flags);

            if (!cursor.isNull())
            {
                _SearchMatches.append(cursor);

                QTextEdit::ExtraSelection sel;
                sel.cursor = cursor;
                sel.format = format;
                selections.append(sel);
            }
        }

        _EditorText->setExtraSelections(selections);

        if (!_SearchMatches.isEmpty())
        {
            _SearchMatchIndex = 0;
            slotSearchUpdateHighlight();
        }
    }

    //-----
    // Function: TextEditorFindOverlay::slotSearchUpdateHighlight()
    // Date: 10.11.2026
    // Repaints matches and selects the current index.
    //-----
    void TextEditorFindOverlay::slotSearchUpdateHighlight()
    {
        QList<QTextEdit::ExtraSelection> selections;

        QColor searchColorNormal = QColor(QStringLiteral("#DE8500"));
        searchColorNormal.setAlpha(150);

        QColor searchColorCurrent = QColor(QStringLiteral("#DE8500"));

        QTextCharFormat normalFormat;
        normalFormat.setBackground(searchColorNormal);

        QTextCharFormat currentFormat;
        currentFormat.setBackground(searchColorCurrent);

        for (int i = 0; i < _SearchMatches.size(); i++)
        {
            QTextEdit::ExtraSelection sel;
            sel.cursor = _SearchMatches[i];

            if (i == _SearchMatchIndex)
            {
                sel.format = currentFormat;
            }
            else
            {
                sel.format = normalFormat;
            }

            selections.append(sel);
        }

        _EditorText->setExtraSelections(selections);

        if (_SearchMatchIndex >= 0 && _SearchMatchIndex < _SearchMatches.size())
        {
            _EditorText->setTextCursor(_SearchMatches[_SearchMatchIndex]);
        }
    }

    //-----
    // Function: TextEditorFindOverlay::slotSearchNext()
    // Changed: 10.11.2026 — Remember the query. The count label is gone.
    // Date: 10.11.2026
    // Advances the current match and wraps to the first hit.
    //-----
    void TextEditorFindOverlay::slotSearchNext()
    {
        RememberSearchText();

        if (_SearchMatches.isEmpty())
        {
            return;
        }

        _SearchMatchIndex = (_SearchMatchIndex + 1) % _SearchMatches.size();

        QTextCursor cursor = _SearchMatches[_SearchMatchIndex];
        _EditorText->setTextCursor(cursor);
        slotSearchUpdateHighlight();
    }

    //-----
    // Function: TextEditorFindOverlay::slotSearchPrev()
    // Changed: 10.11.2026 — Remember the query. The count label is gone.
    // Date: 10.11.2026
    // Steps to the previous match and wraps to the last hit.
    //-----
    void TextEditorFindOverlay::slotSearchPrev()
    {
        RememberSearchText();

        if (_SearchMatches.isEmpty())
        {
            return;
        }

        _SearchMatchIndex--;

        if (_SearchMatchIndex < 0)
        {
            _SearchMatchIndex = _SearchMatches.size() - 1;
        }

        QTextCursor cursor = _SearchMatches[_SearchMatchIndex];
        _EditorText->setTextCursor(cursor);
        slotSearchUpdateHighlight();
    }

    //-----
    // Function: TextEditorFindOverlay::slotShowFindMenu()
    // Date: 10.11.2026
    // Shows Find Next (F3) and Find Previous (Shift+F3) under the arrow button.
    //-----
    void TextEditorFindOverlay::slotShowFindMenu()
    {
        QMenu menu(_FindMenuButton);
        QAction* nextAction = menu.addAction(QStringLiteral("Find Next (F3)"));
        QAction* prevAction = menu.addAction(QStringLiteral("Find Previous (Shift+F3)"));
        QAction* chosen = menu.exec(_FindMenuButton->mapToGlobal(QPoint(0, _FindMenuButton->height())));

        if (chosen == nextAction)
        {
            slotSearchNext();
        }
        else if (chosen == prevAction)
        {
            slotSearchPrev();
        }
    }

    //-----
    // Function: TextEditorFindOverlay::slotCaseSensitivityChanged()
    // Date: 10.11.2026
    // Aa toggled, so the current document is highlighted again with the new flags.
    //-----
    void TextEditorFindOverlay::slotCaseSensitivityChanged()
    {
        slotSearchHighlight(SearchText());
    }

    //-----
    // Function: TextEditorFindOverlay::slotDocumentContentsChanged()
    // Changed: 10.11.2026 — Read the query from the combo. Still current document only.
    // Date: 10.11.2026
    // Skips an empty query. Otherwise highlights again after the current edit settles.
    //-----
    void TextEditorFindOverlay::slotDocumentContentsChanged()
    {
        if (SearchText().isEmpty())
        {
            return;
        }

        QTimer::singleShot(0, this, [this]() {
            slotSearchHighlight(SearchText());
        });
    }

}
