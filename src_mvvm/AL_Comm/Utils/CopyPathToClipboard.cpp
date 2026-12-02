#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include "CopyPathToClipboard.h"

namespace AL_Comm
{
	namespace Utils
	{
		//-----
		// Function: AL_Comm::Utils::CopyPathToClipboard()
		// Date: 16.10.2026
		// Builds one path string and writes it to the application clipboard.
		//-----
		bool CopyPathToClipboard(
			QString const& path,
			ClipboardPathKind kind,
			QString const& baseDir)
		{
			if (path.isEmpty())
			{
				return false;
			}

			QFileInfo const info(path);
			// Clipboard text for the requested kind. Added: 16.10.2026
			QString text;

			if (kind == ClipboardPathKind::FullPath)
			{
				text = QDir::cleanPath(info.absoluteFilePath());
			}
			else if (kind == ClipboardPathKind::FileName)
			{
				text = info.fileName();
			}
			else if (kind == ClipboardPathKind::RelativePath)
			{
				if (baseDir.isEmpty())
				{
					return false;
				}

				// Absolute path and project root, both with '/' separators. Added: 16.10.2026
				QString const absolute = QDir::cleanPath(info.absoluteFilePath());
				QString const base = QDir::cleanPath(baseDir);
				text = QDir(base).relativeFilePath(absolute);
				if (text.isEmpty() || text.startsWith(QLatin1String("..")))
				{
					return false;
				}
			}
			else if (kind == ClipboardPathKind::FolderPath)
			{
				text = QDir::cleanPath(info.absolutePath());
			}

			if (text.isEmpty())
			{
				return false;
			}

			QClipboard* clipboard = QGuiApplication::clipboard();
			if (clipboard == nullptr)
			{
				return false;
			}

			clipboard->setText(text);
			return true;
		}

		//-----
		// Function: AL_Comm::Utils::CopyVlnvFieldToClipboard()
		// Date: 19.10.2026
		// Writes VLNV, Name, XML Path, or Folder Path for a library leaf.
		//-----
		bool CopyVlnvFieldToClipboard(
			VLNV const& vlnv,
			QString const& documentPath,
			QString const& kind)
		{
			if (!vlnv.isValid())
			{
				return false;
			}

			// Field text for the QML kind token. Added: 19.10.2026
			QString text;
			if (kind == QLatin1String("vlnv"))
			{
				text = vlnv.toString();
			}
			else if (kind == QLatin1String("name"))
			{
				text = vlnv.getName();
			}
			else if (kind == QLatin1String("xmlPath"))
			{
				if (documentPath.isEmpty())
				{
					return false;
				}

				text = QDir::cleanPath(QFileInfo(documentPath).absoluteFilePath());
			}
			else if (kind == QLatin1String("folderPath"))
			{
				if (documentPath.isEmpty())
				{
					return false;
				}

				text = QDir::cleanPath(QFileInfo(documentPath).absolutePath());
			}
			else
			{
				return false;
			}

			if (text.isEmpty())
			{
				return false;
			}

			QClipboard* clipboard = QGuiApplication::clipboard();
			if (clipboard == nullptr)
			{
				return false;
			}

			clipboard->setText(text);
			return true;
		}

		//-----
		// Function: AL_Comm::Utils::CopyProjectPathToClipboard()
		// Date: 06.11.2026
		// Copies the open project directory with '/' separators.
		//-----
		bool CopyProjectPathToClipboard()
		{
			AwmProperties* props = AwmProperties::Inst();
			if (props == nullptr)
			{
				return false;
			}

			// Open project root. Empty when no project is open. Added: 06.11.2026
			QSharedPointer<AL_Comm::Props::Project::Default const> const projectRoot = props->Project_Default();
			if (projectRoot.isNull())
			{
				return false;
			}

			QString const text = QDir::cleanPath(projectRoot->Dir());
			if (text.isEmpty())
			{
				return false;
			}

			QClipboard* clipboard = QGuiApplication::clipboard();
			if (clipboard == nullptr)
			{
				return false;
			}

			clipboard->setText(text);
			return true;
		}
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
