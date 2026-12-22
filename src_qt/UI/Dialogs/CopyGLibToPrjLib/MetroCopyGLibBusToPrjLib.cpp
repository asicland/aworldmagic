#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroCopyGLibBusToPrjLib.h"

namespace AL_UI2
{

//-----
// Function: MetroCopyGLibBusToPrjLib::MetroCopyGLibBusToPrjLib()
// Date: 01.09.2026
// Bus copy-confirm card: Global read-only, Project dest editable.
//-----
MetroCopyGLibBusToPrjLib::MetroCopyGLibBusToPrjLib(QWidget* parent,
    MetroDialogSettings const& settings,
    VLNV const& srcVlnv)
    : MetroBaseDialog(parent, settings)
    , _SrcVlnv(srcVlnv)
    , _CopyButton(nullptr)
    , _CancelButton(nullptr)
{
    SetTitle(tr("Copy Bus to Project Library"));
    SetupForm();
}

//-----
// Function: MetroCopyGLibBusToPrjLib::Exec()
// Date: 01.09.2026
// MetroWidgetDialog QDialog, no DIM (same as MetroChangeVLNVDialog).
//-----
void MetroCopyGLibBusToPrjLib::Exec(QWidget* owner, VLNV const& srcVlnv)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Copy");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroCopyGLibBusToPrjLib(nullptr, settings, srcVlnv);
    MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroCopyGLibBusToPrjLib::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_Form._DestVendor && _Form._DestVendor->LineEdit())
    {
        _Form._DestVendor->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroCopyGLibBusToPrjLib::SetupForm()
// Date: 01.09.2026
    // Two-column VLNV form, Copy / Cancel, dest preview connections.
    // Changed: 01.09.2026 — Wide rectangle so the title stays on one line.
//-----
void MetroCopyGLibBusToPrjLib::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(16);
    }

    // Changed: 17.12.2026 — Project Library suggestions are not limited to Bus Definition.
    _Form.AddColumnsTo(rootLayout, host, _SrcVlnv, false);
    CopyGLibToPrjLibForm::ApplyWideDialogLayout(TitleLabel(), host);

    auto* buttonRow = new QHBoxLayout;
    buttonRow->setContentsMargins(0, 8, 0, 0);
    buttonRow->addStretch(1);
    // Changed: 11.09.2026 — Copy uses dialog (not dialogAccent) so keyboard focus ring matches Cancel.
    _CopyButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty() ? tr("Copy") : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty() ? tr("Cancel") : _Settings.NegativeButtonText,
        false);
    // Changed: 10.09.2026 — No setDefault; Enter must not activate Copy.
    buttonRow->addWidget(_CopyButton);
    buttonRow->addWidget(_CancelButton);
    rootLayout->addLayout(buttonRow);

    connect(_Form._DestVendor->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibBusToPrjLib::slotUpdateDestPreview);
    connect(_Form._DestLibrary->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibBusToPrjLib::slotUpdateDestPreview);
    connect(_Form._DestName->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibBusToPrjLib::slotUpdateDestPreview);
    connect(_Form._DestVersion->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibBusToPrjLib::slotUpdateDestPreview);
    connect(_CopyButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    // Changed: 11.09.2026 — Cancel Tab wraps to Vendor; Vendor Shift+Tab to Cancel.
    _CancelButton->installEventFilter(this);
    _Form._DestVendor->LineEdit()->installEventFilter(this);

    ApplyTabOrder();
}

//-----
// Function: MetroCopyGLibBusToPrjLib::ApplyTabOrder()
// Date: 01.09.2026
// Dest Vendor → Library → Name → Version → Copy → Cancel.
// Changed: 11.09.2026 — Order via Metro wrappers (focusProxy); Global column stays out of Tab.
//-----
void MetroCopyGLibBusToPrjLib::ApplyTabOrder()
{
    QWidget::setTabOrder(_Form._DestVendor, _Form._DestLibrary);
    QWidget::setTabOrder(_Form._DestLibrary, _Form._DestName);
    QWidget::setTabOrder(_Form._DestName, _Form._DestVersion);
    QWidget::setTabOrder(_Form._DestVersion, _CopyButton);
    QWidget::setTabOrder(_CopyButton, _CancelButton);
}

