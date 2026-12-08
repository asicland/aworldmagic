#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/TestCase/Item/ItemList.h>

namespace AL_Sim
{
	namespace TestCase
	{
		//-----
		// Function: ItemList::ItemList()
		// Date: 14.11.2026
		// Copies the finished rows. There is no later writer.
		//-----
		ItemList::ItemList(const QList<Item>& items)
			: _Items(items)
		{
		}

		//-----
		// Function: ItemList::GetItems()
		// Date: 14.11.2026
		// Returns the rows stored by the constructor.
		//-----
		const QList<Item>& ItemList::GetItems() const
		{
			return _Items;
		}

		//-----
		// Function: ItemList::Count()
		// Date: 14.11.2026
		// Returns the number of stored rows.
		//-----
		int ItemList::Count() const
		{
			return _Items.size();
		}

		//-----
		// Function: ItemList::FindByName()
		// Date: 14.11.2026
		// Returns the first row with this name. Later duplicates stay in GetItems().
		//-----
		const Item* ItemList::FindByName(const QString& name) const
		{
			for (int index = 0; index < _Items.size(); ++index)
			{
				const Item& item = _Items.at(index);
				if (item.GetName() == name)
				{
					return &item;
				}
			}

			return nullptr;
		}

	}
}
