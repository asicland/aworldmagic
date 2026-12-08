#include <AL_Theme/BuildOptions.h>
#include <AL_Theme/Widgets/CheckableListBox.h>

//-----
// Function: CheckableListBox::CheckableListBox()
// Date: 08.10.2026
// Checkable artist-list counterpart from QtThemaAccectSample selection tab.
//-----
CheckableListBox::CheckableListBox(QWidget* parent)
    : QListWidget(parent)
{
    setObjectName(QStringLiteral("CheckableListBox"));
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setAlternatingRowColors(true);
    setMinimumSize(200, 180);
}

//-----
// Function: CheckableListBox::SetItems()
// Date: 08.10.2026
// Rebuild rows as unchecked checkable items.
//-----
void CheckableListBox::SetItems(QStringList const& labels)
{
    clear();
    for (QString const& label : labels)
    {
        auto* item = new QListWidgetItem(label, this);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
}

//-----
// Function: CheckableListBox::CheckedItems()
// Date: 08.10.2026
// Return checked labels in list order.
//-----
QStringList CheckableListBox::CheckedItems() const
{
    QStringList checked;
    for (int row = 0; row < count(); ++row)
    {
        QListWidgetItem const* item = this->item(row);
        if (item != nullptr && item->checkState() == Qt::Checked)
        {
            checked.append(item->text());
        }
    }
    return checked;
}
