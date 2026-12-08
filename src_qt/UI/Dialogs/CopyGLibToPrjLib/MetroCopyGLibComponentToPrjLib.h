#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <UI/Dialogs/CopyGLibToPrjLib/CopyGLibToPrjLibForm.h>

class QPushButton;

namespace AL_UI2
{

    /*!
     * Confirm copying a Global Library Component into the Project Library.
     * Added: 01.09.2026
     *
     * Two-column VLNV: Global is read-only; Project dest is editable (Change VLNV).
     * Copy emits signalProjectLibraryRequestCopyComponentFromGlobalLibrary
     * (src, dest, copyInternalBuses from the checkbox).
     */
    class AL_UI2_EXPORT MetroCopyGLibComponentToPrjLib : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        explicit MetroCopyGLibComponentToPrjLib(QWidget* parent,
            MetroDialogSettings const& settings,
            VLNV const& srcVlnv);

        /*!
         * Modal Metro QDialog until Copy or Cancel.
         * Added: 01.09.2026
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] srcVlnv Global Library Component VLNV.
         */
        static void Exec(QWidget* owner, VLNV const& srcVlnv);

    protected:
        void showEvent(QShowEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;
        /*!
         * Wrap Cancel Tab to Project Vendor; Vendor Shift+Tab back to Cancel.
         * Added: 11.09.2026
         */
        bool eventFilter(QObject* watched, QEvent* event) override;

    private:
        void SetupForm();
        void ApplyTabOrder();
        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();

        //! Global source Component VLNV. Added: 01.09.2026
        VLNV _SrcVlnv;
        //! Shared two-column fields. Added: 01.09.2026
        CopyGLibToPrjLibForm _Form;
        //! Copy button (dialog). Changed: 11.09.2026 — Was dialogAccent. Added: 01.09.2026
        QPushButton* _CopyButton;
        //! Cancel button. Added: 01.09.2026
        QPushButton* _CancelButton;

    private slots:
        void slotUpdateDestPreview();
    };

} // namespace AL_UI2

