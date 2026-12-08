#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/MetroTitleBar.h>

//-----
// Function: MetroTitleBar::MetroTitleBar()
// Date: 27.08.2026
// Builds MahApps-like title bar with command hosts and chrome buttons.
//-----
MetroTitleBar::MetroTitleBar(QWidget* parent)
    : QWidget(parent)
    , _RootLayout(nullptr)
    , _LeftCommandsLayout(nullptr)
    , _RightCommandsLayout(nullptr)
    , _TitleLabel(nullptr)
    , _IconLabel(nullptr)
    , _MaximizeButton(nullptr)
{
    setObjectName(QStringLiteral("MetroTitleBar"));
    setFixedHeight(32);
    setAttribute(Qt::WA_StyledBackground, true);

    _RootLayout = new QHBoxLayout(this);
    _RootLayout->setContentsMargins(8, 0, 0, 0);
    _RootLayout->setSpacing(4);

    auto* leftHost = new QWidget(this);
    leftHost->setObjectName(QStringLiteral("MetroLeftWindowCommands"));
    _LeftCommandsLayout = new QHBoxLayout(leftHost);
    _LeftCommandsLayout->setContentsMargins(0, 0, 0, 0);
    _LeftCommandsLayout->setSpacing(2);
    _RootLayout->addWidget(leftHost);

    _IconLabel = new QLabel(this);
    _IconLabel->setObjectName(QStringLiteral("MetroTitleIcon"));
    _IconLabel->setFixedSize(16, 16);
    _RootLayout->addWidget(_IconLabel);

    _TitleLabel = new QLabel(this);
    _TitleLabel->setObjectName(QStringLiteral("MetroTitleLabel"));
    _RootLayout->addWidget(_TitleLabel);

    _RootLayout->addStretch(1);

    auto* rightHost = new QWidget(this);
    rightHost->setObjectName(QStringLiteral("MetroRightWindowCommands"));
    _RightCommandsLayout = new QHBoxLayout(rightHost);
    _RightCommandsLayout->setContentsMargins(0, 0, 0, 0);
    _RightCommandsLayout->setSpacing(2);
    _RootLayout->addWidget(rightHost);

    QPushButton* minimizeButton = CreateChromeButton(QStringLiteral("─"), QStringLiteral("MetroChromeMinimize"));
    connect(minimizeButton, &QPushButton::clicked, this, &MetroTitleBar::slotMinimize);
    _RootLayout->addWidget(minimizeButton);

    _MaximizeButton = CreateChromeButton(QStringLiteral("☐"), QStringLiteral("MetroChromeMaximize"));
    connect(_MaximizeButton, &QPushButton::clicked, this, &MetroTitleBar::slotToggleMaximize);
    _RootLayout->addWidget(_MaximizeButton);

    QPushButton* closeButton = CreateChromeButton(QStringLiteral("✕"), QStringLiteral("MetroChromeClose"));
    connect(closeButton, &QPushButton::clicked, this, &MetroTitleBar::slotClose);
    _RootLayout->addWidget(closeButton);
}

//-----
// Function: MetroTitleBar::SetTitle()
// Date: 27.08.2026
// Changed: 27.08.2026 — Keep original casing so Version/Project path stay readable.
//-----
void MetroTitleBar::SetTitle(QString const& title)
{
    _TitleLabel->setText(title);
}

//-----
// Function: MetroTitleBar::SetIcon()
// Date: 27.08.2026
//-----
void MetroTitleBar::SetIcon(QIcon const& icon)
{
    _IconLabel->setPixmap(icon.pixmap(16, 16));
}

//-----
// Function: MetroTitleBar::ApplyThemeColors()
// Date: 27.08.2026
// Changed: 31.08.2026 — TitleBar uses WindowTitleBrush (= Accent) + IdealForeground (MahApps).
// Applies inline QSS so title bar tracks Theme/Accent immediately.
//-----
void MetroTitleBar::ApplyThemeColors(QColor const& background, QColor const& foreground, QColor const& accent)
{
    Q_UNUSED(accent);

    // Hover overlay: light on dark IdealForeground, dark on light IdealForeground.
    QString const hoverBg = foreground.lightness() > 128
        ? QStringLiteral("rgba(0, 0, 0, 40)")
        : QStringLiteral("rgba(255, 255, 255, 40)");

    setStyleSheet(QStringLiteral(
        "#MetroTitleBar {"
        "  background-color: %1;"
        "  color: %2;"
        "  border: none;"
        "}"
        "#MetroTitleBar QLabel {"
        "  color: %2;"
        "  background: transparent;"
        "}"
        "#MetroTitleBar QPushButton#MetroWindowCommand {"
        "  color: %2;"
        "  background: transparent;"
        "  border: none;"
        "  padding: 4px 8px;"
        "  min-width: 0px;"
        "  min-height: 24px;"
        "}"
        "#MetroTitleBar QPushButton#MetroWindowCommand:hover {"
        "  background-color: %3;"
        "}"
        "#MetroTitleBar QPushButton#MetroChromeMinimize,"
        "#MetroTitleBar QPushButton#MetroChromeMaximize,"
        "#MetroTitleBar QPushButton#MetroChromeClose {"
        "  color: %2;"
        "  background: transparent;"
        "  border: none;"
        "  padding: 0px;"
        "  min-width: 46px;"
        "  max-width: 46px;"
        "  min-height: 32px;"
        "}"
        "#MetroTitleBar QPushButton#MetroChromeMinimize:hover,"
        "#MetroTitleBar QPushButton#MetroChromeMaximize:hover {"
        "  background-color: %3;"
        "}"
        "#MetroTitleBar QPushButton#MetroChromeClose:hover {"
        "  background-color: #E81123;"
        "  color: white;"
        "}")
                      .arg(background.name(), foreground.name(), hoverBg));
}

