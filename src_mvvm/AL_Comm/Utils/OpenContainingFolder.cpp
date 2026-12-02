#include <AL_Comm/BuildOptions.h>
#include "OpenContainingFolder.h"

namespace AL_Comm
{
	namespace Utils
	{
		//-----
		// Function: AL_Comm::Utils::OpenContainingFolder()
		// Date: 05.10.2026
		// Opens the directory that contains path (see header).
		//-----
		bool OpenContainingFolder(QString const& path)
		{
			if (path.isEmpty())
			{
				return false;
			}

			// Parent of a file, or parent of a directory. Added: 05.10.2026
			QString const folder = QFileInfo(path).absolutePath();
			if (folder.isEmpty() || !QDir(folder).exists())
			{
				return false;
			}

			QApplication::setOverrideCursor(Qt::WaitCursor);
			bool const opened = QDesktopServices::openUrl(QUrl::fromLocalFile(folder));
			QApplication::restoreOverrideCursor();
			return opened;
		}
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
