#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>
#include <AL_Theme/Widgets/VlnvFieldSuggestions.h>

class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI2
{

    /*!
     * Metro card: copy a Project Design Component (+ Design/DesignCfg) to a dest VLNV.
     * Added: 15.09.2026
     * Changed: 15.09.2026 — Same two-column layout as MetroCopyGLibToGLibDialog
     * (Copy Component to Global Library); column headers are Project Design.
     *
     * Dest version defaults to source + "_0". Existing dest VLNV is an inline
     * error (card stays open).
     */
    class AL_UI2_EXPORT MetroCopyPrjDesignDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Source and dest field strings (mirrors MetroCopyGLibToGLibDialog::Fields).
         * Added: 15.09.2026
         */
        struct Fields
        {
            QString vendor;
            QString library;
            QString name;
            QString version;
        };

        MetroCopyPrjDesignDialog(
            QWidget* parent,
            QString const& title,
            MetroDialogSettings const& settings,
            Fields const& src,
            std::function<bool(QString const&, QString const&, QString const&, QString const&)> destExists);

        /*!
         * True when Copy closed the card.
         * Added: 15.09.2026
         */
        bool Accepted() const { return _Accepted; }

        /*!
         * Dest VLNV fields after Copy.
         * Added: 15.09.2026
         */
        Fields DestFields() const { return _DestFields; }

        /*!
         * Modal Metro copy card matching Copy Component to Global Library UX.
         * Added: 15.09.2026
         * Changed: 15.09.2026 — Two-column Project Design / Project Design form.
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] srcVlnv Source Project Design Component VLNV.
         * @param [out] destVlnv Dest Component VLNV when Copy succeeds.
         * @return True when Copy succeeded; false on Cancel.
         */
        static bool Exec(QWidget* owner, VLNV const& srcVlnv, VLNV* destVlnv);

        // Changed: 17.12.2026 — Cascading dest suggestions replace three flat lists.
        void SetDocuments(QList<VlnvFieldDocument> const& documents);

    protected:
        void showEvent(QShowEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;
        bool eventFilter(QObject* watched, QEvent* event) override;

    private:
        void SetupForm();
        void ApplyTabOrder();
        void ApplyWideDialogLayout();
        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();
        Fields ReadDestFields() const;
        void ShowDestExistsErrorIfNeeded();
        static QString TrimString(QString const& text);

        //! Source Vendor (read-only). Added: 15.09.2026
        MetroLineEdit* _SrcVendor;
        //! Source Library (read-only). Added: 15.09.2026
        MetroLineEdit* _SrcLibrary;
        //! Source Name (read-only). Added: 15.09.2026
        MetroLineEdit* _SrcName;
        //! Source Version (read-only). Added: 15.09.2026
        MetroLineEdit* _SrcVersion;
        //! Dest Vendor (editable). Added: 15.09.2026
        MetroLineEdit* _DestVendor;
        //! Dest Library (editable). Added: 15.09.2026
        MetroLineEdit* _DestLibrary;
        //! Dest Name (editable). Added: 15.09.2026
        MetroLineEdit* _DestName;
        //! Dest Version (editable, default source + "_0"). Added: 15.09.2026
        MetroLineEdit* _DestVersion;
        //! Reserved inline error line. Added: 15.09.2026
        QLabel* _ErrorLabel;
        //! Copy button. Added: 15.09.2026
        QPushButton* _CopyButton;
        //! Cancel button. Added: 15.09.2026
        QPushButton* _CancelButton;
        //! Source VLNV strings. Added: 15.09.2026
        Fields _SrcFields;
        //! Dest VLNV captured on Copy. Added: 15.09.2026
        Fields _DestFields;
        //! Dest-exists callback (Project Design). Added: 15.09.2026
        std::function<bool(QString const&, QString const&, QString const&, QString const&)> _DestExists;
        //! True after successful Copy. Added: 15.09.2026
        bool _Accepted;

    private slots:
        void slotUpdateDestPreview();
    };

} // namespace AL_UI2

