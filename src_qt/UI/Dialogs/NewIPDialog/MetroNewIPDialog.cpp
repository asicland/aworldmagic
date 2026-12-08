#include <UI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroNewIPDialog.h"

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
}

//-----
// Function: MetroNewIPDialog::MetroNewIPDialog()
// Date: 31.08.2026
// Changed: 31.08.2026 — Store ELibraryTarget for suggestion DB and create routing.
// Changed: 09.09.2026 — Min width 640 so ExecCard CenterOnOwner adjustSize does not
// shrink the single-column VLNV form to a narrow strip (same floor as MetroChangeVLNVDialog).
// Metro card with Vendor/Library/Name/Version and live VLNV preview.
//-----
MetroNewIPDialog::MetroNewIPDialog(QWidget* parent,
    MetroDialogSettings const& settings,
    ELibraryTarget target)
    : MetroBaseDialog(parent, settings)
    , _LibraryTarget(target)
    , _VendorField(nullptr)
    , _LibraryField(nullptr)
    , _NameField(nullptr)
    , _VersionField(nullptr)
    , _VlnvPreviewLabel(nullptr)
    , _ErrorLabel(nullptr)
    , _CreateButton(nullptr)
    , _CancelButton(nullptr)
{
    SetTitle(tr("New IP"));
    SetupForm();
    // Changed: 09.09.2026 — Match MetroWidgetDialog SetDialog width floor / Change VLNV.
    setMinimumWidth(640);
}

//-----
// Function: MetroNewIPDialog::Exec()
// Date: 31.08.2026
// Changed: 31.08.2026 — Default Theme fill; Accent is the MetroWidgetDialog frame only.
// Changed: 31.08.2026 — (owner, target); dialog loads Vendor/Library/Name from handler.
// MetroWidgetDialog QDialog, no DIM (same as MetroNewProjectDialog).
//-----
void MetroNewIPDialog::Exec(QWidget* owner, ELibraryTarget target)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Create");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroNewIPDialog(nullptr, settings, target);
    MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroNewIPDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_VendorField && _VendorField->LineEdit())
    {
        _VendorField->LineEdit()->setFocus();
    }
}

void MetroNewIPDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(10);
    }

    QString const subtitleText = (_LibraryTarget == ELibraryTarget::Project)
        ? tr("Create a new Component (VLNV) in the Project Library.")
        : tr("Create a new Component (VLNV) in the Global Library.");
    auto* subtitle = new QLabel(subtitleText, host);
    subtitle->setWordWrap(true);
    rootLayout->addWidget(subtitle);

    SetupMetroFields();

    rootLayout->addWidget(_VendorField);
    rootLayout->addWidget(_LibraryField);
    rootLayout->addWidget(_NameField);
    rootLayout->addWidget(_VersionField);

    _VlnvPreviewLabel = new QLabel(host);
    _VlnvPreviewLabel->setWordWrap(true);
    rootLayout->addWidget(_VlnvPreviewLabel);

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    // Changed: 09.09.2026 — Reserve height always (no hide) so Create validation does not shrink the card.
    _ErrorLabel->setMinimumHeight(36);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->clear();
    rootLayout->addWidget(_ErrorLabel);

    // Changed: 09.09.2026 — Bottom (and top) inset under Create/Cancel like MetroNewProjectDialog.
    // Changed: 10.09.2026 — Create uses normal dialog role (same as Cancel), not dialogAccent.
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
    // Changed: 10.09.2026 — No setDefault; Enter must not activate Create (Space when focused).
    buttonRow->addWidget(_CreateButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    connect(_VendorField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewIPDialog::slotUpdateVlnvPreview);
    connect(_LibraryField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewIPDialog::slotUpdateVlnvPreview);
    connect(_NameField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewIPDialog::slotUpdateVlnvPreview);
    connect(_VersionField->LineEdit(), &QLineEdit::textChanged, this, &MetroNewIPDialog::slotUpdateVlnvPreview);
    connect(_CreateButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    ApplyTabOrder();
    slotUpdateVlnvPreview();
}

void MetroNewIPDialog::SetupMetroFields()
{
    QWidget* host = ContentHost();
    _VendorField = CreateMetroField(host, tr("Vendor"));
    _LibraryField = CreateMetroField(host, tr("Library"));
    _NameField = CreateMetroField(host, tr("Name"));
    _VersionField = CreateMetroField(host, tr("Version"));
    _VersionField->LineEdit()->setText(QStringLiteral("1.0"));

    // Unique Vendor/Library/Name of COMPONENT VLNVs from the target handler. Added: 31.08.2026
    QStringList vendorCandidates;
    QStringList libraryCandidates;
    QStringList nameCandidates;
    AL_KactusAPI::LibraryInterface* handler = SourceHandler();
    if (handler != nullptr)
    {
        for (VLNV const& vlnv : handler->getAllVLNVs())
        {
            if (vlnv.getType() != VLNV::COMPONENT)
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

    _VendorField->EnableAutocomplete(true);
    _LibraryField->EnableAutocomplete(true);
    _NameField->EnableAutocomplete(true);
    _VendorField->SetSuggestionDatabase(vendorCandidates);
    _LibraryField->SetSuggestionDatabase(libraryCandidates);
    _NameField->SetSuggestionDatabase(nameCandidates);
}

//-----
// Function: MetroNewIPDialog::SourceHandler()
// Date: 31.08.2026
// ProjectLibraryHandler or GlobalLibraryHandler singleton for _LibraryTarget.
//-----
AL_KactusAPI::LibraryInterface* MetroNewIPDialog::SourceHandler() const
{
    if (_LibraryTarget == ELibraryTarget::Project)
    {
        return AL_AwmApi::ProjectLibraryHandler::getInstance();
    }
    return AL_KactusAPI::GlobalLibraryHandler::getInstance();
}

//-----
// Function: MetroNewIPDialog::DestExistsInSource()
// Date: 31.08.2026
// Use getAllVLNVs() so uniqueness is the target library cache only.
//-----
bool MetroNewIPDialog::DestExistsInSource(VLNV const& destVlnv) const
{
    AL_KactusAPI::LibraryInterface* handler = SourceHandler();
    if (handler == nullptr)
    {
        return false;
    }
    return handler->getAllVLNVs().contains(destVlnv);
}

//-----
// Function: MetroNewIPDialog::DestAlreadyExistsMessage()
// Date: 31.08.2026
// Target-specific inline error when dest VLNV is already in that library.
//-----
QString MetroNewIPDialog::DestAlreadyExistsMessage() const
{
    if (_LibraryTarget == ELibraryTarget::Project)
    {
        return tr("The Project Library already contains this VLNV.");
    }
    return tr("The Global Library already contains this VLNV.");
}

//-----
// Function: MetroNewIPDialog::ApplyTabOrder()
// Date: 31.08.2026
// Vendor → Library → Name → Version → Create → Cancel.
//-----
void MetroNewIPDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_VendorField->LineEdit(), _LibraryField->LineEdit());
    QWidget::setTabOrder(_LibraryField->LineEdit(), _NameField->LineEdit());
    QWidget::setTabOrder(_NameField->LineEdit(), _VersionField->LineEdit());
    QWidget::setTabOrder(_VersionField->LineEdit(), _CreateButton);
    QWidget::setTabOrder(_CreateButton, _CancelButton);
}

QString MetroNewIPDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

QString MetroNewIPDialog::PartOrDash(QString const& text)
{
    QString const trimmed = text.trimmed();
    return trimmed.isEmpty() ? QStringLiteral("—") : trimmed;
}

void MetroNewIPDialog::SetErrorMessage(QString const& message)
{
    // Changed: 09.09.2026 — Text only; keep label visible so the reserved slot does not collapse.
    _ErrorLabel->setText(message);
}

void MetroNewIPDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

//-----
// Function: MetroNewIPDialog::slotUpdateVlnvPreview()
// Date: 31.08.2026
// Show vendor:library:name:version preview under the form.
//-----
void MetroNewIPDialog::slotUpdateVlnvPreview()
{
    _VlnvPreviewLabel->setText(
        tr("VLNV: %1:%2:%3:%4")
            .arg(PartOrDash(_VendorField->LineEdit()->text()),
                 PartOrDash(_LibraryField->LineEdit()->text()),
                 PartOrDash(_NameField->LineEdit()->text()),
                 PartOrDash(_VersionField->LineEdit()->text())));
}

//-----
// Function: MetroNewIPDialog::OnAffirmative()
// Date: 31.08.2026
// Changed: 31.08.2026 — Reject dest already in source getAllVLNVs(); keep dialog open.
// Changed: 31.08.2026 — Route directory and create signal by ELibraryTarget.
// Changed: 10.09.2026 — Close MetroLineEdit suggestion ToolTips before create/close.
// Changed: 14.09.2026 — Global dest uses getDir_GlobalLibrary_Default (G-Lib scan root).
// Validate VLNV fields, emit New Component request, then close.
//-----
void MetroNewIPDialog::OnAffirmative()
{
    // Changed: 10.09.2026 — Close autocomplete ToolTips before create/close (Enter race).
    if (_VendorField)
    {
        _VendorField->CloseSuggestionPopup();
    }
    if (_LibraryField)
    {
        _LibraryField->CloseSuggestionPopup();
    }
    if (_NameField)
    {
        _NameField->CloseSuggestionPopup();
    }
    if (_VersionField)
    {
        _VersionField->CloseSuggestionPopup();
    }

    ClearErrorMessage();

    QString const vendor = TrimString(_VendorField->LineEdit()->text());
    QString const library = TrimString(_LibraryField->LineEdit()->text());
    QString const name = TrimString(_NameField->LineEdit()->text());
    QString const version = TrimString(_VersionField->LineEdit()->text());

    if (vendor.isEmpty())
    {
        SetErrorMessage(tr("Vendor field must be filled"));
        _VendorField->LineEdit()->setFocus();
        return;
    }
    if (library.isEmpty())
    {
        SetErrorMessage(tr("Library field must be filled"));
        _LibraryField->LineEdit()->setFocus();
        return;
    }
    if (name.isEmpty())
    {
        SetErrorMessage(tr("Name field must be filled"));
        _NameField->LineEdit()->setFocus();
        return;
    }
    if (version.isEmpty())
    {
        SetErrorMessage(tr("Version field must be filled"));
        _VersionField->LineEdit()->setFocus();
        return;
    }

    VLNV vlnv;
    vlnv.setType(VLNV::COMPONENT);
    vlnv.setVendor(vendor);
    vlnv.setLibrary(library);
    vlnv.setName(name);
    vlnv.setVersion(version);

    if (SourceHandler() == nullptr)
    {
        SetErrorMessage(tr("Library handler is not available."));
        return;
    }

    if (DestExistsInSource(vlnv))
    {
        SetErrorMessage(DestAlreadyExistsMessage());
        _VendorField->LineEdit()->setFocus();
        return;
    }

    QString path;
    if (_LibraryTarget == ELibraryTarget::Project)
    {
        path = AwmProperties::Inst()->Project_Default_awm()->library();
    }
    else
    {
        // Changed: 14.09.2026 — Write under QSettings G-Lib DefaultLocation (same scan root as New Bus).
        path = AwmProperties::Inst()->getDir_GlobalLibrary_Default();
    }
    QString const directory = path + QDir::separator() + vendor + QDir::separator()
        + library + QDir::separator() + name + QDir::separator() + version;

    AL_IPXACTModels::KactusAttribute::ProductHierarchy const prodHier =
        AL_IPXACTModels::KactusAttribute::ProductHierarchy::FLAT;
    AL_IPXACTModels::KactusAttribute::Firmness const firmness =
        AL_IPXACTModels::KactusAttribute::Firmness::MUTABLE;
    QVector<AL_IPXACTModels::TagData> tags;

    if (_LibraryTarget == ELibraryTarget::Project)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryNewComponentAddRequest(
            prodHier, firmness, tags, vlnv, directory);
    }
    else
    {
        emit AwmSignal2::GetInst()->signalGlobalLibraryNewComponentAddRequest(
            prodHier, firmness, tags, vlnv, directory);
    }

    emit signalFinished();
}

//-----
// Function: MetroNewIPDialog::OnCancel()
// Date: 31.08.2026
// Close the QDialog without creating a component.
//-----
void MetroNewIPDialog::OnCancel()
{
    // Changed: 10.09.2026 — Close autocomplete ToolTips before dialog teardown.
    if (_VendorField)
    {
        _VendorField->CloseSuggestionPopup();
    }
    if (_LibraryField)
    {
        _LibraryField->CloseSuggestionPopup();
    }
    if (_NameField)
    {
        _NameField->CloseSuggestionPopup();
    }
    if (_VersionField)
    {
        _VersionField->CloseSuggestionPopup();
    }
    emit signalFinished();
}

} // namespace AL_UI
