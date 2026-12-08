#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Comm/Validation/Library/Copy.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroCopyLibraryDialog.h"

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
// Function: MetroCopyLibraryDialog::MetroCopyLibraryDialog()
// Date: 26.10.2026
// Changed: 05.11.2026 — Wide two-column card. Title follows the IP-XACT type.
//-----
MetroCopyLibraryDialog::MetroCopyLibraryDialog(QWidget* parent,
    MetroDialogSettings const& settings,
    VLNV const& srcVlnv)
    : MetroBaseDialog(parent, settings)
    , _SrcVlnv(srcVlnv)
    , _OriginalVendor(nullptr)
    , _OriginalLibrary(nullptr)
    , _OriginalName(nullptr)
    , _OriginalVersion(nullptr)
    , _NewVendor(nullptr)
    , _NewLibrary(nullptr)
    , _NewName(nullptr)
    , _NewVersion(nullptr)
    , _ErrorLabel(nullptr)
    , _CopyButton(nullptr)
    , _CancelButton(nullptr)
{
    SetTitle(TitleForDocument());
    SetupForm();
}

//-----
// Function: MetroCopyLibraryDialog::Exec()
// Date: 26.10.2026
// Changed: 05.11.2026 — Theme card, no dim. Copy and Cancel are not default buttons.
//-----
void MetroCopyLibraryDialog::Exec(QWidget* owner, VLNV const& srcVlnv)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Copy");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroCopyLibraryDialog(nullptr, settings, srcVlnv);
    MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroCopyLibraryDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_NewVendor != nullptr && _NewVendor->LineEdit() != nullptr)
    {
        _NewVendor->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroCopyLibraryDialog::eventFilter()
// Changed: 05.11.2026 — Wrap only Tab and Backtab so Shift+letter still types in New Vendor.
// Date: 05.11.2026
// Cancel Tab wraps to New Vendor. New Vendor Shift+Tab wraps to Cancel.
//-----
bool MetroCopyLibraryDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::KeyPress
        && _CancelButton != nullptr
        && _NewVendor != nullptr
        && _NewVendor->LineEdit() != nullptr)
    {
        auto* const keyEvent = static_cast<QKeyEvent*>(event);
        QWidget* const vendorEdit = _NewVendor->LineEdit();
        // Changed: 05.11.2026 — Only Tab and Backtab wrap. Shift+letter must still type.
        bool const tab = keyEvent->key() == Qt::Key_Tab;
        bool const backtab = keyEvent->key() == Qt::Key_Backtab
            || (tab && (keyEvent->modifiers() & Qt::ShiftModifier) != 0);

        if (watched == _CancelButton && tab && !backtab)
        {
            vendorEdit->setFocus(Qt::TabFocusReason);
            return true;
        }
        if (watched == vendorEdit && backtab)
        {
            _CancelButton->setFocus(Qt::BacktabFocusReason);
            return true;
        }
    }

    return MetroBaseDialog::eventFilter(watched, event);
}

