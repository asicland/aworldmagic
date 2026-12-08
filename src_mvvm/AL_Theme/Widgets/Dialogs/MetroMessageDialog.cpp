#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

namespace
{

/*!
 * Message body scroller whose size hint height is the cap, not the full label.
 * Added: 13.10.2026
 *
 * QScrollArea::sizeHint() follows the child and is only bounded near 1000px, so
 * SetDialog() would still open a card taller than the screen.
 */
class MessageBodyScrollArea final : public QScrollArea
{
public:
    /*!
     * Scroll area locked to fixedBodyHeight.
     * Added: 13.10.2026
     *
     * @param [in] fixedBodyHeight Viewport height in px.
     * @param [in] parent Owner widget.
     */
    MessageBodyScrollArea(int fixedBodyHeight, QWidget* parent)
        : QScrollArea(parent)
        , _FixedBodyHeight(fixedBodyHeight)
    {
    }

    /*!
     * Preferred size with the body cap as height.
     * Added: 13.10.2026
     *
     * @return Base scroll hint with height replaced by the cap.
     */
    QSize sizeHint() const override
    {
        QSize hint = QScrollArea::sizeHint();
        hint.setHeight(_FixedBodyHeight);
        return hint;
    }

    /*!
     * Minimum size that cannot exceed the body cap.
     * Added: 13.10.2026
     *
     * @return Base minimum hint with height clamped to the cap.
     */
    QSize minimumSizeHint() const override
    {
        QSize hint = QScrollArea::minimumSizeHint();
        hint.setHeight(qMin(hint.height(), _FixedBodyHeight));
        return hint;
    }

private:
    //! Fixed body viewport height in px. Added: 13.10.2026
    int _FixedBodyHeight;
};

}

//-----
// Function: MetroMessageDialog::MetroMessageDialog()
// Changed: 13.10.2026 — Scroll the body only when it exceeds MaximumBodyHeight, at a fixed height.
// Date: 01.09.2026
// Changed: 14.09.2026 — SelectAndCancel shows 1–4 Selects then Cancel.
// Changed: 14.09.2026 — SelectTwoAndCancel is Select1, Select2, then Cancel.
// Message + right-aligned Square buttons matching MahApps MessageDialog.xaml.
//-----
MetroMessageDialog::MetroMessageDialog(QWidget* parent,
    QString const& title,
    QString const& message,
    EMessageDialogStyle style,
    MetroDialogSettings const& settings)
    : MetroBaseDialog(parent, settings)
    , _MessageLabel(nullptr)
    , _Result(EMessageDialogResult::Canceled)
    , _Style(style)
{
    SetTitle(title);

    auto* bodyLayout = qobject_cast<QVBoxLayout*>(ContentHost()->layout());

    _MessageLabel = new QLabel(message, ContentHost());
    _MessageLabel->setObjectName(QStringLiteral("MetroDialogMessage"));
    _MessageLabel->setWordWrap(true);
    if (settings.DialogMessageFontSize > 0.0)
    {
        QFont font = _MessageLabel->font();
        font.setPointSizeF(settings.DialogMessageFontSize);
        _MessageLabel->setFont(font);
    }
    else
    {
        QFont font = _MessageLabel->font();
        font.setPointSize(15);
        _MessageLabel->setFont(font);
    }

    // Changed: 13.10.2026 — Scroll only when the body is taller than the cap, and fix that
    // height so sizeHint cannot follow the full label (QScrollArea::sizeHint is ~1000px).
    // Approximate content width of the 640px card after side margins. Added: 13.10.2026
    constexpr int messageCardContentWidthPx = 600;
    int const bodyCap = settings.MaximumBodyHeight;
    int const bodyHeight = qMax(
        _MessageLabel->sizeHint().height(),
        _MessageLabel->heightForWidth(messageCardContentWidthPx));
    if (bodyCap > 0 && bodyHeight > bodyCap)
    {
        auto* scroll = new MessageBodyScrollArea(bodyCap, ContentHost());
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scroll->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        scroll->setFixedHeight(bodyCap);
        scroll->setWidget(_MessageLabel);
        bodyLayout->addWidget(scroll);
    }
    else
    {
        bodyLayout->addWidget(_MessageLabel);
    }

    auto* buttonRow = new QWidget(ContentHost());
    auto* buttonLayout = new QHBoxLayout(buttonRow);
    buttonLayout->setContentsMargins(0, 16, 0, 16);
    buttonLayout->setSpacing(8);
    buttonLayout->addStretch(1);
    buttonRow->setMinimumHeight(85);

    auto* affirmative = CreateDialogButton(settings.AffirmativeButtonText, false);
    buttonLayout->addWidget(affirmative);
    connect(affirmative, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::Affirmative); });

    if (style == EMessageDialogStyle::SelectAndCancel)
    {
        // Changed: 14.09.2026 — Visible Select count is 1–4; Cancel is always last.
        int const selectCount = qBound(1, settings.SelectButtonCount, 4);
        if (selectCount >= 2)
        {
            auto* firstAux = CreateDialogButton(settings.FirstAuxiliaryButtonText, false);
            buttonLayout->addWidget(firstAux);
            connect(firstAux, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::FirstAuxiliary); });
        }
        if (selectCount >= 3)
        {
            auto* secondAux = CreateDialogButton(settings.SecondAuxiliaryButtonText, false);
            buttonLayout->addWidget(secondAux);
            connect(secondAux, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::SecondAuxiliary); });
        }
        if (selectCount >= 4)
        {
            auto* thirdAux = CreateDialogButton(settings.ThirdAuxiliaryButtonText, false);
            buttonLayout->addWidget(thirdAux);
            connect(thirdAux, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::ThirdAuxiliary); });
        }

        auto* negative = CreateDialogButton(settings.NegativeButtonText, false);
        buttonLayout->addWidget(negative);
        connect(negative, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::Negative); });
    }
    else
    {
        if (style != EMessageDialogStyle::Affirmative)
        {
            auto* negative = CreateDialogButton(settings.NegativeButtonText, false);
            buttonLayout->addWidget(negative);
            connect(negative, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::Negative); });
        }

        if (style == EMessageDialogStyle::AffirmativeAndNegativeAndSingleAuxiliary
            || style == EMessageDialogStyle::AffirmativeAndNegativeAndDoubleAuxiliary)
        {
            auto* firstAux = CreateDialogButton(settings.FirstAuxiliaryButtonText, false);
            buttonLayout->addWidget(firstAux);
            connect(firstAux, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::FirstAuxiliary); });
        }

        if (style == EMessageDialogStyle::AffirmativeAndNegativeAndDoubleAuxiliary)
        {
            auto* secondAux = CreateDialogButton(settings.SecondAuxiliaryButtonText, false);
            buttonLayout->addWidget(secondAux);
            connect(secondAux, &QPushButton::clicked, this, [this]() { Finish(EMessageDialogResult::SecondAuxiliary); });
        }
    }

    bodyLayout->addWidget(buttonRow);
}

