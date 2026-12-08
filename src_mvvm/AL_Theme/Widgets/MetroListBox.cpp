#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/MetroListBox.h>

//-----
// Function: MetroListBox::MetroListBox()
// Date: 12.10.2026
// Sample selection/ListBox: alternating rows and minimum size, single selection.
//-----
MetroListBox::MetroListBox(QWidget* parent)
    : QListWidget(parent)
{
    setObjectName(QStringLiteral("MetroListBox"));
    setSelectionMode(QAbstractItemView::SingleSelection);
    setAlternatingRowColors(true);
    setMinimumSize(200, 180);
}

//-----
// Function: MetroListBox::SetItems()
// Date: 12.10.2026
// Rebuild rows without selecting one, so an empty selection stays visible.
//-----
void MetroListBox::SetItems(QStringList const& labels)
{
    clear();
    for (QString const& label : labels)
    {
        addItem(label);
    }
    setCurrentRow(-1);
}
