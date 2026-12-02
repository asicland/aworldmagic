#include <AL_Comm/BuildOptions.h>
#include "Convert.h"


namespace AL_Comm
{
	namespace Utils
	{
		namespace String
		{

			//-----
			// Function: Convert::JoinLines()
			// Date: 16.11.2026
			// Joins non-empty trimmed lines with ';' (see header).
			//-----
			QString Convert::JoinLines(QString const& text)
			{
				if (text.trimmed().isEmpty())
				{
					return {};
				}

				// Newline-normalized copy so \r\n and \r split the same way as \n. Added: 16.11.2026
				QString normalized = text;
				normalized.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
				normalized.replace(QLatin1Char('\r'), QLatin1Char('\n'));

				// One entry per line; empty parts from consecutive newlines are skipped. Added: 16.11.2026
				const QStringList lines = normalized.split(QLatin1Char('\n'), Qt::SkipEmptyParts);

				// Trimmed non-blank lines kept for the semicolon join. Added: 16.11.2026
				QStringList kept;
				kept.reserve(lines.size());
				for (QString const& line : lines)
				{
					// Trimmed line; whitespace-only lines are dropped. Added: 16.11.2026
					const QString trimmed = line.trimmed();
					if (trimmed.isEmpty())
					{
						continue;
					}
					kept.append(trimmed);
				}

				return kept.join(QLatin1Char(';'));
			}

		} // end of 'namespace String'
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
