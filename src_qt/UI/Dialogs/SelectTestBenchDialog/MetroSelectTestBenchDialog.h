#pragma once

#include <UI/BuildOptionsH.h>

class QWidget;

namespace AL_UI2
{

    /*!
     * Metro card that checks test-bench names.
     * Added: 20.11.2026
     *
     * The caller supplies the title. An empty title is "Select TestBench".
     * OK returns the checked names. Cancel returns false.
     */
    class AL_UI2_EXPORT MetroSelectTestBenchDialog
    {
    public:
        MetroSelectTestBenchDialog() = delete;

        /*!
         * Modal test-bench check list.
         * Added: 20.11.2026
         *
         * Hosted by MetroCheckableListDialog. OK requires at least one checked row.
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] testBenchNames Selectable names. All start unchecked.
         * @param [out] selectedNames Checked names on OK; cleared on Cancel.
         * @param [in] title Card title. Empty uses "Select TestBench".
         * @return True on OK with at least one checked row; false on Cancel or Esc.
         */
        static bool Exec(
            QWidget* owner,
            QStringList const& testBenchNames,
            QStringList* selectedNames,
            QString const& title = QString());
    };

}
