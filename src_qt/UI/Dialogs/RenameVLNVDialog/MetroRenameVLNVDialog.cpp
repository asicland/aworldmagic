#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Validation/Library/Rename.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroRenameVLNVDialog.h"

namespace AL_UI2
{

namespace
{
    MetroLineEdit* CreateMetroField(QWidget* parent, QString const& watermark)
    {
        auto* field = new MetroLineEdit(parent);
        field->SetWatermark(watermark);
        field->SetFloatingWatermark(true);
        field->setMinimumHeight(40);
        field->setMinimumWidth(360);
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

    void SetClickFocusOnly(MetroLineEdit* field)
    {
        field->setFocusPolicy(Qt::ClickFocus);
        if (field->LineEdit() != nullptr)
        {
            field->LineEdit()->setFocusPolicy(Qt::ClickFocus);
        }
    }
}

//-----
// Function: MetroRenameVLNVDialog::MetroRenameVLNVDialog()
// Date: 05.11.2026
// Wide two-column rename card. Title follows the IP-XACT type.
//-----
MetroRenameVLNVDialog::MetroRenameVLNVDialog(QWidget* parent,
    MetroDialogSettings const& settings,
    VLNV const& currentVlnv,
    EVlnvTreeSource source)
    : MetroBaseDialog(parent, settings)
    , _CurrentVlnv(currentVlnv)
    , _Source(source)
    , _CurrentVendor(nullptr)
    , _CurrentLibrary(nullptr)
    , _CurrentName(nullptr)
    , _CurrentVersion(nullptr)
    , _NewVendor(nullptr)
    , _NewLibrary(nullptr)
    , _NewName(nullptr)
    , _NewVersion(nullptr)
    , _UpdateProjectDesignCheck(nullptr)
    , _UpdateProjectLibraryDesignCheck(nullptr)
    , _ErrorLabel(nullptr)
    , _RenameButton(nullptr)
    , _CancelButton(nullptr)
{
    SetTitle(TitleForDocument());
    SetupForm();
}

//-----
// Function: MetroRenameVLNVDialog::Exec()
// Date: 05.11.2026
// Theme card, no dim. Rename and Cancel are not default buttons.
//-----
void MetroRenameVLNVDialog::Exec(QWidget* owner,
    VLNV const& currentVlnv,
    EVlnvTreeSource source)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Rename");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroRenameVLNVDialog(nullptr, settings, currentVlnv, source);
    MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroRenameVLNVDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_NewVendor != nullptr && _NewVendor->LineEdit() != nullptr)
    {
        _NewVendor->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroRenameVLNVDialog::eventFilter()
// Date: 05.11.2026
// Cancel Tab wraps to New Vendor. New Vendor Shift+Tab wraps to Cancel.
//-----
bool MetroRenameVLNVDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::KeyPress
        && _CancelButton != nullptr
        && _NewVendor != nullptr
        && _NewVendor->LineEdit() != nullptr)
    {
        auto* const keyEvent = static_cast<QKeyEvent*>(event);
        QWidget* const vendorEdit = _NewVendor->LineEdit();
        bool const shiftTab = (keyEvent->modifiers() & Qt::ShiftModifier) != 0
            || keyEvent->key() == Qt::Key_Backtab;

        if (watched == _CancelButton
            && keyEvent->key() == Qt::Key_Tab
            && !shiftTab)
        {
            vendorEdit->setFocus(Qt::TabFocusReason);
            return true;
        }
        if (watched == vendorEdit && shiftTab)
        {
            _CancelButton->setFocus(Qt::BacktabFocusReason);
            return true;
        }
    }

    return MetroBaseDialog::eventFilter(watched, event);
}

