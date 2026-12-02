#include <AL_Comm/BuildOptions.h>
#include "Sh.h"


namespace AL_Comm
{
	namespace Utils
	{
		namespace String
		{

			//-----
			// Function: Sh::GenExportString()
			// Date: 23.11.2026
			// Linux is "export KEY=VALUE". Windows is "set KEY=VALUE&".
			// appendSemicolon adds a trailing ';'. An empty key returns empty.
			//-----
			QString Sh::GenExportString(EOS os, QString const& keyName, QString const& valueName, bool appendSemicolon)
			{
				if (keyName.isEmpty())
				{
					return {};
				}

				// OS assignment. The Windows '&' stays even when the semicolon is omitted. Added: 23.11.2026
				QString text;
				if (os == EOS::Windows)
				{
					text = QStringLiteral("set %1=%2").arg(keyName, valueName);
				}
				else
				{
					text = QStringLiteral("export %1=%2").arg(keyName, valueName);
				}

				if (appendSemicolon)
				{
					if (os == EOS::Windows)
						text += QLatin1Char('&');
					else
						text += QLatin1Char(';');
				}
				return text;
			}

			//-----
			// Function: Sh::GenRunShCommand()
			// Date: 23.11.2026
			// Linux is "source PATH". Windows is "call PATH". An empty path returns empty.
			//-----
			QString Sh::GenRunShCommand(EOS os, QString const& shPathFileName)
			{
				if (shPathFileName.isEmpty())
				{
					return {};
				}

				if (os == EOS::Windows)
				{
					return QStringLiteral("call %1").arg(shPathFileName);
				}
				else
				{
					return QStringLiteral("source %1").arg(shPathFileName);
				}
			}

			//-----
			// Function: Sh::GenFileExistsCheckCommand()
			// Date: 26.11.2026
			// Linux uses bash [ -f ]. Windows uses cmd if exist. Both print OK or MISSING.
			// An empty path returns empty.
			//-----
			QString Sh::GenFileExistsCheckCommand(EOS os, QString const& pathFileName)
			{
				if (pathFileName.isEmpty())
				{
					return {};
				}

				if (os == EOS::Windows)
				{
					return QStringLiteral("if exist \"%1\" (echo OK) else (echo MISSING)")
						.arg(pathFileName);
				}
				else
				{
					return QStringLiteral("[ -f '%1' ] && echo OK || echo MISSING")
						.arg(pathFileName);
				}
			}

		} // end of 'namespace String'
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
