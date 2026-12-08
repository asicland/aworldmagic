#pragma once

#include <AL_Theme/BuildOptionsH.h>

class MetroLineEdit;
class QLabel;

/*!
 * One-row Metro filter bar: field, Send, and Current Filter.
 * Added: 16.11.2026
 *
 * Send and Enter emit the typed text and clear the field. An empty send
 * shows Current Filter as "*". This widget does not match names.
 */
class AL_THEME_EXPORT MetroFilterBar : public QWidget
{
    Q_OBJECT

public:
    /*!
     * Build the Filter / Send / Current Filter row.
     * Added: 16.11.2026
     *
     * @param [in] parent Parent widget.
     */
    explicit MetroFilterBar(QWidget* parent = nullptr);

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
     * Added: 16.11.2026
     *
     * @param [in] text Text from the field. Empty displays as "*".
     */
    void PublishFilter(QString const& text);

    //! Filter entry. Added: 16.11.2026
    MetroLineEdit* _Field;
    //! Yellow Current Filter value. Added: 16.11.2026
    QLabel* _CurrentValue;
    //! Last sent text. Empty means Current Filter shows "*". Added: 16.11.2026
    QString _AppliedFilter;

signals:
    /*!
     * User pressed Send or Enter.
     * Added: 16.11.2026
     *
     * @param [in] filterText Typed text. Empty shows every row for callers that treat it as "*".
     */
    void signalFilterStringSent(QString const& filterText);

private slots:
    /*!
     * Send the current field text.
     * Added: 16.11.2026
     */
    void slotSend();
};
