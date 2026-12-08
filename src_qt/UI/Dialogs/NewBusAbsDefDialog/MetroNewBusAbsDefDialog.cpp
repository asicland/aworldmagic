#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>

#include "MetroNewBusAbsDefDialog.h"

namespace AL_UI2
{

namespace
{
    MetroLineEdit* CreateMetroField(QWidget* parent, QString const& watermark, bool floatingWatermark = true)
    {
        auto* field = new MetroLineEdit(parent);
        field->SetWatermark(watermark);
        field->SetFloatingWatermark(floatingWatermark);
        field->setMinimumHeight(32);
        return field;
    }

    QLabel* CreateColumnHeader(QWidget* parent, QString const& text)
    {
        auto* header = new QLabel(text, parent);
        QFont font = header->font();
        font.setBold(true);
        header->setFont(font);
        return header;
    }

    void CloseFieldPopup(MetroLineEdit* field)
    {
        if (field)
        {
            field->CloseSuggestionPopup();
        }
    }
}

//-----
// Function: MetroNewBusAbsDefDialog::MetroNewBusAbsDefDialog()
// Date: 18.10.2026
// Two-column Metro card: existing Bus VLNV and new BusAbsDef VLNV.
//-----
MetroNewBusAbsDefDialog::MetroNewBusAbsDefDialog(QWidget* parent, MetroDialogSettings const& settings)
    : MetroBaseDialog(parent, settings)
    , _BusVendorField(nullptr)
    , _BusLibraryField(nullptr)
    , _BusNameField(nullptr)
    , _BusVersionField(nullptr)
    , _AbsVendorField(nullptr)
    , _AbsLibraryField(nullptr)
    , _AbsNameField(nullptr)
    , _AbsVersionField(nullptr)
    , _BusPreviewLabel(nullptr)
    , _AbsPreviewLabel(nullptr)
    , _ErrorLabel(nullptr)
    , _CreateButton(nullptr)
    , _CancelButton(nullptr)
{
    SetTitle(tr("New BusAbsDef"));
    SetupForm();
    setMinimumWidth(880);
}

//-----
// Function: MetroNewBusAbsDefDialog::Exec()
// Date: 18.10.2026
// Theme fill; Accent is the MetroWidgetDialog frame only.
//-----
void MetroNewBusAbsDefDialog::Exec(QWidget* owner)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Create");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroNewBusAbsDefDialog(nullptr, settings);
    MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroNewBusAbsDefDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_BusVendorField && _BusVendorField->LineEdit())
    {
        _BusVendorField->LineEdit()->setFocus();
    }
}

void MetroNewBusAbsDefDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(10);
    }

    auto* subtitle = new QLabel(
        tr("Create a Bus Abstraction Definition for an existing Bus in the Project Library."),
        host);
    subtitle->setWordWrap(true);
    rootLayout->addWidget(subtitle);

    SetupMetroFields();

    auto* columns = new QHBoxLayout;
    columns->setSpacing(32);

    auto* busColumn = new QVBoxLayout;
    busColumn->setSpacing(14);
    busColumn->addWidget(CreateColumnHeader(host, tr("Bus")));
    busColumn->addWidget(_BusVendorField);
    busColumn->addWidget(_BusLibraryField);
    busColumn->addWidget(_BusNameField);
    busColumn->addWidget(_BusVersionField);
    _BusPreviewLabel = new QLabel(host);
    _BusPreviewLabel->setWordWrap(true);
    busColumn->addWidget(_BusPreviewLabel);

    auto* absColumn = new QVBoxLayout;
    absColumn->setSpacing(14);
    absColumn->addWidget(CreateColumnHeader(host, tr("BusAbsDef")));
    absColumn->addWidget(_AbsVendorField);
    absColumn->addWidget(_AbsLibraryField);
    absColumn->addWidget(_AbsNameField);
    absColumn->addWidget(_AbsVersionField);
    _AbsPreviewLabel = new QLabel(host);
    _AbsPreviewLabel->setWordWrap(true);
    absColumn->addWidget(_AbsPreviewLabel);

    columns->addLayout(busColumn, 1);
    columns->addLayout(absColumn, 1);
    rootLayout->addLayout(columns);

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setMinimumHeight(36);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->clear();
    rootLayout->addWidget(_ErrorLabel);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->setContentsMargins(0, 12, 0, 16);
    buttonRow->setSpacing(8);
    buttonRow->addStretch(1);
    _CreateButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty() ? tr("Create") : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
        false);
    buttonRow->addWidget(_CreateButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    MetroLineEdit* const fields[] = {
        _BusVendorField, _BusLibraryField, _BusNameField, _BusVersionField,
        _AbsVendorField, _AbsLibraryField, _AbsNameField, _AbsVersionField
    };
    for (MetroLineEdit* field : fields)
    {
        connect(field->LineEdit(), &QLineEdit::textChanged, this, &MetroNewBusAbsDefDialog::slotUpdateVlnvPreview);
    }
    connect(_CreateButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    ApplyTabOrder();
    slotUpdateVlnvPreview();
}

void MetroNewBusAbsDefDialog::SetupMetroFields()
{
    QWidget* host = ContentHost();
    _BusVendorField = CreateMetroField(host, tr("Vendor"));
    _BusLibraryField = CreateMetroField(host, tr("Library"));
    _BusNameField = CreateMetroField(host, tr("Name"));
    _BusVersionField = CreateMetroField(host, tr("Version"));
    _AbsVendorField = CreateMetroField(host, tr("Vendor"));
    _AbsLibraryField = CreateMetroField(host, tr("Library"));
    _AbsNameField = CreateMetroField(host, tr("Name"));
    _AbsVersionField = CreateMetroField(host, tr("Version"));
    _AbsVersionField->LineEdit()->setText(QStringLiteral("1.0"));

    // Added: 18.10.2026 — Bus candidates are existing Bus VLNVs; AbsDef candidates are existing AbsDefs.
    FillCandidates(_BusVendorField, _BusLibraryField, _BusNameField, VLNV::BUSDEFINITION);
    FillCandidates(_AbsVendorField, _AbsLibraryField, _AbsNameField, VLNV::ABSTRACTIONDEFINITION);
}

//-----
// Function: MetroNewBusAbsDefDialog::FillCandidates()
// Date: 18.10.2026
// Vendor/Library/Name autocomplete from Project Library documents of documentType.
//-----
void MetroNewBusAbsDefDialog::FillCandidates(
    MetroLineEdit* vendorField,
    MetroLineEdit* libraryField,
    MetroLineEdit* nameField,
    VLNV::IPXactType documentType)
{
    QStringList vendorCandidates;
    QStringList libraryCandidates;
    QStringList nameCandidates;
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler != nullptr)
    {
        for (VLNV const& vlnv : handler->getAllVLNVs())
        {
            if (vlnv.getType() != documentType)
            {
                continue;
            }
            vendorCandidates.append(vlnv.getVendor());
            libraryCandidates.append(vlnv.getLibrary());
            nameCandidates.append(vlnv.getName());
        }
        vendorCandidates.removeDuplicates();
        libraryCandidates.removeDuplicates();
        nameCandidates.removeDuplicates();
        vendorCandidates.sort(Qt::CaseInsensitive);
        libraryCandidates.sort(Qt::CaseInsensitive);
        nameCandidates.sort(Qt::CaseInsensitive);
    }

    vendorField->EnableAutocomplete(true);
    libraryField->EnableAutocomplete(true);
    nameField->EnableAutocomplete(true);
    vendorField->SetSuggestionDatabase(vendorCandidates);
    libraryField->SetSuggestionDatabase(libraryCandidates);
    nameField->SetSuggestionDatabase(nameCandidates);
}

//-----
// Function: MetroNewBusAbsDefDialog::ApplyTabOrder()
// Date: 18.10.2026
// Bus VLNV fields, then BusAbsDef VLNV fields, then Create and Cancel.
//-----
void MetroNewBusAbsDefDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_BusVendorField->LineEdit(), _BusLibraryField->LineEdit());
    QWidget::setTabOrder(_BusLibraryField->LineEdit(), _BusNameField->LineEdit());
    QWidget::setTabOrder(_BusNameField->LineEdit(), _BusVersionField->LineEdit());
    QWidget::setTabOrder(_BusVersionField->LineEdit(), _AbsVendorField->LineEdit());
    QWidget::setTabOrder(_AbsVendorField->LineEdit(), _AbsLibraryField->LineEdit());
    QWidget::setTabOrder(_AbsLibraryField->LineEdit(), _AbsNameField->LineEdit());
    QWidget::setTabOrder(_AbsNameField->LineEdit(), _AbsVersionField->LineEdit());
    QWidget::setTabOrder(_AbsVersionField->LineEdit(), _CreateButton);
    QWidget::setTabOrder(_CreateButton, _CancelButton);
}

void MetroNewBusAbsDefDialog::CloseSuggestionPopups()
{
    CloseFieldPopup(_BusVendorField);
    CloseFieldPopup(_BusLibraryField);
    CloseFieldPopup(_BusNameField);
    CloseFieldPopup(_BusVersionField);
    CloseFieldPopup(_AbsVendorField);
    CloseFieldPopup(_AbsLibraryField);
    CloseFieldPopup(_AbsNameField);
    CloseFieldPopup(_AbsVersionField);
}

QString MetroNewBusAbsDefDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

QString MetroNewBusAbsDefDialog::PartOrDash(QString const& text)
{
    QString const trimmed = text.trimmed();
    return trimmed.isEmpty() ? QStringLiteral("—") : trimmed;
}

void MetroNewBusAbsDefDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

void MetroNewBusAbsDefDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

bool MetroNewBusAbsDefDialog::RequireField(MetroLineEdit* field, QString const& message)
{
    if (TrimString(field->LineEdit()->text()).isEmpty())
    {
        SetErrorMessage(message);
        field->LineEdit()->setFocus();
        return false;
    }
    return true;
}

