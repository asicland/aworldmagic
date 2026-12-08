#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroDialogHost.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <AL_Theme/AwmThemeManager.h>

namespace
{
    // Longer than MahApps 200ms so Qt Widgets has enough frames to look soft.

#if (AWM_OS==AWM_OS_WIN)
    constexpr int kDimFadeMs = 380*3;
    constexpr int kCardFadeMs = 320*3;
#else
    constexpr int kDimFadeMs = 380 * 1;
    constexpr int kCardFadeMs = 320 * 1;
#endif
    constexpr int kCardShowDelayMs = 50;
    constexpr double kDimTarget = 0.7;
    constexpr double kCardSlideInPx = 16.0;
    constexpr double kCardSlideOutPx = 10.0;

    // Material-style cubic-bezier(0.4, 0, 0.2, 1) — soft start and finish.
    QEasingCurve SoftEase()
    {
        QEasingCurve curve(QEasingCurve::BezierSpline);
        curve.addCubicBezierSegment(QPointF(0.4, 0.0), QPointF(0.2, 1.0), QPointF(1.0, 1.0));
        return curve;
    }
}

//-----
// Function: MetroDimLayer::MetroDimLayer()
// Date: 31.08.2026
// Paint-only overlay; no stylesheet / QGraphicsOpacityEffect (avoids first-frame flash).
//-----
MetroDimLayer::MetroDimLayer(QWidget* parent)
    : QWidget(parent)
    , _Opacity(0.0)
{
    setObjectName(QStringLiteral("MetroDialogOverlay"));
    setAttribute(Qt::WA_StyledBackground, false);
    setAttribute(Qt::WA_NoSystemBackground, true);
    setAutoFillBackground(false);
}

void MetroDimLayer::SetOpacity(double value)
{
    _Opacity = qBound(0.0, value, 1.0);
    update();
}

void MetroDimLayer::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    if (_Opacity <= 0.0)
    {
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setOpacity(_Opacity);
    painter.fillRect(rect(), Qt::black);
}

//-----
// Function: MetroDialogHost::MetroDialogHost()
// Date: 31.08.2026
// Builds inactive / dim / active layers matching MahApps MetroWindow z-order.
//-----
MetroDialogHost::MetroDialogHost(QWidget* windowParent)
    : QWidget(windowParent)
    , _DimLayer(nullptr)
    , _ActiveContainer(nullptr)
    , _ActiveLayout(nullptr)
    , _InactiveContainer(nullptr)
    , _ActiveDialog(nullptr)
    , _ShowDialogsOverTitleBar(true)
    , _DimAnimation(nullptr)
    , _CardSlideY(0.0)
    , _CardSlideAnimation(nullptr)
    , _PopInProgress(false)
{
    setObjectName(QStringLiteral("MetroDialogHost"));
    setAttribute(Qt::WA_StyledBackground, false);
    hide();

    _InactiveContainer = new QWidget(this);
    _InactiveContainer->setObjectName(QStringLiteral("MetroDialogInactive"));
    _InactiveContainer->setAttribute(Qt::WA_StyledBackground, false);
    auto* inactiveLayout = new QVBoxLayout(_InactiveContainer);
    inactiveLayout->setContentsMargins(0, 0, 0, 0);
    inactiveLayout->addStretch(1);

    _DimLayer = new MetroDimLayer(this);

    _ActiveContainer = new QWidget(this);
    _ActiveContainer->setObjectName(QStringLiteral("MetroDialogActive"));
    _ActiveContainer->setAttribute(Qt::WA_StyledBackground, false);
    _ActiveLayout = new QVBoxLayout(_ActiveContainer);
    _ActiveLayout->setContentsMargins(0, 0, 0, 0);
    _ActiveLayout->setSpacing(0);
    _ActiveLayout->addStretch(1);
    _ActiveLayout->addStretch(1);

    if (AwmThemeManager* themeManager = AwmThemeManager::Inst())
    {
        connect(themeManager, &AwmThemeManager::signalThemeChanged, this, [this]() {
            RefreshTheme();
        });
    }

    UpdateGeometryFromWindow();
}

