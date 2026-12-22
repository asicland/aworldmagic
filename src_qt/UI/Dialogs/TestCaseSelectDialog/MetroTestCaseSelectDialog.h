#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroFilterBar;
class QAbstractItemModel;
class QLabel;
class QListWidget;
class QWidget;

namespace AL_UI2
{

    // Changed: 16.11.2026 — MetroFilterBar under the list filters names with * wildcards.
    /*!
     * Metro card that checks simulation test cases.
     * Added: 16.11.2026
     *
     * Each row shows the name, the argument when present, and the absolute path.
     * OK returns the checked names that are still visible. An empty check stays
     * open with an inline error.
     */
    class AL_UI2_EXPORT MetroTestCaseSelectDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Build the check list from a snapshot of the model.
         * Added: 16.11.2026
         *
         * Columns are name, argument, and absolute path. A null model is an empty list.
         *
         * @param [in] parent Unused. Exec() parents the card on the Metro host.
         * @param [in] settings Affirmative and negative button captions.
         * @param [in] model Test-case table. Read once; not observed after construction.
         */
        explicit MetroTestCaseSelectDialog(QWidget* parent,
            MetroDialogSettings const& settings,
            QAbstractItemModel const* model);

        /*!
         * True when OK closed the card.
         * Added: 16.11.2026
         */
        bool Accepted() const { return _Accepted; }

        /*!
         * Checked test-case names captured on OK, in list order.
         * Added: 16.11.2026
         */
        QStringList SelectedNames() const { return _SelectedNames; }

        /*!
         * Modal TestCase Select card.
         * Added: 16.11.2026
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] model Test-case table. Null shows an empty list.
         * @param [out] selectedNames Checked names on OK; cleared on Cancel.
         * @return True on OK with at least one checked row; false on Cancel or Esc.
         */
        static bool Exec(QWidget* owner,
            QAbstractItemModel const* model,
            QStringList* selectedNames);

    protected:
        void showEvent(QShowEvent* event) override;
        bool eventFilter(QObject* watched, QEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        /*!
         * Let the list absorb leftover height inside the Metro card.
         * Added: 16.11.2026
         */
        void GiveListVerticalStretch();

        /*!
         * Append one unchecked row.
         * Added: 16.11.2026
         *
         * @param [in] name Test-case name stored for OK.
         * @param [in] argument Plusarg text. Hidden when empty.
         * @param [in] absolutePath Directory of the test case. Hidden when empty.
         */
        void AddRow(QString const& name, QString const& argument, QString const& absolutePath);

        /*!
         * Flip the check on the row widget and clear the error when it becomes checked.
         * Added: 16.11.2026
         *
         * @param [in] rowWidget Item widget installed on the list.
         */
        void ToggleRow(QWidget* rowWidget);

        // Changed: 16.11.2026 — Skip hidden rows so a filtered-out check is not returned.
        /*!
         * Checked names in list order.
         * Added: 16.11.2026
         *
         * Hidden rows keep their check but are not included.
         */
        QStringList CheckedNames() const;

        /*!
         * Show rows whose name matches the sent filter.
         * Added: 16.11.2026
         *
         * Empty and "*" show every row. Matching uses AL_Comm::Utils::String::Filter.
         *
         * @param [in] filterText Text sent from MetroFilterBar.
         */
        void ApplyNameFilter(QString const& filterText);

        /*!
         * Show or clear the reserved inline error line above OK.
         * Added: 16.11.2026
         *
         * @param [in] message Error text. Empty clears the line but keeps its height.
         */
        void SetErrorMessage(QString const& message);

        /*!
         * Store the result and emit signalFinished so the QDialog host closes.
         * Added: 16.11.2026
         *
         * @param [in] accepted True for OK.
         */
        void Finish(bool accepted);

        //! Check-list of test cases. Added: 16.11.2026
        QListWidget* _List;
        //! Name filter under the list. Added: 16.11.2026
        MetroFilterBar* _FilterBar;
        //! Reserved red error line above the buttons. Added: 16.11.2026
        QLabel* _ErrorLabel;
        //! Names captured on OK. Added: 16.11.2026
        QStringList _SelectedNames;
        //! True after OK. Added: 16.11.2026
        bool _Accepted;

    private slots:
        /*!
         * Apply the filter sent by MetroFilterBar.
         * Changed: 17.12.2026 — filterGroup is the selected combo text. This list still matches names.
         * Added: 16.11.2026
         *
         * @param [in] filterGroup Selected combo text. This dialog's only group is Name.
         * @param [in] filterText  Typed text. Empty shows every row.
         */
        void slotFilterStringSent(QString const& filterGroup, QString const& filterText);
    };

}
