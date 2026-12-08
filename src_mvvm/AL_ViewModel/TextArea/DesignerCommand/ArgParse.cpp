#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{

			//-----
			// Function: ArgParse::StripOptionalQuotes()
			// Date: 17.09.2026
			// Remove one pair of surrounding double quotes from -key=value values.
			//-----
			QString ArgParse::StripOptionalQuotes(QString value)
			{
				if (value.size() >= 2
					&& value.front() == QLatin1Char('"')
					&& value.back() == QLatin1Char('"'))
				{
					return value.mid(1, value.size() - 2);
				}
				return value;
			}

			//-----
			// Function: ArgParse::ParseDashKeyValues()
			// Changed: 05.10.2026 — flagKeys accept bare -key as "true" and reject -key=value.
			// Date: 17.09.2026
			// Parse argv[startIndex..] as -key=value (optional quotes; keys lowercased).
			//-----
			DashParseResult ArgParse::ParseDashKeyValues(
				int argc,
				const char* argv[],
				int startIndex,
				QSet<QString> const& allowedKeys,
				QSet<QString> const& flagKeys)
			{
				DashParseResult out;
				for (int i = startIndex; i < argc; ++i)
				{
					if (argv[i] == nullptr)
					{
						out.Ok = false;
						out.Error = QStringLiteral(
							"Expected -key=value, got null argument.\n"
							"Type help for usage.");
						return out;
					}
					QString const raw = QString::fromUtf8(argv[i]).trimmed();
					if (!raw.startsWith(QLatin1Char('-')))
					{
						out.Ok = false;
						out.Error = QStringLiteral(
							"Expected -key=value, got: %1\n"
							"Type help for usage.")
							.arg(raw);
						return out;
					}
					int const eq = raw.indexOf(QLatin1Char('='));
					// Changed: 05.10.2026 — Bare -key is "true" only when the key is listed in flagKeys.
					if (eq < 0)
					{
						QString const flagKey = raw.mid(1).trimmed().toLower();
						if (flagKey.isEmpty() || !flagKeys.contains(flagKey))
						{
							out.Ok = false;
							out.Error = QStringLiteral(
								"Expected -key=value, got: %1\n"
								"Type help for usage.")
								.arg(raw);
							return out;
						}
						out.Values.insert(flagKey, QStringLiteral("true"));
						continue;
					}
					if (eq <= 1)
					{
						out.Ok = false;
						out.Error = QStringLiteral(
							"Expected -key=value, got: %1\n"
							"Type help for usage.")
							.arg(raw);
						return out;
					}
					QString const key = raw.mid(1, eq - 1).trimmed().toLower();
					// Changed: 05.10.2026 — A declared flag key rejects any -key=value form.
					if (flagKeys.contains(key))
					{
						out.Ok = false;
						out.Error = QStringLiteral(
							"Flag option -%1 does not take a value, got: %2\n"
							"Type help for usage.")
							.arg(key, raw);
						return out;
					}
					QString const value = StripOptionalQuotes(raw.mid(eq + 1));

					if (!allowedKeys.isEmpty() && !allowedKeys.contains(key))
					{
						out.Ok = false;
						out.Error = QStringLiteral(
							"Unknown option: -%1\n"
							"Type help for usage.")
							.arg(key);
						return out;
					}
					out.Values.insert(key, value);
				}
				return out;
			}

		} // namespace DesignerCommand
	} // namespace TextArea
} // namespace AL_ViewModel