//-----
// Function: MetroDialogHost::EnsureOn()
// Date: 31.08.2026
// Reuses a direct-child host on owner and filters resize (MainWindow has no resizeEvent).
//-----
MetroDialogHost* MetroDialogHost::EnsureOn(QWidget* owner)
{
    if (!owner)
    {
        return nullptr;
    }

    if (auto* existing = owner->findChild<MetroDialogHost*>(
            QStringLiteral("MetroDialogHost"), Qt::FindDirectChildrenOnly))
    {
        existing->UpdateGeometryFromWindow();
        return existing;
    }

    auto* host = new MetroDialogHost(owner);
    owner->installEventFilter(host);
    return host;
}

//-----
// Function: MetroDialogHost::eventFilter()
// Date: 31.08.2026
// Keep the overlay sized to the owner window.
//-----
bool MetroDialogHost::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == parentWidget() && event && event->type() == QEvent::Resize)
    {
        UpdateGeometryFromWindow();
    }
    return QWidget::eventFilter(watched, event);
}

//-----
// Function: MetroDialogHost::SetShowDialogsOverTitleBar()
// Date: 31.08.2026
// Toggles overlay coverage of TitleBar+Menu (MahApps ShowDialogsOverTitleBar).
//-----
void MetroDialogHost::SetShowDialogsOverTitleBar(bool value)
{
    _ShowDialogsOverTitleBar = value;
    UpdateGeometryFromWindow();
}

//-----
// Function: MetroDialogHost::UpdateGeometryFromWindow()
// Date: 31.08.2026
// Sizes the host to the owner window or to the area below menuWidget.
//-----
void MetroDialogHost::UpdateGeometryFromWindow()
{
    QWidget* window = parentWidget();
    if (!window)
    {
        return;
    }

    QRect geo = window->rect();
    if (!_ShowDialogsOverTitleBar)
    {
        if (auto* mainWindow = qobject_cast<QMainWindow*>(window))
        {
            if (QWidget* menuWidget = mainWindow->menuWidget())
            {
                int const top = menuWidget->geometry().bottom() + 1;
                geo = QRect(0, top, window->width(), window->height() - top);
            }
        }
    }

    setGeometry(geo);
    _InactiveContainer->setGeometry(rect());
    _DimLayer->setGeometry(rect());
    _ActiveContainer->setGeometry(rect());
    raise();
}

//-----
// Function: MetroDialogHost::RefreshTheme()
// Date: 31.08.2026
// Pushes current Theme/Accent onto the active and inactive cards.
//-----
void MetroDialogHost::RefreshTheme()
{
    if (_ActiveDialog)
    {
        _ActiveDialog->ApplyColorScheme();
    }
    for (MetroBaseDialog* dialog : _InactiveDialogs)
    {
        if (dialog)
        {
            dialog->ApplyColorScheme();
        }
    }
}

double MetroDialogHost::DimOpacity() const
{
    return _DimLayer ? _DimLayer->Opacity() : 0.0;
}

void MetroDialogHost::SetDimOpacity(double value)
{
    if (_DimLayer)
    {
        _DimLayer->SetOpacity(value);
    }
}

void MetroDialogHost::SetCardSlideY(double value)
{
    _CardSlideY = value;
    if (_ActiveLayout)
    {
        _ActiveLayout->setContentsMargins(0, qRound(value), 0, 0);
    }
}

void MetroDialogHost::StopDimAnimation()
{
    if (_DimAnimation)
    {
        _DimAnimation->stop();
        _DimAnimation->deleteLater();
        _DimAnimation = nullptr;
    }
}

