#include <UI/BuildOptions.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroCopyPrjDesignDialog.h"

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
        field->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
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
}

//-----
// Function: MetroCopyPrjDesignDialog::MetroCopyPrjDesignDialog()
// Date: 15.09.2026
// Changed: 15.09.2026 — Two-column Project Design form (same UX as Copy to Global Library).
//-----
MetroCopyPrjDesignDialog::MetroCopyPrjDesignDialog(
    QWidget* parent,
    QString const& title,
    MetroDialogSettings const& settings,
    Fields const& src,
    std::function<bool(QString const&, QString const&, QString const&, QString const&)> destExists)
    : MetroBaseDialog(parent, settings)
    , _SrcVendor(nullptr)
    , _SrcLibrary(nullptr)
    , _SrcName(nullptr)
    , _SrcVersion(nullptr)
    , _DestVendor(nullptr)
    , _DestLibrary(nullptr)
    , _DestName(nullptr)
    , _DestVersion(nullptr)
    , _ErrorLabel(nullptr)
    , _CopyButton(nullptr)
    , _CancelButton(nullptr)
    , _SrcFields(src)
    , _DestExists(destExists)
    , _Accepted(false)
{
    SetTitle(title);
    SetupForm();
}

//-----
// Function: MetroCopyPrjDesignDialog::Exec()
// Date: 15.09.2026
// Changed: 15.09.2026 — Mirror MetroCopyGLibToGLibDialog::Exec (suggestions + destExists).
//-----
bool MetroCopyPrjDesignDialog::Exec(QWidget* owner, VLNV const& srcVlnv, VLNV* destVlnv)
{
    Fields srcFields;
    srcFields.vendor = srcVlnv.getVendor();
    srcFields.library = srcVlnv.getLibrary();
    srcFields.name = srcVlnv.getName();
    srcFields.version = srcVlnv.getVersion();

    QStringList vendorSuggestions;
    QStringList librarySuggestions;
    QStringList nameSuggestions;
    AL_KactusAPI::LibraryInterface* handler = AL_KactusAPI::ProjectDesignHandler::getInstance();
    if (handler != nullptr)
    {
        for (VLNV const& vlnv : handler->getAllVLNVs())
        {
            if (vlnv.getType() != VLNV::COMPONENT)
            {
                continue;
            }
            vendorSuggestions.append(vlnv.getVendor());
            librarySuggestions.append(vlnv.getLibrary());
            nameSuggestions.append(vlnv.getName());
        }
        vendorSuggestions.removeDuplicates();
        librarySuggestions.removeDuplicates();
        nameSuggestions.removeDuplicates();
        vendorSuggestions.sort(Qt::CaseInsensitive);
        librarySuggestions.sort(Qt::CaseInsensitive);
        nameSuggestions.sort(Qt::CaseInsensitive);
    }

    auto destExists = [](
        QString const& vendor, QString const& library, QString const& name, QString const& version) {
        AL_KactusAPI::LibraryInterface* projectDesign = AL_KactusAPI::ProjectDesignHandler::getInstance();
        if (projectDesign == nullptr)
        {
            return false;
        }
        VLNV dest(VLNV::COMPONENT, vendor, library, name, version);
        return projectDesign->getAllVLNVs().contains(dest);
    };

    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Copy");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroCopyPrjDesignDialog(
        nullptr,
        QStringLiteral("Copy Component to Design"),
        settings,
        srcFields,
        destExists);
    dialog->SetSuggestionLists(vendorSuggestions, librarySuggestions, nameSuggestions);

    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted && destVlnv != nullptr)
    {
        Fields const dest = dialog->DestFields();
        *destVlnv = VLNV(VLNV::COMPONENT, dest.vendor, dest.library, dest.name, dest.version);
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroCopyPrjDesignDialog::SetSuggestionLists()
// Date: 15.09.2026
// Dest Vendor/Library/Name autocomplete from Project Design Component VLNVs.
//-----
void MetroCopyPrjDesignDialog::SetSuggestionLists(
    QStringList const& vendorSuggestions,
    QStringList const& librarySuggestions,
    QStringList const& nameSuggestions)
{
    if (_DestVendor == nullptr || _DestLibrary == nullptr || _DestName == nullptr)
    {
        return;
    }
    _DestVendor->EnableAutocomplete(true);
    _DestLibrary->EnableAutocomplete(true);
    _DestName->EnableAutocomplete(true);
    _DestVendor->SetSuggestionDatabase(vendorSuggestions);
    _DestLibrary->SetSuggestionDatabase(librarySuggestions);
    _DestName->SetSuggestionDatabase(nameSuggestions);
}

void MetroCopyPrjDesignDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_DestVendor && _DestVendor->LineEdit())
    {
        _DestVendor->LineEdit()->setFocus();
    }
    ShowDestExistsErrorIfNeeded();
}

