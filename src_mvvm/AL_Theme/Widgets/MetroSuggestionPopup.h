#pragma once

#include <AL_Theme/BuildOptionsH.h>

class QKeyEvent;
class QLineEdit;
class QListWidget;

/*!
 * Autocomplete suggestion popup anchored below a QLineEdit.
 * Added: 28.08.2026
 */
class AL_THEME_EXPORT MetroSuggestionPopup : public QWidget
{
    Q_OBJECT

public:
    explicit MetroSuggestionPopup(QWidget* parent = nullptr);

    void ShowBelow(QLineEdit* anchor);
    void HidePopup();
    void SetItems(QStringList const& items);
    bool IsVisiblePopup() const;
    bool TryHandleKey(QKeyEvent* event);

private:
    void SelectRow(int row);
    bool eventFilter(QObject* watched, QEvent* event) override;
    /*!
     * Accent ring around the white list (layout inset + Accent fill).
     * Added: 31.08.2026
     */
    void ApplyAccentChrome();

    //! Anchor line edit for popup placement. Added: 28.08.2026
    QLineEdit* _Anchor;
    //! Suggestion list widget. Added: 28.08.2026
    QListWidget* _ListWidget;

signals:
    void signalItemSelected(QString const& text);

private slots:
    void slotItemActivated();
    void slotThemeChanged();
};
