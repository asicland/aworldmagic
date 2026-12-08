#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class QLabel;

/*!
 * MahApps MessageDialog: title, wrapped message, 1–4 Square buttons.
 * Added: 01.09.2026
 *
 * Sample Dialogs > Show MessageDialog counterpart. Hosted in MetroWidgetDialog
 * (no DIM). Emits MetroBaseDialog::signalFinished after storing Result().
 */
class AL_THEME_EXPORT MetroMessageDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    MetroMessageDialog(QWidget* parent,
        QString const& title,
        QString const& message,
        EMessageDialogStyle style,
        MetroDialogSettings const& settings);

    /*!
     * Last button result after the card closes.
     * Added: 01.09.2026
     */
    EMessageDialogResult Result() const { return _Result; }

    /*!
     * Modal Metro MessageDialog in a QDialog; returns the button result.
     * Added: 01.09.2026
     * Changed: 13.10.2026 — Caps body height to the owner screen when MaximumBodyHeight is unset.
     * Changed: 14.09.2026 — Icon is Question / Warning / none (was bool showAskIcon).
     * Changed: 14.09.2026 — Optional question icon for Ask / ShowSelect.
     * Changed: 11.09.2026 — Keeps SetDialog width floor (no shrink on center).
     *
     * Same host as sample ShowMessageWidget (MetroWidgetDialog, no DIM).
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [in] message Body text.
     * @param [in] style Button layout.
     * @param [in] settings Button texts and chrome.
     * @param [in] icon None, Question, Warning, or Information side icon.
     * @return Affirmative / Negative / auxiliary / Canceled.
     */
    static EMessageDialogResult Exec(QWidget* owner,
        QString const& title,
        QString const& message,
        EMessageDialogStyle style,
        MetroDialogSettings const& settings,
        EMessageDialogIcon icon = EMessageDialogIcon::None);

    /*!
     * Modal OK-only Error card with a red bold title (reusable app-wide).
     * Added: 11.09.2026
     * Changed: 13.10.2026 — Caps body height to the owner screen when MaximumBodyHeight is unset.
     *
     * Applies SetTitleColor after SetDialog so ApplyColorScheme does not reset it.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (e.g. "Error").
     * @param [in] message Body text.
     */
    static void ShowError(QWidget* owner, QString const& title, QString const& message);

    /*!
     * Modal OK-only Info card with the Information icon (reusable app-wide).
     * Added: 15.09.2026
     *
     * Same host as ShowError (width floor, side margin). Theme title (not red).
     * Changed: 13.10.2026 — Caps body height to the owner screen when MaximumBodyHeight is unset.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (e.g. "Copy to Design").
     * @param [in] message Body text.
     */
    static void ShowInfo(QWidget* owner, QString const& title, QString const& message);

    /*!
     * Modal OK-only Warning card with the Warning icon (reusable app-wide).
     * Added: 15.09.2026
     *
     * Same host as ShowError. Distinct from two-button ShowWarning (Yes/No).
     * Changed: 13.10.2026 — Caps body height to the owner screen when MaximumBodyHeight is unset.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [in] message Body text.
     */
    static void ShowWarningOk(QWidget* owner, QString const& title, QString const& message);

    /*!
     * Modal two-button question card (Yes/No, Continue/Skip, etc.).
     * Added: 14.09.2026
     * Changed: 14.09.2026 — Shows the question (Ask) icon left of title and body.
     *
     * Reuses AffirmativeAndNegative chrome so callers do not copy MetroDialogSettings.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (the question).
     * @param [in] message Body text under the title.
     * @param [in] affirmativeText Affirmative button (e.g. Yes, Continue).
     * @param [in] negativeText Negative button (e.g. No, Skip).
     * @return Affirmative or Negative (Esc maps to Negative).
     */
    static EMessageDialogResult Ask(QWidget* owner,
        QString const& title,
        QString const& message,
        QString const& affirmativeText,
        QString const& negativeText);

    /*!
     * Modal Yes / No card with the question icon.
     * Added: 14.09.2026
     *
     * Same Exec host as Ask (Theme, AffirmativeAndNegative, Esc → Negative).
     * Title and buttons are 16pt like ShowSelect / ShowYesNoCancel.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (the question).
     * @param [in] message Body text under the title (may be empty).
     * @param [in] yesText Yes button (default Yes).
     * @param [in] noText No button (default No).
     * @return Affirmative or Negative (Esc maps to Negative).
     */
    static EMessageDialogResult ShowYesNo(QWidget* owner,
        QString const& title,
        QString const& message,
        QString const& yesText = QStringLiteral("Yes"),
        QString const& noText = QStringLiteral("No"));

    /*!
     * Modal choice card: 1–4 Select buttons then Cancel.
     * Added: 14.09.2026
     * Changed: 14.09.2026 — Select count follows selectTexts size (max 4).
     * Changed: 14.09.2026 — Main title 16pt.
     *
     * Select1 Affirmative, Select2 FirstAuxiliary, Select3 SecondAuxiliary,
     * Select4 ThirdAuxiliary, Cancel Negative (Esc). Same Theme chrome as Ask.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (the question).
     * @param [in] message Body text under the title.
     * @param [in] selectTexts Select captions; size 1–4 (empty returns Negative).
     * @param [in] cancelText Cancel button.
     * @return Affirmative / auxiliary / Negative.
     */
    static EMessageDialogResult ShowSelect(QWidget* owner,
        QString const& title,
        QString const& message,
        QStringList const& selectTexts,
        QString const& cancelText);

    /*!
     * Modal Yes / No / Cancel card with a Warning (exclamation) icon.
     * Added: 14.09.2026
     * Changed: 14.09.2026 — Main title and Yes/No/Cancel buttons 16pt.
     *
     * Yes is Affirmative, No is FirstAuxiliary, Cancel is Negative (Esc).
     * Theme chrome like Ask; not the red ShowWarning title.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (the question).
     * @param [in] message Body text under the title.
     * @param [in] yesText Yes button (default Yes).
     * @param [in] noText No button (default No).
     * @param [in] cancelText Cancel button (default Cancel).
     * @return Affirmative, FirstAuxiliary, or Negative.
     */
    static EMessageDialogResult ShowYesNoCancel(QWidget* owner,
        QString const& title,
        QString const& message,
        QString const& yesText = QStringLiteral("Yes"),
        QString const& noText = QStringLiteral("No"),
        QString const& cancelText = QStringLiteral("Cancel"));

    /*!
     * Modal two-button Warning card with a red title (reusable app-wide).
     * Added: 14.09.2026
     *
     * Same host as ShowError (width floor, side margin). Title color is applied
     * after SetDialog. Caller supplies the full title (including "Warning : ").
     * Changed: 13.10.2026 — Caps body height to the owner screen when MaximumBodyHeight is unset.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title (e.g. "Warning : Delete this VLNV").
     * @param [in] message Body text (plain, or HTML when richText is true).
     * @param [in] affirmativeText Affirmative button (e.g. Continue, Yes).
     * @param [in] negativeText Negative button (e.g. Cancel, No).
     * @param [in] richText True to interpret message as Qt rich text.
     * @return Affirmative or Negative (Esc maps to Negative).
     */
    static EMessageDialogResult ShowWarning(QWidget* owner,
        QString const& title,
        QString const& message,
        QString const& affirmativeText,
        QString const& negativeText,
        bool richText = false);

    /*!
     * Interpret the message body as Qt rich text (HTML spans, br, etc.).
     * Added: 09.09.2026
     *
     * @param [in] enabled True to set Qt::RichText on the message label.
     */
    void SetMessageRichTextEnabled(bool enabled);

