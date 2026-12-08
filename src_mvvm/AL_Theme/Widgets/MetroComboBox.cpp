#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/AwmThemeManager.h>
#include <AL_Theme/Widgets/MetroComboBox.h>

namespace
{
    constexpr int kClearButtonWidth = 20;
    constexpr int kClearButtonHeight = 18;
    constexpr int kDropDownWidth = 20;
    //! Compact two-line layout aligned with MahApps floating ComboBox. Added: 31.08.2026
    constexpr int kFloatingComboHeight = 36;
    // Changed: 31.08.2026 — Extra 2px so the 1px top/bottom border is not clipped.
    constexpr int kFloatingComboFramePx = 2;
    constexpr int kFloatingLabelTop = 2;
    constexpr int kFloatingLabelLeft = 6;
    constexpr int kValueTextTop = 15;
}

/*!
 * Non-editable QComboBox that paints empty/placeholder when index is -1.
 * Changed: 10.09.2026 — Paint visible chevron; force popup list below the combo.
 * Added: 31.08.2026
 */
class MetroComboBoxInner : public QComboBox
{
public:
    explicit MetroComboBoxInner(QWidget* parent = nullptr);

    void SetFloatingWatermarkLayout(bool enabled);

protected:
    void paintEvent(QPaintEvent* event) override;
    // Changed: 10.09.2026 — Keep the drop-down list under the combo frame.
    void showPopup() override;

private:
    /*!
     * Draw a chevron in the drop-down arrow rect (QSS has no down-arrow image).
     * Added: 10.09.2026
     */
    void PaintDropDownArrow(QPainter& painter, QStyleOptionComboBox const& opt) const;

    /*!
     * Accent focus ring (custom paintEvent can miss QSS QComboBox:focus).
     * Added: 11.09.2026
     */
    void PaintFocusBorder(QPainter& painter) const;

    //! When true, value text is drawn below the floating watermark. Added: 31.08.2026
    bool _FloatingWatermarkLayout;
};

//-----
// Function: MetroComboBoxInner::MetroComboBoxInner()
// Date: 31.08.2026
// Inner combo used by MetroComboBox (sample Selection ComboBox type 4).
//-----
MetroComboBoxInner::MetroComboBoxInner(QWidget* parent)
    : QComboBox(parent)
    , _FloatingWatermarkLayout(false)
{
}

void MetroComboBoxInner::SetFloatingWatermarkLayout(bool enabled)
{
    _FloatingWatermarkLayout = enabled;
    update();
}

void MetroComboBoxInner::paintEvent(QPaintEvent* event)
{
    if (!_FloatingWatermarkLayout)
    {
        if (currentIndex() < 0)
        {
            QStylePainter painter(this);
            QStyleOptionComboBox opt;
            initStyleOption(&opt);
            painter.drawComplexControl(QStyle::CC_ComboBox, opt);
            // Changed: 10.09.2026 — Theme QSS omits down-arrow image; paint chevron.
            PaintDropDownArrow(painter, opt);

            if (!hasFocus() && !placeholderText().isEmpty())
            {
                opt.palette.setBrush(QPalette::ButtonText, opt.palette.placeholderText());
                opt.currentText = placeholderText();
                painter.drawControl(QStyle::CE_ComboBoxLabel, opt);
            }

            // Changed: 11.09.2026 — Match MetroLineEdit Accent focus border.
            PaintFocusBorder(painter);
            Q_UNUSED(event);
            return;
        }

        QComboBox::paintEvent(event);
        // Changed: 10.09.2026 — Native paint also lacks arrow under Metro QSS.
        {
            QStylePainter painter(this);
            QStyleOptionComboBox opt;
            initStyleOption(&opt);
            PaintDropDownArrow(painter, opt);
            // Changed: 11.09.2026 — Accent focus ring after base paint.
            PaintFocusBorder(painter);
        }
        return;
    }

    QStylePainter painter(this);
    QStyleOptionComboBox opt;
    initStyleOption(&opt);
    painter.drawComplexControl(QStyle::CC_ComboBox, opt);
    // Changed: 10.09.2026 — Visible drop-down chevron for floating watermark combos.
    PaintDropDownArrow(painter, opt);

    if (currentIndex() >= 0)
    {
        QRect editRect = style()->subControlRect(QStyle::CC_ComboBox, &opt, QStyle::SC_ComboBoxEditField, this);
        editRect.setTop(kValueTextTop);
        editRect.setBottom(height() - 2);
        opt.rect = editRect;
        opt.currentText = currentText();
        if (!itemIcon(currentIndex()).isNull())
        {
            opt.currentIcon = itemIcon(currentIndex());
        }

        painter.drawControl(QStyle::CE_ComboBoxLabel, opt);
    }

    // Changed: 11.09.2026 — Floating layout paints its own frame; draw Accent when focused.
    PaintFocusBorder(painter);
    Q_UNUSED(event);
}

