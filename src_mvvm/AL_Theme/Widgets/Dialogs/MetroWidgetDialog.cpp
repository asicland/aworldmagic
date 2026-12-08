#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <AL_Theme/AwmThemeManager.h>

namespace
{
    //! Visible Accent ring around Theme (window-colored) cards. Added: 31.08.2026
    constexpr int kAccentFramePx = 2;
}

//-----
// Function: MetroWidgetDialog::MetroWidgetDialog()
// Date: 31.08.2026
// Changed: 31.08.2026 — 2px layout inset so the Accent frame is not covered by the card.
// Frameless QDialog so the Metro card is the chrome (no OS title bar, no DIM).
//-----
MetroWidgetDialog::MetroWidgetDialog(QWidget* owner)
    : QDialog(owner, Qt::FramelessWindowHint | Qt::Dialog)
    , _Owner(owner)
    , _Dialog(nullptr)
    , _ShrinkToHintOnCenter(true)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setObjectName(QStringLiteral("MetroWidgetDialog"));
    setModal(true);
    setWindowModality(owner ? Qt::WindowModal : Qt::ApplicationModal);
    ApplyAccentChrome();

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(kAccentFramePx, kAccentFramePx, kAccentFramePx, kAccentFramePx);
    layout->setSpacing(0);

    connect(AwmThemeManager::Inst(), &AwmThemeManager::signalThemeChanged,
            this, &MetroWidgetDialog::slotThemeChanged);
}

//-----
// Function: MetroWidgetDialog::SetDialog()
// Date: 31.08.2026
// Changed: 31.08.2026 — Size includes the Accent frame inset.
// Changed: 04.09.2026 — Prefer sizeHint when larger than the 640 floor so wide forms
// (e.g. New Project two-column) are not clipped; still floor small cards at 420/640.
// Reparents the card and sizes this QDialog to the card hint.
//-----
void MetroWidgetDialog::SetDialog(MetroBaseDialog* dialog)
{
    if (!dialog)
    {
        return;
    }
    _Dialog = dialog;
    dialog->setParent(this);
    layout()->addWidget(dialog);
    dialog->ApplyColorScheme();
    dialog->show();
    dialog->adjustSize();

    int width = qMax(dialog->sizeHint().width(), 420);
    if (_Owner)
    {
        // Raise small cards toward 640; do not shrink cards that already need more width.
        width = qMax(width, qMin(_Owner->width(), 640));
    }
    int const contentHeight = qMax(dialog->sizeHint().height(), 160);
    resize(width + kAccentFramePx * 2, contentHeight + kAccentFramePx * 2);
    setWindowTitle(dialog->windowTitle());
}

//-----
// Function: MetroWidgetDialog::SetShrinkToHintOnCenter()
// Date: 04.09.2026
// Opt out of CenterOnOwner adjustSize so SetDialog floors stay (Busy cards).
//-----
void MetroWidgetDialog::SetShrinkToHintOnCenter(bool shrink)
{
    _ShrinkToHintOnCenter = shrink;
}

//-----
// Function: MetroWidgetDialog::CenterOnOwner()
// Date: 31.08.2026
// Changed: 04.09.2026 — Center on owner window in global coords; clamp to available screen
// so oversized cards are not pushed off toward the bottom-right.
// Changed: 04.09.2026 — Skip adjustSize when Busy keeps the 640x160 host size.
//-----
void MetroWidgetDialog::CenterOnOwner()
{
    if (_ShrinkToHintOnCenter)
    {
        adjustSize();
    }

    QRect ref;
    if (_Owner)
    {
        QWidget* const ownerWindow = _Owner->window() ? _Owner->window() : _Owner;
        ref = ownerWindow->frameGeometry();
    }
    else if (QScreen* screen = QGuiApplication::primaryScreen())
    {
        ref = screen->availableGeometry();
    }
    else
    {
        return;
    }

    QPoint topLeft(ref.center().x() - width() / 2, ref.center().y() - height() / 2);

    QScreen* screen = QGuiApplication::screenAt(ref.center());
    if (!screen)
    {
        screen = QGuiApplication::primaryScreen();
    }
    if (screen)
    {
        QRect const avail = screen->availableGeometry();
        if (width() <= avail.width())
        {
            topLeft.setX(qBound(topLeft.x(), avail.left(), avail.right() - width() + 1));
        }
        else
        {
            topLeft.setX(avail.left());
        }
        if (height() <= avail.height())
        {
            topLeft.setY(qBound(topLeft.y(), avail.top(), avail.bottom() - height() + 1));
        }
        else
        {
            topLeft.setY(avail.top());
        }
    }

    move(topLeft);
}

//-----
// Function: MetroWidgetDialog::ExecCard()
// Date: 31.08.2026
// Changed: 04.09.2026 — Re-center after show so final laid-out size is used.
//-----
void MetroWidgetDialog::ExecCard(QWidget* owner, MetroBaseDialog* dialog)
{
    if (!dialog)
    {
        return;
    }
    auto* window = new MetroWidgetDialog(owner);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    // Layout may settle after the first show; recenter once before blocking. Added: 04.09.2026
    QTimer::singleShot(0, window, [window]() {
        if (window)
        {
            window->CenterOnOwner();
        }
    });
    window->exec();
    window->deleteLater();
}

//-----
// Function: MetroWidgetDialog::keyPressEvent()
// Date: 10.09.2026
// Do not let QDialog activate a default button on Enter; Space on focused button only.
//-----
void MetroWidgetDialog::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
    {
        return;
    }
    QDialog::keyPressEvent(event);
}

//-----
// Function: MetroWidgetDialog::ApplyAccentChrome()
// Date: 31.08.2026
// Changed: 31.08.2026 — Opaque Accent fill in the layout inset (Theme cards match
// the window; a 0-margin stylesheet border is covered by the child).
//-----
void MetroWidgetDialog::ApplyAccentChrome()
{
    QColor const accent(AwmThemeManager::Inst()->AccentColor());
    setStyleSheet(QStringLiteral(
        "QDialog#MetroWidgetDialog {"
        "  background-color: %1;"
        "}")
                      .arg(accent.name()));
}

//-----
// Function: MetroWidgetDialog::slotThemeChanged()
// Date: 31.08.2026
// Refresh Accent frame and hosted card colors.
//-----
void MetroWidgetDialog::slotThemeChanged()
{
    ApplyAccentChrome();
    if (_Dialog)
    {
        _Dialog->ApplyColorScheme();
    }
}
