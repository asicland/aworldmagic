#pragma once

#include <AL_Theme/BuildOptionsH.h>

class QLabel;
class QPushButton;
class QHBoxLayout;

/*!
 * MahApps.Metro-style custom title bar for frameless windows.
 * Added: 27.08.2026
 *
 * Provides icon, title, left/right WindowCommands hosts, and min/max/close.
 * Apps add command widgets via AddLeftCommand / AddRightCommand.
 */
class AL_THEME_EXPORT MetroTitleBar : public QWidget
{
    Q_OBJECT

public:
    explicit MetroTitleBar(QWidget* parent = nullptr);

    /*!
     * Set the window title text shown next to the icon.
     * Added: 27.08.2026
     * Changed: 27.08.2026 — Preserves casing (Version/Project path must stay readable).
     */
    void SetTitle(QString const& title);

    /*!
     * Set the small icon shown on the title bar.
     * Added: 27.08.2026
     */
    void SetIcon(QIcon const& icon);

    /*!
     * Apply WindowTitleBrush / IdealForeground to the title bar chrome.
     * Added: 27.08.2026
     * Changed: 31.08.2026 — background is Accent (MahApps WindowTitleBrush); foreground is IdealForeground.
     *
     * @param [in] background WindowTitleBrush color (Accent).
     * @param [in] foreground IdealForeground for title/commands on Accent.
     * @param [in] accent Current accent (kept for API compatibility; unused when bg is Accent).
     */
    void ApplyThemeColors(QColor const& background, QColor const& foreground, QColor const& accent);

    /*!
     * Update maximize button glyph for maximized vs restored state.
     * Added: 27.08.2026
     */
    void SetMaximizedVisual(bool isMaximized);

    /*!
     * Insert a widget into the LeftWindowCommands area (before icon/title).
     * Added: 27.08.2026
     */
    void AddLeftCommand(QWidget* commandWidget);

    /*!
     * Insert a widget into the RightWindowCommands area (before min/max/close).
     * Added: 27.08.2026
     */
    void AddRightCommand(QWidget* commandWidget);

    /*!
     * Create a flat text command button styled for WindowCommands.
     * Added: 27.08.2026
     */
    QPushButton* CreateCommandButton(QString const& text);

protected:
    // Changed: 31.08.2026 — Top-edge press starts system resize, not window move.
    void mousePressEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private:
    QPushButton* CreateChromeButton(QString const& text, QString const& objectName);
    bool IsInteractiveChild(QWidget* widget) const;
    QWidget* WindowHost() const;

    //! Root horizontal layout. Added: 27.08.2026
    QHBoxLayout* _RootLayout;
    //! Left WindowCommands host layout. Added: 27.08.2026
    QHBoxLayout* _LeftCommandsLayout;
    //! Right WindowCommands host layout. Added: 27.08.2026
    QHBoxLayout* _RightCommandsLayout;
    //! Title text next to the app icon. Added: 27.08.2026
    QLabel* _TitleLabel;
    //! App icon on the title bar. Added: 27.08.2026
    QLabel* _IconLabel;
    //! Maximize/restore chrome button. Added: 27.08.2026
    QPushButton* _MaximizeButton;

private slots:
    void slotMinimize();
    void slotToggleMaximize();
    void slotClose();
};
