#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroBusyHatchBar.h>
#include <AL_Theme/AwmThemeManager.h>

namespace
{
    //! MahApps ProgressBar MinHeight. Added: 05.09.2026
    constexpr int kBarHeightPx = 10;
    //! Absolute gradient period (StartPoint 20). Added: 05.09.2026
    constexpr qreal kPeriodPx = 20.0;
    //! Storyboard duration for X 0..20. Added: 05.09.2026
    constexpr int kPeriodMs = 350;
    //! paint timer. Added: 05.09.2026
    constexpr int kTickMs = 16;
    //! tan(30deg) for SkewTransform AngleX=-30. Added: 05.09.2026
    constexpr qreal kShearX = 0.57735026919;
}

//-----
// Function: MetroBusyHatchBar::MetroBusyHatchBar()
// Date: 05.09.2026
// 10px Accent strip; timer starts when shown.
//-----
MetroBusyHatchBar::MetroBusyHatchBar(QWidget* parent)
    : QWidget(parent)
    , _Accent(AwmThemeManager::Inst()->AccentColor())
    , _Offset(0.0)
    , _Timer(new QTimer(this))
{
    setObjectName(QStringLiteral("MetroBusyHatchBar"));
    setFixedHeight(kBarHeightPx);
    setAttribute(Qt::WA_StyledBackground, false);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    _Timer->setInterval(kTickMs);
    connect(_Timer, &QTimer::timeout, this, &MetroBusyHatchBar::slotTick);
    connect(AwmThemeManager::Inst(), &AwmThemeManager::signalThemeChanged,
        this, &MetroBusyHatchBar::slotThemeChanged);
}

//-----
// Function: MetroBusyHatchBar::paintEvent()
// Date: 05.09.2026
// Accent fill, then MahApps ProgressIndeterminate overlay (repeat + -30 shear).
//-----
void MetroBusyHatchBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.fillRect(rect(), _Accent);

    QLinearGradient gradient(QPointF(kPeriodPx, 0.0), QPointF(0.0, 0.0));
    gradient.setSpread(QGradient::RepeatSpread);
    gradient.setColorAt(0.0, QColor(0x87, 0x87, 0x87, 0x33));
    gradient.setColorAt(0.093, QColor(0, 0, 0, 0x4C));
    gradient.setColorAt(0.548, QColor(0, 0, 0, 0x4C));
    gradient.setColorAt(0.651, QColor(0x95, 0x95, 0x95, 0x33));

    painter.save();
    painter.setOpacity(0.7);
    painter.translate(_Offset, 0.0);
    painter.shear(-kShearX, 0.0);

    int const extra = static_cast<int>(kShearX * static_cast<qreal>(height())) + 1
        + static_cast<int>(kPeriodPx);
    QRect const fillRect(
        -extra - static_cast<int>(kPeriodPx),
        0,
        width() + 2 * extra + 2 * static_cast<int>(kPeriodPx),
        height());
    painter.fillRect(fillRect, gradient);
    painter.restore();
}

//-----
// Function: MetroBusyHatchBar::showEvent()
// Date: 05.09.2026
// Run the hatch while the Busy card is visible.
//-----
void MetroBusyHatchBar::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    StartTimer();
}

//-----
// Function: MetroBusyHatchBar::hideEvent()
// Date: 05.09.2026
// Stop the hatch when the card is hidden.
//-----
void MetroBusyHatchBar::hideEvent(QHideEvent* event)
{
    StopTimer();
    QWidget::hideEvent(event);
}

//-----
// Function: MetroBusyHatchBar::StartTimer()
// Date: 05.09.2026
//-----
void MetroBusyHatchBar::StartTimer()
{
    if (!_Timer->isActive())
    {
        _Timer->start();
    }
}

//-----
// Function: MetroBusyHatchBar::StopTimer()
// Date: 05.09.2026
//-----
void MetroBusyHatchBar::StopTimer()
{
    _Timer->stop();
}

//-----
// Function: MetroBusyHatchBar::slotTick()
// Date: 05.09.2026
// Advance offset so one period completes in 350ms.
//-----
void MetroBusyHatchBar::slotTick()
{
    _Offset += kPeriodPx * static_cast<qreal>(kTickMs) / static_cast<qreal>(kPeriodMs);
    if (_Offset >= kPeriodPx)
    {
        _Offset -= kPeriodPx;
    }
    update();
}

//-----
// Function: MetroBusyHatchBar::slotThemeChanged()
// Date: 05.09.2026
//-----
void MetroBusyHatchBar::slotThemeChanged()
{
    _Accent = QColor(AwmThemeManager::Inst()->AccentColor());
    update();
}
