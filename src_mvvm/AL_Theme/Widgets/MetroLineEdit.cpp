#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/AwmThemeManager.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/MetroSuggestionPopup.h>
#include <AL_Theme/Widgets/MetroSuggestionRanker.h>

namespace
{
    constexpr int kSideButtonWidth = 28;
    constexpr int kClearButtonWidth = 24;
}

//-----
// Function: MetroLineEdit::MetroLineEdit()
// Date: 28.08.2026
// Changed: 10.09.2026 — Parent suggestion popup to this so dialog close destroys it
// (nullptr parent left orphan Qt::ToolTip windows after New IP Enter/Create).
// MahApps TextBoxHelper-style composite with optional autocomplete database.
//-----
MetroLineEdit::MetroLineEdit(QWidget* parent)
    : QWidget(parent)
    , _LineEdit(new QLineEdit(this))
    , _ClearButton(new QToolButton(this))
    , _SideButton(new QToolButton(this))
    , _FloatingLabel(new QLabel(this))
    , _SuggestionPopup(new MetroSuggestionPopup(this))
    , _ClearButtonEnabled(false)
    , _FloatingWatermark(false)
    , _SelectAllOnFocus(false)
    , _SearchStyle(false)
    , _AutocompleteEnabled(false)
    , _ShowDatabaseWhenUnmatched(false)
    , _WatermarkAlignment(Qt::AlignLeft | Qt::AlignTop)
{
    _ClearButton->setText(QStringLiteral("\xC3\x97"));
    _ClearButton->setObjectName(QStringLiteral("MetroClearButton"));
    _ClearButton->setCursor(Qt::ArrowCursor);
    _ClearButton->hide();

    _SideButton->setObjectName(QStringLiteral("MetroSideButton"));
    _SideButton->setCursor(Qt::ArrowCursor);
    _SideButton->hide();

    _FloatingLabel->setObjectName(QStringLiteral("MetroFloatingWatermark"));
    _FloatingLabel->setProperty("awmRole", QStringLiteral("floatingWatermark"));
    _FloatingLabel->hide();

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(_LineEdit);

    // Changed: 11.09.2026 — Dialog setTabOrder on MetroLineEdit reaches the inner QLineEdit.
    setFocusProxy(_LineEdit);

    _LineEdit->installEventFilter(this);

    connect(_LineEdit, &QLineEdit::textChanged, this, &MetroLineEdit::slotTextChanged);
    connect(_ClearButton, &QToolButton::clicked, this, &MetroLineEdit::slotClearClicked);
    connect(_SideButton, &QToolButton::clicked, this, &MetroLineEdit::slotSideClicked);
    connect(AwmThemeManager::Inst(), &AwmThemeManager::signalThemeChanged, this, [this]() {
        UpdateFloatingLabelStyle();
    });
    connect(_SuggestionPopup, &MetroSuggestionPopup::signalItemSelected, this, &MetroLineEdit::slotSuggestionSelected);

    UpdateFloatingLabelStyle();
}

//-----
// Function: MetroLineEdit::~MetroLineEdit()
// Date: 10.09.2026
// Hide ToolTip popup before QObject child teardown (avoids orphan visible windows).
//-----
MetroLineEdit::~MetroLineEdit()
{
    CloseSuggestionPopup();
}

//-----
// Function: MetroLineEdit::CloseSuggestionPopup()
// Date: 10.09.2026
//-----
void MetroLineEdit::CloseSuggestionPopup()
{
    if (_SuggestionPopup)
    {
        _SuggestionPopup->HidePopup();
    }
}

//-----
// Function: MetroLineEdit::hideEvent()
// Date: 10.09.2026
// Dialog hide/accept must close the top-level suggestion ToolTip immediately.
//-----
void MetroLineEdit::hideEvent(QHideEvent* event)
{
    CloseSuggestionPopup();
    QWidget::hideEvent(event);
}

void MetroLineEdit::SetWatermark(QString const& text)
{
    _LineEdit->setPlaceholderText(text);
    _FloatingLabel->setText(text);
    UpdateFloatingLabel();
}

void MetroLineEdit::SetClearButton(bool enabled)
{
    _ClearButtonEnabled = enabled;
    UpdateButtonVisibility();
}

void MetroLineEdit::SetFloatingWatermark(bool enabled)
{
    _FloatingWatermark = enabled;
    UpdateFloatingLabel();
    UpdateMargins();
}

void MetroLineEdit::SetWatermarkAlignment(Qt::Alignment alignment)
{
    _WatermarkAlignment = alignment;
    resizeEvent(nullptr);
}