//-----
// Function: MetroDialogHost::StartDimAnimation()
// Date: 31.08.2026
// Non-blocking paint-alpha fade. Easing matches MahApps AccelerationRatio.
//-----
QAbstractAnimation* MetroDialogHost::StartDimAnimation(double from, double to, bool animate)
{
    StopDimAnimation();
    SetDimOpacity(from);
    if (!animate)
    {
        SetDimOpacity(to);
        return nullptr;
    }

    auto* animation = new QPropertyAnimation(this, "dimOpacity", this);
    animation->setDuration(kDimFadeMs);
    animation->setStartValue(from);
    animation->setEndValue(to);
    animation->setEasingCurve(SoftEase());
    _DimAnimation = animation;
    connect(animation, &QPropertyAnimation::finished, this, [this, animation]() {
        if (_DimAnimation == animation)
        {
            _DimAnimation = nullptr;
        }
    });
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    return animation;
}

//-----
// Function: MetroDialogHost::StartCardSlide()
// Date: 31.08.2026
// Eases the card vertically so the appear/dismiss is not opacity-only.
//-----
QAbstractAnimation* MetroDialogHost::StartCardSlide(double from, double to, bool animate, int startDelayMs)
{
    if (_CardSlideAnimation)
    {
        _CardSlideAnimation->stop();
        _CardSlideAnimation->deleteLater();
        _CardSlideAnimation = nullptr;
    }

    SetCardSlideY(from);
    if (!animate)
    {
        SetCardSlideY(to);
        return nullptr;
    }

    auto* animation = new QPropertyAnimation(this, "cardSlideY", this);
    animation->setDuration(kCardFadeMs);
    animation->setStartValue(from);
    animation->setEndValue(to);
    animation->setEasingCurve(SoftEase());

    auto* group = new QSequentialAnimationGroup(this);
    if (startDelayMs > 0)
    {
        group->addPause(startDelayMs);
    }
    group->addAnimation(animation);
    _CardSlideAnimation = group;
    connect(group, &QSequentialAnimationGroup::finished, this, [this, group]() {
        if (_CardSlideAnimation == group)
        {
            _CardSlideAnimation = nullptr;
        }
    });
    group->start(QAbstractAnimation::DeleteWhenStopped);
    return group;
}

//-----
// Function: MetroDialogHost::ShowCard()
// Date: 31.08.2026
// Changed: 31.08.2026 — Finish a pending async hide before showing a new card.
// Public entry: fade the card in using its MetroDialogSettings.
//-----
void MetroDialogHost::ShowCard(MetroBaseDialog* dialog)
{
    if (!dialog)
    {
        return;
    }
    if (_PopInProgress && _ActiveDialog)
    {
        StopDimAnimation();
        if (_CardSlideAnimation)
        {
            _CardSlideAnimation->stop();
            _CardSlideAnimation->deleteLater();
            _CardSlideAnimation = nullptr;
        }
        FinishPopDialog(_ActiveDialog);
    }
    PushDialog(dialog, dialog->Settings().AnimateShow);
}

//-----
// Function: MetroDialogHost::PushDialog()
// Date: 31.08.2026
// Changed: 31.08.2026 — Dim paint-alpha + card slide only (no opacity effect).
//-----
void MetroDialogHost::PushDialog(MetroBaseDialog* dialog, bool animateShow)
{
    bool const firstDialog = (_ActiveDialog == nullptr && _InactiveDialogs.isEmpty());

    if (_ActiveDialog)
    {
        _ActiveLayout->removeWidget(_ActiveDialog);
        _ActiveDialog->setParent(_InactiveContainer);
        _InactiveContainer->layout()->addWidget(_ActiveDialog);
        _InactiveDialogs.append(_ActiveDialog);
    }

    _ActiveDialog = dialog;
    dialog->setParent(_ActiveContainer);
    _ActiveLayout->insertWidget(1, dialog);
    dialog->ApplyColorScheme();

    UpdateGeometryFromWindow();
    if (firstDialog)
    {
        SetDimOpacity(0.0);
    }
    show();
    raise();
    _DimLayer->show();

    if (firstDialog)
    {
        ShowDim(animateShow);
    }

    // Changed: 31.08.2026 — No QGraphicsOpacityEffect (slow pixmap path on Linux).
    dialog->setGraphicsEffect(nullptr);
    dialog->show();
    StartCardSlide(kCardSlideInPx, 0.0, animateShow, animateShow ? kCardShowDelayMs : 0);
    dialog->setFocus();
}