//-----
// Function: MetroMessageDialog::CapBodyHeightToScreen()
// Date: 13.10.2026
// Limit an unset body cap so the title and button row stay on the owner screen.
//-----
void MetroMessageDialog::CapBodyHeightToScreen(QWidget* owner, MetroDialogSettings& settings)
{
    if (settings.MaximumBodyHeight > 0)
    {
        return;
    }

    // Title, button row (minimum 85), and card margins. Added: 13.10.2026
    constexpr int chromeReservePx = 280;
    constexpr int bodyHeightFloorPx = 180;
    constexpr int bodyHeightCeilingPx = 420;

    int availableHeight = 800;
    QWidget* const window = owner != nullptr
        ? (owner->window() != nullptr ? owner->window() : owner)
        : nullptr;
    QScreen* screen = window != nullptr ? window->screen() : nullptr;
    if (screen == nullptr)
    {
        screen = QGuiApplication::primaryScreen();
    }
    if (screen != nullptr)
    {
        availableHeight = screen->availableGeometry().height();
    }

    int const cap = availableHeight - chromeReservePx;
    settings.MaximumBodyHeight = qBound(bodyHeightFloorPx, cap, bodyHeightCeilingPx);
}

//-----
// Function: MetroMessageDialog::Exec()
// Changed: 13.10.2026 — Cap body height to the owner screen before building the card.
// Date: 01.09.2026
// Host the card in MetroWidgetDialog (no DIM); return Result before deleteLater.
// Changed: 14.09.2026 — Icon enum (Question / Warning / none) instead of bool.
// Changed: 14.09.2026 — Optional question icon for Ask / ShowSelect.
// Changed: 11.09.2026 — Keep SetDialog width floor (no shrink) for long VLNV messages.
//-----
EMessageDialogResult MetroMessageDialog::Exec(QWidget* owner,
    QString const& title,
    QString const& message,
    EMessageDialogStyle style,
    MetroDialogSettings const& settings,
    EMessageDialogIcon icon)
{
    MetroDialogSettings cappedSettings = settings;
    // Changed: 13.10.2026 — Apply the screen body cap before the card measures its label.
    CapBodyHeightToScreen(owner, cappedSettings);
    auto* dialog = new MetroMessageDialog(nullptr, title, message, style, cappedSettings);
    if (icon != EMessageDialogIcon::None)
    {
        dialog->ShowSideIcon(icon);
    }
    auto* window = new MetroWidgetDialog(owner);
    // Changed: 11.09.2026 — Preserve SetDialog ~640 width; adjustSize was collapsing to sizeHint.
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();
    EMessageDialogResult const result = dialog->Result();
    window->deleteLater();
    return result;
}

