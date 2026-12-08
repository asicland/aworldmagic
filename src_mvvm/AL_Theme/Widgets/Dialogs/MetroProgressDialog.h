#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class QLabel;
class QProgressBar;
class QPushButton;
class MetroProgressDialog;

/*!
 * Controller returned by MetroProgressDialog::Show (MahApps ProgressDialogController).
 * Added: 03.09.2026
 */
class AL_THEME_EXPORT MetroProgressController : public QObject
{
    Q_OBJECT

public:
    explicit MetroProgressController(MetroProgressDialog* dialog);

    void SetIndeterminate();
    void SetProgress(double value);
    void SetMessage(QString const& message);
    void SetCancelable(bool cancelable);
    bool IsCanceled() const { return _Canceled; }

    /*!
     * Mark canceled (Break / Esc) without closing the dialog.
     * Changed: 10.09.2026 — Flag only so caller Close() after import loops stop.
     * Added: 03.09.2026
     */
    void MarkCanceled();

    /*!
     * Hide the progress dialog (MahApps CloseAsync).
     * Added: 03.09.2026
     */
    void Close();

    bool IsOpen() const { return _Open; }
    void MarkClosed() { _Open = false; }

private:
    //! Dialog this controller drives. Added: 03.09.2026
    MetroProgressDialog* _Dialog;
    //! True after the user clicks Close now. Added: 03.09.2026
    bool _Canceled;
    //! False after Close() or host pop. Added: 03.09.2026
    bool _Open;

signals:
    void signalCloseRequested();
};

/*!
 * MahApps ProgressDialog: message + optional cancel + bottom progress bar.
 * Added: 03.09.2026
 *
 * Sample QtThemaAccectSample MetroProgressDialog counterpart. Hosted in
 * MetroWidgetDialog (no DIM) via Show().
 */
class AL_THEME_EXPORT MetroProgressDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    MetroProgressDialog(QWidget* parent,
        QString const& title,
        QString const& message,
        MetroDialogSettings const& settings);

    MetroProgressController* Controller() const { return _Controller; }

    void SetMessageText(QString const& message);
    void SetIndeterminate();
    void SetProgressValue(double value);
    void SetCancelVisible(bool visible);

    /*!
     * Non-blocking ProgressDialog in a MetroWidgetDialog; returns the controller.
     * Added: 03.09.2026
     *
     * Caller drives SetProgress / SetMessage then Close(). Same host pattern as
     * sample ShowProgressWidget (open(), not exec()).
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [in] message Initial status text.
     * @param [in] settings Button texts and chrome.
     * @return Controller owned by the dialog; invalid after Close().
     */
    static MetroProgressController* Show(QWidget* owner,
        QString const& title,
        QString const& message,
        MetroDialogSettings const& settings);

protected:
    /*!
     * Hide the percent QProgressBar so Busy can host a hatch strip instead.
     * Added: 05.09.2026
     *
     * Does not change QProgressBar paint or QSS; Import Show() still uses the bar.
     */
    void HidePercentBar();

    void OnAffirmative() override;
    void OnCancel() override;

private:
    //! Status text (MahApps Message). Added: 03.09.2026
    QLabel* _MessageLabel;
    //! Bottom Accent progress bar. Added: 03.09.2026
    QProgressBar* _ProgressBar;
    //! Hidden until SetCancelable(true). Added: 03.09.2026
    QPushButton* _CancelButton;
    //! Session controller returned by Show(). Added: 03.09.2026
    MetroProgressController* _Controller;
};
