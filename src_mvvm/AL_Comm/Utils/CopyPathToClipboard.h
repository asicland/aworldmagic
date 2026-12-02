#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Utils
	{
		/*!
		 * Which path text CopyPathToClipboard writes to the clipboard.
		 * Added: 16.10.2026
		 *
		 * FullPath and FolderPath use '/' separators. RelativePath is relative
		 * to baseDir. FileName is QFileInfo::fileName() only.
		 */
		enum class ClipboardPathKind
		{
			FullPath,
			FileName,
			RelativePath,
			FolderPath
		};

		/*!
		 * Copy one path form of path onto the application clipboard.
		 * Added: 16.10.2026
		 *
		 * Does nothing when path is empty, the chosen text is empty, or
		 * RelativePath cannot be expressed under baseDir. An empty or missing
		 * clipboard is left unchanged.
		 *
		 * @param [in] path    File or directory path. Relative paths are resolved.
		 * @param [in] kind    Which text to copy.
		 * @param [in] baseDir Project root used only for ClipboardPathKind::RelativePath.
		 * @return True when clipboard text was set.
		 */
		AL_COMM_EXPORT bool CopyPathToClipboard(
			QString const& path,
			ClipboardPathKind kind,
			QString const& baseDir = QString());

		/*!
		 * Copy one field of a library leaf onto the application clipboard.
		 * Added: 19.10.2026
		 *
		 * kind is vlnv, name, xmlPath, or folderPath. VLNV is
		 * vendor:library:name:version. Name is VLNV::getName(). XML Path and
		 * Folder Path use documentPath with '/' separators. VLNV and Name copy
		 * even when documentPath is empty. XML Path and Folder Path leave the
		 * clipboard unchanged when documentPath is empty.
		 *
		 * @param [in] vlnv         Leaf VLNV. Invalid VLNV copies nothing.
		 * @param [in] documentPath Absolute path of the leaf document, or empty.
		 * @param [in] kind         Which field to copy.
		 * @return True when clipboard text was set.
		 */
		AL_COMM_EXPORT bool CopyVlnvFieldToClipboard(
			VLNV const& vlnv,
			QString const& documentPath,
			QString const& kind);

		/*!
		 * Copy the open project directory onto the application clipboard.
		 * Added: 06.11.2026
		 *
		 * The text is QDir::cleanPath of AwmProperties::Project_Default()->Dir(),
		 * so separators are '/'. A missing properties instance, a null project,
		 * or an empty directory leaves the clipboard unchanged.
		 *
		 * @return True when clipboard text was set.
		 */
		AL_COMM_EXPORT bool CopyProjectPathToClipboard();
	} // end of 'namespace Utils'
} // end of 'namespace AL_Comm'
