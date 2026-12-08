//-----------------------------------------------------------------------------
// File: MetroImportFromRtlDialog.cpp
//-----------------------------------------------------------------------------
// Project: AWM
//
// Description:
// Metro Flat shell for Import from RTL; hosts existing ImportEditor.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include "MetroImportFromRtlDialog.h"

#include <UI/wizards/ComponentWizard/ImportEditor.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

namespace AL_UI
{
    //-----
    // Function: MetroImportFromRtlDialog::MetroImportFromRtlDialog()
    // Date: 10.09.2026
    // Metro title + ImportEditor + OK/Cancel (same body as legacy QDialog shell).
    //-----
    MetroImportFromRtlDialog::MetroImportFromRtlDialog(
        QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::LibraryInterface* designInterface,
        AL_KactusAPI::LibraryInterface* libraryInterface,
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        AL_KactusAPI::BusInterfaceInterface* busInterface,
        QWidget* parent,
        MetroDialogSettings const& settings)
        : MetroBaseDialog(parent, settings)
        , _ImportEditor(nullptr)
        , _Accepted(false)
        , _OkButton(nullptr)
        , _CancelButton(nullptr)
    {
        SetTitle(tr("Import from RTL"));
        SetTitleWordWrap(false);

        _ImportEditor = new ImportEditor(component, designInterface, libraryInterface,
            parameterFinder, expressionFormatter, busInterface, this);

        SetupForm();

        _ImportEditor->initializeFileSelection();
        connect(_ImportEditor, SIGNAL(componentChanged(QSharedPointer<AL_IPXACTModels::Component>)),
            this, SLOT(slotComponentChanged(QSharedPointer<AL_IPXACTModels::Component>)),
            Qt::UniqueConnection);
    }

    //-----
    // Function: MetroImportFromRtlDialog::Exec()
    // Date: 10.09.2026
    // Host in MetroWidgetDialog; keep ~1280x720 like the legacy ImportEditorDialog.
    //-----
    bool MetroImportFromRtlDialog::Exec(QWidget* owner,
        QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::LibraryInterface* designInterface,
        AL_KactusAPI::LibraryInterface* libraryInterface,
        QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder,
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
        AL_KactusAPI::BusInterfaceInterface* busInterface,
        QSharedPointer<AL_IPXACTModels::Component>* outImported)
    {
        MetroDialogSettings settings;
        settings.AffirmativeButtonText = QStringLiteral("OK");
        settings.NegativeButtonText = QStringLiteral("Cancel");
        settings.ColorScheme = EMetroDialogColorScheme::Theme;
        settings.AnimateShow = false;
        settings.AnimateHide = false;
        settings.ContentSideMarginPx = 10;

        auto* dialog = new MetroImportFromRtlDialog(component, designInterface, libraryInterface,
            parameterFinder, expressionFormatter, busInterface, nullptr, settings);
        // Prefer a large working area for source + ports preview. Added: 10.09.2026
        dialog->setMinimumSize(1260, 700);

        auto* window = new MetroWidgetDialog(owner);
        window->SetShrinkToHintOnCenter(false);
        window->SetDialog(dialog);
        window->resize(1280, 720);
        window->CenterOnOwner();

        QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
        window->exec();

        bool const accepted = dialog->Accepted();
        if (outImported != nullptr && accepted)
        {
            *outImported = dialog->ImportedComponent();
        }

        window->deleteLater();
        return accepted;
    }

    //-----
    // Function: MetroImportFromRtlDialog::ImportedComponent()
    // Date: 10.09.2026
    //-----
    QSharedPointer<AL_IPXACTModels::Component> MetroImportFromRtlDialog::ImportedComponent() const
    {
        return _ImportedComponent;
    }

    //-----
    // Function: MetroImportFromRtlDialog::Accepted()
    // Date: 10.09.2026
    //-----
    bool MetroImportFromRtlDialog::Accepted() const
    {
        return _Accepted;
    }

    //-----
    // Function: MetroImportFromRtlDialog::SetupForm()
    // Date: 10.09.2026
    // Place ImportEditor and Metro OK/Cancel in ContentHost.
    //-----
    void MetroImportFromRtlDialog::SetupForm()
    {
        QWidget* host = ContentHost();
        auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
        if (!rootLayout)
        {
            rootLayout = new QVBoxLayout(host);
        }
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(10);

        rootLayout->addWidget(_ImportEditor, 1);

        auto* buttonRow = new QWidget(host);
        auto* buttonLayout = new QHBoxLayout(buttonRow);
        buttonLayout->setContentsMargins(0, 12, 0, 16);
        buttonLayout->setSpacing(8);
        buttonLayout->addStretch(1);

        _OkButton = CreateDialogButton(
            _Settings.AffirmativeButtonText.isEmpty() ? tr("OK") : _Settings.AffirmativeButtonText,
            true);
        _CancelButton = CreateDialogButton(
            _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
            false);
        // Changed: 10.09.2026 — No setDefault; Enter handled by MetroBaseDialog / MetroWidgetDialog.
        buttonLayout->addWidget(_OkButton);
        buttonLayout->addWidget(_CancelButton);
        rootLayout->addWidget(buttonRow);

        connect(_OkButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
        connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });
    }

    //-----
    // Function: MetroImportFromRtlDialog::OnAffirmative()
    // Date: 10.09.2026
    //-----
    void MetroImportFromRtlDialog::OnAffirmative()
    {
        _Accepted = true;
        emit signalFinished();
    }

    //-----
    // Function: MetroImportFromRtlDialog::OnCancel()
    // Date: 10.09.2026
    //-----
    void MetroImportFromRtlDialog::OnCancel()
    {
        _Accepted = false;
        emit signalFinished();
    }

    //-----
    // Function: MetroImportFromRtlDialog::slotComponentChanged()
    // Date: 10.09.2026
    //-----
    void MetroImportFromRtlDialog::slotComponentChanged(
        QSharedPointer<AL_IPXACTModels::Component> importedComponent)
    {
        _ImportedComponent = importedComponent;
    }
}
