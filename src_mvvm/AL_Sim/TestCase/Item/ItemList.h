#pragma once

#include <AL_Sim/TestCase/Item/Item.h>

namespace AL_Sim
{
	namespace TestCase
	{
		/*!
		 * Read-only list of testcase rows.
		 * Added: 14.11.2026
		 *
		 * The constructor copies the finished rows. Callers cannot add or replace them.
		 */
		class AL_SIM_EXPORT ItemList
		{
		public:
			/*!
			 * Copy the finished testcase rows.
			 * Added: 14.11.2026
			 *
			 * File order and duplicate names are preserved.
			 *
			 * @param [in] items Rows already parsed by the loader.
			 */
			explicit ItemList(const QList<Item>& items);

			/*!
			 * Rows stored by the constructor.
			 * Added: 14.11.2026
			 *
			 * @return Stored rows. The list lives as long as this object.
			 */
			const QList<Item>& GetItems() const;

			/*!
			 * Number of stored testcase rows.
			 * Added: 14.11.2026
			 *
			 * @return GetItems().size().
			 */
			int Count() const;

			/*!
			 * First row whose name matches.
			 * Added: 14.11.2026
			 *
			 * Later rows with the same name stay in GetItems() and are not returned here.
			 *
			 * @param [in] name Testcase name to find.
			 * @return Pointer into GetItems(), or nullptr when no row matches.
			 */
			const Item* FindByName(const QString& name) const;

		private:
			//! Rows in constructor order, including duplicate names. Added: 14.11.2026
			QList<Item> _Items;
		};

	}
}