//-----
// Function: MetroMessageDialog::ShowError()
// Changed: 13.10.2026 — Cap body height to the owner screen before building the card.
// Date: 11.09.2026
// Changed: 11.09.2026 — Keep SetDialog width floor (no shrink); side margin for readable wrap.
// OK-only Error card; red title after SetDialog (same pattern as Warning dialogs).
//-----
void MetroMessageDialog::ShowError(QWidget* owner, QString const& title, QString const& message)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    // Changed: 11.09.2026 — Full-width content column (avoid 25%|50%|25% squeeze).
    settings.ContentSideMarginPx = 10;
    // Changed: 13.10.2026 — Apply the screen body cap before the card measures its label.
    CapBodyHeightToScreen(owner, settings);

    auto* dialog = new MetroMessageDialog(
        nullptr,
        title,
        message,
        EMessageDialogStyle::Affirmative,
        settings);
    dialog->SetTitleWordWrap(false);

    auto* window = new MetroWidgetDialog(owner);
    // Changed: 11.09.2026 — Preserve SetDialog ~640 width; adjustSize was collapsing to sizeHint.
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    // Red title after SetDialog so ApplyColorScheme does not reset it. Added: 11.09.2026
    dialog->SetTitleColor(QColor(0xC4, 0x2B, 0x1C));
    window->CenterOnOwner();
    connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();
    window->deleteLater();
}

//-----
// Function: MetroMessageDialog::ShowInfo()
// Changed: 13.10.2026 — Cap body height to the owner screen before building the card.
// Date: 15.09.2026
// OK-only Info card; Theme title; Information side icon (same host as ShowError).
//-----
void MetroMessageDialog::ShowInfo(QWidget* owner, QString const& title, QString const& message)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;
    // Changed: 13.10.2026 — Apply the screen body cap before the card measures its label.
    CapBodyHeightToScreen(owner, settings);

    auto* dialog = new MetroMessageDialog(
        nullptr,
        title,
        message,
        EMessageDialogStyle::Affirmative,
        settings);
    dialog->SetTitleWordWrap(false);
    dialog->ShowSideIcon(EMessageDialogIcon::Information);

    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();
    window->deleteLater();
}

//-----
// Function: MetroMessageDialog::ShowWarningOk()
// Changed: 13.10.2026 — Cap body height to the owner screen before building the card.
// Date: 15.09.2026
// OK-only Warning card; Warning side icon (distinct from two-button ShowWarning).
//-----
void MetroMessageDialog::ShowWarningOk(QWidget* owner, QString const& title, QString const& message)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;
    // Changed: 13.10.2026 — Apply the screen body cap before the card measures its label.
    CapBodyHeightToScreen(owner, settings);

    auto* dialog = new MetroMessageDialog(
        nullptr,
        title,
        message,
        EMessageDialogStyle::Affirmative,
        settings);
    dialog->SetTitleWordWrap(false);
    dialog->ShowSideIcon(EMessageDialogIcon::Warning);

    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();
    window->deleteLater();
}

//-----
// Function: MetroMessageDialog::Ask()
// Date: 14.09.2026
// Changed: 14.09.2026 — Show the question (Ask) icon.
// Two-button Theme card (Yes/No, Continue/Skip). Same chrome as ShowError, no red title.
//-----
EMessageDialogResult MetroMessageDialog::Ask(QWidget* owner,
    QString const& title,
    QString const& message,
    QString const& affirmativeText,
    QString const& negativeText)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = affirmativeText;
    settings.NegativeButtonText = negativeText;
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    // Full-width content column (avoid 25%|50%|25% squeeze). Added: 14.09.2026
    settings.ContentSideMarginPx = 10;
    return Exec(owner, title, message, EMessageDialogStyle::AffirmativeAndNegative, settings,
        EMessageDialogIcon::Question);
}