//-----
// Function: MetroCopyPrjDesignDialog::SetupForm()
// Date: 15.09.2026
// Changed: 15.09.2026 — Two-column Project Design / Project Design VLNV form.
//-----
void MetroCopyPrjDesignDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(16);
    }

    _SrcVendor = CreateMetroField(host, QStringLiteral("Vendor"));
    _SrcLibrary = CreateMetroField(host, QStringLiteral("Library"));
    _SrcName = CreateMetroField(host, QStringLiteral("Name"));
    _SrcVersion = CreateMetroField(host, QStringLiteral("Version"));
    _DestVendor = CreateMetroField(host, QStringLiteral("Vendor"));
    _DestLibrary = CreateMetroField(host, QStringLiteral("Library"));
    _DestName = CreateMetroField(host, QStringLiteral("Name"));
    _DestVersion = CreateMetroField(host, QStringLiteral("Version"));

    _SrcVendor->SetReadOnly(true);
    _SrcLibrary->SetReadOnly(true);
    _SrcName->SetReadOnly(true);
    _SrcVersion->SetReadOnly(true);
    _SrcVendor->setFocusPolicy(Qt::ClickFocus);
    _SrcLibrary->setFocusPolicy(Qt::ClickFocus);
    _SrcName->setFocusPolicy(Qt::ClickFocus);
    _SrcVersion->setFocusPolicy(Qt::ClickFocus);
    _SrcVendor->LineEdit()->setFocusPolicy(Qt::ClickFocus);
    _SrcLibrary->LineEdit()->setFocusPolicy(Qt::ClickFocus);
    _SrcName->LineEdit()->setFocusPolicy(Qt::ClickFocus);
    _SrcVersion->LineEdit()->setFocusPolicy(Qt::ClickFocus);

    _SrcVendor->LineEdit()->setText(_SrcFields.vendor);
    _SrcLibrary->LineEdit()->setText(_SrcFields.library);
    _SrcName->LineEdit()->setText(_SrcFields.name);
    _SrcVersion->LineEdit()->setText(_SrcFields.version);
    _DestVendor->LineEdit()->setText(_SrcFields.vendor);
    _DestLibrary->LineEdit()->setText(_SrcFields.library);
    _DestName->LineEdit()->setText(_SrcFields.name);
    _DestVersion->LineEdit()->setText(_SrcFields.version + QStringLiteral("_0"));

    auto* columns = new QHBoxLayout;
    columns->setSpacing(32);

    auto* srcColumn = new QVBoxLayout;
    srcColumn->setSpacing(14);
    srcColumn->addWidget(CreateColumnHeader(host, QStringLiteral("Project Design")));
    srcColumn->addWidget(_SrcVendor);
    srcColumn->addWidget(_SrcLibrary);
    srcColumn->addWidget(_SrcName);
    srcColumn->addWidget(_SrcVersion);

    auto* destColumn = new QVBoxLayout;
    destColumn->setSpacing(14);
    destColumn->addWidget(CreateColumnHeader(host, QStringLiteral("Project Design")));
    destColumn->addWidget(_DestVendor);
    destColumn->addWidget(_DestLibrary);
    destColumn->addWidget(_DestName);
    destColumn->addWidget(_DestVersion);

    columns->addLayout(srcColumn, 1);
    columns->addLayout(destColumn, 1);
    rootLayout->addLayout(columns);

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->setMinimumHeight(24);
    _ErrorLabel->clear();
    rootLayout->addWidget(_ErrorLabel);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->setContentsMargins(0, 8, 0, 0);
    buttonRow->addStretch(1);
    _CopyButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty()
            ? QStringLiteral("Copy")
            : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty()
            ? QStringLiteral("Cancel")
            : _Settings.NegativeButtonText,
        false);
    buttonRow->addWidget(_CopyButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    ApplyWideDialogLayout();

    connect(_DestVendor->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyPrjDesignDialog::slotUpdateDestPreview);
    connect(_DestLibrary->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyPrjDesignDialog::slotUpdateDestPreview);
    connect(_DestName->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyPrjDesignDialog::slotUpdateDestPreview);
    connect(_DestVersion->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyPrjDesignDialog::slotUpdateDestPreview);
    connect(_CopyButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    _CancelButton->installEventFilter(this);
    _DestVendor->LineEdit()->installEventFilter(this);

    ApplyTabOrder();
}

//-----
// Function: MetroCopyPrjDesignDialog::ApplyWideDialogLayout()
// Date: 15.09.2026
// Keep the title on one line and widen the two-column editors.
//-----
void MetroCopyPrjDesignDialog::ApplyWideDialogLayout()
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
    auto* hostLayout = qobject_cast<QVBoxLayout*>(contentHost->layout());
    if (hostLayout != nullptr)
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
// Function: MetroCopyPrjDesignDialog::ApplyTabOrder()
// Date: 15.09.2026
// Dest Vendor → Library → Name → Version → Copy → Cancel.
//-----
void MetroCopyPrjDesignDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_DestVendor, _DestLibrary);
    QWidget::setTabOrder(_DestLibrary, _DestName);
    QWidget::setTabOrder(_DestName, _DestVersion);
    QWidget::setTabOrder(_DestVersion, _CopyButton);
    QWidget::setTabOrder(_CopyButton, _CancelButton);
}

