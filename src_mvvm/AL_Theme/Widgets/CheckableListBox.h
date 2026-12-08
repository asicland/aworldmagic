#pragma once

#include <AL_Theme/BuildOptionsH.h>

/*!
 * List with a checkbox on each row (sample Check-ListBox).
 * Added: 08.10.2026
 *
 * Extended selection and alternating rows. Check glyphs use AwmMetroStyle
 * PE_IndicatorCheckBox. Items are plain strings; AL_Theme does not know VLNV.
 */
class AL_THEME_EXPORT CheckableListBox : public QListWidget
{
public:
    explicit CheckableListBox(QWidget* parent = nullptr);

    /*!
     * Replace every row. Each item starts unchecked and user-checkable.
     * Added: 08.10.2026
     *
     * @param [in] labels Display texts, top to bottom.
     */
    void SetItems(QStringList const& labels);

    /*!
     * Checked row texts, top to bottom.
     * Added: 08.10.2026
     *
     * @return Labels whose check state is Qt::Checked.
     */
    QStringList CheckedItems() const;
};
