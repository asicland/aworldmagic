#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/AwmThemeCatalog.h>

namespace
{
    QVector<AwmAccentEntry> const& BuildAccents()
    {
        // MahApps.Metro Light.*.xaml Theme.PrimaryAccentColor values. Added: 27.08.2026
        static QVector<AwmAccentEntry> const accents = {
            { QStringLiteral("Amber"),   QStringLiteral("#F0A30A") },
            { QStringLiteral("Blue"),    QStringLiteral("#0078D7") },
            { QStringLiteral("Brown"),   QStringLiteral("#825A2C") },
            { QStringLiteral("Cobalt"),  QStringLiteral("#0050EF") },
            { QStringLiteral("Crimson"), QStringLiteral("#A20025") },
            { QStringLiteral("Cyan"),    QStringLiteral("#1BA1E2") },
            { QStringLiteral("Emerald"), QStringLiteral("#008A00") },
            { QStringLiteral("Green"),   QStringLiteral("#60A917") },
            { QStringLiteral("Indigo"),  QStringLiteral("#6A00FF") },
            { QStringLiteral("Lime"),    QStringLiteral("#A4C400") },
            { QStringLiteral("Magenta"), QStringLiteral("#D80073") },
            { QStringLiteral("Mauve"),   QStringLiteral("#76608A") },
            { QStringLiteral("Olive"),   QStringLiteral("#6D8764") },
            { QStringLiteral("Orange"),  QStringLiteral("#FA6800") },
            { QStringLiteral("Pink"),    QStringLiteral("#F472D0") },
            { QStringLiteral("Purple"),  QStringLiteral("#6459DF") },
            { QStringLiteral("Red"),     QStringLiteral("#E51400") },
            { QStringLiteral("Sienna"),  QStringLiteral("#A0522D") },
            { QStringLiteral("Steel"),   QStringLiteral("#647687") },
            { QStringLiteral("Taupe"),   QStringLiteral("#87794E") },
            { QStringLiteral("Teal"),    QStringLiteral("#00ABA9") },
            { QStringLiteral("Violet"),  QStringLiteral("#AA00FF") },
            { QStringLiteral("Yellow"),  QStringLiteral("#FEDE06") },
        };
        return accents;
    }
}

//-----
// Function: AwmThemeCatalog::BaseTokens()
// Changed: 31.08.2026 — Add MenuSelection / MenuStroke / MenuStrokePressed
// (MahApps TopMenuItem + SubMenu tokens).
// Date: 27.08.2026
// Returns Light/Dark token set aligned with MahApps ThemeBackground/Foreground.
//-----
AwmBaseThemeTokens AwmThemeCatalog::BaseTokens(EBaseTheme baseTheme)
{
    if (baseTheme == EBaseTheme::Dark)
    {
        return {
            QStringLiteral("#252525"),
            QStringLiteral("#FFFFFF"),
            QStringLiteral("#3F3F3F"),
            QStringLiteral("#333333"),
            QStringLiteral("#555555"),
            QStringLiteral("#7F7F7F"),
            QStringLiteral("#2D2D2D"),
            QStringLiteral("#CCCCCC"),
            QStringLiteral("#313131"),
            QStringLiteral("#90717070"),
            QStringLiteral("#E0717070")
        };
    }

    return {
        QStringLiteral("#FFFFFF"),
        QStringLiteral("#000000"),
        QStringLiteral("#D0D0D0"),
        QStringLiteral("#FFFFFF"),
        QStringLiteral("#CCCCCC"),
        QStringLiteral("#9D9D9D"),
        QStringLiteral("#F5F5F5"),
        QStringLiteral("#333333"),
        QStringLiteral("#DEDEDE"),
        QStringLiteral("#90717070"),
        QStringLiteral("#E0717070")
    };
}

//-----
// Function: AwmThemeCatalog::Accents()
// Date: 27.08.2026
//-----
QVector<AwmAccentEntry> const& AwmThemeCatalog::Accents()
{
    return BuildAccents();
}

