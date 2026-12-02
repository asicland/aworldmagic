#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Utils
	{
		/*!
		 * Verilog module name for a project-design library.
		 * Added: 23.10.2026
		 *
		 * subplat0 and subplat1 are prefixed with the library name. Other
		 * libraries leave the caller's module name unchanged.
		 */
		class DesignVerilogModuleName
		{
		public:
			/*!
			 * Module name override for subplat0 and subplat1.
			 * Added: 23.10.2026
			 *
			 * The stored library is compared case-insensitively and written in
			 * lowercase. The component name is the VLNV name, not an instance name.
			 *
			 * @param [in] library        Component VLNV library.
			 * @param [in] componentName  Component VLNV name.
			 * @return library_componentName for subplat0 or subplat1, otherwise empty.
			 */
			static QString ForLibrary(QString const& library, QString const& componentName)
			{
				QString const normalizedLibrary = library.trimmed().toLower();
				if (normalizedLibrary == QStringLiteral("subplat0")
					|| normalizedLibrary == QStringLiteral("subplat1"))
				{
					return normalizedLibrary + QLatin1Char('_') + componentName;
				}

				return QString();
			}
		};
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
