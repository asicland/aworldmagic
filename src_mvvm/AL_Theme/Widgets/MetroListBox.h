#pragma once

#include <AL_Theme/BuildOptionsH.h>

/*!
 * Single-select list matching the sample selection/ListBox tab.
 * Added: 12.10.2026
 *
 * Look comes from QtThemaAccectSample SelectionExamplesWidget::CreateListBoxTab
 * (alternating rows, 200x180). Selection is single so a dialog can require one row.
 * Items are plain strings; AL_Theme does not know VLNV.
 */
class AL_THEME_EXPORT MetroListBox : public QListWidget
{
public:
    explicit MetroListBox(QWidget* parent = nullptr);

    /*!
     * Replace every row and leave no current row.
     * Added: 12.10.2026
     *
     * @param [in] labels Display texts, top to bottom.
     */
    void SetItems(QStringList const& labels);
};
