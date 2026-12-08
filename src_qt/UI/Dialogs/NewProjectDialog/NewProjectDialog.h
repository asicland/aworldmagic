#pragma once

#include <UI/BuildOptionsH.h>

class MetroComboBox;
class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

    /*!
     * Widget-based New Project dialog (MahApps MetroLineEdit + QML parity).
     * Added: 28.08.2026
     */
    class AL_UI2_EXPORT NewProjectDialog : public QDialog
    {
        Q_OBJECT

    public:
        explicit NewProjectDialog(QWidget* parent = nullptr);
        ~NewProjectDialog() override;

    protected:
        void showEvent(QShowEvent* event) override;

    private:
        void SetupLayout();
        void SetupMetroFields();
        void RefreshVendorDatabase();
        void ApplyProjectVersionForCpuType();
        void ApplySocNameEnabled();

        /*!
         * Project Name → SOC Name → Vendor → remaining fields.
         * Added: 31.08.2026
         */
        void ApplyTabOrder();
        bool IsCpuTypeRequiringVer0() const;
        bool IsCpuTypeRequiringVer1() const;
        bool IsProjectVersionVer1() const;
        int ResolvedProjectVersionIndex() const;
        static QString TrimString(QString const& text);

        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();

        //! Project name MetroLineEdit (watermark only). Added: 28.08.2026
        MetroLineEdit* _NameField;
        //! SOC name MetroLineEdit (Ver1 only). Added: 28.08.2026
        MetroLineEdit* _SocNameField;
        //! Vendor MetroLineEdit with Global Library autocomplete. Added: 28.08.2026
        MetroLineEdit* _VendorField;
        //! Design version MetroLineEdit (watermark only). Added: 28.08.2026
        MetroLineEdit* _VersionField;
        // Changed: 31.08.2026 — MetroComboBox type 4 (floating watermark + clear).
        //! CPU type selector. Added: 28.08.2026
        MetroComboBox* _CpuTypeCombo;
        // Changed: 31.08.2026 — MetroComboBox type 4 (floating watermark + clear).
        //! Project version selector (Ver0/Ver1). Added: 28.08.2026
        MetroComboBox* _ProjectVersionCombo;
        //! Inline validation error (QML errorMessage). Added: 28.08.2026
        QLabel* _ErrorLabel;
        //! Create button. Added: 28.08.2026
        QPushButton* _CreateButton;
        //! Cancel button. Added: 28.08.2026
        QPushButton* _CancelButton;

    private slots:
        void slotCpuTypeChanged();
        void slotProjectVersionChanged();
        void slotCreateClicked();
    };

} // namespace AL_UI

