#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class CheckableListBox;
class QLabel;

/*!
 * Metro card: multi-select a string list with CheckableListBox.
 * Changed: 12.10.2026 — OK with no checked row shows an inline error and stays open.
 * Added: 08.10.2026
 *
 * OK returns the checked labels. Cancel and Esc return false and clear the
 * out-list. Hosted by MetroWidgetDialog (no DIM).
 */
class AL_THEME_EXPORT MetroCheckableListDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    MetroCheckableListDialog(QWidget* parent,
        QString const& title,
        MetroDialogSettings const& settings,
        QStringList const& items);

    /*!
     * True when OK closed the card.
     * Added: 08.10.2026
     */
    bool Accepted() const { return _Accepted; }

    /*!
     * Checked labels captured on OK.
     * Added: 08.10.2026
     */
    QStringList CheckedItems() const { return _CheckedItems; }

    /*!
     * Modal check-list card.
     * Changed: 12.10.2026 — OK with no checked row does not close the card.
     * Added: 08.10.2026
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [in] items Selectable labels. All start unchecked.
     * @param [out] checkedItems Checked labels on OK; cleared on Cancel.
     * @return True on OK with at least one checked row; false on Cancel or Esc.
     */
    static bool Exec(QWidget* owner,
        QString const& title,
        QStringList const& items,
        QStringList* checkedItems);

protected:
    /*!
     * OK: store checked labels and close.
     * Changed: 12.10.2026 — No checked row keeps the card open and shows the inline error.
     * Added: 08.10.2026
     */
    void OnAffirmative() override;

    /*!
     * Cancel / Esc: drop the selection and close.
     * Added: 08.10.2026
     */
    void OnCancel() override;

private:
    /*!
     * Store the result and emit signalFinished so the QDialog host closes.
     * Added: 08.10.2026
     *
     * @param [in] accepted True for OK.
     */
    void Finish(bool accepted);

    /*!
     * Show or clear the reserved inline error line above OK.
     * Added: 12.10.2026
     *
     * @param [in] message Error text. Empty clears the line but keeps its height.
     */
    void SetErrorMessage(QString const& message);

    //! Checkable rows. Added: 08.10.2026
    CheckableListBox* _List;
    //! Reserved red error line above the buttons. Added: 12.10.2026
    QLabel* _ErrorLabel;
    //! Labels captured on OK. Added: 08.10.2026
    QStringList _CheckedItems;
    //! True after OK. Added: 08.10.2026
    bool _Accepted;
};
