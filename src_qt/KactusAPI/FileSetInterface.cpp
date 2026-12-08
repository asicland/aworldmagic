#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: FileSetInterface.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.09.2020
//
// Description:
// Interface for editing file sets.
//-----------------------------------------------------------------------------

#include "FileSetInterface.h"




//#include <FileBuilderInterface.h>
//#include <FileInterface.h>
#include "FileBuilderInterface.h"
#include "FileInterface.h"

namespace
{
    std::string const FILESET_TYPE = "fileSet";
};

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::FileSetInterface()
    //-----------------------------------------------------------------------------
    FileSetInterface::FileSetInterface(QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> validator,
        QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<ExpressionFormatter> expressionFormatter,
        FileInterface* fileInterface, FileBuilderInterface* fileBuilderInterface):
    ParameterizableInterface(expressionParser, expressionFormatter),
    NameGroupInterface(),
    fileSets_(),
    validator_(validator),
    fileInterface_(fileInterface),
    fileBuilderInterface_(fileBuilderInterface)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::setFileSets()
    //-----------------------------------------------------------------------------
    void FileSetInterface::setFileSets(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::FileSet>>> newFileSets)
    {
        fileSets_ = newFileSets;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getItemIndex()
    //-----------------------------------------------------------------------------
    int FileSetInterface::getItemIndex(std::string const& itemName) const
    {
        if (fileSets_)
        {
            for (int i = 0; i < fileSets_->size(); ++i)
            {
                if (fileSets_->at(i)->name().toStdString() == itemName)
                {
                    return i;
                }
            }
        }

        return -1;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getIndexedItemName()
    //-----------------------------------------------------------------------------
    std::string FileSetInterface::getIndexedItemName(int const& itemIndex) const
    {
        std::string fileSetName = "";
        if (fileSets_ && (itemIndex >= 0 && itemIndex < fileSets_->size()))
        {
            fileSetName = fileSets_->at(itemIndex)->name().toStdString();
        }

        return fileSetName;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::itemCount()
    //-----------------------------------------------------------------------------
    int FileSetInterface::itemCount() const
    {
        if (fileSets_)
        {
            return fileSets_->count();
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getItemNames()
    //-----------------------------------------------------------------------------
    std::vector<std::string> FileSetInterface::getItemNames() const
    {
        std::vector<std::string> names;
        if (fileSets_)
        {
            for (auto fileSet : *fileSets_)
            {
                names.push_back(fileSet->name().toStdString());
            }
        }

        return names;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::setName()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::setName(std::string const& currentName, std::string const& newName)
    {
        QSharedPointer<AL_IPXACTModels::FileSet> editedFileSet = getFileSet(currentName);
        if (editedFileSet && nameHasChanged(newName, currentName))
        {
            QString uniqueNewName = getUniqueName(newName, FILESET_TYPE);

            editedFileSet->setName(uniqueNewName);
            return true;
        }
        else
        {
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getDescription()
    //-----------------------------------------------------------------------------
    std::string FileSetInterface::getDescription(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::FileSet> editedFileSet = getFileSet(itemName);
        if (editedFileSet)
        {
            return editedFileSet->description().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::setDescription()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::setDescription(std::string const& itemName, std::string const& newDescription)
    {
        QSharedPointer<AL_IPXACTModels::FileSet> editedFileSet = getFileSet(itemName);
        if (!editedFileSet)
        {
            return false;
        }

        editedFileSet->setDescription(QString::fromStdString(newDescription));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::validateItems()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::validateItems() const
    {
        for (auto fileSet : *fileSets_)
        {
            if (!validator_->validate(fileSet))
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::itemHasValidName()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::itemHasValidName(std::string const& itemName) const
    {
        QSharedPointer<AL_IPXACTModels::FileSet> fileSet = getFileSet(itemName);
        if (fileSet)
        {
            return validator_->hasValidName(fileSet->name());
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getGroups()
    //-----------------------------------------------------------------------------
    std::vector<std::string> FileSetInterface::getGroups(std::string const& fileSetName) const
    {
        std::vector<std::string> groups;

        QSharedPointer<AL_IPXACTModels::FileSet> selectedFileSet = getFileSet(fileSetName);
        if (selectedFileSet)
        {
            for (auto fileSetGroup : *selectedFileSet->getGroups())
            {
                groups.push_back(fileSetGroup.toStdString());
            }
        }

        return groups;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::setGroups()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::setGroups(std::string const& fileSetName, std::vector<std::string> const& newGroups)
    {
        QSharedPointer<AL_IPXACTModels::FileSet> editedFileSet = getFileSet(fileSetName);
        if (!editedFileSet)
        {
            return false;
        }

        editedFileSet->getGroups()->clear();

        QStringList newFileSetGroups;
        for (auto singleGroup : newGroups)
        {
            newFileSetGroups.append(QString::fromStdString(singleGroup));
        }

        editedFileSet->getGroups()->append(newFileSetGroups);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getDependencies()
    //-----------------------------------------------------------------------------
    std::vector<std::string> FileSetInterface::getDependencies(std::string const& fileSetName) const
    {
        std::vector<std::string> dependencies;

        QSharedPointer<AL_IPXACTModels::FileSet> selectedFileSet = getFileSet(fileSetName);
        if (selectedFileSet)
        {
            for (auto fileSetDependency : *selectedFileSet->getDependencies())
            {
                dependencies.push_back(fileSetDependency.toStdString());
            }
        }

        return dependencies;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::setDependencies()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::setDependencies(std::string const& fileSetName,
        std::vector<std::string> const& newDependencies)
    {
        QSharedPointer<AL_IPXACTModels::FileSet> editedFileSet = getFileSet(fileSetName);
        if (!editedFileSet)
        {
            return false;
        }

        editedFileSet->getDependencies()->clear();

        QStringList newFileSetDependencies;
        for (auto singleDependency : newDependencies)
        {
            newFileSetDependencies.append(QString::fromStdString(singleDependency));
        }

        editedFileSet->getDependencies()->append(newFileSetDependencies);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::addFileSet()
    //-----------------------------------------------------------------------------
    void FileSetInterface::addFileSet(int const& row, std::string const& newFileSetName)
    {
        QString fileSetName = getUniqueName(newFileSetName, FILESET_TYPE);

        QSharedPointer<AL_IPXACTModels::FileSet> newFileSet(new AL_IPXACTModels::FileSet());
        newFileSet->setName(fileSetName);

        fileSets_->insert(row, newFileSet);
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::removeFileSet()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::removeFileSet(std::string const& fileName)
    {
        QSharedPointer<AL_IPXACTModels::FileSet> removedFileSet = getFileSet(fileName);
        if (!removedFileSet)
        {
            return false;
        }

        return fileSets_->removeOne(removedFileSet);
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getFileSet()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::FileSet> FileSetInterface::getFileSet(std::string const& fileSetName) const
    {
        if (fileSets_)
        {
            for (auto fileSet : *fileSets_)
            {
                if (fileSet->name().toStdString() == fileSetName)
                {
                    return fileSet;
                }
            }
        }

        return QSharedPointer<AL_IPXACTModels::FileSet>();
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getFileInterface()
    //-----------------------------------------------------------------------------
    FileInterface* FileSetInterface::getFileInterface() const
    {
        return fileInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getFileBuilderInterface()
    //-----------------------------------------------------------------------------
    FileBuilderInterface* FileSetInterface::getFileBuilderInterface() const
    {
        return fileBuilderInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getAllReferencesToIdInItem()
    //-----------------------------------------------------------------------------
    int FileSetInterface::getAllReferencesToIdInItem(const std::string& itemName, std::string const& valueID) const
    {
        int totalReferencesToParameter = 0;

        QSharedPointer<AL_IPXACTModels::FileSet> selectedFileSet = getFileSet(itemName);
        if (selectedFileSet)
        {
            fileBuilderInterface_->setFileBuilders(selectedFileSet->getDefaultFileBuilders());
            for (auto builder : *selectedFileSet->getDefaultFileBuilders())
            {
                totalReferencesToParameter +=
                    fileBuilderInterface_->getAllReferencesToIdInItem(builder->getFileType().toStdString(), valueID);
            }
        }

        return totalReferencesToParameter;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::getExpressionsInSelectedFileSets()
    //-----------------------------------------------------------------------------
    std::vector<std::string> FileSetInterface::getExpressionsInSelectedFileSets(std::vector<std::string> fileSetNames)
    const
    {
        std::vector<std::string> expressionList;

        for (auto name : fileSetNames)
        {
            QSharedPointer<AL_IPXACTModels::FileSet> currentFileSet = getFileSet(name);

            if (currentFileSet)
            {
                fileBuilderInterface_->setFileBuilders(currentFileSet->getDefaultFileBuilders());
                std::vector<std::string> fileBuilderExpressions =
                    fileBuilderInterface_->getExpressionsInSelectedFileBuilders(fileBuilderInterface_->getItemNames());

                for (auto expression : fileBuilderExpressions)
                {
                    expressionList.push_back(expression);
                }

                fileInterface_->setFiles(currentFileSet->getFiles());
                std::vector<std::string> fileExpressions =
                    fileInterface_->getExpressionsInSelectedFiles(fileInterface_->getItemNames());

                for (auto expression : fileExpressions)
                {
                    expressionList.push_back(expression);
                }
            }
        }

        return expressionList;
    }

    //-----------------------------------------------------------------------------
    // Function: FileSetInterface::fileSetExists()
    //-----------------------------------------------------------------------------
    bool FileSetInterface::fileSetExists(std::string const& fileSetName) const
    {
        QString fileSetNameQ = QString::fromStdString(fileSetName);
        foreach(QSharedPointer<AL_IPXACTModels::FileSet> fileSet, *fileSets_)
        {
            if (fileSet->name() == fileSetNameQ)
            {
                return true;
            }
        }
        return false;
    }

} // end of 'namespace AL_KactusAPI'