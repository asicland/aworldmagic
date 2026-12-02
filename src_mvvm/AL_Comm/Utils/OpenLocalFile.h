#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Utils
	{
		/*!
		 * Open filePath with the operating system's default application.
		 * Added: 08.10.2026
		 *
		 * Does nothing when filePath is empty or is not an existing file.
		 * The wait cursor wraps QDesktopServices::openUrl, matching
		 * OpenContainingFolder.
		 *
		 * @param [in] filePath Absolute or relative path of the file to open.
		 * @return True when the file exists and the OS open is invoked successfully.
		 */
		AL_COMM_EXPORT bool OpenLocalFile(QString const& filePath);
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
