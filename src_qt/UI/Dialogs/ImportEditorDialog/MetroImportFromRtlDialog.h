//-----------------------------------------------------------------------------
// File: MetroImportFromRtlDialog.h
//-----------------------------------------------------------------------------
// Project: AWM
//
// Description:
// Metro Flat shell for Import from RTL; hosts existing ImportEditor.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

namespace AL_UI
{
    class ImportEditor;

    /*!
     * Metro card hosting ImportEditor (same body as legacy ImportEditorDialog).
     * Added: 10.09.2026
     */
    class AL_UI_EXPORT MetroImportFromRtlDialog : public MetroBaseDialog
    {
        Q_OBJECT

    public:
        /*!
         * Build the card with ImportEditor in ContentHost.
         * Added: 10.09.2026
         */
        MetroImportFromRtlDialog(QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* designInterface,
            AL_KactusAPI::LibraryInterface* libraryInterface,
            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            AL_KactusAPI::BusInterfaceInterface* busInterface,
            QWidget* parent,
            MetroDialogSettings const& settings);

        /*!
         * Modal Metro host; returns true when OK was pressed.
         * Added: 10.09.2026
         *
         * @param [in] owner Parent window (typically MainWindow or PortsEditor).
         * @param [in] component Component being edited.
         * @param [in] designInterface Design/library interface.
         * @param [in] libraryInterface Library interface.
         * @param [in] parameterFinder Session parameter finder for the dialog.
         * @param [in] expressionFormatter Expression formatter for the dialog.
         * @param [in] busInterface Bus interface.
         * @param [out] outImported Optional; set to ImportEditor snapshot when OK.
         * @return True when the user pressed OK.
         */
        static bool Exec(QWidget* owner,
            QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* designInterface,
            AL_KactusAPI::LibraryInterface* libraryInterface,
            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            AL_KactusAPI::BusInterfaceInterface* busInterface,
            QSharedPointer<AL_IPXACTModels::Component>* outImported = nullptr);

        /*!
         * Latest ImportEditor componentChanged snapshot.
         * Added: 10.09.2026
         */
        QSharedPointer<AL_IPXACTModels::Component> ImportedComponent() const;

        /*!
         * True when the user closed with OK.
         * Added: 10.09.2026
         */
        bool Accepted() const;

    protected:
        void OnAffirmative() override;
        void OnCancel() override;

    private:
        void SetupForm();

        //! ImportEditor body (shared with Component Wizard). Added: 10.09.2026
        ImportEditor* _ImportEditor = nullptr;
        //! Last ImportEditor::componentChanged payload. Added: 10.09.2026
        QSharedPointer<AL_IPXACTModels::Component> _ImportedComponent;
        //! True after OK. Added: 10.09.2026
        bool _Accepted = false;
        //! Metro OK button. Added: 10.09.2026
        QPushButton* _OkButton = nullptr;
        //! Metro Cancel button. Added: 10.09.2026
        QPushButton* _CancelButton = nullptr;

    private slots:
        /*!
         * Cache ImportEditor snapshot for OK apply.
         * Added: 10.09.2026
         */
        void slotComponentChanged(QSharedPointer<AL_IPXACTModels::Component> importedComponent);
    };
}