//-----
// Function: MetroComboBoxInner::PaintDropDownArrow()
// Date: 10.09.2026
// Metro QSS styles drop-down width but provides no down-arrow image.
//-----
void MetroComboBoxInner::PaintDropDownArrow(QPainter& painter, QStyleOptionComboBox const& opt) const
{
    QRect const arrowRect = style()->subControlRect(
        QStyle::CC_ComboBox, &opt, QStyle::SC_ComboBoxArrow, this);
    if (!arrowRect.isValid() || arrowRect.width() < 4 || arrowRect.height() < 4)
    {
        return;
    }

    QColor const arrowColor = opt.palette.color(
        isEnabled() ? QPalette::Active : QPalette::Disabled, QPalette::Text);

    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(arrowColor, 1.6);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    int const cx = arrowRect.center().x();
    int const cy = arrowRect.center().y();
    // Small chevron pointing down. Added: 10.09.2026
    painter.drawLine(cx - 4, cy - 1, cx, cy + 3);
    painter.drawLine(cx, cy + 3, cx + 4, cy - 1);
    painter.restore();
}

//-----
// Function: MetroComboBoxInner::PaintFocusBorder()
// Date: 11.09.2026
// Same Accent edge as QLineEdit:focus (custom paint can omit QSS :focus).
//-----
void MetroComboBoxInner::PaintFocusBorder(QPainter& painter) const
{
    if (!hasFocus() || !isEnabled())
    {
        return;
    }

    QColor const accent(AwmThemeManager::Inst()->AccentColor());
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(accent, 1));
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
    painter.restore();
}

//-----
// Function: MetroComboBoxInner::showPopup()
// Date: 10.09.2026
// QComboBox may flip the popup above when space is tight; keep the list under
// the field for Import / Metro floating combos.
//-----
void MetroComboBoxInner::showPopup()
{
    QComboBox::showPopup();

    // Defer until after Qt finishes placing the popup (may flip above). Added: 10.09.2026
    QTimer::singleShot(0, this, [this]() {
        QAbstractItemView* itemView = view();
        if (!itemView)
        {
            return;
        }

        QWidget* popup = itemView->window();
        if (!popup || popup == window())
        {
            return;
        }

        QPoint const belowLeft = mapToGlobal(QPoint(0, height()));
        popup->move(belowLeft.x(), belowLeft.y());
    });
}

