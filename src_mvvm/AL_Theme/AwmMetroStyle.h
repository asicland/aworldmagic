#pragma once

#include <AL_Theme/BuildOptionsH.h>

/*!
 * Fusion proxy: QSS focus on buttons; MahApps-like CheckBox indicators.
 * Added: 10.09.2026
 * Changed: 11.09.2026 — Paint PE_IndicatorCheckBox (Win10 / standard Accent).
 *
 * Keyboard focus for push/tool buttons uses QSS borders (awm-metro-base.qss).
 * CheckBox glyphs use Accent from AwmThemeManager so Fusion does not cover them.
 */
class AL_THEME_EXPORT AwmMetroStyle : public QProxyStyle
{
public:
    explicit AwmMetroStyle(QStyle* baseStyle);

    void drawPrimitive(PrimitiveElement element,
        QStyleOption const* option,
        QPainter* painter,
        QWidget const* widget = nullptr) const override;

private:
    /*!
     * Draw MahApps Win10 / standard / toggleSwitch checkbox indicator.
     * Added: 11.09.2026
     */
    void DrawCheckBoxIndicator(QStyleOption const* option,
        QPainter* painter,
        QWidget const* widget) const;
};