protected:
    /*!
     * Affirmative button / Space when focused.
     * Changed: 10.09.2026 — Not triggered by Enter (MetroBaseDialog policy).
     * Added: 01.09.2026
     */
    void OnAffirmative() override;
    /*!
     * Escape: Affirmative-only maps to Affirmative; otherwise Negative.
     * Added: 01.09.2026
     */
    void OnCancel() override;

private:
    /*!
     * Fill MaximumBodyHeight from the owner screen when it is still unset.
     * Added: 13.10.2026
     *
     * Keeps an explicit positive MaximumBodyHeight. Otherwise reserves space for
     * the title and button row so the buttons stay on screen, and clamps the
     * body to about 180–420 px. Short bodies are not stretched to this cap.
     *
     * @param [in] owner Parent window used to read available screen height.
     * @param [in,out] settings Dialog settings; MaximumBodyHeight may be written.
     */
    static void CapBodyHeightToScreen(QWidget* owner, MetroDialogSettings& settings);

    /*!
     * Place a standard message icon to the left of title and body.
     * Added: 14.09.2026
     * Changed: 15.09.2026 — Information for ShowInfo; Question or Warning otherwise.
     * Changed: 14.09.2026 — Question or Warning (was Question-only ShowAskIcon).
     *
     * @param [in] icon Question, Warning, or Information; None is ignored.
     */
    void ShowSideIcon(EMessageDialogIcon icon);

    /*!
     * Store the result and emit signalFinished so the QDialog host closes.
     * Added: 01.09.2026
     *
     * @param [in] result Button that closed the dialog.
     */
    void Finish(EMessageDialogResult result);

    // Changed: 13.10.2026 — Fixed-height scroll area only when taller than MaximumBodyHeight.
    //! Message body (scrolls when MaximumBodyHeight is set). Added: 01.09.2026
    QLabel* _MessageLabel;
    //! Last button result. Added: 01.09.2026
    EMessageDialogResult _Result;
    //! Visible button style used for Esc mapping. Added: 01.09.2026
    EMessageDialogStyle _Style;
};
