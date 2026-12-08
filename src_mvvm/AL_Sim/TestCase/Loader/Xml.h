#pragma once

#include <AL_Sim/TestCase/Loader/Base.h>

namespace AL_Sim
{
	namespace TestCase
	{
		namespace Loader
		{
			// Changed: 16.11.2026 — Class lives in AL_Sim::TestCase::Loader.
			class AL_SIM_EXPORT Xml : public Base
			{
			public:
				// Changed: 16.11.2026 — Stores testCaseDirectory/name as each row's absolute path.
				// Changed: 14.11.2026 — Builds one read-only ItemList. Plusarg text may contain several tokens.
				/*!
				 * Load testcase rows from test_case.xml.
				 * Added: 14.11.2026
				 *
				 * Each Testcases element becomes one Item. A missing file, unreadable
				 * file, or parse error leaves the list empty. An empty Testcase name
				 * is skipped. Plusarg and Plusargs children are split on whitespace.
				 * The absolute path of a row is testCaseDirectory plus the testcase name.
				 * An empty directory stores an empty path.
				 *
				 * @param [in] testCaseXmlPath Absolute path of test_case.xml.
				 * @param [in] testCaseDirectory Absolute directory from testcase_path.
				 */
				explicit Xml(const QString& testCaseXmlPath, const QString& testCaseDirectory);

				const ItemList& GetItemList() const override;

			private:
				// Changed: 14.11.2026 — Replaced QList<Item> _Items with a read-only ItemList.
				//! Finished testcase rows. Empty when the file cannot be read. Added: 14.11.2026
				ItemList _ItemList{QList<Item>()};
			};

		}
	}
}
