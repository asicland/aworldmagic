#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/Dialogs/MetroPasswordDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroWidgetDialog.h>
#include <AL_Theme/Widgets/MetroLineEdit.h>

namespace
{
    bool HasAsciiLetter(QString const& text)
    {
        for (QChar const ch : text)
        {
            ushort const code = ch.unicode();
            if ((code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z'))
            {
                return true;
            }
        }
        return false;
    }

    bool HasAsciiDigit(QString const& text)
    {
        for (QChar const ch : text)
        {
            ushort const code = ch.unicode();
            if (code >= '0' && code <= '9')
            {
                return true;
            }
        }
        return false;
    }
}

//-----
// Function: MetroPasswordDialog::MetroPasswordDialog()
// Date: 13.09.2026
// Password + confirm (* mask), show/skip checks, reserved error line, Apply/Cancel.
// Changed: 13.09.2026 — unlockOnly hides Confirm/Skip for Import encrypted ZIP.
//-----
MetroPasswordDialog::MetroPasswordDialog(
    QWidget* parent, QString const& title, MetroDialogSettings const& settings, bool unlockOnly)
    : MetroBaseDialog(parent, settings)
    , _PasswordField(nullptr)
    , _ConfirmField(nullptr)
    , _ShowCharactersCheck(nullptr)
    , _SkipPasswordCheck(nullptr)
    , _ErrorLabel(nullptr)
    , _ApplyButton(nullptr)
    , _CancelButton(nullptr)
    , _Accepted(false)
    , _UnlockOnly(unlockOnly)
{
    SetTitle(title);
    SetupForm();
}

//-----
// Function: MetroPasswordDialog::Exec()
// Date: 13.09.2026
// Modal MetroWidgetDialog host; copies password before the window is deleted.
//-----
bool MetroPasswordDialog::Exec(QWidget* owner, QString const& title, QString* outPassword)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Apply");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;

    auto* dialog = new MetroPasswordDialog(nullptr, title, settings);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted && outPassword != nullptr)
    {
        *outPassword = dialog->Password();
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroPasswordDialog::ExecUnlock()
// Date: 13.09.2026
// Import encrypted ZIP: password + show characters only; Cancel aborts Import.
//-----
bool MetroPasswordDialog::ExecUnlock(QWidget* owner, QString const& title, QString* outPassword)
{
    MetroDialogSettings settings;
    settings.AffirmativeButtonText = QStringLiteral("Apply");
    settings.NegativeButtonText = QStringLiteral("Cancel");
    settings.ColorScheme = EMetroDialogColorScheme::Theme;
    settings.AnimateShow = false;
    settings.AnimateHide = false;
    settings.ContentSideMarginPx = 10;

    auto* dialog = new MetroPasswordDialog(nullptr, title, settings, true);
    auto* window = new MetroWidgetDialog(owner);
    window->SetShrinkToHintOnCenter(false);
    window->SetDialog(dialog);
    window->CenterOnOwner();
    QObject::connect(dialog, &MetroBaseDialog::signalFinished, window, &QDialog::accept);
    window->exec();

    bool const accepted = dialog->Accepted();
    if (accepted && outPassword != nullptr)
    {
        *outPassword = dialog->Password();
    }
    window->deleteLater();
    return accepted;
}

//-----
// Function: MetroPasswordDialog::SetupForm()
// Date: 13.09.2026
// Fields, checkboxes, reserved error slot, then Apply/Cancel (New Project pattern).
//-----
void MetroPasswordDialog::SetupForm()
{
    QWidget* host = ContentHost();
    auto* rootLayout = qobject_cast<QVBoxLayout*>(host->layout());
    if (!rootLayout)
    {
        rootLayout = new QVBoxLayout(host);
    }
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(10);

    _PasswordField = new MetroLineEdit(host);
    _PasswordField->SetWatermark(QStringLiteral("Password"));
    _PasswordField->SetFloatingWatermark(true);
    _PasswordField->setMinimumHeight(32);
    _PasswordField->LineEdit()->setEchoMode(QLineEdit::Password);

    _ConfirmField = new MetroLineEdit(host);
    _ConfirmField->SetWatermark(QStringLiteral("Confirm password"));
    _ConfirmField->SetFloatingWatermark(true);
    _ConfirmField->setMinimumHeight(32);
    _ConfirmField->LineEdit()->setEchoMode(QLineEdit::Password);

    _ShowCharactersCheck = new QCheckBox(QStringLiteral("Show password characters"), host);
    _ShowCharactersCheck->setChecked(false);

    _SkipPasswordCheck = new QCheckBox(QStringLiteral("Skip password"), host);
    _SkipPasswordCheck->setChecked(false);

    _ErrorLabel = new QLabel(host);
    _ErrorLabel->setStyleSheet(QStringLiteral("color: #E81123;"));
    _ErrorLabel->setWordWrap(true);
    _ErrorLabel->setMinimumHeight(36);
    _ErrorLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    _ErrorLabel->clear();

    auto* buttonRow = new QWidget(host);
    auto* buttonLayout = new QHBoxLayout(buttonRow);
    buttonLayout->setContentsMargins(0, 12, 0, 16);
    buttonLayout->setSpacing(8);
    buttonLayout->addStretch(1);
    _ApplyButton = CreateDialogButton(
        _Settings.AffirmativeButtonText.isEmpty()
            ? QStringLiteral("Apply")
            : _Settings.AffirmativeButtonText,
        false);
    _CancelButton = CreateDialogButton(
        _Settings.NegativeButtonText.isEmpty()
            ? QStringLiteral("Cancel")
            : _Settings.NegativeButtonText,
        false);
    buttonLayout->addWidget(_ApplyButton);
    buttonLayout->addWidget(_CancelButton);

    rootLayout->addWidget(_PasswordField);
    rootLayout->addWidget(_ConfirmField);
    rootLayout->addWidget(_ShowCharactersCheck);
    rootLayout->addWidget(_SkipPasswordCheck);
    rootLayout->addWidget(_ErrorLabel);
    rootLayout->addWidget(buttonRow);

    connect(_ApplyButton, &QPushButton::clicked, this, [this]() { OnAffirmative(); });
    connect(_CancelButton, &QPushButton::clicked, this, [this]() { OnCancel(); });
    connect(_ShowCharactersCheck, &QCheckBox::toggled,
        this, &MetroPasswordDialog::slotShowPasswordCharactersToggled);
    connect(_SkipPasswordCheck, &QCheckBox::toggled,
        this, &MetroPasswordDialog::slotSkipPasswordToggled);

    // Changed: 13.09.2026 — Import unlock hides Confirm and Skip password.
    if (_UnlockOnly)
    {
        _ConfirmField->setVisible(false);
        _SkipPasswordCheck->setVisible(false);
    }

    ApplyTabOrder();
    if (_PasswordField->LineEdit() != nullptr)
    {
        _PasswordField->LineEdit()->setFocus();
    }
}

//-----
// Function: MetroPasswordDialog::ApplyTabOrder()
// Date: 13.09.2026
// Password, Confirm, Show, Skip, Apply, Cancel (MetroLineEdit via focusProxy).
// Changed: 13.09.2026 — Unlock omits Confirm and Skip.
//-----
void MetroPasswordDialog::ApplyTabOrder()
{
    // Changed: 13.09.2026 — Unlock: Password, Show, Apply, Cancel.
    if (_UnlockOnly)
    {
        QWidget::setTabOrder(_PasswordField, _ShowCharactersCheck);
        QWidget::setTabOrder(_ShowCharactersCheck, _ApplyButton);
        QWidget::setTabOrder(_ApplyButton, _CancelButton);
        return;
    }
    QWidget::setTabOrder(_PasswordField, _ConfirmField);
    QWidget::setTabOrder(_ConfirmField, _ShowCharactersCheck);
    QWidget::setTabOrder(_ShowCharactersCheck, _SkipPasswordCheck);
    QWidget::setTabOrder(_SkipPasswordCheck, _ApplyButton);
    QWidget::setTabOrder(_ApplyButton, _CancelButton);
}

//-----
// Function: MetroPasswordDialog::ApplyPasswordEchoMode()
// Date: 13.09.2026
// * mask unless Show password characters is checked.
//-----
void MetroPasswordDialog::ApplyPasswordEchoMode()
{
    QLineEdit::EchoMode const echoMode = _ShowCharactersCheck->isChecked()
        ? QLineEdit::Normal
        : QLineEdit::Password;
    _PasswordField->LineEdit()->setEchoMode(echoMode);
    _ConfirmField->LineEdit()->setEchoMode(echoMode);
}

//-----
// Function: MetroPasswordDialog::ApplySkipEnabled()
// Date: 13.09.2026
// Skip disables the password fields so Tab skips them.
//-----
void MetroPasswordDialog::ApplySkipEnabled()
{
    bool const skip = _SkipPasswordCheck->isChecked();
    _PasswordField->setEnabled(!skip);
    _ConfirmField->setEnabled(!skip);
    if (_PasswordField->LineEdit() != nullptr)
    {
        _PasswordField->LineEdit()->setEnabled(!skip);
    }
    if (_ConfirmField->LineEdit() != nullptr)
    {
        _ConfirmField->LineEdit()->setEnabled(!skip);
    }
}

//-----
// Function: MetroPasswordDialog::SetErrorMessage()
// Date: 13.09.2026
// Keep the error label visible with reserved min height.
//-----
void MetroPasswordDialog::SetErrorMessage(QString const& message)
{
    _ErrorLabel->setText(message);
}

//-----
// Function: MetroPasswordDialog::ValidatePassword()
// Date: 13.09.2026
// Min 4 chars, English letters and digits mixed, confirm must match.
//-----
bool MetroPasswordDialog::ValidatePassword(
    QString const& password, QString const& confirm, QString* errorMessage) const
{
    if (password.size() < 4)
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = QStringLiteral("Password must be at least 4 characters.");
        }
        return false;
    }
    if (!HasAsciiLetter(password) || !HasAsciiDigit(password))
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = QStringLiteral("Password must contain both letters and digits.");
        }
        return false;
    }
    if (password != confirm)
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = QStringLiteral("Password and confirmation do not match.");
        }
        return false;
    }
    return true;
}

