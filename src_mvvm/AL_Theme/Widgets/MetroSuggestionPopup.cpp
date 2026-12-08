#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/AwmThemeCatalog.h>
#include <AL_Theme/AwmThemeManager.h>
#include <AL_Theme/Widgets/MetroSuggestionPopup.h>

namespace
{
    //! Visible Accent ring around the white suggestion list. Added: 31.08.2026
    constexpr int kAccentFramePx = 2;
}

//-----
// Function: MetroSuggestionPopup::MetroSuggestionPopup()
// Date: 28.08.2026
// Changed: 31.08.2026 — 2px Accent inset so the white list is visible on Light.
// ToolTip-style popup; keeps keyboard focus on anchor line edit while typing.
//-----
MetroSuggestionPopup::MetroSuggestionPopup(QWidget* parent)
    : QWidget(parent, Qt::ToolTip | Qt::FramelessWindowHint)
    , _Anchor(nullptr)
    , _ListWidget(new QListWidget(this))
{
    setObjectName(QStringLiteral("MetroSuggestionPopup"));
    setAttribute(Qt::WA_ShowWithoutActivating, true);
    setAttribute(Qt::WA_StyledBackground, true);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(kAccentFramePx, kAccentFramePx, kAccentFramePx, kAccentFramePx);
    layout->setSpacing(0);
    layout->addWidget(_ListWidget);

    _ListWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _ListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    _ListWidget->setFocusPolicy(Qt::NoFocus);

    connect(_ListWidget, &QListWidget::itemActivated, this, &MetroSuggestionPopup::slotItemActivated);
    connect(AwmThemeManager::Inst(), &AwmThemeManager::signalThemeChanged,
            this, &MetroSuggestionPopup::slotThemeChanged);

    ApplyAccentChrome();
}

//-----
// Function: MetroSuggestionPopup::ShowBelow()
// Date: 28.08.2026
// Changed: 31.08.2026 — Geometry includes the Accent frame inset.
//-----
void MetroSuggestionPopup::ShowBelow(QLineEdit* anchor)
{
    _Anchor = anchor;
    if (!_Anchor)
    {
        hide();
        return;
    }

    QPoint const globalPos = _Anchor->mapToGlobal(QPoint(0, _Anchor->height()));
    int const width = qMax(_Anchor->width(), 180);
    int rowHeight = _ListWidget->sizeHintForRow(0);
    if (rowHeight <= 0)
    {
        rowHeight = 22;
    }
    int const height = qMin(220, qMax(rowHeight * _ListWidget->count() + 4, rowHeight + 4));

    bool const wasVisible = isVisible();
    setGeometry(globalPos.x(), globalPos.y(), width + kAccentFramePx * 2, height + kAccentFramePx * 2);
    if (!wasVisible)
    {
        show();
    }
    raise();

    if (_ListWidget->count() > 0)
    {
        _ListWidget->setCurrentRow(0);
    }

    _Anchor->setFocus();
}

void MetroSuggestionPopup::HidePopup()
{
    hide();
    _Anchor = nullptr;
}

void MetroSuggestionPopup::SetItems(QStringList const& items)
{
    _ListWidget->clear();
    _ListWidget->addItems(items);
}

bool MetroSuggestionPopup::IsVisiblePopup() const
{
    return isVisible();
}

bool MetroSuggestionPopup::TryHandleKey(QKeyEvent* event)
{
    if (!isVisible() || _ListWidget->count() == 0)
    {
        return false;
    }

    switch (event->key())
    {
    case Qt::Key_Down:
        SelectRow(qMin(_ListWidget->currentRow() + 1, _ListWidget->count() - 1));
        return true;
    case Qt::Key_Up:
        SelectRow(qMax(_ListWidget->currentRow() - 1, 0));
        return true;
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Tab:
        slotItemActivated();
        return true;
    case Qt::Key_Escape:
        HidePopup();
        return true;
    default:
        break;
    }

    return false;
}

bool MetroSuggestionPopup::eventFilter(QObject* watched, QEvent* event)
{
    Q_UNUSED(watched);
    if (event->type() == QEvent::MouseButtonPress && isVisible())
    {
        HidePopup();
    }
    return QWidget::eventFilter(watched, event);
}

void MetroSuggestionPopup::SelectRow(int row)
{
    if (row < 0 || row >= _ListWidget->count())
    {
        return;
    }

    _ListWidget->setCurrentRow(row);
}

//-----
// Function: MetroSuggestionPopup::ApplyAccentChrome()
// Date: 31.08.2026
// 2px Accent frame so the white list is visible on a Light window.
//-----
void MetroSuggestionPopup::ApplyAccentChrome()
{
    AwmThemeManager* themeManager = AwmThemeManager::Inst();
    AwmBaseThemeTokens const tokens = AwmThemeCatalog::BaseTokens(themeManager->BaseTheme());
    QColor const accent(themeManager->AccentColor());

    setStyleSheet(QStringLiteral(
        "QWidget#MetroSuggestionPopup {"
        "  background-color: %1;"
        "}"
        "QWidget#MetroSuggestionPopup QListWidget {"
        "  background-color: %2;"
        "  color: %3;"
        "  border: none;"
        "  outline: none;"
        "}"
        "QWidget#MetroSuggestionPopup QListWidget::item {"
        "  padding: 4px 8px;"
        "}"
        "QWidget#MetroSuggestionPopup QListWidget::item:selected {"
        "  background-color: %1;"
        "  color: white;"
        "}")
                      .arg(accent.name(), tokens.ControlBackground, tokens.Foreground));
}

void MetroSuggestionPopup::slotItemActivated()
{
    QListWidgetItem* item = _ListWidget->currentItem();
    if (!item)
    {
        HidePopup();
        return;
    }

    emit signalItemSelected(item->text());
    HidePopup();
}

//-----
// Function: MetroSuggestionPopup::slotThemeChanged()
// Date: 31.08.2026
// Refresh Accent frame and list colors.
//-----
void MetroSuggestionPopup::slotThemeChanged()
{
    ApplyAccentChrome();
}