//-----
// Function: AwmThemeCatalog::DefaultAccentName()
// Date: 31.08.2026
// Changed: 11.09.2026 — Default Accent is Olive (was Purple).
//-----
QString AwmThemeCatalog::DefaultAccentName()
{
    return QStringLiteral("Olive");
}

//-----
// Function: AwmThemeCatalog::DefaultAccentColorHex()
// Date: 31.08.2026
// Changed: 11.09.2026 — Olive #6D8764 (was Purple #6459DF).
//-----
QString AwmThemeCatalog::DefaultAccentColorHex()
{
    return QStringLiteral("#6D8764");
}

//-----
// Function: AwmThemeCatalog::IndexOfAccent()
// Date: 27.08.2026
// Changed: 31.08.2026 — Unknown names fall back to Purple (was Blue index 1).
//-----
int AwmThemeCatalog::IndexOfAccent(QString const& accentName)
{
    QVector<AwmAccentEntry> const& accents = Accents();
    for (int i = 0; i < accents.size(); ++i)
    {
        if (accents[i].Name.compare(accentName, Qt::CaseInsensitive) == 0)
        {
            return i;
        }
    }

    QString const defaultName = DefaultAccentName();
    for (int i = 0; i < accents.size(); ++i)
    {
        if (accents[i].Name.compare(defaultName, Qt::CaseInsensitive) == 0)
        {
            return i;
        }
    }

    return 0;
}

//-----
// Function: AwmThemeCatalog::AccentNameAt()
// Date: 27.08.2026
// Changed: 31.08.2026 — Out-of-range fallback is Purple (was Blue).
//-----
QString AwmThemeCatalog::AccentNameAt(int index)
{
    QVector<AwmAccentEntry> const& accents = Accents();
    if (index < 0 || index >= accents.size())
    {
        return DefaultAccentName();
    }
    return accents[index].Name;
}

//-----
// Function: AwmThemeCatalog::DefaultFontFamily()
// Date: 27.08.2026
//-----
QString AwmThemeCatalog::DefaultFontFamily()
{
    return QStringLiteral("Segoe UI");
}

//-----
// Function: AwmThemeCatalog::DefaultFontPointSize()
// Date: 27.08.2026
//-----
int AwmThemeCatalog::DefaultFontPointSize()
{
    return 9;
}

//-----
// Function: AwmThemeCatalog::FontFamilies()
// Date: 27.08.2026
// Curated UI font list for the Font menu (installation filtered by Resolve/menu).
//-----
QStringList AwmThemeCatalog::FontFamilies()
{
    return {
        QStringLiteral("Segoe UI"),
        QStringLiteral("Segoe UI Variable"),
        QStringLiteral("Arial"),
        QStringLiteral("Tahoma"),
        QStringLiteral("Calibri"),
        QStringLiteral("Malgun Gothic"),
        QStringLiteral("Noto Sans CJK KR"),
    };
}

//-----
// Function: AwmThemeCatalog::FontPointSizes()
// Date: 27.08.2026
//-----
QList<int> AwmThemeCatalog::FontPointSizes()
{
    return { 8, 9, 10, 11, 12 };
}

//-----
// Function: AwmThemeCatalog::ResolveFontFamily()
// Date: 27.08.2026
// Prefers requested family when installed; else Default; else system UI font.
//-----
QString AwmThemeCatalog::ResolveFontFamily(QString const& requested)
{
    QStringList const installed = QFontDatabase::families();
    auto isInstalled = [&installed](QString const& family) {
        return installed.contains(family, Qt::CaseInsensitive);
    };

    if (!requested.isEmpty() && isInstalled(requested))
    {
        return requested;
    }

    QString const defaultFamily = DefaultFontFamily();
    if (isInstalled(defaultFamily))
    {
        return defaultFamily;
    }

    return QGuiApplication::font().family();
}

//-----
// Function: AwmThemeCatalog::ResolveFontPointSize()
// Date: 27.08.2026
//-----
int AwmThemeCatalog::ResolveFontPointSize(int requested)
{
    for (int size : FontPointSizes())
    {
        if (size == requested)
        {
            return size;
        }
    }
    return DefaultFontPointSize();
}
