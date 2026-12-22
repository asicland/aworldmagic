#pragma once

#include <AL_Theme/BuildOptionsH.h>

class MetroSuggestionPopup;
class QLineEdit;
class QLabel;
class QToolButton;

/*!
 * MahApps TextBoxHelper-style composite line edit with watermark and autocomplete.
 * Added: 28.08.2026
 * Changed: 11.09.2026 — setFocusProxy(inner line edit) for dialog Tab order.
 */
class AL_THEME_EXPORT MetroLineEdit : public QWidget
{
    Q_OBJECT

public:
    explicit MetroLineEdit(QWidget* parent = nullptr);

    QLineEdit* LineEdit() const { return _LineEdit; }

    void SetWatermark(QString const& text);
    void SetClearButton(bool enabled);
    void SetFloatingWatermark(bool enabled);
    void SetWatermarkAlignment(Qt::Alignment alignment);
    void SetWaitingForData(bool waiting);
    void SetSideButton(QString const& text, bool searchStyle = false);
    void SetSelectAllOnFocus(bool enabled);
    void SetRole(QString const& role);

    /*!
     * Enable prefix/contains autocomplete popup.
     * Added: 28.08.2026
     */
    void EnableAutocomplete(bool enabled);

    /*!
     * Set suggestion database (e.g. Global Library vendors).
     * Added: 28.08.2026
     */
    void SetSuggestionDatabase(QStringList const& database);

    /*!
     * When the typed text matches nothing, show the suggestion database.
     * Added: 17.12.2026
     *
     * Empty focus also opens that list. Prefix and contains matches stay
     * unchanged. Used by cascading VLNV fields whose current text can belong
     * to a different parent.
     *
     * @param [in] enabled True to show the database when Rank() is empty.
     */
    void SetShowDatabaseWhenUnmatched(bool enabled);

    /*!
     * Switch the inner line edit between editable and read-only.
     * Added: 01.09.2026
     *
     * Read-only keeps the control enabled (focus, select, copy) but blocks
     * typing. The clear button is hidden and the autocomplete popup is closed,
     * matching MahApps IsReadOnly (clear button off). Visual fill/text come
     * from QSS :read-only (MUTED_FG on TAB_BG).
     *
     * @param [in] readOnly True to lock editing; false to restore typing.
     */
    void SetReadOnly(bool readOnly);

    /*!
     * Hide the autocomplete ToolTip popup if visible.
     * Added: 10.09.2026
     *
     * Call before closing a host dialog so orphan ToolTip windows are not left
     * on screen (popup is a top-level Qt::ToolTip).
     */
    void CloseSuggestionPopup();

    //! Added: 10.09.2026 — Ensure suggestion popup is closed and owned by this.
    ~MetroLineEdit() override;

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    // Changed: 10.09.2026 — Close suggestion popup when the field is hidden with its dialog.
    void hideEvent(QHideEvent* event) override;

private slots:
    void slotTextChanged();
    void slotClearClicked();
    void slotSideClicked();
    void slotSuggestionSelected(QString const& text);

private:
    void UpdateButtonVisibility();
    void UpdateFloatingLabel();
    void UpdateFloatingLabelStyle();
    void UpdateMargins();
    void UpdateAutocompleteSuggestions(bool forceShow = false);

    QLineEdit* _LineEdit;
    QToolButton* _ClearButton;
    QToolButton* _SideButton;
    QLabel* _FloatingLabel;
    MetroSuggestionPopup* _SuggestionPopup;
    QStringList _SuggestionDatabase;
    bool _ClearButtonEnabled;
    bool _FloatingWatermark;
    bool _SelectAllOnFocus;
    bool _SearchStyle;
    bool _AutocompleteEnabled;
    //! Show the database when the typed text matches nothing. Added: 17.12.2026
    bool _ShowDatabaseWhenUnmatched;
    Qt::Alignment _WatermarkAlignment;
};