//-----
// Function: MetroCopyGLibBusToPrjLib::eventFilter()
// Date: 11.09.2026
// Cancel Tab → Project Vendor; Vendor Shift+Tab → Cancel (avoid wrap into Global/Library).
//-----
bool MetroCopyGLibBusToPrjLib::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::KeyPress
        && _CancelButton != nullptr
        && _Form._DestVendor != nullptr
        && _Form._DestVendor->LineEdit() != nullptr)
    {
        auto* const keyEvent = static_cast<QKeyEvent*>(event);
        QWidget* const vendorEdit = _Form._DestVendor->LineEdit();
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

void MetroCopyGLibBusToPrjLib::SetErrorMessage(QString const& message)
{
    // Changed: 01.09.2026 — Do not hide the label; height is reserved at layout time.
    _Form._ErrorLabel->setText(message);
}

void MetroCopyGLibBusToPrjLib::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

//-----
// Function: MetroCopyGLibBusToPrjLib::slotUpdateDestPreview()
// Date: 01.09.2026
// Clear inline error while the user edits dest fields.
//-----
void MetroCopyGLibBusToPrjLib::slotUpdateDestPreview()
{
    ClearErrorMessage();
}

//-----
// Function: MetroCopyGLibBusToPrjLib::OnAffirmative()
// Date: 01.09.2026
// Validate dest; reject existing Project Library VLNV; emit Bus copy.
//-----
void MetroCopyGLibBusToPrjLib::OnAffirmative()
{
    ClearErrorMessage();

    QString const vendor = CopyGLibToPrjLibForm::TrimString(_Form._DestVendor->LineEdit()->text());
    QString const library = CopyGLibToPrjLibForm::TrimString(_Form._DestLibrary->LineEdit()->text());
    QString const name = CopyGLibToPrjLibForm::TrimString(_Form._DestName->LineEdit()->text());
    QString const version = CopyGLibToPrjLibForm::TrimString(_Form._DestVersion->LineEdit()->text());

    if (vendor.isEmpty())
    {
        SetErrorMessage(tr("Vendor field must be filled"));
        _Form._DestVendor->LineEdit()->setFocus();
        return;
    }
    if (library.isEmpty())
    {
        SetErrorMessage(tr("Library field must be filled"));
        _Form._DestLibrary->LineEdit()->setFocus();
        return;
    }
    if (name.isEmpty())
    {
        SetErrorMessage(tr("Name field must be filled"));
        _Form._DestName->LineEdit()->setFocus();
        return;
    }
    if (version.isEmpty())
    {
        SetErrorMessage(tr("Version field must be filled"));
        _Form._DestVersion->LineEdit()->setFocus();
        return;
    }

    VLNV const destVlnv = _Form.ReadDestVlnv(VLNV::BUSDEFINITION);
    if (AL_AwmApi::ProjectLibraryHandler::getInstance() == nullptr)
    {
        SetErrorMessage(tr("Library handler is not available."));
        return;
    }
    if (_Form.DestExistsInProjectLibrary(destVlnv))
    {
        SetErrorMessage(tr("The Project Library already contains this VLNV."));
        _Form._DestVendor->LineEdit()->setFocus();
        return;
    }

    emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyBusFromGlobalLibrary(_SrcVlnv, destVlnv);
    emit signalFinished();
}

//-----
// Function: MetroCopyGLibBusToPrjLib::OnCancel()
// Date: 01.09.2026
// Close without copying.
//-----
void MetroCopyGLibBusToPrjLib::OnCancel()
{
    emit signalFinished();
}

} // namespace AL_UI2