//-----
// Function: MetroDialogHost::PopDialog()
// Date: 31.08.2026
// Changed: 31.08.2026 — Do not block with QEventLoop; Linux hide is instant.
// Fade dim (paint-alpha) without QGraphicsOpacityEffect.
//-----
void MetroDialogHost::PopDialog(MetroBaseDialog* dialog, bool animateHide)
{
    if (!dialog)
    {
        return;
    }

#if (AWM_OS != AWM_OS_WIN)
    // Linux X11: hide animation + nested loop made Cancel feel frozen.
    animateHide = false;
#endif

    bool const lastDialog = (_ActiveDialog == dialog && _InactiveDialogs.isEmpty());
    if (!animateHide)
    {
        FinishPopDialog(dialog);
        return;
    }

    _PopInProgress = true;
    StartCardSlide(0.0, kCardSlideOutPx, true, 0);
    if (lastDialog)
    {
        if (QAbstractAnimation* dimFade = StartDimAnimation(DimOpacity(), 0.0, true))
        {
            connect(dimFade, &QAbstractAnimation::finished, this, [this, dialog]() {
                FinishPopDialog(dialog);
            });
            return;
        }
    }

    FinishPopDialog(dialog);
}

//-----
// Function: MetroDialogHost::FinishPopDialog()
// Date: 31.08.2026
// Remove the card and hide the host (or restore a stacked dialog).
//-----
void MetroDialogHost::FinishPopDialog(MetroBaseDialog* dialog)
{
    _PopInProgress = false;
    if (!dialog)
    {
        return;
    }

    if (_ActiveDialog == dialog)
    {
        _ActiveLayout->removeWidget(dialog);
        _ActiveDialog = nullptr;
    }
    else
    {
        _InactiveDialogs.removeAll(dialog);
        _InactiveContainer->layout()->removeWidget(dialog);
    }

    dialog->hide();
    dialog->deleteLater();

    if (!_InactiveDialogs.isEmpty())
    {
        _ActiveDialog = _InactiveDialogs.takeLast();
        _InactiveContainer->layout()->removeWidget(_ActiveDialog);
        _ActiveDialog->setParent(_ActiveContainer);
        _ActiveLayout->insertWidget(1, _ActiveDialog);
        _ActiveDialog->show();
        _ActiveDialog->setFocus();
    }
    else
    {
        SetDimOpacity(0.0);
        SetCardSlideY(0.0);
        hide();
    }
}

//-----
// Function: MetroDialogHost::ShowDim()
// Date: 31.08.2026
// Animate painted alpha 0→0.7; do not block the UI thread.
//-----
void MetroDialogHost::ShowDim(bool animate)
{
    _DimLayer->show();
    StartDimAnimation(0.0, kDimTarget, animate);
}

void MetroDialogHost::HideDialog(MetroBaseDialog* dialog)
{
    if (!dialog)
    {
        return;
    }
    PopDialog(dialog, dialog->Settings().AnimateHide);
}

//-----
// Function: MetroDialogHost::WaitUntilFinished()
// Date: 31.08.2026
// Changed: 31.08.2026 — Hide is non-blocking so Cancel returns to the owner immediately.
// Block until signalFinished, then hide the card.
//-----
void MetroDialogHost::WaitUntilFinished(MetroBaseDialog* dialog)
{
    if (!dialog)
    {
        return;
    }
    QEventLoop loop;
    connect(dialog, &MetroBaseDialog::signalFinished, &loop, &QEventLoop::quit);
    loop.exec();
    HideDialog(dialog);
}
