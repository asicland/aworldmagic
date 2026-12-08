#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <AL_Theme/AwmThemeCatalog.h>
#include <AL_Theme/AwmThemeManager.h>

//-----
// Function: MetroBaseDialog::MetroBaseDialog()
// Date: 31.08.2026
// Changed: 03.09.2026 — Add optional BottomHost strip for ProgressDialog.
// Changed: 04.09.2026 — ContentSideMarginPx >= 0 uses fixed L/R inset instead of 25%|50%|25%.
// Builds full-width card chrome: 25% | title+content 50% | 25% (legacy), or fixed side margins.
//-----
MetroBaseDialog::MetroBaseDialog(QWidget* parent, MetroDialogSettings const& settings)
    : QWidget(parent)
    , _Settings(settings)
    , _TitleLabel(nullptr)
    , _ContentHost(nullptr)
    , _BottomHost(nullptr)
{
    setObjectName(QStringLiteral("MetroBaseDialog"));
    setAttribute(Qt::WA_StyledBackground, true);
    setFocusPolicy(Qt::StrongFocus);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 10, 0, 0);
    root->setSpacing(0);

    auto* midRow = new QWidget(this);
    auto* midLayout = new QHBoxLayout(midRow);
    midLayout->setContentsMargins(0, 0, 0, 0);
    midLayout->setSpacing(0);

    auto* center = new QWidget(midRow);
    auto* centerLayout = new QVBoxLayout(center);
    centerLayout->setContentsMargins(0, 0, 0, 0);
    centerLayout->setSpacing(8);

    _TitleLabel = new QLabel(center);
    _TitleLabel->setObjectName(QStringLiteral("MetroDialogTitle"));
    _TitleLabel->setWordWrap(true);
    centerLayout->addWidget(_TitleLabel);

    _ContentHost = new QWidget(center);
    _ContentHost->setObjectName(QStringLiteral("MetroDialogContent"));
    auto* contentLayout = new QVBoxLayout(_ContentHost);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(8);
    centerLayout->addWidget(_ContentHost);

    if (_Settings.ContentSideMarginPx >= 0)
    {
        // Changed: 04.09.2026 — Compact L/R inset (e.g. New Project matches top 10px margin).
        midLayout->setContentsMargins(
            _Settings.ContentSideMarginPx, 0, _Settings.ContentSideMarginPx, 0);
        midLayout->addWidget(center, 1);
    }
    else
    {
        midLayout->addStretch(1);
        midLayout->addWidget(center, 2);
        midLayout->addStretch(1);
    }
    root->addWidget(midRow);

    // Full-width bottom strip for ProgressDialog (hidden by default). Added: 03.09.2026
    _BottomHost = new QWidget(this);
    _BottomHost->setObjectName(QStringLiteral("MetroDialogBottom"));
    auto* bottomLayout = new QVBoxLayout(_BottomHost);
    bottomLayout->setContentsMargins(0, 0, 0, 0);
    bottomLayout->setSpacing(0);
    _BottomHost->setVisible(false);
    root->addWidget(_BottomHost);

    ApplyColorScheme();
}

//-----
// Function: MetroBaseDialog::IdealForegroundFor()
// Date: 31.08.2026
// MahApps IdealForeground: black on light accents, else white.
//-----
QColor MetroBaseDialog::IdealForegroundFor(QColor const& accent)
{
    double const luminance = 0.2126 * accent.redF() + 0.7152 * accent.greenF() + 0.0722 * accent.blueF();
    return luminance > 0.55 ? QColor(Qt::black) : QColor(Qt::white);
}

//-----
// Function: MetroBaseDialog::ApplyColorScheme()
// Date: 31.08.2026
// Theme uses window BG/FG; Accented uses Accent + IdealForeground.
//-----
void MetroBaseDialog::ApplyColorScheme()
{
    AwmThemeManager* themeManager = AwmThemeManager::Inst();
    AwmBaseThemeTokens const tokens = AwmThemeCatalog::BaseTokens(themeManager->BaseTheme());
    QColor const accent(themeManager->AccentColor());

    if (_Settings.ColorScheme == EMetroDialogColorScheme::Accented)
    {
        RebuildStyleSheet(accent, IdealForegroundFor(accent));
    }
    else
    {
        RebuildStyleSheet(QColor(tokens.Background), QColor(tokens.Foreground));
    }
}