QString MetroCopyLibraryDialog::TitleForDocument() const
{
    if (_SrcVlnv.getType() == VLNV::COMPONENT)
    {
        return tr("Copy Component in Project Library");
    }
    if (_SrcVlnv.getType() == VLNV::BUSDEFINITION)
    {
        return tr("Copy Bus Definition in Project Library");
    }
    if (_SrcVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
    {
        return tr("Copy Abstraction Definition in Project Library");
    }
    return tr("Copy VLNV in Project Library");
}

bool MetroCopyLibraryDialog::SupportedDocument() const
{
    VLNV::IPXactType const type = _SrcVlnv.getType();
    return type == VLNV::COMPONENT
        || type == VLNV::BUSDEFINITION
        || type == VLNV::ABSTRACTIONDEFINITION;
}

//-----
// Function: MetroCopyLibraryDialog::SetupForm()
// Date: 26.10.2026
// Changed: 05.11.2026 — Original VLNV is read-only. New VLNV is editable. No checkbox.
//-----
void MetroCopyLibraryDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (rootLayout == nullptr)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(16);
    }

    _OriginalVendor = CreateMetroField(host, tr("Vendor"));
    _OriginalLibrary = CreateMetroField(host, tr("Library"));
    _OriginalName = CreateMetroField(host, tr("Name"));
    _OriginalVersion = CreateMetroField(host, tr("Version"));
    _NewVendor = CreateMetroField(host, tr("Vendor"));
    _NewLibrary = CreateMetroField(host, tr("Library"));
    _NewName = CreateMetroField(host, tr("Name"));
    _NewVersion = CreateMetroField(host, tr("Version"));

    _OriginalVendor->LineEdit()->setText(_SrcVlnv.getVendor());
    _OriginalLibrary->LineEdit()->setText(_SrcVlnv.getLibrary());
    _OriginalName->LineEdit()->setText(_SrcVlnv.getName());
    _OriginalVersion->LineEdit()->setText(_SrcVlnv.getVersion());
    _NewVendor->LineEdit()->setText(_SrcVlnv.getVendor());
    _NewLibrary->LineEdit()->setText(_SrcVlnv.getLibrary());
    _NewName->LineEdit()->setText(_SrcVlnv.getName());
    _NewVersion->LineEdit()->setText(_SrcVlnv.getVersion());
    SetReadOnlyColumn();
    FillDestSuggestions();

    auto* columns = new QHBoxLayout;
    columns->setSpacing(32);

    auto* originalColumn = new QVBoxLayout;
    originalColumn->setSpacing(14);
    originalColumn->addWidget(CreateColumnHeader(host, tr("Original VLNV")));
    originalColumn->addWidget(_OriginalVendor);
    originalColumn->addWidget(_OriginalLibrary);
    originalColumn->addWidget(_OriginalName);
    originalColumn->addWidget(_OriginalVersion);

    auto* newColumn = new QVBoxLayout;
    newColumn->setSpacing(14);
    newColumn->addWidget(CreateColumnHeader(host, tr("New VLNV")));
    newColumn->addWidget(_NewVendor);
    newColumn->addWidget(_NewLibrary);
    newColumn->addWidget(_NewName);
    newColumn->addWidget(_NewVersion);

    columns->addLayout(originalColumn, 1);
    columns->addLayout(newColumn, 1);
    rootLayout->addLayout(columns);

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->setMinimumHeight(24);
    rootLayout->addWidget(_ErrorLabel);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->setContentsMargins(0, 8, 0, 0);
    buttonRow->addStretch(1);
    _CopyButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty() ? tr("Copy") : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
        false);
    buttonRow->addWidget(_CopyButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    connect(_NewVendor->LineEdit(), &QLineEdit::textChanged, this, &MetroCopyLibraryDialog::slotClearError);
    connect(_NewLibrary->LineEdit(), &QLineEdit::textChanged, this, &MetroCopyLibraryDialog::slotClearError);
    connect(_NewName->LineEdit(), &QLineEdit::textChanged, this, &MetroCopyLibraryDialog::slotClearError);
    connect(_NewVersion->LineEdit(), &QLineEdit::textChanged, this, &MetroCopyLibraryDialog::slotClearError);
    connect(_NewVendor->LineEdit(), &QLineEdit::returnPressed, this, [this]() { FocusNextField(_NewVendor->LineEdit()); });
    connect(_NewLibrary->LineEdit(), &QLineEdit::returnPressed, this, [this]() { FocusNextField(_NewLibrary->LineEdit()); });
    connect(_NewName->LineEdit(), &QLineEdit::returnPressed, this, [this]() { FocusNextField(_NewName->LineEdit()); });
    connect(_NewVersion->LineEdit(), &QLineEdit::returnPressed, this, [this]() { OnAffirmative(); });
    connect(_CopyButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    _CancelButton->installEventFilter(this);
    _NewVendor->LineEdit()->installEventFilter(this);
    ApplyTabOrder();
    ApplyWideDialogLayout();

    if (!SupportedDocument())
    {
        SetErrorMessage(AL_Comm::Validation::Library::Copy::Message(
            AL_Comm::Validation::Library::CopyError::UnsupportedType));
    }
}

//-----
// Function: MetroCopyLibraryDialog::ApplyWideDialogLayout()
// Date: 05.11.2026
// Keep the title on one line and give the two 360px columns room.
//-----
void MetroCopyLibraryDialog::ApplyWideDialogLayout()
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
// Function: MetroCopyLibraryDialog::ApplyTabOrder()
// Date: 05.11.2026
// New column, then Copy and Cancel. Original column stays out of Tab.
//-----
void MetroCopyLibraryDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_NewVendor, _NewLibrary);
    QWidget::setTabOrder(_NewLibrary, _NewName);
    QWidget::setTabOrder(_NewName, _NewVersion);
    QWidget::setTabOrder(_NewVersion, _CopyButton);
    QWidget::setTabOrder(_CopyButton, _CancelButton);
}

