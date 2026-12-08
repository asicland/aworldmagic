#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroDialogTypes.h>

class QLabel;
class QPushButton;

/*!
 * Full-width MahApps BaseMetroDialog chrome (not a QDialog window).
 * Added: 31.08.2026
 *
 * Horizontal stretch, vertical center via MetroDialogHost. Title + content.
 */
class AL_THEME_EXPORT MetroBaseDialog : public QWidget
{
    Q_OBJECT

public:
    explicit MetroBaseDialog(QWidget* parent, MetroDialogSettings const& settings);

    /*!
     * Apply Theme or Accented colors from the current AwmThemeManager.
     * Added: 31.08.2026
     */
    void ApplyColorScheme();

    /*!
     * Set the large dialog title (MahApps PART_Title, default 26pt).
     * Added: 31.08.2026
     */
    void SetTitle(QString const& title);

    /*!
     * Override title label foreground (e.g. red Warning). Call after ApplyColorScheme.
     * Changed: 09.09.2026 — Also applies bold for Warning-style titles.
     * Added: 03.09.2026
     *
     * @param [in] color Title text color.
     */
    void SetTitleColor(QColor const& color);

    /*!
     * Enable/disable title word wrap (default true).
     * Added: 03.09.2026
     *
     * @param [in] wrap True to wrap long titles onto multiple lines.
     */
    void SetTitleWordWrap(bool wrap);

    MetroDialogSettings const& Settings() const { return _Settings; }

    /*!
     * IdealForeground for Accent (dark text on light accents).
     * Added: 31.08.2026
     */
    static QColor IdealForegroundFor(QColor const& accent);

protected:
    /*!
     * Host for dialog-specific body widgets.
     * Added: 31.08.2026
     */
    QWidget* ContentHost() const { return _ContentHost; }

    /*!
     * Full-width bottom strip (MahApps DialogBottom, e.g. progress bar).
     * Added: 03.09.2026
     */
    QWidget* BottomHost() const { return _BottomHost; }

    QLabel* TitleLabel() const { return _TitleLabel; }

    MetroDialogSettings _Settings;

    /*!
     * Create a Square dialog button (min 80x35).
     * Added: 31.08.2026
     * Changed: 10.09.2026 — Always setAutoDefault/setDefault false (Enter never activates).
     *
     * @param [in] text Button caption.
     * @param [in] accentRole Use dialogAccent role (Create / OK).
     */
    QPushButton* CreateDialogButton(QString const& text, bool accentRole);

    // Changed: 10.09.2026 — Escape cancels; Enter does not accept (use click or Space on focus).
    void keyPressEvent(QKeyEvent* event) override;

    /*!
     * Affirmative action (Create / OK). Invoked by button click or Space when focused.
     * Changed: 10.09.2026 — Not triggered by Enter.
     * Added: 31.08.2026
     */
    virtual void OnAffirmative() = 0;

    /*!
     * Escape / cancel. Subclasses emit signalFinished.
     * Added: 31.08.2026
     */
    virtual void OnCancel() = 0;

private:
    void RebuildStyleSheet(QColor const& background, QColor const& foreground);

    //! Large title (MahApps PART_Title). Added: 31.08.2026
    QLabel* _TitleLabel;
    //! Body widget host. Added: 31.08.2026
    QWidget* _ContentHost;
    //! Optional bottom strip host (hidden until a subclass shows it). Added: 03.09.2026
    QWidget* _BottomHost;

signals:
    void signalFinished();
};
