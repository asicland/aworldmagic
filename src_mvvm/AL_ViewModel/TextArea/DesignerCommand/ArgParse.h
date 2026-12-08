#pragma once

#include <AL_ViewModel/BuildOptionsH.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			/*!
			 * Result of parsing Designer Shell -key=value arguments.
			 * Added: 17.09.2026
			 */
			struct DashParseResult
			{
				bool Ok = true;
				QString Error;
				//! Lowercase key -> value (optional surrounding quotes stripped). Added: 17.09.2026
				QHash<QString, QString> Values;
			};

			/*!
			 * Shared -key=value parser for Designer Shell (project create style).
			 * Added: 17.09.2026
			 *
			 * Subcommand verbs stay positional; call with startIndex after verbs.
			 * -vendor="x" and -vendor=x are equivalent.
			 * Keys listed in flagKeys are bare -key flags stored as "true".
			 */
			class ArgParse
			{
			public:
				ArgParse() = delete;

				/*!
				 * Strip one pair of surrounding double quotes from a value.
				 * Added: 17.09.2026
				 */
				static QString StripOptionalQuotes(QString value);

				// Changed: 05.10.2026 — Optional flagKeys: bare -key stores "true"; -key=value on a flag key is an error.
				/*!
				 * Parse argv[startIndex..] as -key=value entries.
				 * Added: 17.09.2026
				 *
				 * @param [in] allowedKeys When non-empty, unknown keys fail. Empty = accept any key.
				 * @param [in] flagKeys Bare -key options stored as "true". An equals sign on these keys fails.
				 *                      Flag keys are allowed even when allowedKeys is non-empty. Keys are lowercase.
				 */
				static DashParseResult ParseDashKeyValues(
					int argc,
					const char* argv[],
					int startIndex,
					QSet<QString> const& allowedKeys = QSet<QString>(),
					QSet<QString> const& flagKeys = QSet<QString>());
			};

		} // namespace DesignerCommand
	} // namespace TextArea
} // namespace AL_ViewModel
