#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/TestCase/Item/Item.h>

namespace AL_Sim
{
	namespace TestCase
	{
		//-----
		// Function: Item::Item(const QString&, const QString&, const QString&)
		// Changed: 16.11.2026 — Store absolutePath with the single plusarg token.
		// Date: 14.11.2026
		// Stores one plusarg token. An empty string leaves the list empty.
		//-----
		Item::Item(const QString& name, const QString& plusarg, const QString& absolutePath)
			: _Name(name)
			, _AbsolutePath(absolutePath)
		{
			if (!plusarg.isEmpty())
			{
				_PlusargList.append(plusarg);
			}
		}

		//-----
		// Function: Item::Item(const QString&, const QStringList&, const QString&)
		// Changed: 16.11.2026 — Store absolutePath with the caller-supplied plusarg list.
		// Date: 14.11.2026
		// Copies the caller-supplied plusarg list without splitting it again.
		//-----
		Item::Item(const QString& name, const QStringList& plusargList, const QString& absolutePath)
			: _Name(name)
			, _PlusargList(plusargList)
			, _AbsolutePath(absolutePath)
		{
		}

		//-----
		// Function: Item::GetName()
		// Date: 14.11.2026
		// Returns the testcase name stored by the constructor.
		//-----
		const QString& Item::GetName() const
		{
			return _Name;
		}

		//-----
		// Function: Item::GetPlusargList()
		// Date: 14.11.2026
		// Returns the plusarg tokens stored by the constructor.
		//-----
		const QStringList& Item::GetPlusargList() const
		{
			return _PlusargList;
		}

		//-----
		// Function: Item::GetAbsolutePath()
		// Date: 16.11.2026
		// Returns the absolute testcase directory stored by the constructor.
		//-----
		const QString& Item::GetAbsolutePath() const
		{
			return _AbsolutePath;
		}

	}
}
