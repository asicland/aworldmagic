#pragma once

namespace AL_Sim
{
	namespace TestCase
	{
		// Changed: 16.11.2026 — Each row also stores its absolute directory.
		// Changed: 14.11.2026 — Read-only class. Plusargs are a list. Name and Plusarg fields are gone.
		/*!
		 * One row from test_case.xml.
		 * Added: 14.11.2026
		 *
		 * The name, plusarg list, and absolute path are fixed by the constructor.
		 * A leading '+' stays on each plusarg token.
		 */
		class AL_SIM_EXPORT Item
		{
		public:
			// Changed: 16.11.2026 — Stores absolutePath with the name and one plusarg.
			/*!
			 * Store one plusarg string without splitting it.
			 * Added: 14.11.2026
			 *
			 * An empty plusarg leaves the plusarg list empty.
			 *
			 * @param [in] name Testcase text.
			 * @param [in] plusarg One plusarg token, or empty.
			 * @param [in] absolutePath Absolute directory of this testcase. Empty when unresolved.
			 */
			Item(const QString& name, const QString& plusarg, const QString& absolutePath);

			// Changed: 16.11.2026 — Stores absolutePath with the name and plusarg list.
			/*!
			 * Store a finished plusarg list.
			 * Added: 14.11.2026
			 *
			 * @param [in] name Testcase text.
			 * @param [in] plusargList Plusarg tokens already split by the caller.
			 * @param [in] absolutePath Absolute directory of this testcase. Empty when unresolved.
			 */
			Item(const QString& name, const QStringList& plusargList, const QString& absolutePath);

			/*!
			 * Testcase name stored by the constructor.
			 * Added: 14.11.2026
			 *
			 * @return Stored name.
			 */
			const QString& GetName() const;

			/*!
			 * Plusarg tokens stored by the constructor.
			 * Added: 14.11.2026
			 *
			 * @return Stored plusarg list. Empty when the row has no plusarg.
			 */
			const QStringList& GetPlusargList() const;

			/*!
			 * Absolute directory of this testcase.
			 * Added: 16.11.2026
			 *
			 * @return Stored path. Empty when testcase_path was not resolved.
			 */
			const QString& GetAbsolutePath() const;

		private:
			//! Testcase element text. Added: 14.11.2026
			QString _Name;

			//! Plusarg tokens. Empty when the row has no plusarg. Added: 14.11.2026
			QStringList _PlusargList;

			//! Absolute directory of this testcase. Empty when unresolved. Added: 16.11.2026
			QString _AbsolutePath;
		};

	}
}
