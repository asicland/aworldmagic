#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Utils
	{
		namespace String
		{
			/*!
			 * Text conversions for newline-separated lists.
			 * Added: 16.11.2026
			 *
			 * JoinLines turns one item per line into a single semicolon-separated line.
			 */
			class AL_COMM_EXPORT Convert
			{
			public:
				Convert() = delete;

				/*!
				 * Join non-empty lines with a semicolon.
				 * Added: 16.11.2026
				 *
				 * "Command1\nCommand2" becomes "Command1;Command2".
				 * Blank lines and surrounding whitespace on each line are dropped.
				 * Empty or whitespace-only input returns an empty string.
				 *
				 * @param [in] text Newline-separated text (\n, \r\n, or \r).
				 * @return Semicolon-separated text, or empty when nothing remains.
				 */
				static QString JoinLines(QString const& text);
			};

		} // end of 'namespace String'
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