//-----
// Function: MetroPasswordDialog::OnAffirmative()
// Date: 13.09.2026
// Skip yields empty password; otherwise validate then close.
// Changed: 13.09.2026 — Unlock mode accepts any non-empty password.
//-----
void MetroPasswordDialog::OnAffirmative()
{
    SetErrorMessage(QString());
    // Changed: 13.09.2026 — Unlock mode: non-empty password only (no strength rules).
    if (_UnlockOnly)
    {
        QString const password = _PasswordField->LineEdit()->text();
        if (password.isEmpty())
        {
            SetErrorMessage(QStringLiteral("Password is required."));
            _PasswordField->LineEdit()->setFocus();
            return;
        }
        _Password = password;
        _Accepted = true;
        emit signalFinished();
        return;
    }
    if (_SkipPasswordCheck->isChecked())
    {
        _Password.clear();
        _Accepted = true;
        emit signalFinished();
        return;
    }

    QString const password = _PasswordField->LineEdit()->text();
    QString const confirm = _ConfirmField->LineEdit()->text();
    QString errorMessage;
    if (!ValidatePassword(password, confirm, &errorMessage))
    {
        SetErrorMessage(errorMessage);
        _PasswordField->LineEdit()->setFocus();
        return;
    }

    _Password = password;
    _Accepted = true;
    emit signalFinished();
}

//-----
// Function: MetroPasswordDialog::OnCancel()
// Date: 13.09.2026
// Escape / Cancel aborts without a password.
//-----
void MetroPasswordDialog::OnCancel()
{
    _Accepted = false;
    _Password.clear();
    emit signalFinished();
}

//-----
// Function: MetroPasswordDialog::slotShowPasswordCharactersToggled()
// Date: 13.09.2026
// Toggle * versus visible characters on both fields.
//-----
void MetroPasswordDialog::slotShowPasswordCharactersToggled(bool checked)
{
    Q_UNUSED(checked);
    ApplyPasswordEchoMode();
}

//-----
// Function: MetroPasswordDialog::slotSkipPasswordToggled()
// Date: 13.09.2026
// Disable password fields and clear the inline error.
//-----
void MetroPasswordDialog::slotSkipPasswordToggled(bool checked)
{
    Q_UNUSED(checked);
    ApplySkipEnabled();
    SetErrorMessage(QString());
}
