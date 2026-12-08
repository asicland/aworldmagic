#pragma once

#include <AL_Theme/BuildOptionsH.h>

/*!
 * MahApps MetroDialogColorScheme subset used by in-window Metro dialogs.
 * Added: 31.08.2026
 */
enum class EMetroDialogColorScheme
{
    Theme = 0,
    Accented = 1
};

/*!
 * MahApps MessageDialogStyle button layout.
 * Added: 01.09.2026
 */
enum class EMessageDialogStyle
{
    Affirmative = 0,
    AffirmativeAndNegative = 1,
    AffirmativeAndNegativeAndSingleAuxiliary = 2,
    AffirmativeAndNegativeAndDoubleAuxiliary = 3,
    //! Select 1–4 then Cancel (Esc = Cancel / Negative). Changed: 14.09.2026 — Renamed from SelectTwoAndCancel.
    //! Added: 14.09.2026
    SelectAndCancel = 4
};

/*!
 * Side icon for Metro MessageDialog (Ask / ShowSelect / ShowYesNoCancel).
 * Added: 14.09.2026
 */
enum class EMessageDialogIcon
{
    None = 0,
    Question = 1,
    Warning = 2,
    //! Info icon for ShowInfo (OK-only). Added: 15.09.2026
    Information = 3
};

/*!
 * MahApps MessageDialogResult.
 * Added: 01.09.2026
 */
enum class EMessageDialogResult
{
    Canceled = -1,
    Negative = 0,
    Affirmative = 1,
    FirstAuxiliary = 2,
    SecondAuxiliary = 3,
    //! Fourth Select button when SelectAndCancel count is 4. Added: 14.09.2026
    ThirdAuxiliary = 4
};

/*!
 * Settings shared by Metro overlay dialogs (MahApps MetroDialogSettings subset).
 * Added: 31.08.2026
 * Changed: 14.09.2026 — SelectButtonCount and ThirdAuxiliaryButtonText for ShowSelect 1–4.
 * Changed: 01.09.2026 — Auxiliary button texts and MaximumBodyHeight for MessageDialog.
 */
struct AL_THEME_EXPORT MetroDialogSettings
{
    QString AffirmativeButtonText = QStringLiteral("OK");
    QString NegativeButtonText = QStringLiteral("Cancel");
    //! First extra button (3-button MessageDialog). Added: 01.09.2026
    QString FirstAuxiliaryButtonText;
    //! Second extra button (4-button MessageDialog). Added: 01.09.2026
    QString SecondAuxiliaryButtonText;
    //! Fourth Select caption when SelectAndCancel count is 4. Added: 14.09.2026
    QString ThirdAuxiliaryButtonText;
    //! How many Select buttons to show for SelectAndCancel (clamped 1–4). Added: 14.09.2026
    int SelectButtonCount = 1;
    EMetroDialogColorScheme ColorScheme = EMetroDialogColorScheme::Theme;
    bool AnimateShow = true;
    bool AnimateHide = true;
    //! Maximum message body height in px; -1 means unlimited. Added: 01.09.2026
    int MaximumBodyHeight = -1;
    double DialogButtonFontSize = -1.0;
    double DialogTitleFontSize = -1.0;
    double DialogMessageFontSize = -1.0;
    //! Horizontal inset for title+content. -1 keeps legacy stretch 1|2|1 (25%|50%|25%).
    //! Use ~10 to match MetroBaseDialog top margin. Added: 04.09.2026
    int ContentSideMarginPx = -1;
};
