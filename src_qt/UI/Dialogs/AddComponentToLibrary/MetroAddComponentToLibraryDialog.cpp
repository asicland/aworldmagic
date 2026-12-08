//-----------------------------------------------------------------------------
// File: MetroAddComponentToLibraryDialog.cpp
//-----------------------------------------------------------------------------
// Project: AWM
//
// Description:
// Metro card to pack a draft HW Design instance into a Project Library Component.
//-----------------------------------------------------------------------------

#include <UI/BuildOptions.h>
#include "MetroAddComponentToLibraryDialog.h"

#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Theme/Widgets/MetroComboBox.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <UI/Widgets/tagEditor/TagEditorContainer.h>

namespace AL_UI
{

namespace
{
    constexpr int kEditFieldHeight = 32;

    MetroLineEdit* CreateMetroField(QWidget* parent, QString const& watermark)
    {
        auto* field = new MetroLineEdit(parent);
        field->SetWatermark(watermark);
        field->SetFloatingWatermark(true);
        field->setMinimumHeight(kEditFieldHeight);
        return field;
    }

    MetroComboBox* CreateMetroCombo(QWidget* parent, QString const& watermark)
    {
        auto* combo = new MetroComboBox(parent);
        combo->SetWatermark(watermark);
        combo->SetFloatingWatermark(true);
        combo->SetClearButton(false);
        return combo;
    }
}

//-----
// Function: MetroAddComponentToLibraryDialog::MetroAddComponentToLibraryDialog()
// Date: 14.09.2026
// Changed: 14.09.2026 — Project Library only; drop Directory/Browse; VLNV matches New IP.
// Metro card with Kactus attributes and New IP-style VLNV fields.
//-----
MetroAddComponentToLibraryDialog::MetroAddComponentToLibraryDialog(
    AL_KactusAPI::LibraryInterface* library,
    VLNV const& suggestedVlnv,
    QWidget* parent,
    MetroDialogSettings const& settings)
    : MetroBaseDialog(parent, settings)
    , _Library(library)
    , _Accepted(false)
{
    SetTitle(tr("Add Component to Library"));
    SetTitleWordWrap(false);
    SetupForm();
    ApplySuggestedVlnv(suggestedVlnv);
    setMinimumWidth(640);
}

//-----
// Function: MetroAddComponentToLibraryDialog::Exec()
// Date: 14.09.2026
// Host in MetroWidgetDialog; copy Result before deleteLater (ExecCard is void).
//-----
bool MetroAddComponentToLibraryDialog::Exec(QWidget* owner,
    AL_KactusAPI::LibraryInterface* library,
    VLNV const& suggestedVlnv,
    Result* outResult)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("OK");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroAddComponentToLibraryDialog(library, suggestedVlnv, nullptr, settings);
    auto* window = new MetroWidgetDialog(owner);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    QTimer::singleShot(0, window, [window]() {
        if (window)
        {
            window->CenterOnOwner();
        }
    });
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted && outResult != nullptr)
    {
        *outResult = dialog->AcceptedResult();
    }

    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroAddComponentToLibraryDialog::Accepted()
// Date: 14.09.2026
//-----
bool MetroAddComponentToLibraryDialog::Accepted() const
{
    return _Accepted;
}

//-----
// Function: MetroAddComponentToLibraryDialog::AcceptedResult()
// Date: 14.09.2026
//-----
MetroAddComponentToLibraryDialog::Result MetroAddComponentToLibraryDialog::AcceptedResult() const
{
    return _AcceptedResult;
}

void MetroAddComponentToLibraryDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_VendorField && _VendorField->LineEdit())
    {
        _VendorField->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroAddComponentToLibraryDialog::SetupForm()
// Date: 14.09.2026
// Changed: 14.09.2026 — Drop Directory/Browse; VLNV preview + reserved error like New IP.
// Hierarchy/Firmness/Tags, then New IP VLNV fields, preview, error, OK/Cancel.
//-----
void MetroAddComponentToLibraryDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(10);
    }

    auto* subtitle = new QLabel(tr("Create a new Component (VLNV) in the Project Library."), host);
    subtitle->setWordWrap(true);
    rootLayout->addWidget(subtitle);

    SetupMetroFields();

    rootLayout->addWidget(_ProductHierarchyCombo);
    rootLayout->addWidget(_FirmnessCombo);

    auto* tagsLabel = new QLabel(tr("Tags"), host);
    rootLayout->addWidget(tagsLabel);
    rootLayout->addWidget(_TagEditor);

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
    _ErrorLabel->setMinimumHeight(36);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->clear();
    rootLayout->addWidget(_ErrorLabel);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->setContentsMargins(0, 12, 0, 16);
    buttonRow->setSpacing(8);
    buttonRow->addStretch(1);
    _OkButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty() ? tr("OK") : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
        false);
    buttonRow->addWidget(_OkButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    connect(_VendorField->LineEdit(), &QLineEdit::textChanged,
        this, &MetroAddComponentToLibraryDialog::slotUpdateVlnvPreview);
    connect(_LibraryField->LineEdit(), &QLineEdit::textChanged,
        this, &MetroAddComponentToLibraryDialog::slotUpdateVlnvPreview);
    connect(_NameField->LineEdit(), &QLineEdit::textChanged,
        this, &MetroAddComponentToLibraryDialog::slotUpdateVlnvPreview);
    connect(_VersionField->LineEdit(), &QLineEdit::textChanged,
        this, &MetroAddComponentToLibraryDialog::slotUpdateVlnvPreview);
    connect(_OkButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    ApplyTabOrder();
    slotUpdateVlnvPreview();
}

//-----
// Function: MetroAddComponentToLibraryDialog::SetupMetroFields()
// Date: 14.09.2026
// Changed: 14.09.2026 — New IP VLNV fields; autocomplete from Project Library COMPONENT VLNVs.
// Hierarchy/Firmness combos, TagEditorContainer, Vendor/Library/Name/Version.
//-----
void MetroAddComponentToLibraryDialog::SetupMetroFields()
{
    QWidget* host = ContentHost();

    _ProductHierarchyCombo = CreateMetroCombo(host, tr("Product Hierarchy"));
    for (unsigned int i = 0; i < AL_IPXACTModels::KactusAttribute::KTS_PRODHIER_COUNT; ++i)
    {
        auto const value = static_cast<AL_IPXACTModels::KactusAttribute::ProductHierarchy>(i);
        _ProductHierarchyCombo->ComboBox()->addItem(
            AL_IPXACTModels::KactusAttribute::hierarchyToString(value));
    }
    _ProductHierarchyCombo->ComboBox()->setCurrentIndex(
        static_cast<int>(AL_IPXACTModels::KactusAttribute::FLAT));

    _FirmnessCombo = CreateMetroCombo(host, tr("Firmness"));
    for (unsigned int i = 0; i < AL_IPXACTModels::KactusAttribute::KTS_REUSE_LEVEL_COUNT; ++i)
    {
        auto const value = static_cast<AL_IPXACTModels::KactusAttribute::Firmness>(i);
        _FirmnessCombo->ComboBox()->addItem(
            AL_IPXACTModels::KactusAttribute::firmnessToString(value));
    }
    _FirmnessCombo->ComboBox()->setCurrentIndex(
        static_cast<int>(AL_IPXACTModels::KactusAttribute::MUTABLE));

    _TagEditor = new TagEditorContainer(host);

    _VendorField = CreateMetroField(host, tr("Vendor"));
    _LibraryField = CreateMetroField(host, tr("Library"));
    _NameField = CreateMetroField(host, tr("Name"));
    _VersionField = CreateMetroField(host, tr("Version"));
    _VersionField->LineEdit()->setText(QStringLiteral("1.0"));

    QStringList vendorCandidates;
    QStringList libraryCandidates;
    QStringList nameCandidates;
    if (_Library != nullptr)
    {
        for (VLNV const& vlnv : _Library->getAllVLNVs())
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
// Function: MetroAddComponentToLibraryDialog::ApplySuggestedVlnv()
// Date: 14.09.2026
// Changed: 14.09.2026 — Keep Version 1.0 when the draft suggestion has no version.
// Prefill after the form exists; Name is typically the draft instance name.
//-----
void MetroAddComponentToLibraryDialog::ApplySuggestedVlnv(VLNV const& suggestedVlnv)
{
    if (_VendorField && _VendorField->LineEdit())
    {
        _VendorField->LineEdit()->setText(suggestedVlnv.getVendor());
    }
    if (_LibraryField && _LibraryField->LineEdit())
    {
        _LibraryField->LineEdit()->setText(suggestedVlnv.getLibrary());
    }
    if (_NameField && _NameField->LineEdit())
    {
        _NameField->LineEdit()->setText(suggestedVlnv.getName());
    }
    if (_VersionField && _VersionField->LineEdit())
    {
        QString const version = TrimString(suggestedVlnv.getVersion());
        _VersionField->LineEdit()->setText(version.isEmpty() ? QStringLiteral("1.0") : version);
    }
}

//-----
// Function: MetroAddComponentToLibraryDialog::ApplyTabOrder()
// Date: 14.09.2026
// Changed: 14.09.2026 — Drop Directory/Browse from tab order (New IP VLNV chain).
// Hierarchy → Firmness → Vendor → Library → Name → Version → OK → Cancel.
//-----
void MetroAddComponentToLibraryDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_ProductHierarchyCombo, _FirmnessCombo);
    QWidget::setTabOrder(_FirmnessCombo, _VendorField->LineEdit());
    QWidget::setTabOrder(_VendorField->LineEdit(), _LibraryField->LineEdit());
    QWidget::setTabOrder(_LibraryField->LineEdit(), _NameField->LineEdit());
    QWidget::setTabOrder(_NameField->LineEdit(), _VersionField->LineEdit());
    QWidget::setTabOrder(_VersionField->LineEdit(), _OkButton);
    QWidget::setTabOrder(_OkButton, _CancelButton);
}

void MetroAddComponentToLibraryDialog::CloseSuggestionPopups()
{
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
}

QString MetroAddComponentToLibraryDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

QString MetroAddComponentToLibraryDialog::PartOrDash(QString const& text)
{
    QString const trimmed = text.trimmed();
    return trimmed.isEmpty() ? QStringLiteral("—") : trimmed;
}

VLNV MetroAddComponentToLibraryDialog::BuildVlnv() const
{
    VLNV vlnv;
    vlnv.setType(VLNV::COMPONENT);
    vlnv.setVendor(TrimString(_VendorField->LineEdit()->text()));
    vlnv.setLibrary(TrimString(_LibraryField->LineEdit()->text()));
    vlnv.setName(TrimString(_NameField->LineEdit()->text()));
    vlnv.setVersion(TrimString(_VersionField->LineEdit()->text()));
    return vlnv;
}

//-----
// Function: MetroAddComponentToLibraryDialog::DestExistsInProjectLibrary()
// Date: 14.09.2026
// Use getAllVLNVs() so uniqueness is the Project Library cache only (same as New IP).
//-----
bool MetroAddComponentToLibraryDialog::DestExistsInProjectLibrary(VLNV const& destVlnv) const
{
    if (_Library == nullptr)
    {
        return false;
    }
    return _Library->getAllVLNVs().contains(destVlnv);
}

//-----
// Function: MetroAddComponentToLibraryDialog::BuildProjectLibraryDirectory()
// Date: 14.09.2026
// V0/V1 root from Project_Default_awm()->library(); never G-Lib or designs/.
//-----
QString MetroAddComponentToLibraryDialog::BuildProjectLibraryDirectory(QString const& vendor,
    QString const& library, QString const& name, QString const& version) const
{
    AwmProperties* const props = AwmProperties::Inst();
    if (props == nullptr)
    {
        return QString();
    }
    QSharedPointer<AL_Comm::Props::Project::Default_awm const> const awm = props->Project_Default_awm();
    if (awm.isNull())
    {
        return QString();
    }
    QString const root = TrimString(awm->library());
    if (root.isEmpty())
    {
        return QString();
    }
    // Same join as MetroNewIPDialog Project target; V0/V1 live in library(). Added: 14.09.2026
    return root + QDir::separator() + vendor + QDir::separator()
        + library + QDir::separator() + name + QDir::separator() + version;
}

void MetroAddComponentToLibraryDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

void MetroAddComponentToLibraryDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

//-----
// Function: MetroAddComponentToLibraryDialog::slotUpdateVlnvPreview()
// Date: 14.09.2026
// Show vendor:library:name:version preview under the form (same as New IP).
//-----
void MetroAddComponentToLibraryDialog::slotUpdateVlnvPreview()
{
    _VlnvPreviewLabel->setText(
        tr("VLNV: %1:%2:%3:%4")
            .arg(PartOrDash(_VendorField->LineEdit()->text()),
                 PartOrDash(_LibraryField->LineEdit()->text()),
                 PartOrDash(_NameField->LineEdit()->text()),
                 PartOrDash(_VersionField->LineEdit()->text())));
}

//-----
// Function: MetroAddComponentToLibraryDialog::OnAffirmative()
// Date: 14.09.2026
// Changed: 14.09.2026 — Project Library path only; duplicate VLNV stays on the card.
// Validate VLNV; copy Result; keep the card open on error.
//-----
void MetroAddComponentToLibraryDialog::OnAffirmative()
{
    CloseSuggestionPopups();
    ClearErrorMessage();

    if (_ProductHierarchyCombo->ComboBox()->currentIndex() < 0)
    {
        SetErrorMessage(tr("Product Hierarchy must be selected."));
        _ProductHierarchyCombo->ComboBox()->setFocus();
        return;
    }
    if (_FirmnessCombo->ComboBox()->currentIndex() < 0)
    {
        SetErrorMessage(tr("Firmness must be selected."));
        _FirmnessCombo->ComboBox()->setFocus();
        return;
    }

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

    VLNV const vlnv = BuildVlnv();
    if (_Library == nullptr)
    {
        SetErrorMessage(tr("Library handler is not available."));
        return;
    }
    if (DestExistsInProjectLibrary(vlnv))
    {
        SetErrorMessage(tr("The Project Library already contains this VLNV."));
        _VendorField->LineEdit()->setFocus();
        return;
    }

    QString const directory = BuildProjectLibraryDirectory(vendor, library, name, version);
    if (directory.isEmpty())
    {
        SetErrorMessage(tr("Project Library path is not available."));
        return;
    }

    _AcceptedResult.ComponentVlnv = vlnv;
    _AcceptedResult.Directory = directory;
    _AcceptedResult.ProductHierarchy =
        static_cast<AL_IPXACTModels::KactusAttribute::ProductHierarchy>(
            _ProductHierarchyCombo->ComboBox()->currentIndex());
    _AcceptedResult.Firmness =
        static_cast<AL_IPXACTModels::KactusAttribute::Firmness>(
            _FirmnessCombo->ComboBox()->currentIndex());
    _AcceptedResult.Tags = _TagEditor->getTags();
    _Accepted = true;
    emit signalFinished();
}

//-----
// Function: MetroAddComponentToLibraryDialog::OnCancel()
// Date: 14.09.2026
//-----
void MetroAddComponentToLibraryDialog::OnCancel()
{
    CloseSuggestionPopups();
    _Accepted = false;
    emit signalFinished();
}

} // namespace AL_UI
