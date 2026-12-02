#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Utils
	{
		/*!
		 * Open the folder that contains path in the OS file manager.
		 * Added: 05.10.2026
		 *
		 * path may be a file or a directory. The opened folder is always
		 * QFileInfo::absolutePath() of path, so a file opens its directory and
		 * a directory opens its parent. Does nothing when that folder is missing.
		 *
		 * @param [in] path File or directory whose containing folder should open.
		 * @return True when the resolved folder exists and the OS open is invoked.
		 */
		AL_COMM_EXPORT bool OpenContainingFolder(QString const& path);
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
