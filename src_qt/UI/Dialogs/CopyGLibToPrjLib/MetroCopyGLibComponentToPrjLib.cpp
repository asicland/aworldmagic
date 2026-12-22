#include <UI/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>

#include "MetroCopyGLibComponentToPrjLib.h"

namespace AL_UI2
{

//-----
// Function: MetroCopyGLibComponentToPrjLib::MetroCopyGLibComponentToPrjLib()
// Date: 01.09.2026
// Component copy-confirm card: Global read-only, Project dest editable.
//-----
MetroCopyGLibComponentToPrjLib::MetroCopyGLibComponentToPrjLib(QWidget* parent,
    MetroDialogSettings const& settings,
    VLNV const& srcVlnv)
    : MetroBaseDialog(parent, settings)
    , _SrcVlnv(srcVlnv)
    , _CopyButton(nullptr)
    , _CancelButton(nullptr)
{
    SetTitle(tr("Copy Component to Project Library"));
    SetupForm();
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::Exec()
// Date: 01.09.2026
// MetroWidgetDialog QDialog, no DIM (same as MetroChangeVLNVDialog).
//-----
void MetroCopyGLibComponentToPrjLib::Exec(QWidget* owner, VLNV const& srcVlnv)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Copy");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;

    auto* dialog = new MetroCopyGLibComponentToPrjLib(nullptr, settings, srcVlnv);
    MetroWidgetDialog::ExecCard(owner, dialog);
}

void MetroCopyGLibComponentToPrjLib::showEvent(QShowEvent* event)
{
    MetroBaseDialog::showEvent(event);
    if (_Form._DestVendor && _Form._DestVendor->LineEdit())
    {
        _Form._DestVendor->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::SetupForm()
// Date: 01.09.2026
    // Two-column VLNV form, Copy / Cancel, dest preview connections.
    // Changed: 01.09.2026 — Wide rectangle so the title stays on one line.
//-----
void MetroCopyGLibComponentToPrjLib::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(16);
    }

    // Changed: 17.12.2026 — Project Library suggestions are not limited to Component.
    _Form.AddColumnsTo(rootLayout, host, _SrcVlnv, true);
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
        this, &MetroCopyGLibComponentToPrjLib::slotUpdateDestPreview);
    connect(_Form._DestLibrary->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibComponentToPrjLib::slotUpdateDestPreview);
    connect(_Form._DestName->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibComponentToPrjLib::slotUpdateDestPreview);
    connect(_Form._DestVersion->LineEdit(), &QLineEdit::textChanged,
        this, &MetroCopyGLibComponentToPrjLib::slotUpdateDestPreview);
    connect(_CopyButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });

    // Changed: 11.09.2026 — Cancel Tab wraps to Vendor; Vendor Shift+Tab to Cancel.
    _CancelButton->installEventFilter(this);
    _Form._DestVendor->LineEdit()->installEventFilter(this);

    ApplyTabOrder();
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::ApplyTabOrder()
// Date: 01.09.2026
// Dest Vendor → Library → Name → Version → CopyBuses check → Copy → Cancel.
// Changed: 11.09.2026 — Order via Metro wrappers (focusProxy); Global column stays out of Tab.
// Changed: 11.09.2026 — Insert Also-copy-buses checkbox after Version.
//-----
void MetroCopyGLibComponentToPrjLib::ApplyTabOrder()
{
    QWidget::setTabOrder(_Form._DestVendor, _Form._DestLibrary);
    QWidget::setTabOrder(_Form._DestLibrary, _Form._DestName);
    QWidget::setTabOrder(_Form._DestName, _Form._DestVersion);
    QWidget::setTabOrder(_Form._DestVersion, _Form._CopyInternalBusesCheck);
    QWidget::setTabOrder(_Form._CopyInternalBusesCheck, _CopyButton);
    QWidget::setTabOrder(_CopyButton, _CancelButton);
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::eventFilter()
// Date: 11.09.2026
// Cancel Tab → Project Vendor; Vendor Shift+Tab → Cancel (avoid wrap into Global/Library).
//-----
bool MetroCopyGLibComponentToPrjLib::eventFilter(QObject* watched, QEvent* event)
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

void MetroCopyGLibComponentToPrjLib::SetErrorMessage(QString const& message)
{
    // Changed: 01.09.2026 — Do not hide the label; height is reserved at layout time.
    _Form._ErrorLabel->setText(message);
}

void MetroCopyGLibComponentToPrjLib::ClearErrorMessage()
{
    SetErrorMessage(QString());
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::slotUpdateDestPreview()
// Date: 01.09.2026
// Clear inline error while the user edits dest fields.
//-----
void MetroCopyGLibComponentToPrjLib::slotUpdateDestPreview()
{
    ClearErrorMessage();
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::OnAffirmative()
// Date: 01.09.2026
// Validate dest; reject existing Project Library VLNV; emit Component copy.
// Changed: 11.09.2026 — Pass copyInternalBuses from checkbox (default true).
//-----
void MetroCopyGLibComponentToPrjLib::OnAffirmative()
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

    VLNV const destVlnv = _Form.ReadDestVlnv(VLNV::COMPONENT);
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

    // Changed: 11.09.2026 — Checkbox default true; Bus dialog hides this control.
    bool const copyInternalBuses =
        _Form._CopyInternalBusesCheck != nullptr && _Form._CopyInternalBusesCheck->isChecked();
    emit AwmSignal2::GetInst()->signalProjectLibraryRequestCopyComponentFromGlobalLibrary(
        _SrcVlnv, destVlnv, copyInternalBuses);
    emit signalFinished();
}

//-----
// Function: MetroCopyGLibComponentToPrjLib::OnCancel()
// Date: 01.09.2026
// Close without copying.
//-----
void MetroCopyGLibComponentToPrjLib::OnCancel()
{
    emit signalFinished();
}

} // namespace AL_UI2
