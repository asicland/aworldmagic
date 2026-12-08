#pragma once

#include <AL_Sim/TestCase/Item/ItemList.h>

namespace AL_Sim
{
	namespace TestCase
	{
		namespace Loader
		{
			// Changed: 16.11.2026 — Class lives in AL_Sim::TestCase::Loader.
			class AL_SIM_EXPORT Base
			{
			public:
				/*!
				 * Release a testcase loader through the abstract interface.
				 * Added: 14.11.2026
				 */
				virtual ~Base();

				// Changed: 14.11.2026 — GetItems(), Count(), and FindByName() moved to ItemList.
				/*!
				 * Read-only testcase rows loaded from the XML file.
				 * Added: 14.11.2026
				 *
				 * The list is empty when the file cannot be read or parsed.
				 *
				 * @return ItemList owned by this loader.
				 */
				virtual const ItemList& GetItemList() const = 0;
			};

		}
	}
}
