#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroListBox;
class QLabel;

namespace AL_UI2
{

/*!
 * Pick one chip component and one of its views for Generate TOP SDC.
 * Added: 10.12.2026
 *
 * The card has no checkbox. Select stays open until both a component and a
 * view are chosen. Cancel returns null to the caller.
 */
class AL_UI2_EXPORT MetroGenerateTopSdcDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    /*!
     * Modal chip design-view card.
     * Added: 10.12.2026
     *
     * Shows an error card when no project directory is open.
     *
     * @param [in] owner Parent window.
     * @param [out] componentVlnv Selected component. Cleared on Cancel.
     * @param [out] viewName Selected view name. Cleared on Cancel.
     * @return True when Select closed the card.
     */
    static bool Exec(QWidget* owner, VLNV* componentVlnv, QString* viewName);

    /*!
     * True when Select closed the card.
     * Added: 10.12.2026
     */
    bool Accepted() const { return _Accepted; }

    /*!
     * Component VLNV captured on Select.
     * Added: 10.12.2026
     */
    VLNV SelectedVlnv() const { return _SelectedVlnv; }

    /*!
     * View name captured on Select.
     * Added: 10.12.2026
     */
    QString SelectedView() const { return _SelectedView; }

protected:
    void OnAffirmative() override;
    void OnCancel() override;

private:
    /*!
     * Build the chip component list and the view list.
     * Added: 10.12.2026
     *
     * @param [in] parent Owner widget. Exec() parents the card on the Metro host.
     * @param [in] settings Affirmative and negative button captions.
     */
    MetroGenerateTopSdcDialog(QWidget* parent, MetroDialogSettings const& settings);

    /*!
     * Fill the component list with chip-library COMPONENT documents.
     * Added: 10.12.2026
     */
    void LoadComponents();

    /*!
     * Show or clear the line above the buttons.
     * Added: 10.12.2026
     *
     * @param [in] message Error text. Empty keeps the reserved height.
     */
    void SetErrorMessage(QString const& message);

    /*!
     * Snapshot the selection, then close the Metro host.
     * Added: 10.12.2026
     *
     * @param [in] accepted True when Select stored a component and a view.
     */
    void Finish(bool accepted);

    //! Chip COMPONENT documents shown in the left list. Added: 10.12.2026
    QList<VLNV> _Components;
    //! Left list. Added: 10.12.2026
    MetroListBox* _ComponentList;
    //! Right list. Added: 10.12.2026
    MetroListBox* _ViewList;
    //! Reserved error line. Added: 10.12.2026
    QLabel* _ErrorLabel;
    //! Component captured on Select. Added: 10.12.2026
    VLNV _SelectedVlnv;
    //! View captured on Select. Added: 10.12.2026
    QString _SelectedView;
    //! True after Select. Added: 10.12.2026
    bool _Accepted;

private slots:
    /*!
     * Refill the view list from the component row.
     * Added: 10.12.2026
     *
     * @param [in] row Current component row, or -1.
     */
    void slotComponentCurrentRowChanged(int row);

    /*!
     * Clear the inline error when a view row is chosen.
     * Added: 10.12.2026
     *
     * @param [in] row Current view row, or -1.
     */
    void slotViewCurrentRowChanged(int row);
};

}