void MetroLineEdit::SetWaitingForData(bool waiting)
{
    _LineEdit->setProperty("awmState", waiting ? QVariant(QStringLiteral("waiting")) : QVariant());
    _LineEdit->style()->unpolish(_LineEdit);
    _LineEdit->style()->polish(_LineEdit);
}

void MetroLineEdit::SetSideButton(QString const& text, bool searchStyle)
{
    _SearchStyle = searchStyle;
    _SideButton->setText(text);
    _SideButton->show();
    SetRole(searchStyle ? QStringLiteral("search") : QStringLiteral("button"));
    UpdateMargins();
    resizeEvent(nullptr);
}

void MetroLineEdit::SetSelectAllOnFocus(bool enabled)
{
    _SelectAllOnFocus = enabled;
}

void MetroLineEdit::SetRole(QString const& role)
{
    _LineEdit->setProperty("awmRole", role);
    _LineEdit->style()->unpolish(_LineEdit);
    _LineEdit->style()->polish(_LineEdit);
}

void MetroLineEdit::EnableAutocomplete(bool enabled)
{
    _AutocompleteEnabled = enabled;
    if (!enabled)
    {
        _SuggestionPopup->HidePopup();
    }
}

void MetroLineEdit::SetSuggestionDatabase(QStringList const& database)
{
    _SuggestionDatabase = database;
}

//-----
// Function: MetroLineEdit::SetShowDatabaseWhenUnmatched()
// Date: 17.12.2026
// Cascading VLNV fields show their scoped list when the current text matches nothing.
//-----
void MetroLineEdit::SetShowDatabaseWhenUnmatched(bool enabled)
{
    _ShowDatabaseWhenUnmatched = enabled;
}

//-----
// Function: MetroLineEdit::SetReadOnly()
// Date: 01.09.2026
// Locks typing via QLineEdit::setReadOnly, hides the clear button, and closes
// the autocomplete popup. Visual fill comes from QSS :read-only.
//-----
void MetroLineEdit::SetReadOnly(bool readOnly)
{
    _LineEdit->setReadOnly(readOnly);
    if (readOnly)
    {
        _SuggestionPopup->HidePopup();
    }
    UpdateButtonVisibility();
}

bool MetroLineEdit::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == _LineEdit)
    {
        if (event->type() == QEvent::FocusIn)
        {
            if (_SelectAllOnFocus)
            {
                _LineEdit->selectAll();
            }
            UpdateFloatingLabel();
            // Changed: 01.09.2026 — Skip autocomplete while the field is read-only.
            // Changed: 17.12.2026 — Unmatched mode also opens the list when the field is empty.
            bool const hasSuggestionText = !_LineEdit->text().isEmpty() || _ShowDatabaseWhenUnmatched;
            if (_AutocompleteEnabled && !_LineEdit->isReadOnly() && hasSuggestionText)
            {
                UpdateAutocompleteSuggestions(true);
            }
        }
        else if (event->type() == QEvent::FocusOut)
        {
            UpdateFloatingLabel();
            if (_AutocompleteEnabled)
            {
                QTimer::singleShot(150, this, [this]() {
                    QWidget* focusWidget = QApplication::focusWidget();
                    if (focusWidget == _LineEdit)
                    {
                        return;
                    }
                    if (focusWidget && _SuggestionPopup->isAncestorOf(focusWidget))
                    {
                        return;
                    }
                    _SuggestionPopup->HidePopup();
                });
            }
        }
        // Changed: 01.09.2026 — Ctrl+Space / popup keys must not open suggestions in read-only.
        else if (_AutocompleteEnabled && !_LineEdit->isReadOnly() && event->type() == QEvent::KeyPress)
        {
            auto* keyEvent = static_cast<QKeyEvent*>(event);
            if ((keyEvent->modifiers() & Qt::ControlModifier) && keyEvent->key() == Qt::Key_Space)
            {
                UpdateAutocompleteSuggestions(true);
                return true;
            }

            if (_SuggestionPopup->TryHandleKey(keyEvent))
            {
                return true;
            }
        }
    }

    return QWidget::eventFilter(watched, event);
}

void MetroLineEdit::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);

    int right = width() - 2;
    if (_ClearButton->isVisible())
    {
        _ClearButton->setGeometry(right - kClearButtonWidth, 2, kClearButtonWidth, height() - 4);
        right -= kClearButtonWidth;
    }

    if (_SideButton->isVisible())
    {
        _SideButton->setGeometry(right - kSideButtonWidth, 2, kSideButtonWidth, height() - 4);
    }

    if (_FloatingWatermark && _FloatingLabel->isVisible())
    {
        _FloatingLabel->adjustSize();
        int x = 8;
        if (_WatermarkAlignment.testFlag(Qt::AlignRight))
        {
            int labelRight = width() - 2;
            if (_ClearButton->isVisible())
            {
                labelRight -= kClearButtonWidth;
            }
            if (_SideButton->isVisible())
            {
                labelRight -= kSideButtonWidth;
            }
            x = qMax(8, labelRight - _FloatingLabel->width());
        }
        _FloatingLabel->move(x, 2);
        _FloatingLabel->raise();
    }
}

