#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

    /*!
     * Metro dialog that creates a Project Library Bus Abstraction Definition.
     * Added: 18.10.2026
     *
     * Left column is an existing Bus VLNV. Right column is the new
     * Abstraction Definition VLNV. The new document is not written beside the
     * Bus XML; Library stores it under the AbsDef VLNV path.
     */
    class AL_UI2_EXPORT MetroNewBusAbsDefDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        explicit MetroNewBusAbsDefDialog(QWidget* parent, MetroDialogSettings const& settings);

        /*!
         * Show a modal Metro card and wait until Create or Cancel.
         * Added: 18.10.2026
         *
         * @param [in] owner Parent window (typically MainWindow).
         */
        static void Exec(QWidget* owner);

    protected:
        void showEvent(QShowEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        void SetupForm();
        void SetupMetroFields();
        void ApplyTabOrder();
        void CloseSuggestionPopups();
        static QString TrimString(QString const& text);
        static QString PartOrDash(QString const& text);
        // Changed: 17.12.2026 — Candidates are every Project Library document, not one IP-XACT type.
        // Changed: 17.12.2026 — Version joins the cascading suggestion fields.
        void FillCandidates(
            MetroLineEdit* vendorField,
            MetroLineEdit* libraryField,
            MetroLineEdit* nameField,
            MetroLineEdit* versionField);

        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();
        bool RequireField(MetroLineEdit* field, QString const& message);

        /*!
         * True when busVlnv matches a Project Library BUSDEFINITION.
         * Added: 18.10.2026
         *
         * VLNV equality ignores document type, so the type is checked on each item.
         */
        bool BusExists(VLNV const& busVlnv) const;
        /*!
         * True when the 4-tuple is already in the Project Library.
         * Added: 18.10.2026
         */
        bool AbsDefExists(VLNV const& absVlnv) const;

        //! Bus vendor. Added: 18.10.2026
        MetroLineEdit* _BusVendorField;
        //! Bus library. Added: 18.10.2026
        MetroLineEdit* _BusLibraryField;
        //! Bus name. Added: 18.10.2026
        MetroLineEdit* _BusNameField;
        //! Bus version. Added: 18.10.2026
        MetroLineEdit* _BusVersionField;
        //! New AbsDef vendor. Added: 18.10.2026
        MetroLineEdit* _AbsVendorField;
        //! New AbsDef library. Added: 18.10.2026
        MetroLineEdit* _AbsLibraryField;
        //! New AbsDef name. Added: 18.10.2026
        MetroLineEdit* _AbsNameField;
        //! New AbsDef version (default 1.0). Added: 18.10.2026
        MetroLineEdit* _AbsVersionField;
        //! Live Bus VLNV preview. Added: 18.10.2026
        QLabel* _BusPreviewLabel;
        //! Live AbsDef VLNV preview. Added: 18.10.2026
        QLabel* _AbsPreviewLabel;
        //! Inline validation error, reserved above Create. Added: 18.10.2026
        QLabel* _ErrorLabel;
        //! Create button. Added: 18.10.2026
        QPushButton* _CreateButton;
        //! Cancel button. Added: 18.10.2026
        QPushButton* _CancelButton;

    private slots:
        void slotUpdateVlnvPreview();
    };

} // namespace AL_UI2