//-----
// Function: MetroComboBox::MetroComboBox()
// Date: 31.08.2026
// Floating watermark + optional clear button (MahApps ComboBox / sample type 4).
//-----
MetroComboBox::MetroComboBox(QWidget* parent)
    : QWidget(parent)
    , _ComboBox(new MetroComboBoxInner(this))
    , _ClearButton(new QToolButton(_ComboBox))
    , _FloatingLabel(new QLabel(this))
    , _ClearButtonEnabled(false)
    , _FloatingWatermark(false)
{
    _ClearButton->setText(QStringLiteral("\xC3\x97"));
    _ClearButton->setObjectName(QStringLiteral("MetroClearButton"));
    _ClearButton->setCursor(Qt::ArrowCursor);
    _ClearButton->setFocusPolicy(Qt::NoFocus);
    _ClearButton->setFixedSize(kClearButtonWidth, kClearButtonHeight);
    _ClearButton->hide();

    _FloatingLabel->setObjectName(QStringLiteral("MetroFloatingWatermark"));
    _FloatingLabel->setProperty("awmRole", QStringLiteral("floatingWatermark"));
    _FloatingLabel->hide();

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(_ComboBox);

    // Changed: 11.09.2026 — Tab order targeting MetroComboBox reaches the inner combo.
    setFocusProxy(_ComboBox);

    _ComboBox->installEventFilter(this);
    _ComboBox->setProperty("awmRole", QStringLiteral("comboFloating"));

    connect(_ClearButton, &QToolButton::clicked, this, &MetroComboBox::slotClearClicked);
    connect(_ComboBox, qOverload<int>(&QComboBox::currentIndexChanged), this, &MetroComboBox::slotCurrentIndexChanged);
    connect(AwmThemeManager::Inst(), &AwmThemeManager::signalThemeChanged, this, [this]() {
        UpdateFloatingLabelStyle();
    });

    UpdateFloatingLabelStyle();
}

//-----
// Function: MetroComboBox::SetWatermark()
// Date: 31.08.2026
// Updates floating label and empty-state placeholder.
//-----
void MetroComboBox::SetWatermark(QString const& text)
{
    _FloatingLabel->setText(text);
    if (_ComboBox->currentIndex() < 0)
    {
        _ComboBox->setPlaceholderText(text);
    }

    UpdateFloatingLabel();
}

//-----
// Function: MetroComboBox::SetFloatingWatermark()
// Date: 31.08.2026
// Changed: 31.08.2026 — Host/combo height includes 2px border so the bottom
// line is not clipped by max-height / parent clip (New Project overlay).
// Toggles the 36px two-line layout used by sample ComboBox type 4.
//-----
void MetroComboBox::SetFloatingWatermark(bool enabled)
{
    _FloatingWatermark = enabled;

    auto* innerCombo = static_cast<MetroComboBoxInner*>(_ComboBox);
    innerCombo->SetFloatingWatermarkLayout(enabled);

    if (enabled)
    {
        int const framedHeight = kFloatingComboHeight + kFloatingComboFramePx;
        setFixedHeight(framedHeight);
        _ComboBox->setFixedHeight(framedHeight);
    }
    else
    {
        setMinimumHeight(0);
        setMaximumHeight(QWIDGETSIZE_MAX);
        _ComboBox->setMinimumHeight(0);
        _ComboBox->setMaximumHeight(QWIDGETSIZE_MAX);
    }

    UpdateFloatingLabel();
    UpdateComboPadding();
}

void MetroComboBox::SetClearButton(bool enabled)
{
    _ClearButtonEnabled = enabled;
    UpdateClearButton();
}

bool MetroComboBox::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == _ComboBox && event->type() == QEvent::Resize)
    {
        UpdateOverlayGeometry();
    }

    if (watched == _ComboBox && _ClearButton->isVisible())
    {
        if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonRelease)
        {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (_ClearButton->geometry().contains(mouseEvent->pos()))
            {
                if (event->type() == QEvent::MouseButtonRelease
                    && mouseEvent->button() == Qt::LeftButton)
                {
                    ClearSelection();
                }

                return true;
            }
        }
    }

    if (watched == _ComboBox && event->type() == QEvent::FocusIn)
    {
        _ComboBox->update();
    }

    return QWidget::eventFilter(watched, event);
}

void MetroComboBox::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    UpdateOverlayGeometry();
}

void MetroComboBox::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    UpdateOverlayGeometry();
}

