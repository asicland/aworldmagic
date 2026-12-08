#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>

//-----------------------------------------------------------------------------
// File: LibraryLoader.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 07.04.2018
//
// Description:
//
//-----------------------------------------------------------------------------

#include "LibraryLoader.h"

#include <AL_Comm/AwmAppLifecycle.h>

namespace AL_KactusAPI
{

namespace
{
    bool ShouldAbortLibraryScan()
    {
        return AwmAppLifecycle::IsApplicationShuttingDown();
    }
}

    //-----------------------------------------------------------------------------
    // Function: LibraryLoader::LibraryLoader()
    //-----------------------------------------------------------------------------
    LibraryLoader::LibraryLoader(MessageMediator* messageChannel) :
        messageChannel_(messageChannel)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: LibraryLoader::parseLibrary()
    //-----------------------------------------------------------------------------
    QVector<LibraryLoader::LoadTarget> LibraryLoader::parseLibrary()
    {
        QVector<LoadTarget> vlnvPaths;
        QStringList xmlFilter(QLatin1String("*.xml"));

        QString location = AwmProperties::Inst()->getDir_GlobalLibrary_Default();
        QDirIterator fileIterator(location, xmlFilter, QDir::Files,
            QDirIterator::Subdirectories | QDirIterator::FollowSymlinks);

        ALOGD("Library/DefaultLocation=[" << location << "]");

        while (fileIterator.hasNext())
        {
            if (ShouldAbortLibraryScan())
            {
                break;
            }

            QString filePath(fileIterator.next());

            if (ShouldAbortLibraryScan())
            {
                break;
            }

            VLNV vlnv = getDocumentVLNV(filePath);
            if (vlnv.isValid())
            {
                vlnvPaths.append(LoadTarget(vlnv, filePath));
            }
        }

        return vlnvPaths;
    }

    QVector<LibraryLoader::LoadTarget> LibraryLoader::parseLibrary(const VLNV& vlnv)
    {
        QVector<LoadTarget> vlnvPaths;
        QSharedPointer<LibraryLoader::LoadTarget> target = nullptr;
        QString location(AwmProperties::Inst()->getDir_GlobalLibrary_Default_vlnv(vlnv));
        QStringList xmlFilter(QLatin1String("*.xml"));
        QDirIterator fileIterator(location, xmlFilter, QDir::Files, QDirIterator::Subdirectories | QDirIterator::FollowSymlinks);

        while (fileIterator.hasNext())
        {
            if (ShouldAbortLibraryScan())
            {
                break;
            }

            QString filePath(fileIterator.next());

            if (ShouldAbortLibraryScan())
            {
                break;
            }

            VLNV vlnv = getDocumentVLNV(filePath);
            if (vlnv.isValid())
            {
                vlnvPaths.append(LoadTarget(vlnv, filePath));
            }
        }

        return vlnvPaths;
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryLoader::clean()
    //-----------------------------------------------------------------------------
    void LibraryLoader::clean(QStringList const& changedDirectories) const
    {
        QStringList libraryLocations = AwmProperties::Inst()->getDir_GlobalLibrary_LocationList();

        for (QString const& changedDirectory : changedDirectories)
        {
            clearDirectoryStructure(changedDirectory, libraryLocations);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryLoader::getDocumentVLNV()
    //-----------------------------------------------------------------------------
    VLNV LibraryLoader::getDocumentVLNV(QString const& path)
    {
        QFile documentFile(path);
        if (!documentFile.open(QFile::ReadOnly))
        {
            messageChannel_->showError(QObject::tr("File %1 could not be read.").arg(path));
            return VLNV();
        }

        QXmlStreamReader documentReader(&documentFile);
        documentReader.readNextStartElement();

        QString type = documentReader.qualifiedName().toString();
        if (type.startsWith(QLatin1String("spirit:")))
        {
            //        messageChannel_->showMessage(QObject::tr("File %1 contains an IP-XACT description not compatible "
            //            "with the 1685-2014 standard and could not be read.").arg(path));
            documentFile.close();
            return VLNV();
        }

        if (!type.startsWith("ipxact:") && !type.startsWith("kactus2:"))
        {
            return VLNV();
        }

        // Find the first element of the VLVN.
        while (documentReader.readNextStartElement() &&
            documentReader.qualifiedName().compare(QLatin1String("ipxact:vendor")) != 0)
        {
            // Empty loop on purpose.
        }

        QString vendor = documentReader.readElementText();

        QMap<QString, QString> vlnvElements;
        for (int i = 0; i < 3; ++i)
        {
            documentReader.readNextStartElement();
            vlnvElements.insert(documentReader.qualifiedName().toString(), documentReader.readElementText());
        }

        documentFile.close();

        QString library(vlnvElements.value(QLatin1String("ipxact:library")));
        QString name(vlnvElements.value(QLatin1String("ipxact:name")));
        QString version(vlnvElements.value(QLatin1String("ipxact:version")));

        VLNV documentVLNV(type, vendor, library, name, version);
        if (!documentVLNV.isValid())
        {
            //        messageChannel_->showError(QObject::tr("File %1 contains an invalid IP-XACT identifier %2:%3:%4:%5.").
            //            arg(path, vendor, library, name, version));
        }

        return documentVLNV;
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryLoader::clearDirectoryStructure()
    //-----------------------------------------------------------------------------
    void LibraryLoader::clearDirectoryStructure(QString const& dirPath, QStringList const& libraryLocations) const
    {
        QDir dir(dirPath);

        while (containsPath(QDir::cleanPath(dir.absolutePath()), libraryLocations))
        {
            QString directoryName = dir.dirName();

            // if not possible to move up anymore (the dir could possibly have been destroyed already).
            if (!dir.cdUp())
            {
                return;
            }

            // if the directory is not empty then it can't be removed and we can stop.
            if (!dir.rmdir(directoryName))
            {
                return;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: LibraryLoader::containsPath()
    //-----------------------------------------------------------------------------
    bool LibraryLoader::containsPath(QString const& path, QStringList const& pathsToSearch) const
    {
        for (QString const& searchPath : pathsToSearch)
        {
            // As long as the path is not the same as search path but still contains the search path,
            // it is a parent directory of the path.
            if (path.contains(searchPath) && path.compare(searchPath) != 0)
            {
                return true;
            }
        }

        // None of the paths to search were contained in the path.
        return false;
    }

}