void MetroLineEdit::slotTextChanged()
{
    UpdateButtonVisibility();
    UpdateFloatingLabel();
    // Changed: 01.09.2026 — Do not refresh the autocomplete popup in read-only.
    if (_AutocompleteEnabled && !_LineEdit->isReadOnly())
    {
        UpdateAutocompleteSuggestions(false);
    }
}

void MetroLineEdit::slotClearClicked()
{
    _LineEdit->clear();
    _LineEdit->setFocus();
}

void MetroLineEdit::slotSideClicked()
{
    // Side button is optional chrome; apps may connect externally if needed.
}

void MetroLineEdit::slotSuggestionSelected(QString const& text)
{
    _LineEdit->setText(text);
    _LineEdit->setFocus();
    _LineEdit->setCursorPosition(text.size());
}

void MetroLineEdit::UpdateAutocompleteSuggestions(bool forceShow)
{
    // Changed: 01.09.2026 — Read-only and disabled fields must not show the popup.
    if (_LineEdit->isReadOnly() || !_LineEdit->isEnabled())
    {
        _SuggestionPopup->HidePopup();
        return;
    }

    QString const typed = _LineEdit->text();
    if (typed.isEmpty() && !forceShow)
    {
        _SuggestionPopup->HidePopup();
        return;
    }

    QStringList matches = MetroSuggestionRanker::Rank(typed, _SuggestionDatabase);
    // Changed: 17.12.2026 — A parent change can leave text that matches no child.
    // Show the scoped database instead of an empty popup.
    if (matches.isEmpty() && _ShowDatabaseWhenUnmatched && !_SuggestionDatabase.isEmpty())
    {
        matches = MetroSuggestionRanker::Rank(QString(), _SuggestionDatabase);
    }

    if (matches.isEmpty())
    {
        _SuggestionPopup->HidePopup();
        return;
    }

    if (!forceShow && matches.size() == 1 && matches.first().compare(typed, Qt::CaseInsensitive) == 0)
    {
        _SuggestionPopup->HidePopup();
        return;
    }

    _SuggestionPopup->SetItems(matches);
    _SuggestionPopup->ShowBelow(_LineEdit);
}

void MetroLineEdit::UpdateButtonVisibility()
{
    // Changed: 01.09.2026 — MahApps hides the clear button while IsReadOnly is true.
    bool const showClear = _ClearButtonEnabled && !_LineEdit->isReadOnly() && !_LineEdit->text().isEmpty();
    _ClearButton->setVisible(showClear);
    UpdateMargins();
    resizeEvent(nullptr);
}

void MetroLineEdit::UpdateFloatingLabel()
{
    if (!_FloatingWatermark)
    {
        _FloatingLabel->hide();
        return;
    }

    bool const show = _LineEdit->hasFocus() || !_LineEdit->text().isEmpty();
    _FloatingLabel->setVisible(show);
    if (show && _LineEdit->text().isEmpty())
    {
        _LineEdit->setPlaceholderText(QString());
    }
    else if (!show)
    {
        _LineEdit->setPlaceholderText(_FloatingLabel->text());
    }

    resizeEvent(nullptr);
}

void MetroLineEdit::UpdateFloatingLabelStyle()
{
    _FloatingLabel->setStyleSheet(
        QStringLiteral("color: %1; font-size: 11px; background: transparent;")
            .arg(AwmThemeManager::Inst()->AccentColor()));
}

void MetroLineEdit::UpdateMargins()
{
    int rightPad = 4;
    // Changed: 01.09.2026 — Do not reserve clear-button padding while read-only.
    if (_ClearButton->isVisible() || (_ClearButtonEnabled && !_LineEdit->isReadOnly()))
    {
        rightPad += kClearButtonWidth;
    }
    if (_SideButton->isVisible())
    {
        rightPad += kSideButtonWidth;
    }
    if (_SearchStyle)
    {
        _LineEdit->setTextMargins(24, _FloatingWatermark ? 14 : 0, rightPad, 0);
    }
    else
    {
        _LineEdit->setTextMargins(6, _FloatingWatermark ? 14 : 0, rightPad, 0);
    }
}