//-----
// Function: MetroCopyPrjDesignDialog::eventFilter()
// Date: 15.09.2026
// Cancel Tab → dest Vendor; Vendor Shift+Tab → Cancel.
//-----
bool MetroCopyPrjDesignDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::KeyPress
        && _CancelButton != nullptr
        && _DestVendor != nullptr
        && _DestVendor->LineEdit() != nullptr)
    {
        auto* const keyEvent = static_cast<QKeyEvent*>(event);
        QWidget* const vendorEdit = _DestVendor->LineEdit();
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

QString MetroCopyPrjDesignDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

MetroCopyPrjDesignDialog::Fields MetroCopyPrjDesignDialog::ReadDestFields() const
{
    Fields dest;
    dest.vendor = TrimString(_DestVendor->LineEdit()->text());
    dest.library = TrimString(_DestLibrary->LineEdit()->text());
    dest.name = TrimString(_DestName->LineEdit()->text());
    dest.version = TrimString(_DestVersion->LineEdit()->text());
    return dest;
}

void MetroCopyPrjDesignDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

void MetroCopyPrjDesignDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

//-----
// Function: MetroCopyPrjDesignDialog::ShowDestExistsErrorIfNeeded()
// Date: 15.09.2026
// Inline error when dest VLNV is already in Project Design (open and Copy).
//-----
void MetroCopyPrjDesignDialog::ShowDestExistsErrorIfNeeded()
{
    if (!_DestExists)
    {
        return;
    }
    Fields const dest = ReadDestFields();
    if (dest.vendor.isEmpty() || dest.library.isEmpty() || dest.name.isEmpty() || dest.version.isEmpty())
    {
        return;
    }
    if (_DestExists(dest.vendor, dest.library, dest.name, dest.version))
    {
        SetErrorMessage(QStringLiteral("The Project Design already contains this VLNV."));
        if (_DestVendor->LineEdit() != nullptr)
        {
            _DestVendor->LineEdit()->setFocus();
        }
    }
}

//-----
// Function: MetroCopyPrjDesignDialog::slotUpdateDestPreview()
// Date: 15.09.2026
// Clear inline error while the user edits dest fields.
//-----
void MetroCopyPrjDesignDialog::slotUpdateDestPreview()
{
    ClearErrorMessage();
}

//-----
// Function: MetroCopyPrjDesignDialog::OnAffirmative()
// Date: 15.09.2026
// Changed: 15.09.2026 — Same validation flow as MetroCopyGLibToGLibDialog.
//-----
void MetroCopyPrjDesignDialog::OnAffirmative()
{
    ClearErrorMessage();

    Fields const dest = ReadDestFields();
    if (dest.vendor.isEmpty())
    {
        SetErrorMessage(QStringLiteral("Vendor field must be filled"));
        _DestVendor->LineEdit()->setFocus();
        return;
    }
    if (dest.library.isEmpty())
    {
        SetErrorMessage(QStringLiteral("Library field must be filled"));
        _DestLibrary->LineEdit()->setFocus();
        return;
    }
    if (dest.name.isEmpty())
    {
        SetErrorMessage(QStringLiteral("Name field must be filled"));
        _DestName->LineEdit()->setFocus();
        return;
    }
    if (dest.version.isEmpty())
    {
        SetErrorMessage(QStringLiteral("Version field must be filled"));
        _DestVersion->LineEdit()->setFocus();
        return;
    }
    if (_DestExists && _DestExists(dest.vendor, dest.library, dest.name, dest.version))
    {
        SetErrorMessage(QStringLiteral("The Project Design already contains this VLNV."));
        _DestVendor->LineEdit()->setFocus();
        return;
    }

    _DestFields = dest;
    _Accepted = true;
    emit signalFinished();
}

//-----
// Function: MetroCopyPrjDesignDialog::OnCancel()
// Date: 15.09.2026
// Close without copying.
//-----
void MetroCopyPrjDesignDialog::OnCancel()
{
    _Accepted = false;
    emit signalFinished();
}

} // namespace AL_UI2
