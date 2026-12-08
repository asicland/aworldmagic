#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <AL_Comm/Validation/Project/Create.h>

class MetroComboBox;
class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

    // Changed: 31.08.2026 — QDialog via MetroWidgetDialog; overlay DIM dropped.
    /*!
     * Metro New Project form hosted in a QDialog (sample Dialogs, no DIM).
     * Added: 31.08.2026
     * Changed: 09.09.2026 — Persist last CPU Type across dialog opens (QSettings).
     * Changed: 09.09.2026 — Show MainWindow Busy for create until ManualReloadDone.
     * Changed: 09.09.2026 — Close all open documents before Create (Cancel aborts).
     * Changed: 11.09.2026 — Reject folder-illegal chars in Name/SOC/Vendor/Version.
     * Changed: 17.09.2026 — Domain rules / messages via AL_Comm::Validation::Project::Create.
     */
    class AL_UI2_EXPORT MetroNewProjectDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        explicit MetroNewProjectDialog(QWidget* parent, MetroDialogSettings const& settings);

        /*!
         * Show a modal Metro QDialog and wait until Create or Cancel.
         * Added: 31.08.2026
         * Changed: 31.08.2026 — MetroWidgetDialog::ExecCard (no DIM overlay).
         * Changed: 31.08.2026 — Theme fill; Accent is the 2px host frame only.
         *
         * @param [in] owner Parent window (typically MainWindow).
         */
        static void Exec(QWidget* owner);

    protected:
        void showEvent(QShowEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

        /*!
         * Intercept Tab on Design Version → CPU Type (grid skips disabled Project Version).
         * Added: 11.09.2026
         */
        bool eventFilter(QObject* watched, QEvent* event) override;

    private:
        // Changed: 04.09.2026 — Bottom button-row margins; always reserve inline error slot height.
        // Changed: 04.09.2026 — Project Directory + 3-column field grid.
        void SetupForm();
        void SetupMetroFields();
        void RefreshVendorDatabase();
        void ApplyProjectVersionForCpuType();
        void ApplySocNameEnabled();

        /*!
         * Project Directory → Name → SOC → Vendor → remaining fields.
         * Added: 31.08.2026
         * Changed: 04.09.2026 — Include Project Directory and browse button.
         */
        void ApplyTabOrder();
        // Changed: 17.09.2026 — Delegates to AL_Comm::Validation::Project::Create (ECpuType).
        bool IsCpuTypeRequiringVer0() const;
        bool IsCpuTypeRequiringVer1() const;
        bool IsProjectVersionVer1() const;
        int ResolvedProjectVersionIndex() const;
        //! Current combo CPU (Unknown if cleared). Added: 17.09.2026
        ECpuType CurrentCpuType() const;
        static QString TrimString(QString const& text);

        // Changed: 04.09.2026 — Clear text only; do not hide so the error slot stays reserved.
        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();
        // Changed: 17.09.2026 — Focus field matching CreateError after Validate.
        void FocusForCreateError(AL_Comm::Validation::Project::CreateError error);

        //! Parent folder for the new project (read-only + browse). Added: 04.09.2026
        MetroLineEdit* _ProjectDirectoryField;
        //! Opens QFileDialog::getExistingDirectory. Added: 04.09.2026
        QPushButton* _BrowseDirectoryButton;
        //! Project name MetroLineEdit (watermark only). Added: 31.08.2026
        MetroLineEdit* _NameField;
        //! SOC name MetroLineEdit (Ver1 only). Added: 31.08.2026
        MetroLineEdit* _SocNameField;
        //! Vendor MetroLineEdit with Global Library autocomplete. Added: 31.08.2026
        MetroLineEdit* _VendorField;
        //! Design version MetroLineEdit (watermark only). Added: 31.08.2026
        MetroLineEdit* _VersionField;
        // Changed: 31.08.2026 — Sample Selection ComboBox type 4 (MetroComboBox).
        //! CPU type selector. Added: 31.08.2026
        MetroComboBox* _CpuTypeCombo;
        // Changed: 31.08.2026 — Sample Selection ComboBox type 4 (MetroComboBox).
        //! Project version selector (Ver0/Ver1). Added: 31.08.2026
        MetroComboBox* _ProjectVersionCombo;
        //! Inline validation error. Added: 31.08.2026
        QLabel* _ErrorLabel;
        //! Create button (dialog). Changed: 11.09.2026 — Was dialogAccent. Added: 31.08.2026
        QPushButton* _CreateButton;
        //! Cancel button (dialog). Added: 31.08.2026
        QPushButton* _CancelButton;

    private slots:
        void slotCpuTypeChanged();
        void slotProjectVersionChanged();
        // Changed: 09.09.2026 — Updates Edit only when the selected folder still exists.
        //! Browse for Project Directory parent folder. Added: 04.09.2026
        void slotBrowseProjectDirectory();
    };

} // namespace AL_UI

