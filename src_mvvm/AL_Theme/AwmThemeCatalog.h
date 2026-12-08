#pragma once

#include <AL_Theme/BuildOptionsH.h>

//! Accent color entry matching MahApps Metro color schemes. Added: 27.08.2026
struct AL_THEME_EXPORT AwmAccentEntry
{
    QString Name;
    QString ColorHex;
};

//! Base theme color tokens used to resolve QSS placeholders. Added: 27.08.2026
struct AL_THEME_EXPORT AwmBaseThemeTokens
{
    QString Background;
    QString Foreground;
    QString Border;
    QString ControlBackground;
    QString ControlBorder;
    QString DisabledForeground;
    QString TabBackground;
    QString MutedForeground;
    //! MahApps MenuItem.SelectionFill / TopMenuItem.PressedFill. Added: 31.08.2026
    QString MenuSelection;
    //! MahApps TopMenuItem.SelectionStroke (#90717070). Added: 31.08.2026
    QString MenuStroke;
    //! MahApps TopMenuItem.PressedStroke / SubMenu.Border (#E0717070). Added: 31.08.2026
    QString MenuStrokePressed;
};

/*!
 * Catalog of MahApps-compatible Light/Dark tokens and Accent colors.
 * Added: 27.08.2026
 *
 * Provides the static color tables used by AwmThemeManager when resolving
 * Fusion + QSS themes at runtime.
 */
class AL_THEME_EXPORT AwmThemeCatalog
{
public:
    /*!
     * Return background/foreground/border tokens for the given base theme.
     * Added: 27.08.2026
     * Changed: 31.08.2026 — Includes MenuSelection / MenuStroke / MenuStrokePressed.
     *
     * @param [in] baseTheme Light or Dark base scheme.
     * @return Token set used for QSS placeholder substitution.
     */
    static AwmBaseThemeTokens BaseTokens(EBaseTheme baseTheme);

    /*!
     * Return the fixed MahApps Accent list (23 colors).
     * Added: 27.08.2026
     */
    static QVector<AwmAccentEntry> const& Accents();

    /*!
     * Default Accent name when unset or unknown (Olive).
     * Added: 31.08.2026
     * Changed: 11.09.2026 — Olive (was Purple).
     */
    static QString DefaultAccentName();

    /*!
     * Default Accent color hex for Olive (#6D8764).
     * Added: 31.08.2026
     * Changed: 11.09.2026 — Olive #6D8764 (was Purple #6459DF).
     */
    static QString DefaultAccentColorHex();

    /*!
     * Find accent index by name (case-insensitive); defaults to Olive.
     * Added: 27.08.2026
     * Changed: 31.08.2026 — Fallback Accent is Purple (was Blue).
     * Changed: 11.09.2026 — Fallback Accent is Olive (was Purple).
     *
     * @param [in] accentName Accent display name (e.g. "Olive").
     * @return Index into Accents(), or Olive index when not found.
     */
    static int IndexOfAccent(QString const& accentName);

    /*!
     * Return accent name for index; Olive when out of range.
     * Added: 27.08.2026
     * Changed: 31.08.2026 — Out-of-range fallback is Purple (was Blue).
     * Changed: 11.09.2026 — Out-of-range fallback is Olive (was Purple).
     */
    static QString AccentNameAt(int index);

    /*!
     * Default UI font family (Segoe UI).
     * Added: 27.08.2026
     */
    static QString DefaultFontFamily();

    /*!
     * Default UI font point size (9).
     * Added: 27.08.2026
     */
    static int DefaultFontPointSize();

    /*!
     * Curated app UI font family list (not filtered by installation).
     * Added: 27.08.2026
     */
    static QStringList FontFamilies();

    /*!
     * Allowed UI font point sizes.
     * Added: 27.08.2026
     */
    static QList<int> FontPointSizes();

    /*!
     * Resolve a requested family to an installed font (Default then system fallback).
     * Added: 27.08.2026
     */
    static QString ResolveFontFamily(QString const& requested);

    /*!
     * Resolve point size to an allowed size; Default when not in the list.
     * Added: 27.08.2026
     */
    static int ResolveFontPointSize(int requested);
};