//-----
// Function: MetroMessageDialog::ShowYesNo()
// Date: 14.09.2026
// Two-button Theme card: Yes / No. Same Exec path as Ask; title and buttons 16pt.
//-----
EMessageDialogResult MetroMessageDialog::ShowYesNo(QWidget* owner,
    QString const& title,
    QString const& message,
    QString const& yesText,
    QString const& noText)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = yesText;
    settings.NegativeButtonText = noText;
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;
    // Title and Yes/No buttons 16pt (same as ShowSelect). Added: 14.09.2026
    settings.DialogTitleFontSize = 16.0;
    settings.DialogButtonFontSize = 16.0;
    return Exec(owner, title, message, EMessageDialogStyle::AffirmativeAndNegative, settings,
        EMessageDialogIcon::Question);
}

//-----
// Function: MetroMessageDialog::ShowSelect()
// Date: 14.09.2026
// Changed: 14.09.2026 — Select count follows selectTexts (1–4), then Cancel.
// Changed: 14.09.2026 — Main title 16pt.
// Theme card with question icon like Ask.
//-----
EMessageDialogResult MetroMessageDialog::ShowSelect(QWidget* owner,
    QString const& title,
    QString const& message,
    QStringList const& selectTexts,
    QString const& cancelText)
{
    if (selectTexts.isEmpty())
    {
        return EMessageDialogResult::Negative;
    }

    int const selectCount = qMin(4, selectTexts.size());
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = selectTexts.at(0);
    if (selectCount >= 2)
    {
        settings.FirstAuxiliaryButtonText = selectTexts.at(1);
    }
    if (selectCount >= 3)
    {
        settings.SecondAuxiliaryButtonText = selectTexts.at(2);
    }
    if (selectCount >= 4)
    {
        settings.ThirdAuxiliaryButtonText = selectTexts.at(3);
    }
    settings.SelectButtonCount = selectCount;
    settings.NegativeButtonText = cancelText;
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;
    // Changed: 14.09.2026 — Main title 16pt (default MessageDialog title is 26pt).
    settings.DialogTitleFontSize = 16.0;
    return Exec(owner, title, message, EMessageDialogStyle::SelectAndCancel, settings,
        EMessageDialogIcon::Question);
}

//-----
// Function: MetroMessageDialog::ShowYesNoCancel()
// Date: 14.09.2026
// Changed: 14.09.2026 — Title and body font are 2/3 of the default MessageDialog sizes.
// Changed: 14.09.2026 — Main title and Yes/No/Cancel buttons 16pt.
// Three-button Theme card: Yes, No, Cancel. Warning (exclamation) icon.
//-----
EMessageDialogResult MetroMessageDialog::ShowYesNoCancel(QWidget* owner,
    QString const& title,
    QString const& message,
    QString const& yesText,
    QString const& noText,
    QString const& cancelText)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = yesText;
    settings.FirstAuxiliaryButtonText = noText;
    settings.NegativeButtonText = cancelText;
    settings.SelectButtonCount = 2;
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;
    // Changed: 14.09.2026 — Title/body at 2/3 of MetroMessageDialog defaults (26pt / 15pt).
    // Changed: 14.09.2026 — Main title and Yes/No/Cancel buttons 16pt (same title as ShowSelect).
    settings.DialogTitleFontSize = 16.0;
    settings.DialogButtonFontSize = 16.0;
    settings.DialogMessageFontSize = 15.0 * 2.0 / 3.0;
    return Exec(owner, title, message, EMessageDialogStyle::SelectAndCancel, settings,
        EMessageDialogIcon::Warning);
}

//-----
// Function: MetroMessageDialog::ShowWarning()
// Changed: 13.10.2026 — Cap body height to the owner screen before building the card.
// Date: 14.09.2026
// Two-button Warning card; red title after SetDialog (same host as ShowError).
//-----
EMessageDialogResult MetroMessageDialog::ShowWarning(QWidget* owner,
    QString const& title,
    QString const& message,
    QString const& affirmativeText,
    QString const& negativeText,
    bool richText)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = affirmativeText;
    settings.NegativeButtonText = negativeText;
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;
    // Changed: 13.10.2026 — Apply the screen body cap before the card measures its label.
    CapBodyHeightToScreen(owner, settings);

    auto* dialog = new MetroMessageDialog(
        nullptr,
        title,
        message,
        EMessageDialogStyle::AffirmativeAndNegative,
        settings);
    dialog->SetTitleWordWrap(false);
    if (richText)
    {
        dialog->SetMessageRichTextEnabled(true);
    }

    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    dialog->SetTitleColor(QColor(0xC4, 0x2B, 0x1C));
    window->CenterOnOwner();
    connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();
    EMessageDialogResult const result = dialog->Result();
    window->deleteLater();
    return result;
}

