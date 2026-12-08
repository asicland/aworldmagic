#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/AwmThemeManager.h>
#include <AL_Theme/AwmMetroStyle.h>

namespace
{
    QString ReplaceAll(QString text, QString const& token, QString const& value)
    {
        return text.replace(token, value);
    }
}

//-----
// Function: AwmThemeManager::Inst()
// Date: 27.08.2026
// Process-wide singleton used from main.cpp and Theme/Accent menus.
//-----
AwmThemeManager* AwmThemeManager::Inst()
{
    static AwmThemeManager instance;
    return &instance;
}

//-----
// Function: AwmThemeManager::AwmThemeManager()
// Date: 27.08.2026
// Changed: 31.08.2026 — Default Accent is Purple (was Blue).
// Changed: 31.08.2026 — Default BaseTheme is Light (was Dark).
// Defaults: Light + Purple + Segoe UI 9pt.
//-----
AwmThemeManager::AwmThemeManager(QObject* parent)
    : QObject(parent)
    , _BaseTheme(EBaseTheme::Light)
    , _AccentName(AwmThemeCatalog::DefaultAccentName())
    , _AccentColor(AwmThemeCatalog::DefaultAccentColorHex())
    , _FontFamily(AwmThemeCatalog::DefaultFontFamily())
    , _FontPointSize(AwmThemeCatalog::DefaultFontPointSize())
{
}

//-----
// Function: AwmThemeManager::LoadSettings()
// Date: 27.08.2026
// Changed: 27.08.2026 — Load FontFamily / FontPointSize from Theme settings group.
// Changed: 31.08.2026 — Default Accent is Purple; restores last saved Accent on startup.
// Changed: 31.08.2026 — Default BaseTheme is Light (was Dark).
//-----
void AwmThemeManager::LoadSettings()
{
    QSettings settings;
    settings.beginGroup(QStringLiteral("Theme"));
    QString const baseName = settings.value(QStringLiteral("BaseTheme"), QStringLiteral("Light")).toString();
    _BaseTheme = baseName.compare(QStringLiteral("Light"), Qt::CaseInsensitive) == 0
        ? EBaseTheme::Light
        : EBaseTheme::Dark;

    _AccentName = settings.value(QStringLiteral("Accent"), AwmThemeCatalog::DefaultAccentName()).toString();
    int const accentIndex = AwmThemeCatalog::IndexOfAccent(_AccentName);
    _AccentName = AwmThemeCatalog::AccentNameAt(accentIndex);
    _AccentColor = AwmThemeCatalog::Accents().at(accentIndex).ColorHex;

    QString const storedFamily = settings.value(
        QStringLiteral("FontFamily"),
        AwmThemeCatalog::DefaultFontFamily()).toString();
    int const storedPointSize = settings.value(
        QStringLiteral("FontPointSize"),
        AwmThemeCatalog::DefaultFontPointSize()).toInt();
    _FontFamily = AwmThemeCatalog::ResolveFontFamily(storedFamily);
    _FontPointSize = AwmThemeCatalog::ResolveFontPointSize(storedPointSize);
    settings.endGroup();
}

//-----
// Function: AwmThemeManager::SaveSettings()
// Date: 27.08.2026
// Changed: 27.08.2026 — Persist FontFamily / FontPointSize.
// Changed: 31.08.2026 — sync() so Accent survives process exit.
//-----
void AwmThemeManager::SaveSettings() const
{
    QSettings settings;
    settings.beginGroup(QStringLiteral("Theme"));
    settings.setValue(QStringLiteral("BaseTheme"),
        _BaseTheme == EBaseTheme::Light ? QStringLiteral("Light") : QStringLiteral("Dark"));
    settings.setValue(QStringLiteral("Accent"), _AccentName);
    settings.setValue(QStringLiteral("FontFamily"), _FontFamily);
    settings.setValue(QStringLiteral("FontPointSize"), _FontPointSize);
    settings.endGroup();
    settings.sync();
}

//-----
// Function: AwmThemeManager::SetBaseTheme()
// Date: 27.08.2026
//-----
void AwmThemeManager::SetBaseTheme(EBaseTheme baseTheme)
{
    if (_BaseTheme == baseTheme)
    {
        return;
    }

    _BaseTheme = baseTheme;
    SaveSettings();
    emit signalThemeChanged();
}

//-----
// Function: AwmThemeManager::SetAccent()
// Date: 27.08.2026
//-----
void AwmThemeManager::SetAccent(QString const& accentName)
{
    int const accentIndex = AwmThemeCatalog::IndexOfAccent(accentName);
    QString const resolvedName = AwmThemeCatalog::AccentNameAt(accentIndex);
    QString const resolvedColor = AwmThemeCatalog::Accents().at(accentIndex).ColorHex;

    if (_AccentName == resolvedName && _AccentColor == resolvedColor)
    {
        return;
    }

    _AccentName = resolvedName;
    _AccentColor = resolvedColor;
    SaveSettings();
    emit signalThemeChanged();
}