QString MetroRenameVLNVDialog::TitleForDocument() const
{
    if (_CurrentVlnv.getType() == VLNV::COMPONENT)
    {
        return tr("Rename Component in Project Library");
    }
    if (_CurrentVlnv.getType() == VLNV::BUSDEFINITION)
    {
        return tr("Rename Bus Definition in Project Library");
    }
    if (_CurrentVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
    {
        return tr("Rename Abstraction Definition in Project Library");
    }
    return tr("Rename VLNV in Project Library");
}

bool MetroRenameVLNVDialog::SupportedDocument() const
{
    if (_Source != EVlnvTreeSource::ProjectLibrary)
    {
        return false;
    }
    VLNV::IPXactType const type = _CurrentVlnv.getType();
    return type == VLNV::COMPONENT
        || type == VLNV::BUSDEFINITION
        || type == VLNV::ABSTRACTIONDEFINITION;
}

//-----
// Function: MetroRenameVLNVDialog::SetupForm()
// Date: 05.11.2026
// Current VLNV is read-only. New VLNV is editable. Checkboxes sit above the error line.
//-----
void MetroRenameVLNVDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (rootLayout == nullptr)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(16);
    }

    _CurrentVendor = CreateMetroField(host, tr("Vendor"));
    _CurrentLibrary = CreateMetroField(host, tr("Library"));
    _CurrentName = CreateMetroField(host, tr("Name"));
    _CurrentVersion = CreateMetroField(host, tr("Version"));
    _NewVendor = CreateMetroField(host, tr("Vendor"));
    _NewLibrary = CreateMetroField(host, tr("Library"));
    _NewName = CreateMetroField(host, tr("Name"));
    _NewVersion = CreateMetroField(host, tr("Version"));

    _CurrentVendor->LineEdit()->setText(_CurrentVlnv.getVendor());
    _CurrentLibrary->LineEdit()->setText(_CurrentVlnv.getLibrary());
    _CurrentName->LineEdit()->setText(_CurrentVlnv.getName());
    _CurrentVersion->LineEdit()->setText(_CurrentVlnv.getVersion());
    _NewVendor->LineEdit()->setText(_CurrentVlnv.getVendor());
    _NewLibrary->LineEdit()->setText(_CurrentVlnv.getLibrary());
    _NewName->LineEdit()->setText(_CurrentVlnv.getName());
    _NewVersion->LineEdit()->setText(_CurrentVlnv.getVersion());
    SetReadOnlyColumn();
    FillDestSuggestions();

    auto* columns = new QHBoxLayout;
    columns->setSpacing(32);

    auto* currentColumn = new QVBoxLayout;
    currentColumn->setSpacing(14);
    currentColumn->addWidget(CreateColumnHeader(host, tr("Current VLNV")));
    currentColumn->addWidget(_CurrentVendor);
    currentColumn->addWidget(_CurrentLibrary);
    currentColumn->addWidget(_CurrentName);
    currentColumn->addWidget(_CurrentVersion);

    auto* newColumn = new QVBoxLayout;
    newColumn->setSpacing(14);
    newColumn->addWidget(CreateColumnHeader(host, tr("New VLNV")));
    newColumn->addWidget(_NewVendor);
    newColumn->addWidget(_NewLibrary);
    newColumn->addWidget(_NewName);
    newColumn->addWidget(_NewVersion);

    columns->addLayout(currentColumn, 1);
    columns->addLayout(newColumn, 1);
    rootLayout->addLayout(columns);

    if (SupportedDocument() && _CurrentVlnv.getType() == VLNV::COMPONENT)
    {
        _UpdateProjectDesignCheck = new QCheckBox(
            tr("Also update all Designs in Project Design that use this Component"), host);
        _UpdateProjectDesignCheck->setChecked(true);
        rootLayout->addWidget(_UpdateProjectDesignCheck);
    }
    else if (SupportedDocument() && _CurrentVlnv.getType() == VLNV::BUSDEFINITION)
    {
        _UpdateProjectDesignCheck = new QCheckBox(
            tr("Also update all Designs in Project Design that use this Bus"), host);
        _UpdateProjectLibraryDesignCheck = new QCheckBox(
            tr("Also update all Designs in Project Library that use this Bus"), host);
        _UpdateProjectDesignCheck->setChecked(true);
        _UpdateProjectLibraryDesignCheck->setChecked(true);
        rootLayout->addWidget(_UpdateProjectDesignCheck);
        rootLayout->addWidget(_UpdateProjectLibraryDesignCheck);
    }
    else if (SupportedDocument() && _CurrentVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
    {
        _UpdateProjectDesignCheck = new QCheckBox(
            tr("Also update all Designs in Project Design that use this Abstraction Definition"), host);
        _UpdateProjectLibraryDesignCheck = new QCheckBox(
            tr("Also update all Designs in Project Library that use this Abstraction Definition"), host);
        _UpdateProjectDesignCheck->setChecked(true);
        _UpdateProjectLibraryDesignCheck->setChecked(true);
        rootLayout->addWidget(_UpdateProjectDesignCheck);
        rootLayout->addWidget(_UpdateProjectLibraryDesignCheck);
    }

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->setMinimumHeight(24);
    rootLayout->addWidget(_ErrorLabel);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->setContentsMargins(0, 8, 0, 0);
    buttonRow->addStretch(1);
    _RenameButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty() ? tr("Rename") : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
        false);
    buttonRow->addWidget(_RenameButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    connect(_NewVendor->LineEdit(), &QLineEdit::textChanged, this, &MetroRenameVLNVDialog::slotClearError);
    connect(_NewLibrary->LineEdit(), &QLineEdit::textChanged, this, &MetroRenameVLNVDialog::slotClearError);
    connect(_NewName->LineEdit(), &QLineEdit::textChanged, this, &MetroRenameVLNVDialog::slotClearError);
    connect(_NewVersion->LineEdit(), &QLineEdit::textChanged, this, &MetroRenameVLNVDialog::slotClearError);
    connect(_RenameButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    _CancelButton->installEventFilter(this);
    _NewVendor->LineEdit()->installEventFilter(this);
    ApplyTabOrder();
    ApplyWideDialogLayout();

    if (!SupportedDocument())
    {
        SetErrorMessage(AL_Comm::Validation::Library::Rename::Message(
            AL_Comm::Validation::Library::RenameError::UnsupportedType));
    }
}

//-----
// Function: MetroRenameVLNVDialog::ApplyWideDialogLayout()
// Date: 05.11.2026
// Keep the title on one line and give the two 360px columns room.
//-----
void MetroRenameVLNVDialog::ApplyWideDialogLayout()
{
    if (TitleLabel() != nullptr)
    {
        TitleLabel()->setWordWrap(false);
    }
    QWidget* contentHost = ContentHost();
    if (contentHost == nullptr)
    {
        return;
    }
    contentHost->setMinimumWidth(800);
    if (auto* hostLayout = qobject_cast<QVBoxLayout*>(contentHost->layout()))
    {
        hostLayout->setContentsMargins(0, 8, 0, 8);
        hostLayout->setSpacing(16);
    }
    if (QWidget* center = contentHost->parentWidget())
    {
        if (auto* centerLayout = qobject_cast<QVBoxLayout*>(center->layout()))
        {
            centerLayout->setContentsMargins(28, 12, 28, 20);
            centerLayout->setSpacing(16);
        }
    }
}

//-----
// Function: MetroRenameVLNVDialog::ApplyTabOrder()
// Date: 05.11.2026
// New column, then visible checkboxes, then Rename and Cancel. Current column stays out of Tab.
//-----
void MetroRenameVLNVDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_NewVendor, _NewLibrary);
    QWidget::setTabOrder(_NewLibrary, _NewName);
    QWidget::setTabOrder(_NewName, _NewVersion);
    QWidget* previous = _NewVersion;
    if (_UpdateProjectDesignCheck != nullptr)
    {
        QWidget::setTabOrder(previous, _UpdateProjectDesignCheck);
        previous = _UpdateProjectDesignCheck;
    }
    if (_UpdateProjectLibraryDesignCheck != nullptr)
    {
        QWidget::setTabOrder(previous, _UpdateProjectLibraryDesignCheck);
        previous = _UpdateProjectLibraryDesignCheck;
    }
    QWidget::setTabOrder(previous, _RenameButton);
    QWidget::setTabOrder(_RenameButton, _CancelButton);
}