//-----
// Function: MetroCopyLibraryDialog::FocusNextField()
// Date: 05.11.2026
// Enter on Vendor, Library, or Name moves to the next field.
//-----
void MetroCopyLibraryDialog::FocusNextField(QLineEdit* current)
{
    if (current == _NewVendor->LineEdit())
    {
        _NewLibrary->LineEdit()->setFocus();
        return;
    }
    if (current == _NewLibrary->LineEdit())
    {
        _NewName->LineEdit()->setFocus();
        return;
    }
    if (current == _NewName->LineEdit())
    {
        _NewVersion->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroCopyLibraryDialog::FillDestSuggestions()
// Date: 05.11.2026
// Vendor, Library, and Name suggestions come from the same IP-XACT type in the Project Library.
//-----
void MetroCopyLibraryDialog::FillDestSuggestions()
{
    QStringList vendorCandidates;
    QStringList libraryCandidates;
    QStringList nameCandidates;
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler != nullptr)
    {
        VLNV::IPXactType const docType = _SrcVlnv.getType();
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
// Function: MetroCopyLibraryDialog::SetReadOnlyColumn()
// Date: 05.11.2026
// Original VLNV uses Metro read-only styling and is outside the Tab chain.
//-----
void MetroCopyLibraryDialog::SetReadOnlyColumn()
{
    MetroLineEdit* const fields[] = { _OriginalVendor, _OriginalLibrary, _OriginalName, _OriginalVersion };
    for (MetroLineEdit* field : fields)
    {
        field->SetReadOnly(true);
        SetClickFocusOnly(field);
    }
}

void MetroCopyLibraryDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

void MetroCopyLibraryDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

void MetroCopyLibraryDialog::slotClearError()
{
    ClearErrorMessage();
}

void MetroCopyLibraryDialog::FocusForError(AL_Comm::Validation::Library::CopyError error)
{
    MetroLineEdit* field = _NewVendor;
    if (error == AL_Comm::Validation::Library::CopyError::LibraryEmpty)
    {
        field = _NewLibrary;
    }
    else if (error == AL_Comm::Validation::Library::CopyError::NameEmpty)
    {
        field = _NewName;
    }
    else if (error == AL_Comm::Validation::Library::CopyError::VersionEmpty)
    {
        field = _NewVersion;
    }
    if (field != nullptr && field->LineEdit() != nullptr)
    {
        field->LineEdit()->setFocus();
    }
}

QString MetroCopyLibraryDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

//-----
// Function: MetroCopyLibraryDialog::OnAffirmative()
// Date: 26.10.2026
// Changed: 05.11.2026 — Validate with AL_Comm, then emit the signal for the document type.
//-----
void MetroCopyLibraryDialog::OnAffirmative()
{
    ClearErrorMessage();
    if (!SupportedDocument())
    {
        SetErrorMessage(AL_Comm::Validation::Library::Copy::Message(
            AL_Comm::Validation::Library::CopyError::UnsupportedType));
        return;
    }

    QString const vendor = TrimString(_NewVendor->LineEdit()->text());
    QString const library = TrimString(_NewLibrary->LineEdit()->text());
    QString const name = TrimString(_NewName->LineEdit()->text());
    QString const version = TrimString(_NewVersion->LineEdit()->text());
    QList<VLNV> libraryVlnvs;
    bool hasHandler = false;
    AL_AwmApi::ProjectLibraryHandler* handler = AL_AwmApi::ProjectLibraryHandler::getInstance();
    if (handler != nullptr)
    {
        hasHandler = true;
        libraryVlnvs = handler->getAllVLNVs();
    }
    VLNV const dest = AL_Comm::Validation::Library::Copy::BuildDest(_SrcVlnv, vendor, library, name, version);
    AL_Comm::Validation::Library::CopyLibraryFacts const facts =
        AL_Comm::Validation::Library::Copy::FactsFromLibrary(_SrcVlnv, dest, libraryVlnvs, hasHandler);
    AL_Comm::Validation::Library::CopyError const error =
        AL_Comm::Validation::Library::Copy::ValidateTyped(_SrcVlnv, vendor, library, name, version, facts);
    if (error != AL_Comm::Validation::Library::CopyError::None)
    {
        SetErrorMessage(AL_Comm::Validation::Library::Copy::Message(error));
        FocusForError(error);
        return;
    }

    if (_SrcVlnv.getType() == VLNV::BUSDEFINITION && handler != nullptr)
    {
        QList<VLNV> children;
        handler->getChildren(children, _SrcVlnv);
        AL_Comm::Validation::Library::CopyBusAbsCheck const absCheck =
            AL_Comm::Validation::Library::Copy::ValidateBusAbs(dest, children, libraryVlnvs);
        if (absCheck.Error != AL_Comm::Validation::Library::CopyError::None)
        {
            SetErrorMessage(AL_Comm::Validation::Library::Copy::Message(absCheck.Error, absCheck.Detail));
            _NewVendor->LineEdit()->setFocus();
            return;
        }
    }

    if (_SrcVlnv.getType() == VLNV::COMPONENT)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyComponentVLNV(_SrcVlnv, dest);
    }
    else if (_SrcVlnv.getType() == VLNV::BUSDEFINITION)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyBusDefinitionVLNV(_SrcVlnv, dest);
    }
    else if (_SrcVlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
    {
        emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyAbstractionDefinitionVLNV(_SrcVlnv, dest);
    }
    else
    {
        SetErrorMessage(AL_Comm::Validation::Library::Copy::Message(
            AL_Comm::Validation::Library::CopyError::UnsupportedType));
        return;
    }

    emit signalFinished();
}

//-----
// Function: MetroCopyLibraryDialog::OnCancel()
// Date: 26.10.2026
// Close without emitting a copy request.
//-----
void MetroCopyLibraryDialog::OnCancel()
{
    emit signalFinished();
}

}
