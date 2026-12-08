#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Comm/Validation/Library/Copy.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QLabel;
class QLineEdit;
class QPushButton;

namespace AL_UI2
{

    /*!
     * Two-column Project Library VLNV copy card.
     * Added: 26.10.2026
     * Changed: 05.11.2026 — Original VLNV is read-only. New VLNV is editable.
     *          No checkbox. Copy emits one typed signal after Validation::Library::Copy.
     *
     * The source document stays. Existing Design and library references are not rewritten.
     */
    class AL_UI2_EXPORT MetroCopyLibraryDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Build the copy card for one leaf VLNV.
         * Added: 26.10.2026
         * Changed: 05.11.2026 — Title follows Component, Bus Definition, or Abstraction Definition.
         *
         * @param [in] parent Unused. Exec() parents the card on the Metro host.
         * @param [in] settings Affirmative and negative button captions.
         * @param [in] srcVlnv Selected Project Library leaf.
         */
        explicit MetroCopyLibraryDialog(QWidget* parent,
            MetroDialogSettings const& settings,
            VLNV const& srcVlnv);

        /*!
         * Show the modal copy card and wait until Copy or Cancel.
         * Added: 26.10.2026
         * Changed: 05.11.2026 — Wide two-column card. Enter on Version runs Copy.
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] srcVlnv VLNV of the selected Project Library leaf.
         */
        static void Exec(QWidget* owner, VLNV const& srcVlnv);

    protected:
        void showEvent(QShowEvent* event) override;
        bool eventFilter(QObject* watched, QEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        void SetupForm();
        void ApplyWideDialogLayout();
        void ApplyTabOrder();
        void FillDestSuggestions();
        void SetReadOnlyColumn();
        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();
        void FocusForError(AL_Comm::Validation::Library::CopyError error);
        void FocusNextField(QLineEdit* current);
        bool SupportedDocument() const;
        QString TitleForDocument() const;
        static QString TrimString(QString const& text);

        //! Leaf VLNV opened from the tree. Added: 26.10.2026
        VLNV _SrcVlnv;
        //! Read-only original vendor. Added: 05.11.2026
        MetroLineEdit* _OriginalVendor;
        //! Read-only original library. Added: 05.11.2026
        MetroLineEdit* _OriginalLibrary;
        //! Read-only original name. Added: 05.11.2026
        MetroLineEdit* _OriginalName;
        //! Read-only original version. Added: 05.11.2026
        MetroLineEdit* _OriginalVersion;
        //! Editable new vendor. Added: 05.11.2026
        MetroLineEdit* _NewVendor;
        //! Editable new library. Added: 05.11.2026
        MetroLineEdit* _NewLibrary;
        //! Editable new name. Added: 05.11.2026
        MetroLineEdit* _NewName;
        //! Editable new version. Added: 05.11.2026
        MetroLineEdit* _NewVersion;
        //! Reserved inline error line. Added: 26.10.2026
        QLabel* _ErrorLabel;
        //! Copy button. Added: 26.10.2026
        QPushButton* _CopyButton;
        //! Cancel button. Added: 26.10.2026
        QPushButton* _CancelButton;

    private slots:
        //! Clear the inline error while the new VLNV is edited. Added: 05.11.2026
        void slotClearError();
    };

}
