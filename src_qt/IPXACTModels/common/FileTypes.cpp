#include <IPXACTModels/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileTypes.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 10.09.2015
//
// Description:
// NameSpace FileTypes is used to store functions related to file types.
//-----------------------------------------------------------------------------

#include "FileTypes.h"

namespace AL_IPXACTModels
{

	//-----------------------------------------------------------------------------
	// Function: FileTypes::isIpXactFileType()
	//-----------------------------------------------------------------------------
	bool FileTypes::isIpXactFileType( const QString& fileType )
	{
		for (unsigned int i = 0; i < FileTypes::FILE_TYPE_COUNT; ++i)
		{
			if (QString(FileTypes::FILE_TYPES[i]) == fileType)
			{
				return true;
			}
		}
		return false;
	}

	//-----------------------------------------------------------------------------
	// Function: FileTypes::getFileTypes()
	//-----------------------------------------------------------------------------
	QStringList FileTypes::getFileTypes( QSettings& settings, const QString& fileSuffix )
	{
		QStringList types;

		settings.beginGroup(QStringLiteral("FileTypes"));
		foreach (QString const& type, settings.childGroups())
		{
			QString extensions = settings.value(type + QStringLiteral("/Extensions")).toString();

	#if (QT_VERSION >= QT_VERSION_CHECK(5, 11, 0))
			foreach (QString const& extension, extensions.split(QLatin1Char(';'), Qt::SkipEmptyParts))
	#else		
			foreach (QString const& extension, extensions.split(QLatin1Char(';'), QString::SkipEmptyParts))     //. not surported Qt5.11. 부터 지원
	#endif		
			{
				if (extension.compare(fileSuffix, Qt::CaseInsensitive) == 0)
				{
					types.append(type);
				}
			}
		}
		settings.endGroup();

		return types;
	}

	//-----------------------------------------------------------------------------
	// Function: generaldeclarations::getFileTypes()
	//-----------------------------------------------------------------------------
	QStringList FileTypes::getFileTypes( QSettings& settings, const QFileInfo& file )
	{
		return FileTypes::getFileTypes(settings, file.suffix());
	}

	// Changed: 13.09.2026 — Map .sdc (case-insensitive) to EFileIdx::SDC for File set persist.
	FileTypes::EFileIdx FileTypes::GetFileTypeIdWithFileExtenstion(const QString filePathName)
	{
		EFileIdx eIdx = EFileIdx::unknown;

		if (filePathName.endsWith(QLatin1String(".v")))
		{
			eIdx = EFileIdx::verilogSource;
		}
		else if (filePathName.endsWith(QLatin1String(".vh")))
		{
			eIdx = EFileIdx::verilogSource;
		}
		// Changed: 13.09.2026 — Map Synopsys Design Constraints to IP-XACT SDC
		// so File set drop/add persists <ipxact:fileType>SDC</ipxact:fileType>.
		else if (filePathName.endsWith(QLatin1String(".sdc"), Qt::CaseInsensitive))
		{
			eIdx = EFileIdx::SDC;
		}

		return eIdx;
	}

	const QString& FileTypes::GetFileTypeStringWithFileExtenstion(const QString filePathName)
	{
		EFileIdx eIdx = GetFileTypeIdWithFileExtenstion(filePathName);
		return GetFileTypeString(eIdx);
	}

	const QString& FileTypes::GetFileTypeString(EFileIdx eIdx)
	{
		int iIdx = (int)eIdx;
		Q_ASSERT((iIdx >= 0) && (iIdx < (int)EFileIdx::unknown));
		return FILE_TYPES[iIdx];
	}

	bool FileTypes::IsValid(EFileIdx eIdx)
	{
		int iIdx = (int)eIdx;
		return ((iIdx >= 0) && (iIdx < (int)EFileIdx::unknown));
	}

} // namespace AL_IPXACTModels
