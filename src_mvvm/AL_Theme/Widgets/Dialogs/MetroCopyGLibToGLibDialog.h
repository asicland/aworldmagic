#pragma once

#include <AL_Theme/BuildOptionsH.h>
#include <AL_Theme/Widgets/Dialogs/MetroBaseDialog.h>

class MetroLineEdit;
class QLabel;
class QPushButton;

/*!
 * Metro card: copy a Global Library VLNV into Global Library.
 * Added: 13.09.2026
 *
 * Two-column source/dest fields. Dest version defaults to source + "_0".
 * Existing dest VLNV is an inline error (card stays open).
 * Changed: 13.09.2026 — No Also-copy-buses checkbox; Component copy is Component-only.
 */
class AL_THEME_EXPORT MetroCopyGLibToGLibDialog : public MetroBaseDialog
{
    Q_OBJECT

public:
    /*!
     * Source and dest field strings for Exec() (no VLNV in AL_Theme).
     * Added: 13.09.2026
     */
    struct Fields
    {
        QString vendor;
        QString library;
        QString name;
        QString version;
    };

    // Changed: 13.09.2026 — Drop Also-copy-buses checkbox; Component copy is Component-only.
    MetroCopyGLibToGLibDialog(
        QWidget* parent,
        QString const& title,
        MetroDialogSettings const& settings,
        Fields const& src,
        std::function<bool(QString const&, QString const&, QString const&, QString const&)> destExists);

    /*!
     * True when Copy closed the card.
     * Added: 13.09.2026
     */
    bool Accepted() const { return _Accepted; }

    /*!
     * Dest VLNV fields after Copy.
     * Added: 13.09.2026
     */
    Fields DestFields() const { return _DestFields; }

    /*!
     * Modal Metro copy card. Cancel returns false.
     * Added: 13.09.2026
     * Changed: 13.09.2026 — Remove showCopyInternalBuses / copyInternalBuses; no related-bus copy.
     *
     * destExists(vendor, library, name, version) is true when dest is already
     * in the Global Library. Copy then shows an inline error and stays open.
     *
     * @param [in] owner Parent window (typically MainWindow).
     * @param [in] title Card title.
     * @param [in] src Source VLNV strings.
     * @param [in] destExists Dest uniqueness callback.
     * @param [in] vendorSuggestions Dest Vendor autocomplete.
     * @param [in] librarySuggestions Dest Library autocomplete.
     * @param [in] nameSuggestions Dest Name autocomplete.
     * @param [out] dest Dest VLNV strings on Copy.
     * @return True when Copy succeeded; false on Cancel.
     */
    static bool Exec(
        QWidget* owner,
        QString const& title,
        Fields const& src,
        std::function<bool(QString const&, QString const&, QString const&, QString const&)> destExists,
        QStringList const& vendorSuggestions,
        QStringList const& librarySuggestions,
        QStringList const& nameSuggestions,
        Fields* dest);

    void SetSuggestionLists(
        QStringList const& vendorSuggestions,
        QStringList const& librarySuggestions,
        QStringList const& nameSuggestions);

private:
    void SetupForm();
    void ApplyTabOrder();
    void ApplyWideDialogLayout();
    void SetErrorMessage(QString const& message);
    void ClearErrorMessage();
    Fields ReadDestFields() const;
    void ShowDestExistsErrorIfNeeded();
    static QString TrimString(QString const& text);

    //! Source Vendor (read-only). Added: 13.09.2026
    MetroLineEdit* _SrcVendor;
    //! Source Library (read-only). Added: 13.09.2026
    MetroLineEdit* _SrcLibrary;
    //! Source Name (read-only). Added: 13.09.2026
    MetroLineEdit* _SrcName;
    //! Source Version (read-only). Added: 13.09.2026
    MetroLineEdit* _SrcVersion;
    //! Dest Vendor (editable). Added: 13.09.2026
    MetroLineEdit* _DestVendor;
    //! Dest Library (editable). Added: 13.09.2026
    MetroLineEdit* _DestLibrary;
    //! Dest Name (editable). Added: 13.09.2026
    MetroLineEdit* _DestName;
    //! Dest Version (editable, default source + "_0"). Added: 13.09.2026
    MetroLineEdit* _DestVersion;
    //! Reserved inline error line. Added: 13.09.2026
    QLabel* _ErrorLabel;
    //! Copy button. Added: 13.09.2026
    QPushButton* _CopyButton;
    //! Cancel button. Added: 13.09.2026
    QPushButton* _CancelButton;
    //! Source VLNV strings. Added: 13.09.2026
    Fields _SrcFields;
    //! Dest VLNV captured on Copy. Added: 13.09.2026
    Fields _DestFields;
    //! Dest-exists callback from GlobalLibrary.cpp. Added: 13.09.2026
    std::function<bool(QString const&, QString const&, QString const&, QString const&)> _DestExists;
    //! True after successful Copy. Added: 13.09.2026
    bool _Accepted;

protected:
    void showEvent(QShowEvent* event) override;
    void OnAffirmative() override;
    void OnCancel() override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void slotUpdateDestPreview();
};
