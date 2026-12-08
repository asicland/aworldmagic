#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class QCheckBox;

namespace AL_UI2
{

    /*!
     * Metro card for the four Windows Make TestBench file-sync options.
     * Added: 20.11.2026
     *
     * Each box is Sync AWM, Design, Simulation, or Tool files. OK writes
     * Default_sim. Cancel leaves the user ini unchanged.
     */
    class AL_UI2_EXPORT MetroMakeTestBenchOptionDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Build the four checkboxes from the current Default_sim values.
         * Added: 20.11.2026
         *
         * @param [in] parent Unused. Exec() parents the card on the Metro host.
         * @param [in] settings Affirmative and negative button captions.
         */
        explicit MetroMakeTestBenchOptionDialog(QWidget* parent, MetroDialogSettings const& settings);

        /*!
         * True when OK closed the card.
         * Added: 20.11.2026
         */
        bool Accepted() const { return _Accepted; }

        /*!
         * Modal Make TestBench option card.
         * Added: 20.11.2026
         *
         * OK stores the four file-sync flags. Cancel does not write them.
         *
         * @param [in] owner Parent window (typically the active main window).
         * @return True on OK; false on Cancel or Esc.
         */
        static bool Exec(QWidget* owner);

    protected:
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        /*!
         * Checkboxes and OK/Cancel inside the Metro content host.
         * Added: 20.11.2026
         */
        void SetupForm();

        //! AWM file sync. Added: 20.11.2026
        QCheckBox* _SyncAwmFile;
        //! Design file sync. Added: 20.11.2026
        QCheckBox* _SyncDesignFile;
        //! Simulation file sync. Added: 20.11.2026
        QCheckBox* _SyncSimFile;
        //! Tool file sync. Added: 20.11.2026
        QCheckBox* _SyncToolFile;
        //! True after OK. Added: 20.11.2026
        bool _Accepted;
    };

}
