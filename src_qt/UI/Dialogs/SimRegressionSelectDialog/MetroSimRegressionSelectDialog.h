#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroFilterBar;
class QAbstractItemModel;
class QCheckBox;
class QLabel;
class QListWidget;
class QListWidgetItem;
class QWidget;

namespace AL_UI2
{

    /*!
     * Metro card that picks one test bench and one or more test cases.
     * Added: 19.11.2026
     *
     * The left column is a single-selection test-bench list with a name filter.
     * The right column is a check list of test cases with a name filter and a
     * select-all box.
     * OK returns the bench and the chosen case names. An incomplete choice
     * stays open with an inline error.
     */
    class AL_UI2_EXPORT MetroSimRegressionSelectDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Build both columns from a snapshot of the caller data.
         * Added: 19.11.2026
         *
         * Test-case columns are name, argument, and absolute path. A null model
         * is an empty test-case list. The lists are not observed after construction.
         *
         * @param [in] parent Unused. Exec() parents the card on the Metro host.
         * @param [in] settings Affirmative and negative button captions.
         * @param [in] testBenchNames Test-bench names, one row each.
         * @param [in] testCaseModel Test-case table. Read once.
         */
        explicit MetroSimRegressionSelectDialog(QWidget* parent,
            MetroDialogSettings const& settings,
            QStringList const& testBenchNames,
            QAbstractItemModel const* testCaseModel);

        /*!
         * True when OK closed the card.
         * Added: 19.11.2026
         */
        bool Accepted() const { return _Accepted; }

        /*!
         * Test-bench name captured on OK.
         * Added: 19.11.2026
         */
        QString SelectedTestBench() const { return _SelectedTestBench; }

        /*!
         * Test-case names captured on OK, in list order.
         * Added: 19.11.2026
         */
        QStringList SelectedTestCases() const { return _SelectedTestCases; }

        /*!
         * Modal Simulation Regression card.
         * Added: 19.11.2026
         *
         * @param [in] owner Parent window (typically the active main window).
         * @param [in] testBenchNames Test-bench names. Empty shows an empty left column.
         * @param [in] testCaseModel Test-case table. Null shows an empty right column.
         * @param [out] selectedTestBench Bench name on OK; cleared on Cancel.
         * @param [out] selectedTestCases Case names on OK; cleared on Cancel.
         * @return True on OK with a bench and at least one case; false on Cancel or Esc.
         */
        static bool Exec(QWidget* owner,
            QStringList const& testBenchNames,
            QAbstractItemModel const* testCaseModel,
            QString* selectedTestBench,
            QStringList* selectedTestCases);

