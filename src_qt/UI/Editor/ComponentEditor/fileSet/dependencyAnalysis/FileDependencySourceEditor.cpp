#include <UI/BuildOptions.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>
//-----------------------------------------------------------------------------
// File: FileDependencySourceEditor.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Editor for changing source directories.
//-----------------------------------------------------------------------------

#include "FileDependencySourceEditor.h"
#include <UI/Common/AwmFileDialog.h>


#include <UI/Views/EditableListView/EditableListView.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::FileDependencySourceEditor()
    //-----------------------------------------------------------------------------
    // Changed: 08.12.2026 — Forward the Global Library component XML path to the directory list.
    FileDependencySourceEditor::FileDependencySourceEditor(QString const& basePath, QStringList const& sourceDirs,
                                                           QWidget* parent, QString const& componentXmlPath):
    DirListManager(tr("File set source directories"), basePath, parent, componentXmlPath),
        basePath_(basePath),
        _ComponentXmlPath(componentXmlPath)
    {   
        if (basePath_.endsWith(QLatin1Char('/')) == false)
        {
            basePath_.append(QLatin1Char('/'));
        }

        initialize(sourceDirs);
    }
    
    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::~FileDependencySourceEditor()
    //-----------------------------------------------------------------------------
    FileDependencySourceEditor::~FileDependencySourceEditor()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::getSourceDirectories()
    //-----------------------------------------------------------------------------
    QStringList FileDependencySourceEditor::getSourceDirectories() const
    {
        QStringList directories = items();
        directories.removeAll(QString());

        return directories;   
    }

    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::initialize()
    //-----------------------------------------------------------------------------
    void FileDependencySourceEditor::initialize(QStringList const& items)
    {
        DirListManager::initialize(items);

        disconnect(view_, SIGNAL(addItem(QModelIndex const&)), model_, SLOT(addItem(QModelIndex const&)));
        connect(view_, SIGNAL(addItem(QModelIndex const&)), this, SLOT(addSource()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::addSource()
    // Changed: 13.09.2026 — Linux Qt file dialog via PlatformOptions; Windows native.
    //-----------------------------------------------------------------------------
    void FileDependencySourceEditor::addSource()
    {
        QString newDirectory = QFileDialog::getExistingDirectory(
            this, tr("Choose Source Directory"), basePath_,
            AwmFileDialog::PlatformOptions(QFileDialog::ShowDirsOnly));

        if (newDirectory.isEmpty())
        {
            return;
        }

        newDirectory = QFileInfo(newDirectory).filePath();
        newDirectory = General::getRelativePath(basePath_, newDirectory);

        if (newDirectory.isEmpty())
        {
            newDirectory = QStringLiteral(".");
        }

        if (checkIfSelectedDirectoryHasBeenPreviouslyAdded(newDirectory) == false)
        {
            removeUnnecessaryDirectories(newDirectory);

            QStringList newDirectories = items();
            newDirectories.push_back(newDirectory);
            setItems(newDirectories);
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::checkIfSelectedDirectoryHasBeenPreviouslyAdded()
    //-----------------------------------------------------------------------------------------
    bool FileDependencySourceEditor::checkIfSelectedDirectoryHasBeenPreviouslyAdded(QString const& newDirectory)
    {
        QStringList oldDirectoriesAbs = getAbsoluteDirectories();
        oldDirectoriesAbs.removeAll(QString());

        QString newDirAbs = QFileInfo(General::getAbsolutePath(basePath_, newDirectory)).canonicalFilePath();
    
        // Check if the selected directory is part of any existing directory.
        for (int i = 0; i < oldDirectoriesAbs.count(); ++i)
        {
            if (newDirAbs.startsWith(oldDirectoriesAbs.at(i)))
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::removeUnnecessaryDirectories()
    //-----------------------------------------------------------------------------
    void FileDependencySourceEditor::removeUnnecessaryDirectories(QString const& newDirectory)
    { 
        QString newDirAbs = QFileInfo(General::getAbsolutePath(basePath_, newDirectory)).canonicalFilePath();
        if (newDirAbs.isEmpty())
        {
            return;
        }

        // First change everything to absolute paths.
        QStringList oldDirectoriesAbs =  getAbsoluteDirectories();

        QStringList tempDirectoryList;

        // Checking if unnecessary directories exist in the list.
        for (int i = 0; i < oldDirectoriesAbs.count(); ++i)
        {
            if (oldDirectoriesAbs.at(i).startsWith(newDirAbs) == false)
            {
                tempDirectoryList.append(items().at(i));
            }
        }

        // Update the source directory model.
        setItems(tempDirectoryList);
    }

    //-----------------------------------------------------------------------------
    // Function: FileDependencySourceEditor::getAbsoluteDirectories()
    //-----------------------------------------------------------------------------
    QStringList FileDependencySourceEditor::getAbsoluteDirectories()
    {
        QStringList directories;

        foreach (QString const& directory, items())
        {
            // Changed: 08.12.2026 — Global Library REPO_* is resolved from the component XML directory.
            QString absolutePath;
            if (!_ComponentXmlPath.isEmpty())
            {
                absolutePath = AL_Comm::Props::ResolveGlobalLibraryRepoMacroFilePath(_ComponentXmlPath, directory);
            }
            else
            {
                absolutePath = AL_Comm::Props::ResolveRepoMacroFilePath(directory);
            }
            if (absolutePath.isEmpty())
            {
                absolutePath = General::getAbsolutePath(basePath_, directory);
            }
            directories.push_back(QFileInfo(absolutePath).canonicalFilePath());     
        }

        return directories;
    }

}; // end of 'namespace AL_UI'