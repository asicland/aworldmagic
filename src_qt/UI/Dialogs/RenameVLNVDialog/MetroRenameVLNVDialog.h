#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Comm/Validation/Library/Rename.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QCheckBox;
class QLabel;
class QPushButton;

namespace AL_UI2
{

    /*!
     * Two-column Project Library VLNV rename card.
     * Added: 05.11.2026
     *
     * Left column is the current VLNV and is read-only. Right column is the
     * new VLNV. Checkboxes choose Design scans. Rename emits one typed signal
     * after AL_Comm::Validation::Library::Rename accepts the fields.
     */
    class AL_UI2_EXPORT MetroRenameVLNVDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Build the rename card for one leaf VLNV.
         * Added: 05.11.2026
         *
         * @param [in] parent Unused. Exec() parents the card on the Metro host.
         * @param [in] settings Affirmative and negative button captions.
         * @param [in] currentVlnv Selected Project Library leaf.
         * @param [in] source Tree that opened the dialog.
         */
        explicit MetroRenameVLNVDialog(QWidget* parent,
            MetroDialogSettings const& settings,
            VLNV const& currentVlnv,
            EVlnvTreeSource source);

        /*!
         * Show the modal rename card and wait until Rename or Cancel.
         * Added: 05.11.2026
         *
         * @param [in] owner Parent window (typically MainWindow).
         * @param [in] currentVlnv Selected leaf VLNV.
         * @param [in] source Project Design, Project Library, or Global Library.
         */
        static void Exec(QWidget* owner,
            VLNV const& currentVlnv,
            EVlnvTreeSource source);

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
        void FocusForError(AL_Comm::Validation::Library::RenameError error);
        bool SupportedDocument() const;
        QString TitleForDocument() const;
        static QString TrimString(QString const& text);

        //! Leaf VLNV opened from the tree. Added: 05.11.2026
        VLNV _CurrentVlnv;
        //! Tree that opened this dialog. Added: 05.11.2026
        EVlnvTreeSource _Source;
        //! Read-only current vendor. Added: 05.11.2026
        MetroLineEdit* _CurrentVendor;
        //! Read-only current library. Added: 05.11.2026
        MetroLineEdit* _CurrentLibrary;
        //! Read-only current name. Added: 05.11.2026
        MetroLineEdit* _CurrentName;
        //! Read-only current version. Added: 05.11.2026
        MetroLineEdit* _CurrentVersion;
        //! Editable new vendor. Added: 05.11.2026
        MetroLineEdit* _NewVendor;
        //! Editable new library. Added: 05.11.2026
        MetroLineEdit* _NewLibrary;
        //! Editable new name. Added: 05.11.2026
        MetroLineEdit* _NewName;
        //! Editable new version. Added: 05.11.2026
        MetroLineEdit* _NewVersion;
        //! Project Design scan. Null when the type has no checkbox. Added: 05.11.2026
        QCheckBox* _UpdateProjectDesignCheck;
        //! Project Library Design scan. Null for Component. Added: 05.11.2026
        QCheckBox* _UpdateProjectLibraryDesignCheck;
        //! Reserved inline error line. Added: 05.11.2026
        QLabel* _ErrorLabel;
        //! Rename button. Added: 05.11.2026
        QPushButton* _RenameButton;
        //! Cancel button. Added: 05.11.2026
        QPushButton* _CancelButton;

    private slots:
        //! Clear the inline error while the new VLNV is edited. Added: 05.11.2026
        void slotClearError();
    };

}
