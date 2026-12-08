#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/AwmThemeCatalog.h>

/*!
 * Runtime Theme/Accent manager (MahApps ThemeManager counterpart for Qt).
 * Added: 27.08.2026
 *
 * Loads Fusion + QSS from resources, persists Light/Dark, Accent, and app UI
 * font via QSettings, and emits signalThemeChanged when the active theme changes.
 */
class AL_THEME_EXPORT AwmThemeManager : public QObject
{
    Q_OBJECT

public:
    /*!
     * Return the process-wide theme manager singleton.
     * Added: 27.08.2026
     */
    static AwmThemeManager* Inst();

    /*!
     * Load BaseTheme/Accent/Font from QSettings (defaults: Light + Purple + Segoe UI 9).
     * Added: 27.08.2026
     * Changed: 27.08.2026 — Also loads FontFamily / FontPointSize.
     * Changed: 31.08.2026 — Default Accent is Purple (was Blue).
     * Changed: 31.08.2026 — Default BaseTheme is Light (was Dark).
     */
    void LoadSettings();

    /*!
     * Persist the current BaseTheme/Accent/Font to QSettings.
     * Added: 27.08.2026
     * Changed: 27.08.2026 — Also saves FontFamily / FontPointSize.
     * Changed: 31.08.2026 — sync() so Accent survives process exit.
     */
    void SaveSettings() const;

    /*!
     * Apply Fusion style, palette, app font, and resolved QSS to the application.
     * Added: 27.08.2026
     * Changed: 27.08.2026 — Applies app UI font via QApplication::setFont.
     *
     * @param [in] application QApplication instance to style.
     */
    void Apply(QApplication* application);

    EBaseTheme BaseTheme() const { return _BaseTheme; }
    QString AccentName() const { return _AccentName; }
    QString AccentColor() const { return _AccentColor; }

    /*!
     * Active app UI font family after Catalog resolve.
     * Added: 27.08.2026
     */
    QString FontFamily() const { return _FontFamily; }

    /*!
     * Active app UI font point size after Catalog resolve.
     * Added: 27.08.2026
     */
    int FontPointSize() const { return _FontPointSize; }

    /*!
     * Build QFont from the active family and point size.
     * Added: 27.08.2026
     */
    QFont Font() const;

    /*!
     * Switch Light/Dark base theme and persist; emits signalThemeChanged.
     * Added: 27.08.2026
     */
    void SetBaseTheme(EBaseTheme baseTheme);

    /*!
     * Switch Accent color scheme by name and persist; emits signalThemeChanged.
     * Added: 27.08.2026
     */
    void SetAccent(QString const& accentName);

    /*!
     * Switch app UI font (family + point size), persist, and emit signalThemeChanged.
     * Added: 27.08.2026
     *
     * @param [in] family Requested font family (resolved via Catalog).
     * @param [in] pointSize Requested point size (resolved via Catalog).
     */
    void SetFont(QString const& family, int pointSize);

private:
    explicit AwmThemeManager(QObject* parent = nullptr);

    QString ResolveStylesheet() const;
    void ApplyPalette(QApplication* application) const;
    void ApplyFont(QApplication* application) const;

    //! Active Light/Dark base scheme. Added: 27.08.2026
    EBaseTheme _BaseTheme;

    //! Active Accent name (e.g. Purple). Added: 27.08.2026
    //! Changed: 31.08.2026 — Default is Purple.
    QString _AccentName;

    //! Active Accent color hex (e.g. #6459DF). Added: 27.08.2026
    //! Changed: 31.08.2026 — Default is Purple #6459DF.
    QString _AccentColor;

    //! Active app UI font family. Added: 27.08.2026
    QString _FontFamily;

    //! Active app UI font point size. Added: 27.08.2026
    int _FontPointSize;

signals:
    /*!
     * Emitted after BaseTheme, Accent, or Font changes (before or after Apply by caller).
     * Added: 27.08.2026
     * Changed: 27.08.2026 — Also emitted for Font changes.
     */
    void signalThemeChanged();
};
