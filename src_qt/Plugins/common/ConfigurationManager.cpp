#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ConfigurationManager.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 21.04.2023
//
// Description:
// Manager for storing and restoring editor configurations.
//-----------------------------------------------------------------------------

#include "ConfigurationManager.h"







namespace AL_Plugins
{

namespace
{
    //! Identifier for configuration file set name.
    const QString CONFIGURATIONFILESETNAME = "configurations";

    //! File type for JSON files.
    const QString JSONFILETYPE = "json";

};

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::ConfigurationManager()
//-----------------------------------------------------------------------------
ConfigurationManager::ConfigurationManager(AL_KactusAPI::LibraryInterface* library) :
library_(library)
{

}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getConfigurationDocument()
//-----------------------------------------------------------------------------
QJsonDocument ConfigurationManager::getConfigurationDocument(QSharedPointer<AL_IPXACTModels::Component> component, QString const& fileTypeName)
{
    QSharedPointer<AL_IPXACTModels::FileSet> configurationFileSet = getConfigurationFileSet(component);
    if (configurationFileSet)
    {
        QSharedPointer<AL_IPXACTModels::File> configurationFileItem = getConfigurationFile(configurationFileSet, fileTypeName);
        if (configurationFileItem)
        {
            QString componentPath = library_->getDirectoryPath(component->getVlnv()) + "/";
            QString configurationFilePath = General::getAbsolutePath(componentPath, configurationFileItem->name());

            QFile configurationFile(configurationFilePath);

            if (!configurationFile.open(QFile::ReadOnly))
            {
                printError("Could not open configuration file " + configurationFilePath);
            }
            else
            {
                QJsonDocument configurationDocument = QJsonDocument::fromJson(configurationFile.readAll());
                return configurationDocument;
            }
        }
    }

    return QJsonDocument();
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getPathToConfigurationFile()
//-----------------------------------------------------------------------------
QString ConfigurationManager::getPathToConfigurationFile(QSharedPointer<AL_IPXACTModels::Component> component, QString const& fileExtension)
{
    QSharedPointer<AL_IPXACTModels::File> configurationFileItem = getOrCreateConfigurationFile(component, fileExtension);
    QString componentPath = library_->getDirectoryPath(component->getVlnv()) + "/";
    QString configurationFilePath = General::getAbsolutePath(componentPath, configurationFileItem->name());

    return configurationFilePath;
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getOrCreateConfigurationFile()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::File> ConfigurationManager::getOrCreateConfigurationFile(QSharedPointer<AL_IPXACTModels::Component> containingComponent, QString const& fileTypeName)
{
    QSharedPointer<AL_IPXACTModels::FileSet> configurationFileSet = getOrCreateConfigurationFileSet(containingComponent);
    QSharedPointer<AL_IPXACTModels::File> configurationFileItem = getConfigurationFile(configurationFileSet, fileTypeName);
    if (!configurationFileItem)
    {
        QString configurationFileName = containingComponent->getVlnv().getName() + "." + containingComponent->getVlnv().getVersion() + "_" + fileTypeName + "." + JSONFILETYPE;

        configurationFileItem = QSharedPointer<AL_IPXACTModels::File>(new AL_IPXACTModels::File(configurationFileName));
        configurationFileItem->getFileTypes()->append(JSONFILETYPE);

        configurationFileSet->getFiles()->append(configurationFileItem);
    }

    return configurationFileItem;
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getOrCreateConfigurationFileSet()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::FileSet> ConfigurationManager::getOrCreateConfigurationFileSet(QSharedPointer<AL_IPXACTModels::Component> containingComponent)
{
    QSharedPointer<AL_IPXACTModels::FileSet> configurationFileSet = getConfigurationFileSet(containingComponent);
    if (!configurationFileSet)
    {
        configurationFileSet = QSharedPointer<AL_IPXACTModels::FileSet>(new AL_IPXACTModels::FileSet(CONFIGURATIONFILESETNAME));
        containingComponent->getFileSets()->append(configurationFileSet);
    }

    return configurationFileSet;
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getConfigurationFileSet()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::FileSet> ConfigurationManager::getConfigurationFileSet(QSharedPointer<AL_IPXACTModels::Component> targetComponent)
{
    for (auto fileSet : *targetComponent->getFileSets())
    {
        if (fileSet->name() == CONFIGURATIONFILESETNAME)
        {
            return fileSet;
        }
    }

    return QSharedPointer<AL_IPXACTModels::FileSet>();
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getConfigurationFile()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::File> ConfigurationManager::getConfigurationFile(QSharedPointer<AL_IPXACTModels::FileSet> configurationFileSet, QString const& fileType)
{
    if (configurationFileSet)
    {
        for (auto containedFile : *configurationFileSet->getFiles())
        {
            if (containedFile->name().contains(fileType))
            {
                return containedFile;
            }
        }
    }

    return QSharedPointer<AL_IPXACTModels::File>();
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::getLibrary()
//-----------------------------------------------------------------------------
AL_KactusAPI::LibraryInterface* ConfigurationManager::getLibrary() const
{
    return library_;
}

//-----------------------------------------------------------------------------
// Function: ConfigurationManager::writeModelToFile()
//-----------------------------------------------------------------------------
void ConfigurationManager::writeModelToFile(QSharedPointer<AL_IPXACTModels::Component> component)
{
    library_->writeModelToFile(component);
}

} // namespace AL_Plugins