//-----
// Function: MetroMessageDialog::SetMessageRichTextEnabled()
// Date: 09.09.2026
// Allows HTML in the body (e.g. red bold warning phrases).
//-----
void MetroMessageDialog::SetMessageRichTextEnabled(bool enabled)
{
    if (!_MessageLabel)
    {
        return;
    }
    _MessageLabel->setTextFormat(enabled ? Qt::RichText : Qt::PlainText);
}

//-----
// Function: MetroMessageDialog::ShowSideIcon()
// Date: 14.09.2026
// Changed: 14.09.2026 — Question or Warning pixmap (was ShowAskIcon Question-only).
// Changed: 15.09.2026 — Information pixmap for ShowInfo.
// Put a standard message icon to the left of title and body.
//-----
void MetroMessageDialog::ShowSideIcon(EMessageDialogIcon icon)
{
    if (icon == EMessageDialogIcon::None)
    {
        return;
    }

    QLabel* const titleLabel = TitleLabel();
    if (titleLabel == nullptr || ContentHost() == nullptr)
    {
        return;
    }

    QWidget* const center = titleLabel->parentWidget();
    auto* centerLayout = center ? qobject_cast<QVBoxLayout*>(center->layout()) : nullptr;
    if (centerLayout == nullptr)
    {
        return;
    }

    QStyle::StandardPixmap pixmapRole = QStyle::SP_MessageBoxQuestion;
    if (icon == EMessageDialogIcon::Warning)
    {
        pixmapRole = QStyle::SP_MessageBoxWarning;
    }
    else if (icon == EMessageDialogIcon::Information)
    {
        pixmapRole = QStyle::SP_MessageBoxInformation;
    }

    auto* iconLabel = new QLabel(center);
    iconLabel->setObjectName(QStringLiteral("MetroDialogSideIcon"));
    iconLabel->setPixmap(style()->standardIcon(pixmapRole).pixmap(32, 32));
    iconLabel->setFixedSize(32, 32);
    iconLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    auto* textColumn = new QWidget(center);
    auto* textLayout = new QVBoxLayout(textColumn);
    textLayout->setContentsMargins(0, 0, 0, 0);
    textLayout->setSpacing(centerLayout->spacing());
    centerLayout->removeWidget(titleLabel);
    centerLayout->removeWidget(ContentHost());
    textLayout->addWidget(titleLabel);
    textLayout->addWidget(ContentHost());

    auto* iconRow = new QWidget(center);
    auto* iconRowLayout = new QHBoxLayout(iconRow);
    iconRowLayout->setContentsMargins(0, 0, 0, 0);
    iconRowLayout->setSpacing(12);
    iconRowLayout->addWidget(iconLabel, 0, Qt::AlignTop);
    iconRowLayout->addWidget(textColumn, 1);
    centerLayout->addWidget(iconRow);
}

//-----
// Function: MetroMessageDialog::Finish()
// Date: 01.09.2026
// Store the result and close the MetroWidgetDialog via signalFinished().
//-----
void MetroMessageDialog::Finish(EMessageDialogResult result)
{
    _Result = result;
    emit signalFinished();
}

//-----
// Function: MetroMessageDialog::OnAffirmative()
// Date: 01.09.2026
// Changed: 10.09.2026 — Invoked by button click / Space when focused (not Enter).
//-----
void MetroMessageDialog::OnAffirmative()
{
    Finish(EMessageDialogResult::Affirmative);
}

//-----
// Function: MetroMessageDialog::OnCancel()
// Date: 01.09.2026
// Escape: Affirmative-only maps to Affirmative; otherwise Negative (MahApps).
//-----
void MetroMessageDialog::OnCancel()
{
    // MahApps: Affirmative-only maps Esc to Affirmative; otherwise Negative.
    if (_Style == EMessageDialogStyle::Affirmative)
    {
        Finish(EMessageDialogResult::Affirmative);
    }
    else
    {
        Finish(EMessageDialogResult::Negative);
    }
}
