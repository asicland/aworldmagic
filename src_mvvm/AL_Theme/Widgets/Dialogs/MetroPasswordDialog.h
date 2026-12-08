#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QCheckBox;
class QLabel;
class QPushButton;

/*!
 * Metro card: password + confirm, show/skip checkboxes, inline error, Apply/Cancel.
 * Added: 13.09.2026
 *
 * Hosted in MetroWidgetDialog (no DIM). Password fields use * unless
 * Show password characters is checked. Skip password disables the fields
 * and yields an empty password (plain ZIP). Unlock mode (Import) hides
 * Confirm and Skip; Apply requires a non-empty password only.
 */
class AL_THEME_EXPORT MetroPasswordDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    // Changed: 13.09.2026 — unlockOnly hides Confirm/Skip (Import encrypted ZIP).
    MetroPasswordDialog(
        QWidget* parent,
        QString const& title,
        MetroDialogSettings const& settings,
        bool unlockOnly = false);

    /*!
     * True when Apply closed the card (including Skip password).
     * Added: 13.09.2026
     */
    bool Accepted() const { return _Accepted; }

    /*!
     * Password text after Apply. Empty when Skip password was checked.
     * Added: 13.09.2026
     */
    QString Password() const { return _Password; }

    /*!
     * Modal Metro password card. Cancel returns false.
     * Added: 13.09.2026
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [out] outPassword Set on Apply; empty when Skip password is checked.
     * @return True when Apply succeeded; false on Cancel.
     */
    static bool Exec(QWidget* owner, QString const& title, QString* outPassword);

    /*!
     * Unlock card: password + show characters only (no Confirm / Skip).
     * Added: 13.09.2026
     *
     * Apply requires a non-empty password. Strength rules are not applied;
     * a wrong password is detected when the ZIP is decrypted.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [out] outPassword Set on Apply.
     * @return True when Apply succeeded; false on Cancel.
     */
    static bool ExecUnlock(QWidget* owner, QString const& title, QString* outPassword);

private:
    void SetupForm();
    void ApplyTabOrder();
    void ApplyPasswordEchoMode();
    void ApplySkipEnabled();
    void SetErrorMessage(QString const& message);
    bool ValidatePassword(QString const& password, QString const& confirm, QString* errorMessage) const;

    //! Password field (* mask by default). Added: 13.09.2026
    MetroLineEdit* _PasswordField;
    //! Confirm password field. Added: 13.09.2026
    MetroLineEdit* _ConfirmField;
    //! Reveal typed characters in both fields. Added: 13.09.2026
    QCheckBox* _ShowCharactersCheck;
    //! Skip encryption (plain ZIP). Added: 13.09.2026
    QCheckBox* _SkipPasswordCheck;
    //! Reserved inline error line (never hidden). Added: 13.09.2026
    QLabel* _ErrorLabel;
    //! Apply button. Added: 13.09.2026
    QPushButton* _ApplyButton;
    //! Cancel button. Added: 13.09.2026
    QPushButton* _CancelButton;
    //! True after successful Apply. Added: 13.09.2026
    bool _Accepted;
    //! Password captured on Apply. Added: 13.09.2026
    QString _Password;
    //! Hide Confirm/Skip; Apply only checks non-empty password. Added: 13.09.2026
    bool _UnlockOnly;

protected:
    void OnAffirmative() override;
    void OnCancel() override;

private slots:
    void slotShowPasswordCharactersToggled(bool checked);
    void slotSkipPasswordToggled(bool checked);
};
