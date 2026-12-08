#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroCopyGLibToGLibDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>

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
// Function: MetroCopyGLibToGLibDialog::MetroCopyGLibToGLibDialog()
// Date: 13.09.2026
// Two-column G-Lib copy card; dest version is source + "_0".
// Changed: 13.09.2026 — Remove Also-copy-buses checkbox; Component copy is Component-only.
//-----
MetroCopyGLibToGLibDialog::MetroCopyGLibToGLibDialog(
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
// Function: MetroCopyGLibToGLibDialog::Exec()
// Date: 13.09.2026
// Modal MetroWidgetDialog host; copies dest fields before the window is deleted.
// Changed: 13.09.2026 — Drop copyInternalBuses out-parameter and bus checkbox.
//-----
bool MetroCopyGLibToGLibDialog::Exec(
    QWidget* owner,
    QString const& title,
    Fields const& src,
    std::function<bool(QString const&, QString const&, QString const&, QString const&)> destExists,
    QStringList const& vendorSuggestions,
    QStringList const& librarySuggestions,
    QStringList const& nameSuggestions,
    Fields* dest)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Copy");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroCopyGLibToGLibDialog(
        nullptr, title, settings, src, destExists);
    dialog->SetSuggestionLists(vendorSuggestions, librarySuggestions, nameSuggestions);

    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted)
    {
        if (dest != nullptr)
        {
            *dest = dialog->DestFields();
        }
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroCopyGLibToGLibDialog::SetSuggestionLists()
// Date: 13.09.2026
// Dest Vendor/Library/Name autocomplete from Global Library VLNVs.
//-----
void MetroCopyGLibToGLibDialog::SetSuggestionLists(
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

void MetroCopyGLibToGLibDialog::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_DestVendor && _DestVendor->LineEdit())
    {
        _DestVendor->LineEdit()->setFocus();
    }
    ShowDestExistsErrorIfNeeded();
}

//-----
// Function: MetroCopyGLibToGLibDialog::SetupForm()
// Date: 13.09.2026
// Two-column Global/Global VLNV form, Copy / Cancel, dest version suffix _0.
// Changed: 13.09.2026 — Remove Also-copy-buses checkbox.
//-----
void MetroCopyGLibToGLibDialog::SetupForm()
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
    srcColumn->addWidget(CreateColumnHeader(host, QStringLiteral("Global Library")));
    srcColumn->addWidget(_SrcVendor);
    srcColumn->addWidget(_SrcLibrary);
    srcColumn->addWidget(_SrcName);
    srcColumn->addWidget(_SrcVersion);

    auto* destColumn = new QVBoxLayout;
    destColumn->setSpacing(14);
    destColumn->addWidget(CreateColumnHeader(host, QStringLiteral("Global Library")));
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
        this, &MetroCopyGLibToGLibDialog::slotUpdateDestPreview);
    connect(_DestLibrary->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibToGLibDialog::slotUpdateDestPreview);
    connect(_DestName->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibToGLibDialog::slotUpdateDestPreview);
    connect(_DestVersion->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibToGLibDialog::slotUpdateDestPreview);
    connect(_CopyButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    _CancelButton->installEventFilter(this);
    _DestVendor->LineEdit()->installEventFilter(this);

    ApplyTabOrder();
}

//-----
// Function: MetroCopyGLibToGLibDialog::ApplyWideDialogLayout()
// Date: 13.09.2026
// Keep the title on one line and widen the two-column editors.
//-----
void MetroCopyGLibToGLibDialog::ApplyWideDialogLayout()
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
// Function: MetroCopyGLibToGLibDialog::ApplyTabOrder()
// Date: 13.09.2026
// Dest Vendor → Library → Name → Version → Copy → Cancel.
// Changed: 13.09.2026 — Remove bus-checkbox tab stop.
//-----
void MetroCopyGLibToGLibDialog::ApplyTabOrder()
{
    QWidget::setTabOrder(_DestVendor, _DestLibrary);
    QWidget::setTabOrder(_DestLibrary, _DestName);
    QWidget::setTabOrder(_DestName, _DestVersion);
    QWidget::setTabOrder(_DestVersion, _CopyButton);
    QWidget::setTabOrder(_CopyButton, _CancelButton);
}

//-----
// Function: MetroCopyGLibToGLibDialog::eventFilter()
// Date: 13.09.2026
// Cancel Tab → dest Vendor; Vendor Shift+Tab → Cancel.
//-----
bool MetroCopyGLibToGLibDialog::eventFilter(QObject* watched, QEvent* event)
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

QString MetroCopyGLibToGLibDialog::TrimString(QString const& text)
{
    return text.trimmed();
}

MetroCopyGLibToGLibDialog::Fields MetroCopyGLibToGLibDialog::ReadDestFields() const
{
    Fields dest;
    dest.vendor = TrimString(_DestVendor->LineEdit()->text());
    dest.library = TrimString(_DestLibrary->LineEdit()->text());
    dest.name = TrimString(_DestName->LineEdit()->text());
    dest.version = TrimString(_DestVersion->LineEdit()->text());
    return dest;
}

void MetroCopyGLibToGLibDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

void MetroCopyGLibToGLibDialog::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

//-----
// Function: MetroCopyGLibToGLibDialog::ShowDestExistsErrorIfNeeded()
// Date: 13.09.2026
// Inline error when dest VLNV is already in Global Library (open and Copy).
//-----
void MetroCopyGLibToGLibDialog::ShowDestExistsErrorIfNeeded()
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
        SetErrorMessage(QStringLiteral("The Global Library already contains this VLNV."));
        if (_DestVendor->LineEdit() != nullptr)
        {
            _DestVendor->LineEdit()->setFocus();
        }
    }
}

//-----
// Function: MetroCopyGLibToGLibDialog::slotUpdateDestPreview()
// Date: 13.09.2026
// Clear inline error while the user edits dest fields.
//-----
void MetroCopyGLibToGLibDialog::slotUpdateDestPreview()
{
    ClearErrorMessage();
}

//-----
// Function: MetroCopyGLibToGLibDialog::OnAffirmative()
// Date: 13.09.2026
// Validate dest; reject existing Global Library VLNV; keep the card open on error.
//-----
void MetroCopyGLibToGLibDialog::OnAffirmative()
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
        SetErrorMessage(QStringLiteral("The Global Library already contains this VLNV."));
        _DestVendor->LineEdit()->setFocus();
        return;
    }

    _DestFields = dest;
    _Accepted = true;
    emit signalFinished();
}

//-----
// Function: MetroCopyGLibToGLibDialog::OnCancel()
// Date: 13.09.2026
// Close without copying.
//-----
void MetroCopyGLibToGLibDialog::OnCancel()
{
    _Accepted = false;
    emit signalFinished();
}
