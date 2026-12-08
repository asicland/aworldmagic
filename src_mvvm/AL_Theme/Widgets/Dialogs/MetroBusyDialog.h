#pragma once

#include <AL_Theme/Widgets/Dialogs/MetroProgressDialog.h>

class MetroBusyHatchBar;

/*!
 * Indeterminate Progress card (flowing bar only; no %).
 * Added: 04.09.2026
 * Changed: 05.09.2026 — Bottom strip is MetroBusyHatchBar, not QProgressBar.
 *
 * Hosted like MetroProgressDialog::Show but keeps SetDialog() size
 * (SetShrinkToHintOnCenter(false)).
 */
class AL_THEME_EXPORT MetroBusyDialog : public MetroProgressDialog
{
    Q_OBJECT

public:
    MetroBusyDialog(QWidget* parent,
        QString const& title,
        QString const& message,
        MetroDialogSettings const& settings);

    /*!
     * Non-blocking busy card; caller Close()s via the controller.
     * Added: 04.09.2026
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [in] message Initial status text.
     * @param [in] settings Button texts and chrome.
     * @return Controller owned by the dialog; invalid after Close().
     */
    static MetroProgressController* ShowBusy(QWidget* owner,
        QString const& title,
        QString const& message,
        MetroDialogSettings const& settings);

private:
    //! MahApps hatch strip (Busy only). Added: 05.09.2026
    MetroBusyHatchBar* _HatchBar;
};
