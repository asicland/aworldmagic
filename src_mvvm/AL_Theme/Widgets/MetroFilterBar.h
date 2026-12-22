#pragma once

#include <AL_Theme/BuildOptionsH.h>

class MetroComboBox;
class MetroLineEdit;
class QLabel;

/*!
 * One-row Metro filter bar: group combo, field, Send, and Current Filter.
 * Changed: 17.12.2026 — Left combo selects the filter group. Send emits that name with the text.
 * Added: 16.11.2026
 *
 * Send and Enter emit the selected group and the typed text, then clear the field.
 * An empty send shows Current Filter as "*". This widget does not match names.
 */
class AL_THEME_EXPORT MetroFilterBar : public QWidget
{
    Q_OBJECT

public:
    /*!
     * Build the group combo, Filter field, Send, and Current Filter row.
     * Changed: 17.12.2026 — filterGroups fills the left combo. The first item is selected.
     * Added: 16.11.2026
     *
     * @param [in] filterGroups Combo entries. The selected text is sent as filterGroup.
     * @param [in] parent       Parent widget.
     */
    explicit MetroFilterBar(QStringList const& filterGroups, QWidget* parent = nullptr);

    /*!
     * Text last sent. Empty until the first send, and after an empty send.
     * Added: 16.11.2026
     *
     * The Current Filter label shows "*" when this is empty.
     */
    QString AppliedFilter() const { return _AppliedFilter; }

private:
    /*!
     * Publish one filter string, update Current Filter, and clear the field.
     * Changed: 17.12.2026 — Also emit the combo's selected group name.
     * Added: 16.11.2026
     *
     * @param [in] filterGroup Selected combo text.
     * @param [in] text        Text from the field. Empty displays as "*".
     */
    void PublishFilter(QString const& filterGroup, QString const& text);

    //! Left group combo. Added: 17.12.2026
    MetroComboBox* _GroupCombo;
    //! Filter entry. Added: 16.11.2026
    MetroLineEdit* _Field;
    //! Yellow Current Filter value. Added: 16.11.2026
    QLabel* _CurrentValue;
    //! Last sent text. Empty means Current Filter shows "*". Added: 16.11.2026
    QString _AppliedFilter;

signals:
    /*!
     * User pressed Send or Enter.
     * Changed: 17.12.2026 — First argument is the selected combo group name.
     * Added: 16.11.2026
     *
     * @param [in] filterGroup Selected combo text.
     * @param [in] filterText  Typed text. Empty shows every row for callers that treat it as "*".
     */
    void signalFilterStringSent(QString const& filterGroup, QString const& filterText);

private slots:
    /*!
     * Send the selected group and the current field text.
     * Changed: 17.12.2026 — Include the combo's current text as filterGroup.
     * Added: 16.11.2026
     */
    void slotSend();
};