void MetroComboBox::UpdateOverlayGeometry()
{
    int const hostW = _ComboBox->width() > 1 ? _ComboBox->width() : width();
    int const hostH = _ComboBox->height() > 1 ? _ComboBox->height() : height();
    int const clearX = qMax(0, hostW - 2 - kDropDownWidth - kClearButtonWidth);
    int const clearY = qMax(0, (hostH - kClearButtonHeight) / 2);

    _ClearButton->setGeometry(clearX, clearY, kClearButtonWidth, kClearButtonHeight);
    if (_ClearButton->isVisible())
    {
        _ClearButton->raise();
    }

    if (_FloatingWatermark && !_FloatingLabel->text().isEmpty())
    {
        _FloatingLabel->adjustSize();
        _FloatingLabel->move(kFloatingLabelLeft, kFloatingLabelTop);
        _FloatingLabel->raise();
    }
}

void MetroComboBox::slotClearClicked()
{
    ClearSelection();
}

void MetroComboBox::ClearSelection()
{
    if (_ComboBox->currentIndex() < 0)
    {
        return;
    }

    if (!_FloatingLabel->text().isEmpty())
    {
        _ComboBox->setPlaceholderText(_FloatingLabel->text());
    }

    _ComboBox->setCurrentIndex(-1);
    UpdateFloatingLabel();
    UpdateClearButton();
    _ComboBox->update();
    _ComboBox->setFocus();
}

void MetroComboBox::slotCurrentIndexChanged(int index)
{
    Q_UNUSED(index);
    UpdateFloatingLabel();
    UpdateClearButton();
    _ComboBox->update();
}

void MetroComboBox::UpdateFloatingLabel()
{
    if (!_FloatingWatermark)
    {
        _FloatingLabel->hide();
        return;
    }

    _FloatingLabel->setVisible(!_FloatingLabel->text().isEmpty());

    if (_ComboBox->currentIndex() < 0 && !_FloatingLabel->text().isEmpty())
    {
        _ComboBox->setPlaceholderText(_FloatingLabel->text());
    }

    UpdateOverlayGeometry();
}

void MetroComboBox::UpdateFloatingLabelStyle()
{
    _FloatingLabel->setStyleSheet(
        QStringLiteral("color: %1; font-size: 10px; background: transparent; padding: 0px; margin: 0px;")
            .arg(AwmThemeManager::Inst()->AccentColor()));
}

void MetroComboBox::UpdateClearButton()
{
    bool const show = _ClearButtonEnabled && _ComboBox->currentIndex() >= 0;
    _ClearButton->setVisible(show);
    UpdateComboPadding();
    UpdateOverlayGeometry();
}

void MetroComboBox::UpdateComboPadding()
{
    // Changed: 10.09.2026 — Do not add kDropDownWidth to padding-right; QComboBox::drop-down
    // already reserves the arrow strip. Extra pad was a large gap before the chevron and
    // clipped the value text. Only reserve clear-button width when clear is enabled.
    int rightPad = 2;
    if (_ClearButton->isVisible() || _ClearButtonEnabled)
    {
        rightPad += kClearButtonWidth;
    }

    if (_FloatingWatermark)
    {
        // Changed: 31.08.2026 — Drop max-height; it clips the 1px bottom border.
        // Changed: 10.09.2026 — Keep drop-down arrow hit area when widget QSS overrides padding.
        _ComboBox->setStyleSheet(
            QStringLiteral(
                "QComboBox {"
                " padding-top: 0px;"
                " padding-bottom: 0px;"
                " padding-left: 6px;"
                " padding-right: %1px;"
                " min-height: %2px;"
                "}"
                "QComboBox::drop-down {"
                " border: none;"
                " width: %3px;"
                " subcontrol-origin: padding;"
                " subcontrol-position: center right;"
                "}"
                "QComboBox::down-arrow {"
                " width: 10px;"
                " height: 10px;"
                "}")
                .arg(rightPad)
                .arg(kFloatingComboHeight)
                .arg(kDropDownWidth));
        return;
    }

    _ComboBox->setStyleSheet(
        QStringLiteral(
            "QComboBox { padding-top: 0px; padding-right: %1px; }"
            "QComboBox::drop-down {"
            " border: none;"
            " width: %2px;"
            " subcontrol-origin: padding;"
            " subcontrol-position: center right;"
            "}"
            "QComboBox::down-arrow { width: 10px; height: 10px; }")
            .arg(rightPad)
            .arg(kDropDownWidth));
}
