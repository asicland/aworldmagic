#pragma once

#include <AL_Theme/BuildOptionsH.h>

/*!
 * MahApps-style indeterminate hatch strip used only by MetroBusyDialog.
 * Added: 05.09.2026
 *
 * Full-width Accent fill plus a -30 degree repeating overlay that scrolls
 * (Controls.ProgressBar.xaml IndeterminateRoot). Not a QProgressBar.
 */
class AL_THEME_EXPORT MetroBusyHatchBar : public QWidget
{
    Q_OBJECT

public:
    explicit MetroBusyHatchBar(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    void StartTimer();
    void StopTimer();

    //! Accent fill under the hatch. Added: 05.09.2026
    QColor _Accent;
    //! Scroll offset in px (wraps at the gradient period). Added: 05.09.2026
    qreal _Offset;
    //! Drives the 0.35s hatch period. Added: 05.09.2026
    QTimer* _Timer;

private slots:
    /*!
     * Advance the hatch offset by one timer step.
     * Added: 05.09.2026
     */
    void slotTick();

    /*!
     * Refresh Accent from AwmThemeManager after a theme change.
     * Added: 05.09.2026
     */
    void slotThemeChanged();
};
