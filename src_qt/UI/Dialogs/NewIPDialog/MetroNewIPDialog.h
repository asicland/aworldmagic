#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

    /*!
     * Metro New IP form hosted in a QDialog (sample Dialogs, no DIM).
     * Changed: 31.08.2026 — Inline error when dest VLNV already exists; keep dialog open.
     * Changed: 31.08.2026 — ELibraryTarget; Vendor/Library/Name autocomplete from
     * ProjectLibraryHandler or GlobalLibraryHandler getAllVLNVs().
     * Changed: 09.09.2026 — Minimum width 640 so ExecCard adjustSize keeps a readable card.
     * Changed: 09.09.2026 — Reserve inline error slot height (no show/hide layout jump).
     * Added: 31.08.2026
     *
     * Collects VLNV and emits Project or Global New Component request.
     */
    class AL_UI2_EXPORT MetroNewIPDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        explicit MetroNewIPDialog(QWidget* parent,
            MetroDialogSettings const& settings,
            ELibraryTarget target);

        /*!
         * Show a modal Metro QDialog and wait until Create or Cancel.
         * Added: 31.08.2026
         * Changed: 31.08.2026 — Theme fill; Accent is the 2px host frame only.
         * Changed: 31.08.2026 — Pass ELibraryTarget so suggestion DB and create
         * path use Project or Global handler.
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] target Project Library or Global Library.
         */
        static void Exec(QWidget* owner, ELibraryTarget target);

    protected:
        void showEvent(QShowEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        void SetupForm();
        void SetupMetroFields();
        void ApplyTabOrder();
        static QString TrimString(QString const& text);
        static QString PartOrDash(QString const& text);

        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();

        /*!
         * LibraryInterface singleton for _LibraryTarget, or nullptr.
         * Added: 31.08.2026
         */
        AL_KactusAPI::LibraryInterface* SourceHandler() const;
        /*!
         * True when dest is already listed in SourceHandler()->getAllVLNVs().
         * Added: 31.08.2026
         */
        bool DestExistsInSource(VLNV const& destVlnv) const;
        /*!
         * Inline error when dest already exists in the target library.
         * Added: 31.08.2026
         */
        QString DestAlreadyExistsMessage() const;

        //! Project vs Global library for path, signals, and suggestion DB. Added: 31.08.2026
        ELibraryTarget _LibraryTarget;
        //! Vendor MetroLineEdit. Added: 31.08.2026
        MetroLineEdit* _VendorField;
        //! Library MetroLineEdit. Added: 31.08.2026
        MetroLineEdit* _LibraryField;
        //! Component name MetroLineEdit. Added: 31.08.2026
        MetroLineEdit* _NameField;
        //! Version MetroLineEdit (default 1.0). Added: 31.08.2026
        MetroLineEdit* _VersionField;
        //! Live VLNV preview. Added: 31.08.2026
        QLabel* _VlnvPreviewLabel;
        //! Inline validation error. Added: 31.08.2026
        QLabel* _ErrorLabel;
        // Changed: 10.09.2026 — Normal dialog role (same as Cancel); was dialogAccent.
        //! Create button (dialog). Added: 31.08.2026
        QPushButton* _CreateButton;
        //! Cancel button (dialog). Added: 31.08.2026
        QPushButton* _CancelButton;

    private slots:
        void slotUpdateVlnvPreview();
    };

} // namespace AL_UI

