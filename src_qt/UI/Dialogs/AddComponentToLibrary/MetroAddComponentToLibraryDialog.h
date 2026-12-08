//-----------------------------------------------------------------------------
// File: MetroAddComponentToLibraryDialog.h
//-----------------------------------------------------------------------------
// Project: AWM
//
// Description:
// Metro card to pack a draft HW Design instance into a Project Library Component.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroComboBox;
class MetroLineEdit;
class QLabel;
class QPushButton;

namespace AL_UI
{
    class TagEditorContainer;

    /*!
     * Metro Add Component to Library form (Draft instance double-click / Add to Library).
     * Changed: 14.09.2026 — Project Library only; no Directory/Browse; VLNV fields match New IP.
     * Added: 14.09.2026
     *
     * Collects Kactus attributes and VLNV. Output path is always Project Library.
     */
    class AL_UI_EXPORT MetroAddComponentToLibraryDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Values copied when the user presses OK.
         * Added: 14.09.2026
         */
        struct Result
        {
            VLNV ComponentVlnv;
            QString Directory;
            AL_IPXACTModels::KactusAttribute::ProductHierarchy ProductHierarchy =
                AL_IPXACTModels::KactusAttribute::FLAT;
            AL_IPXACTModels::KactusAttribute::Firmness Firmness =
                AL_IPXACTModels::KactusAttribute::MUTABLE;
            QVector<AL_IPXACTModels::TagData> Tags;
        };

        /*!
         * Build the Metro card.
         * Changed: 14.09.2026 — library is Project Library for uniqueness and suggestions.
         * Added: 14.09.2026
         *
         * @param [in] library Project Library handler for contains() and autocomplete.
         * @param [in] suggestedVlnv Prefill; Name is typically the draft instance name.
         * @param [in] parent Qt parent (usually nullptr; hosted by MetroWidgetDialog).
         * @param [in] settings Metro chrome settings.
         */
        MetroAddComponentToLibraryDialog(AL_KactusAPI::LibraryInterface* library,
            VLNV const& suggestedVlnv,
            QWidget* parent,
            MetroDialogSettings const& settings);

        /*!
         * Modal Metro QDialog. Returns true when OK was pressed.
         * Added: 14.09.2026
         *
         * @param [in] owner Parent window.
         * @param [in] library Project Library handler used for contains() uniqueness.
         * @param [in] suggestedVlnv Prefill VLNV.
         * @param [out] outResult Filled when OK.
         * @return True when the user pressed OK.
         */
        static bool Exec(QWidget* owner,
            AL_KactusAPI::LibraryInterface* library,
            VLNV const& suggestedVlnv,
            Result* outResult);

        /*!
         * True when the user closed with OK.
         * Added: 14.09.2026
         */
        bool Accepted() const;

        /*!
         * Snapshot copied on OK.
         * Added: 14.09.2026
         */
        Result AcceptedResult() const;

    protected:
        void showEvent(QShowEvent* event) override;
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        void SetupForm();
        void SetupMetroFields();
        void ApplySuggestedVlnv(VLNV const& suggestedVlnv);
        void ApplyTabOrder();
        void CloseSuggestionPopups();

        static QString TrimString(QString const& text);
        static QString PartOrDash(QString const& text);

        VLNV BuildVlnv() const;
        bool DestExistsInProjectLibrary(VLNV const& destVlnv) const;
        QString BuildProjectLibraryDirectory(QString const& vendor, QString const& library,
            QString const& name, QString const& version) const;
        void SetErrorMessage(QString const& message);
        void ClearErrorMessage();

        //! Project Library used for VLNV uniqueness and suggestions. Added: 14.09.2026
        AL_KactusAPI::LibraryInterface* _Library;
        //! True after OK. Added: 14.09.2026
        bool _Accepted = false;
        //! Copied on OK. Added: 14.09.2026
        Result _AcceptedResult;

        //! Product Hierarchy combo (Flat default). Added: 14.09.2026
        MetroComboBox* _ProductHierarchyCombo = nullptr;
        //! Firmness combo (Mutable default). Added: 14.09.2026
        MetroComboBox* _FirmnessCombo = nullptr;
        //! Existing tag editor (same as NewObjectDialog). Added: 14.09.2026
        TagEditorContainer* _TagEditor = nullptr;
        //! Vendor MetroLineEdit. Added: 14.09.2026
        MetroLineEdit* _VendorField = nullptr;
        //! Library MetroLineEdit. Added: 14.09.2026
        MetroLineEdit* _LibraryField = nullptr;
        //! Name MetroLineEdit (draft instance name). Added: 14.09.2026
        MetroLineEdit* _NameField = nullptr;
        //! Version MetroLineEdit (default 1.0). Added: 14.09.2026
        MetroLineEdit* _VersionField = nullptr;
        //! Live VLNV preview. Added: 14.09.2026
        QLabel* _VlnvPreviewLabel = nullptr;
        //! Inline validation error (reserved 36px). Added: 14.09.2026
        QLabel* _ErrorLabel = nullptr;
        //! OK button. Added: 14.09.2026
        QPushButton* _OkButton = nullptr;
        //! Cancel button. Added: 14.09.2026
        QPushButton* _CancelButton = nullptr;

    private slots:
        /*!
         * Refresh the VLNV preview label from the four fields.
         * Added: 14.09.2026
         */
        void slotUpdateVlnvPreview();
    };

} // namespace AL_UI