//-----
// Function: MetroBaseDialog::RebuildStyleSheet()
// Date: 31.08.2026
// Pushes card/title/message colors so Accented overrides global QSS.
//-----
void MetroBaseDialog::RebuildStyleSheet(QColor const& background, QColor const& foreground)
{
    double titlePt = _Settings.DialogTitleFontSize > 0.0 ? _Settings.DialogTitleFontSize : 26.0;
    setStyleSheet(QStringLiteral(
        "QWidget#MetroBaseDialog {"
        "  background-color: %1;"
        "  color: %2;"
        "}"
        "QLabel#MetroDialogTitle {"
        "  color: %2;"
        "  font-size: %3pt;"
        "  background: transparent;"
        "}"
        "QLabel#MetroDialogMessage {"
        "  color: %2;"
        "  background: transparent;"
        "}"
        "QWidget#MetroDialogContent {"
        "  background: transparent;"
        "  color: %2;"
        "}")
                      .arg(background.name(), foreground.name())
                      .arg(titlePt));
}

//-----
// Function: MetroBaseDialog::SetTitle()
// Date: 31.08.2026
// Updates PART_Title and hides the label when empty.
//-----
void MetroBaseDialog::SetTitle(QString const& title)
{
    _TitleLabel->setText(title);
    _TitleLabel->setVisible(!title.isEmpty());
}

//-----
// Function: MetroBaseDialog::SetTitleColor()
// Date: 03.09.2026
// Forces title label color after ApplyColorScheme (Warning dialogs).
// Changed: 09.09.2026 — Also bold the title for Warning emphasis.
//-----
void MetroBaseDialog::SetTitleColor(QColor const& color)
{
    if (!_TitleLabel)
    {
        return;
    }

    double titlePt = _Settings.DialogTitleFontSize > 0.0 ? _Settings.DialogTitleFontSize : 26.0;
    _TitleLabel->setStyleSheet(QStringLiteral(
        "QLabel#MetroDialogTitle {"
        "  color: %1;"
        "  font-size: %2pt;"
        "  font-weight: bold;"
        "  background: transparent;"
        "}")
                                   .arg(color.name())
                                   .arg(titlePt));
}

//-----
// Function: MetroBaseDialog::SetTitleWordWrap()
// Date: 03.09.2026
// Keeps short Warning titles on a single line; widens card so the 50% center
// column can hold the full title (mid layout is stretch 1 | 2 | 1).
//-----
void MetroBaseDialog::SetTitleWordWrap(bool wrap)
{
    if (!_TitleLabel)
    {
        return;
    }

    _TitleLabel->setWordWrap(wrap);
    if (wrap || _TitleLabel->text().isEmpty())
    {
        return;
    }

    // Match title pt used in RebuildStyleSheet / SetTitleColor. Added: 03.09.2026
    double titlePt = _Settings.DialogTitleFontSize > 0.0 ? _Settings.DialogTitleFontSize : 26.0;
    QFont titleFont = _TitleLabel->font();
    titleFont.setPointSizeF(titlePt);
    QFontMetrics const metrics(titleFont);
    int const titlePx = metrics.horizontalAdvance(_TitleLabel->text()) + 24;
    // Center column is ~half the card width. Added: 03.09.2026
    setMinimumWidth(qMax(minimumWidth(), titlePx * 2));
}

//-----
// Function: MetroBaseDialog::CreateDialogButton()
// Date: 31.08.2026
// Changed: 10.09.2026 — Polish after awmRole so dialogAccent :focus QSS applies.
// Changed: 10.09.2026 — Disable autoDefault/default so Enter never clicks the button.
// Square dialog button; optional Accent fill for Create/OK.
//-----
QPushButton* MetroBaseDialog::CreateDialogButton(QString const& text, bool accentRole)
{
    auto* button = new QPushButton(text, this);
    bool const accentedCard = _Settings.ColorScheme == EMetroDialogColorScheme::Accented;
    button->setProperty(QByteArrayLiteral("awmRole"),
        (accentRole && !accentedCard) ? QStringLiteral("dialogAccent") : QStringLiteral("dialog"));
    button->setMinimumSize(80, 35);
    // Changed: 10.09.2026 — Affirmative only via click or Space when focused (not Enter).
    button->setAutoDefault(false);
    button->setDefault(false);
    // Changed: 10.09.2026 — Re-polish so [awmRole=...] :focus QSS binds after setProperty.
    button->style()->unpolish(button);
    button->style()->polish(button);
    if (_Settings.DialogButtonFontSize > 0.0)
    {
        QFont font = button->font();
        font.setPointSizeF(_Settings.DialogButtonFontSize);
        button->setFont(font);
    }
    return button;
}

//-----
// Function: MetroBaseDialog::keyPressEvent()
// Date: 31.08.2026
// Changed: 10.09.2026 — Escape cancels only; Enter does not call OnAffirmative.
//-----
void MetroBaseDialog::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
    {
        OnCancel();
        return;
    }
    QWidget::keyPressEvent(event);
}
