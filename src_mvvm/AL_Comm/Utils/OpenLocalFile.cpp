#include <AL_Comm/BuildOptions.h>
#include "OpenLocalFile.h"

namespace AL_Comm
{
	namespace Utils
	{
		//-----
		// Function: AL_Comm::Utils::OpenLocalFile()
		// Date: 08.10.2026
		// Opens an existing file with the OS default application (see header).
		//-----
		bool OpenLocalFile(QString const& filePath)
		{
			if (filePath.isEmpty() || !QFileInfo(filePath).isFile())
			{
				return false;
			}

			QApplication::setOverrideCursor(Qt::WaitCursor);
			bool const opened = QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
			QApplication::restoreOverrideCursor();
			return opened;
		}
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