//-----
// Function: MetroRenameVLNVDialog::FillDestSuggestions()
// Date: 05.11.2026
// Vendor, Library, and Name suggestions come from the same IP-XACT type in the Project Library.
//-----
void MetroRenameVLNVDialog::FillDestSuggestions()
{
    QStringList vendorCandidates;
    QStringList libraryCandidates;
    QStringList nameCandidates;
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler != nullptr)
    {
        VLNV::IPXactType const docType = _CurrentVlnv.getType();
        for (VLNV const& vlnv : handler->getAllVLNVs())
        {
            if (vlnv.getType() != docType)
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

    _NewVendor->EnableAutocomplete(true);
    _NewLibrary->EnableAutocomplete(true);
    _NewName->EnableAutocomplete(true);
    _NewVendor->SetSuggestionDatabase(vendorCandidates);
    _NewLibrary->SetSuggestionDatabase(libraryCandidates);
    _NewName->SetSuggestionDatabase(nameCandidates);
}

//-----
// Function: MetroRenameVLNVDialog::SetReadOnlyColumn()
// Date: 05.11.2026
// Current VLNV uses Metro read-only styling and is outside the Tab chain.
//-----
void MetroRenameVLNVDialog::SetReadOnlyColumn()
{
    MetroLineEdit* const fields[] = { _CurrentVendor, _CurrentLibrary, _CurrentName, _CurrentVersion };
    for (MetroLineEdit* field : fields)
    {
        field->SetReadOnly(true);
        SetClickFocusOnly(field);
    }
}

void MetroRenameVLNVDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

void MetroRenameVLNVDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

void MetroRenameVLNVDialog::slotClearError()
{
    ClearErrorMessage();
}

void MetroRenameVLNVDialog::FocusForError(AL_Comm::Validation::Library::RenameError error)
{
    MetroLineEdit* field = _NewVendor;
    if (error == AL_Comm::Validation::Library::RenameError::LibraryEmpty)
    {
        field = _NewLibrary;
    }
    else if (error == AL_Comm::Validation::Library::RenameError::NameEmpty)
    {
        field = _NewName;
    }
    else if (error == AL_Comm::Validation::Library::RenameError::VersionEmpty)
    {
        field = _NewVersion;
    }
    if (field != nullptr && field->LineEdit() != nullptr)
    {
        field->LineEdit()->setFocus();
    }
}

QString MetroRenameVLNVDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

//-----
// Function: MetroRenameVLNVDialog::OnAffirmative()
// Date: 05.11.2026
// Validate, then emit the signal that matches the document type. The dialog stays open on error.
//-----
void MetroRenameVLNVDialog::OnAffirmative()
{
    ClearErrorMessage();
    if (!SupportedDocument())
    {
        SetErrorMessage(AL_Comm::Validation::Library::Rename::Message(
            AL_Comm::Validation::Library::RenameError::UnsupportedType));
        return;
    }

    QString const vendor = TrimString(_NewVendor->LineEdit()->text());
    QString const library = TrimString(_NewLibrary->LineEdit()->text());
    QString const name = TrimString(_NewName->LineEdit()->text());
    QString const version = TrimString(_NewVersion->LineEdit()->text());
    AL_Comm::Validation::Library::RenameLibraryFacts facts;
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler != nullptr)
    {
        facts.HasHandler = true;
        facts.ContainsSource = handler->contains(_CurrentVlnv);
        facts.ContainsDest = handler->contains(
            AL_Comm::Validation::Library::Rename::BuildDest(_CurrentVlnv, vendor, library, name, version));
    }
    AL_Comm::Validation::Library::RenameError const error =
        AL_Comm::Validation::Library::Rename::ValidateTyped(_CurrentVlnv, vendor, library, name, version, facts);
    if (error != AL_Comm::Validation::Library::RenameError::None)
    {
        SetErrorMessage(AL_Comm::Validation::Library::Rename::Message(error));
        FocusForError(error);
        return;
    }

    VLNV const dest = AL_Comm::Validation::Library::Rename::BuildDest(
        _CurrentVlnv, vendor, library, name, version);
    bool const updateProjectDesign = _UpdateProjectDesignCheck == nullptr || _UpdateProjectDesignCheck->isChecked();
    bool const updateProjectLibraryDesign = _UpdateProjectLibraryDesignCheck == nullptr
        || _UpdateProjectLibraryDesignCheck->isChecked();

    if (_CurrentVlnv.getType() == VLNV::COMPONENT)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryRequestRenameComponentVLNV(
            _CurrentVlnv, dest, updateProjectDesign);
    }
    else if (_CurrentVlnv.getType() == VLNV::BUSDEFINITION)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryRequestRenameBusDefinitionVLNV(
            _CurrentVlnv, dest, updateProjectDesign, updateProjectLibraryDesign);
    }
    else if (_CurrentVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryRequestRenameAbstractionDefinitionVLNV(
            _CurrentVlnv, dest, updateProjectDesign, updateProjectLibraryDesign);
    }
    else
    {
        SetErrorMessage(AL_Comm::Validation::Library::Rename::Message(
            AL_Comm::Validation::Library::RenameError::UnsupportedType));
        return;
    }

    emit signalFinished();
}

//-----
// Function: MetroRenameVLNVDialog::OnCancel()
// Date: 05.11.2026
// Close without emitting a rename request.
//-----
void MetroRenameVLNVDialog::OnCancel()
{
    emit signalFinished();
}

}
