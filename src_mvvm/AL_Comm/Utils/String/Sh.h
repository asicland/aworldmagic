#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Utils
	{
		namespace String
		{
			/*!
			 * OS-specific shell text for environment exports and script runs.
			 * Added: 23.11.2026
			 *
			 * Linux uses bash export and source. Windows uses cmd set and call.
			 */
			class AL_COMM_EXPORT Sh
			{
			public:
				Sh() = delete;

				/*!
				 * Build one environment assignment for the tool-server OS.
				 * Added: 23.11.2026
				 *
				 * Linux is "export KEY=VALUE". Windows is "set KEY=VALUE&".
				 * appendSemicolon adds a trailing ';' after that text. The default is false.
				 * An empty key returns an empty string. The value is not quoted.
				 *
				 * @param [in] os Tool-server OS. Linux when remote is true.
				 * @param [in] keyName Environment variable name.
				 * @param [in] valueName Environment variable value.
				 * @param [in] appendSemicolon When true, append ';' after the OS text.
				 * @return OS assignment, or empty when keyName is empty.
				 */
				static QString GenExportString(EOS os, QString const& keyName, QString const& valueName, bool appendSemicolon = false);

				/*!
				 * Build the command that runs one shell script.
				 * Added: 23.11.2026
				 *
				 * Linux is "source PATH". Windows is "call PATH".
				 * An empty path returns an empty string. The path is not quoted.
				 *
				 * @param [in] os Tool-server OS. Linux when remote is true.
				 * @param [in] shPathFileName Shell script path.
				 * @return OS run command, or empty when shPathFileName is empty.
				 */
				static QString GenRunShCommand(EOS os, QString const& shPathFileName);

				/*!
				 * Build a shell command that prints OK when a file exists, else MISSING.
				 * Added: 26.11.2026
				 *
				 * Linux is "[ -f 'PATH' ] && echo OK || echo MISSING".
				 * Windows is "if exist \"PATH\" (echo OK) else (echo MISSING)".
				 * An empty path returns an empty string.
				 *
				 * @param [in] os Tool-server OS. Linux when remote is true.
				 * @param [in] pathFileName File path to test.
				 * @return OS existence check command, or empty when pathFileName is empty.
				 */
				static QString GenFileExistsCheckCommand(EOS os, QString const& pathFileName);
			};

		} // end of 'namespace String'
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