//-----
// Function: MetroTitleBar::SetMaximizedVisual()
// Date: 27.08.2026
//-----
void MetroTitleBar::SetMaximizedVisual(bool isMaximized)
{
    _MaximizeButton->setText(isMaximized ? QStringLiteral("❐") : QStringLiteral("☐"));
}

//-----
// Function: MetroTitleBar::AddLeftCommand()
// Date: 27.08.2026
//-----
void MetroTitleBar::AddLeftCommand(QWidget* commandWidget)
{
    if (!commandWidget || !_LeftCommandsLayout)
    {
        return;
    }

    commandWidget->setParent(_LeftCommandsLayout->parentWidget());
    _LeftCommandsLayout->addWidget(commandWidget);
}

//-----
// Function: MetroTitleBar::AddRightCommand()
// Date: 27.08.2026
//-----
void MetroTitleBar::AddRightCommand(QWidget* commandWidget)
{
    if (!commandWidget || !_RightCommandsLayout)
    {
        return;
    }

    commandWidget->setParent(_RightCommandsLayout->parentWidget());
    _RightCommandsLayout->addWidget(commandWidget);
}

//-----
// Function: MetroTitleBar::CreateCommandButton()
// Date: 27.08.2026
//-----
QPushButton* MetroTitleBar::CreateCommandButton(QString const& text)
{
    auto* button = new QPushButton(text, this);
    button->setObjectName(QStringLiteral("MetroWindowCommand"));
    button->setCursor(Qt::PointingHandCursor);
    button->setFlat(true);
    button->setFocusPolicy(Qt::NoFocus);
    return button;
}

//-----
// Function: MetroTitleBar::mousePressEvent()
// Date: 27.08.2026
// Changed: 31.08.2026 — Top (and corner) edge of the title bar starts
// startSystemResize so height shrinks instead of the window translating.
//-----
void MetroTitleBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        QWidget* child = childAt(event->position().toPoint());
        if (!IsInteractiveChild(child))
        {
            QWidget* host = window();
            if (QWindow* handle = host ? host->windowHandle() : nullptr)
            {
                if (!host->isMaximized())
                {
                    constexpr int kBorderWidth = 6;
                    QPoint const windowPos = mapTo(host, event->position().toPoint());
                    Qt::Edges edges;
                    if (windowPos.x() <= kBorderWidth)
                    {
                        edges |= Qt::LeftEdge;
                    }
                    if (windowPos.x() >= host->width() - kBorderWidth)
                    {
                        edges |= Qt::RightEdge;
                    }
                    if (windowPos.y() <= kBorderWidth)
                    {
                        edges |= Qt::TopEdge;
                    }
                    if (edges)
                    {
                        handle->startSystemResize(edges);
                        event->accept();
                        return;
                    }
                }

                handle->startSystemMove();
                event->accept();
                return;
            }
        }
    }

    QWidget::mousePressEvent(event);
}

//-----
// Function: MetroTitleBar::mouseDoubleClickEvent()
// Date: 27.08.2026
//-----
void MetroTitleBar::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        QWidget* child = childAt(event->position().toPoint());
        if (!IsInteractiveChild(child))
        {
            slotToggleMaximize();
            event->accept();
            return;
        }
    }

    QWidget::mouseDoubleClickEvent(event);
}

//-----
// Function: MetroTitleBar::CreateChromeButton()
// Date: 27.08.2026
//-----
QPushButton* MetroTitleBar::CreateChromeButton(QString const& text, QString const& objectName)
{
    auto* button = new QPushButton(text, this);
    button->setObjectName(objectName);
    button->setFlat(true);
    button->setFocusPolicy(Qt::NoFocus);
    return button;
}

//-----
// Function: MetroTitleBar::IsInteractiveChild()
// Date: 27.08.2026
// True for buttons or widgets hosted in left/right command areas.
//-----
bool MetroTitleBar::IsInteractiveChild(QWidget* widget) const
{
    for (QWidget* current = widget; current && current != this; current = current->parentWidget())
    {
        if (qobject_cast<QAbstractButton*>(current))
        {
            return true;
        }

        QString const objectName = current->objectName();
        if (objectName == QStringLiteral("MetroLeftWindowCommands")
            || objectName == QStringLiteral("MetroRightWindowCommands"))
        {
            return true;
        }
    }
    return false;
}

//-----
// Function: MetroTitleBar::WindowHost()
// Date: 27.08.2026
//-----
QWidget* MetroTitleBar::WindowHost() const
{
    return window();
}

//-----
// Function: MetroTitleBar::slotMinimize()
// Date: 27.08.2026
//-----
void MetroTitleBar::slotMinimize()
{
    if (QWidget* host = WindowHost())
    {
        host->showMinimized();
    }
}

//-----
// Function: MetroTitleBar::slotToggleMaximize()
// Date: 27.08.2026
//-----
void MetroTitleBar::slotToggleMaximize()
{
    QWidget* host = WindowHost();
    if (!host)
    {
        return;
    }

    if (host->isMaximized())
    {
        host->showNormal();
        SetMaximizedVisual(false);
    }
    else
    {
        host->showMaximized();
        SetMaximizedVisual(true);
    }
}

//-----
// Function: MetroTitleBar::slotClose()
// Date: 27.08.2026
//-----
void MetroTitleBar::slotClose()
{
    if (QWidget* host = WindowHost())
    {
        host->close();
    }
}
