//-----------------------------------------------------------------------------
// File: AwmFileDialog.h
// Added: 13.09.2026
// Windows uses the native file dialog; Linux uses the Qt widget dialog
// (DontUseNativeDialog) with enlarged nav-button icons.
//-----------------------------------------------------------------------------

#pragma once

namespace AL_UI
{
namespace AwmFileDialog
{

/*!
 * Combine extra QFileDialog flags with the OS file-dialog policy.
 * Added: 13.09.2026
 *
 * Linux adds DontUseNativeDialog so static getOpen/Save/ExistingDirectory
 * APIs use the Qt widget dialog. Windows leaves extra unchanged (native).
 *
 * @param [in] extra Caller flags such as ShowDirsOnly.
 * @return extra, with DontUseNativeDialog set on non-Windows.
 */
inline QFileDialog::Options PlatformOptions(QFileDialog::Options extra = {})
{
#ifndef Q_OS_WIN
    extra |= QFileDialog::DontUseNativeDialog;
#endif
    return extra;
}

/*!
 * Enlarge Qt file-dialog nav tool buttons (48px pixmaps + fixedSize).
 * Added: 13.09.2026
 *
 * setIconSize alone does not upscale Qt stock icons; createToolButtons()
 * also locks button size with setFixedSize.
 *
 * @param [in,out] fileDialog Qt (non-native) file dialog whose nav buttons
 *                            are already created.
 */
inline void ApplyNavIcons(QFileDialog& fileDialog)
{
    static constexpr int iconPx = 48;
    QSize const iconSize(iconPx, iconPx);
    struct NavButtonIcon
    {
        const char* objectName;
        QStyle::StandardPixmap pixmap;
    };
    static const NavButtonIcon navButtonIcons[] = {
        { "backButton", QStyle::SP_ArrowBack },
        { "forwardButton", QStyle::SP_ArrowForward },
        { "toParentButton", QStyle::SP_FileDialogToParent },
        { "newFolderButton", QStyle::SP_FileDialogNewFolder },
        { "listModeButton", QStyle::SP_FileDialogListView },
        { "detailModeButton", QStyle::SP_FileDialogDetailedView },
    };
    for (NavButtonIcon const& entry : navButtonIcons)
    {
        QAbstractButton* button =
            fileDialog.findChild<QAbstractButton*>(QLatin1String(entry.objectName));
        if (!button)
        {
            continue;
        }
        QIcon const baseIcon = fileDialog.style()->standardIcon(entry.pixmap, nullptr, &fileDialog);
        QIcon largeIcon;
        largeIcon.addPixmap(baseIcon.pixmap(iconSize));
        button->setIcon(largeIcon);
        button->setIconSize(iconSize);
        button->setFixedSize(iconSize);
    }
}

/*!
 * Apply Windows-native vs Linux-Qt policy on a constructed QFileDialog.
 * Added: 13.09.2026
 *
 * Linux: DontUseNativeDialog and 48px nav icons. Windows: no-op (native).
 *
 * @param [in,out] dialog File dialog constructed by the caller.
 */
inline void ApplyPlatformPolicy(QFileDialog& dialog)
{
#ifndef Q_OS_WIN
    dialog.setOption(QFileDialog::DontUseNativeDialog);
    ApplyNavIcons(dialog);
#endif
}

} // namespace AwmFileDialog
} // namespace AL_UI