    protected:
        void showEvent(QShowEvent* event) override;
        bool eventFilter(QObject* watched, QEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        /*!
         * Let the splitter absorb leftover height inside the Metro card.
         * Added: 19.11.2026
         */
        void GiveListsVerticalStretch();

        /*!
         * Append one test-bench row.
         * Added: 19.11.2026
         *
         * @param [in] name Test-bench name stored as the row text.
         */
        void AddTestBenchRow(QString const& name);

        /*!
         * Append one unchecked test-case row.
         * Added: 19.11.2026
         *
         * @param [in] name Test-case name stored for OK.
         * @param [in] argument Plusarg text. Hidden when empty.
         * @param [in] absolutePath Directory of the test case. Hidden when empty.
         */
        void AddTestCaseRow(QString const& name, QString const& argument, QString const& absolutePath);

        /*!
         * Flip the check on one test-case row and sync the select-all box.
         * Added: 19.11.2026
         *
         * @param [in] rowWidget Item widget installed on the test-case list.
         */
        void ToggleRow(QWidget* rowWidget);

        /*!
         * Write the check flag and the row checkbox together.
         * Added: 19.11.2026
         *
         * @param [in] item List row. Ignored when null.
         * @param [in] checked New check state.
         */
        void SetRowChecked(QListWidgetItem* item, bool checked);

        /*!
         * Check the select-all box when every test-case row is checked.
         * Added: 19.11.2026
         *
         * Does not emit the checkbox signal, so unchecking one row does not
         * clear the other rows.
         */
        void SyncSelectAllBox();

        // Changed: 19.11.2026 — A row hidden by the test-bench filter is not selected.
        /*!
         * Current test-bench name. Empty when nothing is selected or the current row is hidden.
         * Added: 19.11.2026
         */
        QString SelectedTestBenchName() const;

        /*!
         * Every test-case name in list order, including rows hidden by the filter.
         * Added: 19.11.2026
         */
        QStringList AllTestCaseNames() const;

        /*!
         * Checked test-case names that are still visible, in list order.
         * Added: 19.11.2026
         */
        QStringList VisibleCheckedNames() const;

        /*!
         * Show test-bench rows whose name matches the sent filter.
         * Added: 19.11.2026
         *
         * Empty and "*" show every row. Matching uses AL_Comm::Utils::String::Filter.
         * A current row that the filter hides is cleared so OK cannot return it.
         *
         * @param [in] filterText Text sent from the test-bench MetroFilterBar.
         */
        void ApplyTestBenchNameFilter(QString const& filterText);

        /*!
         * Show test-case rows whose name matches the sent filter.
         * Added: 19.11.2026
         *
         * Empty and "*" show every row. Matching uses AL_Comm::Utils::String::Filter.
         *
         * @param [in] filterText Text sent from the test-case MetroFilterBar.
         */
        void ApplyNameFilter(QString const& filterText);

        /*!
         * Show or clear the reserved inline error line above OK.
         * Added: 19.11.2026
         *
         * @param [in] message Error text. Empty clears the line but keeps its height.
         */
        void SetErrorMessage(QString const& message);

        /*!
         * Store the result and emit signalFinished so the QDialog host closes.
         * Added: 19.11.2026
         *
         * @param [in] accepted True for OK.
         */
        void Finish(bool accepted);

        //! Single-selection test-bench list. Added: 19.11.2026
        QListWidget* _TestBenchList;
        //! Check-list of test cases. Added: 19.11.2026
        QListWidget* _TestCaseList;
        //! Name filter under the test-bench list. Added: 19.11.2026
        MetroFilterBar* _TestBenchFilterBar;
        //! Name filter under the test-case list. Added: 19.11.2026
        MetroFilterBar* _FilterBar;
        //! Bottom of the test-case column. Checked means OK returns every name. Added: 19.11.2026
        QCheckBox* _SelectAll;
        //! Reserved red error line above the buttons. Added: 19.11.2026
        QLabel* _ErrorLabel;
        //! Bench name captured on OK. Added: 19.11.2026
        QString _SelectedTestBench;
        //! Case names captured on OK. Added: 19.11.2026
        QStringList _SelectedTestCases;
        //! True after OK. Added: 19.11.2026
        bool _Accepted;

    private slots:
        /*!
         * Clear the inline error when a non-empty test bench becomes current.
         * Added: 19.11.2026
         *
         * @param [in] current Newly current row. Null clears nothing.
         */
        void slotTestBenchCurrentChanged(QListWidgetItem* current);

        /*!
         * Apply the filter sent by the test-bench MetroFilterBar.
         * Changed: 17.12.2026 — filterGroup is the selected combo text. Bench rows still match the name.
         * Added: 19.11.2026
         *
         * @param [in] filterGroup Selected combo text. This bar's only group is Name.
         * @param [in] filterText  Typed text. Empty shows every row.
         */
        void slotTestBenchFilterStringSent(QString const& filterGroup, QString const& filterText);

        /*!
         * Apply the filter sent by MetroFilterBar.
         * Changed: 17.12.2026 — filterGroup is the selected combo text. Case rows still match the name.
         * Added: 19.11.2026
         *
         * @param [in] filterGroup Selected combo text. This bar's only group is Name.
         * @param [in] filterText  Typed text. Empty shows every row.
         */
        void slotFilterStringSent(QString const& filterGroup, QString const& filterText);

        /*!
         * Check or clear every test-case row from the select-all box.
         * Added: 19.11.2026
         *
         * @param [in] checked True checks every row, including rows hidden by the filter.
         */
        void slotSelectAllChanged(bool checked);
    };

}