//-----
// Function: MetroNewBusAbsDefDialog::BusExists()
// Date: 18.10.2026
// Match vendor/library/name/version only when the document type is BUSDEFINITION.
//-----
bool MetroNewBusAbsDefDialog::BusExists(VLNV const& busVlnv) const
{
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler == nullptr)
    {
        return false;
    }
    for (VLNV const& item : handler->getAllVLNVs())
    {
        if (item.getType() == VLNV::BUSDEFINITION && item == busVlnv)
        {
            return true;
        }
    }
    return false;
}

//-----
// Function: MetroNewBusAbsDefDialog::AbsDefExists()
// Date: 18.10.2026
// contains() matches the 4-tuple regardless of document type.
//-----
bool MetroNewBusAbsDefDialog::AbsDefExists(VLNV const& absVlnv) const
{
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler == nullptr)
    {
        return false;
    }
    return handler->contains(absVlnv);
}

//-----
// Function: MetroNewBusAbsDefDialog::slotUpdateVlnvPreview()
// Date: 18.10.2026
// Show vendor:library:name:version under each column.
//-----
void MetroNewBusAbsDefDialog::slotUpdateVlnvPreview()
{
    _BusPreviewLabel->setText(
        tr("VLNV: %1:%2:%3:%4")
            .arg(PartOrDash(_BusVendorField->LineEdit()->text()),
                 PartOrDash(_BusLibraryField->LineEdit()->text()),
                 PartOrDash(_BusNameField->LineEdit()->text()),
                 PartOrDash(_BusVersionField->LineEdit()->text())));
    _AbsPreviewLabel->setText(
        tr("VLNV: %1:%2:%3:%4")
            .arg(PartOrDash(_AbsVendorField->LineEdit()->text()),
                 PartOrDash(_AbsLibraryField->LineEdit()->text()),
                 PartOrDash(_AbsNameField->LineEdit()->text()),
                 PartOrDash(_AbsVersionField->LineEdit()->text())));
}

//-----
// Function: MetroNewBusAbsDefDialog::OnAffirmative()
// Date: 18.10.2026
// Keep the dialog open on inline errors. Emit the new BusAbsDef request on success.
//-----
void MetroNewBusAbsDefDialog::OnAffirmative()
{
    CloseSuggestionPopups();
    ClearErrorMessage();

    if (!RequireField(_BusVendorField, tr("Bus Vendor field must be filled")))
    {
        return;
    }
    if (!RequireField(_BusLibraryField, tr("Bus Library field must be filled")))
    {
        return;
    }
    if (!RequireField(_BusNameField, tr("Bus Name field must be filled")))
    {
        return;
    }
    if (!RequireField(_BusVersionField, tr("Bus Version field must be filled")))
    {
        return;
    }
    if (!RequireField(_AbsVendorField, tr("BusAbsDef Vendor field must be filled")))
    {
        return;
    }
    if (!RequireField(_AbsLibraryField, tr("BusAbsDef Library field must be filled")))
    {
        return;
    }
    if (!RequireField(_AbsNameField, tr("BusAbsDef Name field must be filled")))
    {
        return;
    }
    if (!RequireField(_AbsVersionField, tr("BusAbsDef Version field must be filled")))
    {
        return;
    }

    if (AL_AwmApi::ProjectLibraryHandler::getInstance() == nullptr)
    {
        SetErrorMessage(tr("Project Library handler is not available."));
        return;
    }

    VLNV busVlnv;
    busVlnv.setType(VLNV::BUSDEFINITION);
    busVlnv.setVendor(TrimString(_BusVendorField->LineEdit()->text()));
    busVlnv.setLibrary(TrimString(_BusLibraryField->LineEdit()->text()));
    busVlnv.setName(TrimString(_BusNameField->LineEdit()->text()));
    busVlnv.setVersion(TrimString(_BusVersionField->LineEdit()->text()));

    if (!BusExists(busVlnv))
    {
        SetErrorMessage(tr("The Project Library does not contain this Bus."));
        _BusVendorField->LineEdit()->setFocus();
        return;
    }

    VLNV absVlnv;
    absVlnv.setType(VLNV::ABSTRACTIONDEFINITION);
    absVlnv.setVendor(TrimString(_AbsVendorField->LineEdit()->text()));
    absVlnv.setLibrary(TrimString(_AbsLibraryField->LineEdit()->text()));
    absVlnv.setName(TrimString(_AbsNameField->LineEdit()->text()));
    absVlnv.setVersion(TrimString(_AbsVersionField->LineEdit()->text()));

    if (AbsDefExists(absVlnv))
    {
        SetErrorMessage(tr("The Project Library already contains this BusAbsDef VLNV."));
        _AbsVendorField->LineEdit()->setFocus();
        return;
    }

    emit AwmSignal2::GetInst()->signalProjectLibraryNewBusAbsDefAddRequest(busVlnv, absVlnv);
    emit signalFinished();
}

//-----
// Function: MetroNewBusAbsDefDialog::OnCancel()
// Date: 18.10.2026
// Close the card without creating an Abstraction Definition.
//-----
void MetroNewBusAbsDefDialog::OnCancel()
{
    CloseSuggestionPopups();
    emit signalFinished();
}

} // namespace AL_UI2
