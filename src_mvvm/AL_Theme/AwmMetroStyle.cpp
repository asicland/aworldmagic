#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/AwmMetroStyle.h>
#include <AL_Theme/AwmThemeCatalog.h>
#include <AL_Theme/AwmThemeManager.h>

namespace
{
    // IdealForeground for Accent-filled Win10 check (MahApps). Added: 11.09.2026
    QColor IdealForegroundFor(QColor const& accent)
    {
        double const luminance =
            0.2126 * accent.redF() + 0.7152 * accent.greenF() + 0.0722 * accent.blueF();
        return luminance > 0.55 ? QColor(Qt::black) : QColor(Qt::white);
    }

    // MahApps-style check path inside the indicator rect. Added: 11.09.2026
    void DrawCheckMark(QPainter* painter, QRectF const& rect, QColor const& color)
    {
        QPen pen(color, qMax(1.6, rect.width() / 7.5), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);
        QPainterPath path;
        path.moveTo(rect.left() + rect.width() * 0.18, rect.top() + rect.height() * 0.50);
        path.lineTo(rect.left() + rect.width() * 0.40, rect.top() + rect.height() * 0.72);
        path.lineTo(rect.left() + rect.width() * 0.82, rect.top() + rect.height() * 0.28);
        painter->drawPath(path);
    }
}

//-----
// Function: AwmMetroStyle::AwmMetroStyle()
// Date: 10.09.2026
// Wraps Fusion (or any base) so button focus comes from QSS only.
//-----
AwmMetroStyle::AwmMetroStyle(QStyle* baseStyle)
    : QProxyStyle(baseStyle)
{
}

//-----
// Function: AwmMetroStyle::DrawCheckBoxIndicator()
// Date: 11.09.2026
// MahApps Win10 (Accent fill + IdealForeground check) vs standard (Accent check glyph).
//-----
void AwmMetroStyle::DrawCheckBoxIndicator(QStyleOption const* option,
    QPainter* painter,
    QWidget const* widget) const
{
    if (!option || !painter)
    {
        return;
    }

    AwmThemeManager* themeManager = AwmThemeManager::Inst();
    AwmBaseThemeTokens const tokens = AwmThemeCatalog::BaseTokens(themeManager->BaseTheme());
    QColor const accent(themeManager->AccentColor());
    QColor const controlBg(tokens.ControlBackground);
    QColor const controlBorder(tokens.ControlBorder);
    QColor const disabledFg(tokens.DisabledForeground);
    QColor const mutedFg(tokens.MutedForeground);
    QColor const themeFg(tokens.Foreground);

    bool const enabled = option->state.testFlag(QStyle::State_Enabled);
    bool const isOn = option->state.testFlag(QStyle::State_On);
    bool const isIndeterminate = option->state.testFlag(QStyle::State_NoChange);
    QString const awmStyle =
        widget ? widget->property(QByteArrayLiteral("awmStyle")).toString() : QString();
    QString const awmRole =
        widget ? widget->property(QByteArrayLiteral("awmRole")).toString() : QString();
    bool const win10 = awmStyle == QLatin1String("win10");

    QRectF const rect = QRectF(option->rect).adjusted(0.5, 0.5, -0.5, -0.5);

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    // ToggleSwitch: Accent / gray pill (no check glyph). Added: 11.09.2026
    if (awmRole == QLatin1String("toggleSwitch"))
    {
        QColor fill = enabled
            ? (isOn ? accent : controlBorder)
            : QColor(tokens.TabBackground);
        painter->setPen(Qt::NoPen);
        painter->setBrush(fill);
        painter->drawRoundedRect(rect, rect.height() / 2.0, rect.height() / 2.0);
        painter->restore();
        return;
    }

    if (win10)
    {
        if (isIndeterminate)
        {
            // Accent stroke + dark inner square (Win10 Null). Added: 11.09.2026
            QColor const stroke = enabled ? accent : disabledFg;
            painter->setPen(QPen(stroke, 1.0));
            painter->setBrush(controlBg);
            painter->drawRoundedRect(rect, 2.0, 2.0);
            QRectF const inner = rect.adjusted(4.0, 4.0, -4.0, -4.0);
            painter->fillRect(inner, enabled ? themeFg : disabledFg);
        }
        else if (isOn)
        {
            QColor const fill = enabled ? accent : controlBg;
            QColor const stroke = enabled ? accent : disabledFg;
            painter->setPen(QPen(stroke, 1.0));
            painter->setBrush(fill);
            painter->drawRoundedRect(rect, 2.0, 2.0);
            QColor const glyph = enabled ? IdealForegroundFor(accent) : disabledFg;
            DrawCheckMark(painter, rect.adjusted(1.0, 1.0, -1.0, -1.0), glyph);
        }
        else
        {
            painter->setPen(QPen(enabled ? controlBorder : disabledFg, 1.0));
            painter->setBrush(controlBg);
            painter->drawRoundedRect(rect, 2.0, 2.0);
        }
    }
    else
    {
        // Standard MahApps: ThemeBackground box + Accent check / Gray dash. Added: 11.09.2026
        painter->setPen(QPen(enabled ? controlBorder : disabledFg, 1.0));
        painter->setBrush(controlBg);
        painter->drawRect(rect);

        if (isIndeterminate)
        {
            qreal const dashW = rect.width() * 0.45;
            qreal const dashH = qMax(2.0, rect.height() * 0.16);
            QRectF const dash(
                rect.center().x() - dashW / 2.0,
                rect.center().y() - dashH / 2.0,
                dashW,
                dashH);
            painter->fillRect(dash, enabled ? mutedFg : disabledFg);
        }
        else if (isOn)
        {
            // Accent check glyph on ThemeBackground (MahApps CheckmarkFill). Added: 11.09.2026
            DrawCheckMark(painter, rect.adjusted(1.0, 1.0, -1.0, -1.0),
                enabled ? accent : disabledFg);
        }
    }

    painter->restore();
}

//-----
// Function: AwmMetroStyle::drawPrimitive()
// Date: 10.09.2026
// Changed: 11.09.2026 — Custom PE_IndicatorCheckBox (MahApps Accent Win10/standard).
// Drop PE_FrameFocusRect for QPushButton / QToolButton (QSS :focus border instead).
//-----
void AwmMetroStyle::drawPrimitive(PrimitiveElement element,
    QStyleOption const* option,
    QPainter* painter,
    QWidget const* widget) const
{
    if (element == PE_FrameFocusRect
        && widget != nullptr
        && (qobject_cast<QPushButton const*>(widget) != nullptr
            || qobject_cast<QToolButton const*>(widget) != nullptr))
    {
        return;
    }

    // MahApps CheckBox / ToggleSwitch indicator (skip Fusion glyph). Added: 11.09.2026
    if (element == PE_IndicatorCheckBox)
    {
        DrawCheckBoxIndicator(option, painter, widget);
        return;
    }

    QProxyStyle::drawPrimitive(element, option, painter, widget);
}