//-----
// Function: AwmThemeManager::SetFont()
// Date: 27.08.2026
// Resolves family/size via Catalog, persists, and notifies listeners to Apply.
//-----
void AwmThemeManager::SetFont(QString const& family, int pointSize)
{
    QString const resolvedFamily = AwmThemeCatalog::ResolveFontFamily(family);
    int const resolvedPointSize = AwmThemeCatalog::ResolveFontPointSize(pointSize);

    if (_FontFamily == resolvedFamily && _FontPointSize == resolvedPointSize)
    {
        return;
    }

    _FontFamily = resolvedFamily;
    _FontPointSize = resolvedPointSize;
    SaveSettings();
    emit signalThemeChanged();
}

//-----
// Function: AwmThemeManager::Font()
// Date: 27.08.2026
//-----
QFont AwmThemeManager::Font() const
{
    return QFont(
        AwmThemeCatalog::ResolveFontFamily(_FontFamily),
        AwmThemeCatalog::ResolveFontPointSize(_FontPointSize));
}

//-----
// Function: AwmThemeManager::ResolveStylesheet()
// Changed: 31.08.2026 — Substitute @MENU_SELECTION@ / @MENU_STROKE@ /
// @MENU_STROKE_PRESSED@ for MahApps menu chrome.
// Date: 27.08.2026
// Load QRC QSS and substitute MahApps-style color tokens.
//-----
QString AwmThemeManager::ResolveStylesheet() const
{
    QFile qssFile(QStringLiteral(":/AL_Theme/theme/awm-metro-base.qss"));
    if (!qssFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return {};
    }

    AwmBaseThemeTokens const tokens = AwmThemeCatalog::BaseTokens(_BaseTheme);
    QString stylesheet = QString::fromUtf8(qssFile.readAll());

    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@ACCENT@"), _AccentColor);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@BG@"), tokens.Background);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@FG@"), tokens.Foreground);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@BORDER@"), tokens.Border);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@CONTROL_BG@"), tokens.ControlBackground);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@CONTROL_BORDER@"), tokens.ControlBorder);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@DISABLED_FG@"), tokens.DisabledForeground);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@TAB_BG@"), tokens.TabBackground);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@MUTED_FG@"), tokens.MutedForeground);
    // Changed: 31.08.2026 — MahApps menu selection/stroke (not Accent fill).
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@MENU_SELECTION@"), tokens.MenuSelection);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@MENU_STROKE@"), tokens.MenuStroke);
    stylesheet = ReplaceAll(stylesheet, QStringLiteral("@MENU_STROKE_PRESSED@"), tokens.MenuStrokePressed);

    return stylesheet;
}

//-----
// Function: AwmThemeManager::ApplyPalette()
// Date: 27.08.2026
//-----
void AwmThemeManager::ApplyPalette(QApplication* application) const
{
    AwmBaseThemeTokens const tokens = AwmThemeCatalog::BaseTokens(_BaseTheme);
    QPalette palette = application->style()->standardPalette();
    palette.setColor(QPalette::Window, QColor(tokens.Background));
    palette.setColor(QPalette::WindowText, QColor(tokens.Foreground));
    palette.setColor(QPalette::Base, QColor(tokens.ControlBackground));
    palette.setColor(QPalette::AlternateBase, QColor(tokens.TabBackground));
    palette.setColor(QPalette::Text, QColor(tokens.Foreground));
    palette.setColor(QPalette::Button, QColor(tokens.ControlBackground));
    palette.setColor(QPalette::ButtonText, QColor(tokens.Foreground));
    palette.setColor(QPalette::Highlight, QColor(_AccentColor));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(tokens.DisabledForeground));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(tokens.DisabledForeground));
    application->setPalette(palette);
}

//-----
// Function: AwmThemeManager::ApplyFont()
// Date: 27.08.2026
// Sets the process-wide UI font from Manager state.
//-----
void AwmThemeManager::ApplyFont(QApplication* application) const
{
    application->setFont(Font());
}

//-----
// Function: AwmThemeManager::Apply()
// Date: 27.08.2026
// Changed: 27.08.2026 — Apply app UI font together with Fusion palette and QSS.
// Changed: 10.09.2026 — Wrap Fusion with AwmMetroStyle to suppress native button focus rect.
//-----
void AwmThemeManager::Apply(QApplication* application)
{
    // Changed: 10.09.2026 — QSS draws button :focus borders; skip PE_FrameFocusRect.
    QApplication::setStyle(new AwmMetroStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    ApplyPalette(application);
    ApplyFont(application);
    application->setStyleSheet(ResolveStylesheet());
}
