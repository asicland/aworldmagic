//-----------------------------------------------------------------------------
// File: DirListManagerModel.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 26.04.2013
//
// Description:
// The model which re-implements the validity check of dir paths.
//-----------------------------------------------------------------------------
#include <UI/BuildOptions.h>
#include <AL_Comm/Props/RepoMacroPathResolve.h>

#include "DirListManagerModel.h"

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: dirlistmanagermodel::DirListManagerModel()
    //-----------------------------------------------------------------------------
    // Changed: 08.12.2026 — Store the Global Library component XML path for REPO_* checks.
    DirListManagerModel::DirListManagerModel(QString const& basePath, QStringList const& items, QObject* parent,
        QString const& componentXmlPath):
    ListManagerModel(items, parent),
        basePath_(basePath),
        _ComponentXmlPath(componentXmlPath)
    {
        if (!basePath_.endsWith(QLatin1Char('/')))
        {
            basePath_.append(QLatin1Char('/'));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: dirlistmanagermodel::~DirListManagerModel()
    //-----------------------------------------------------------------------------
    DirListManagerModel::~DirListManagerModel()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: dirlistmanagermodel::data()
    //-----------------------------------------------------------------------------
    QVariant DirListManagerModel::data(QModelIndex const& index, int role) const
    {
        if (!index.isValid())
        {
            return QVariant();
        }

        // if there are items to display then check the validity of them
        else if (role == Qt::ForegroundRole && items_.isEmpty() == false)
        {
            if (directoryExistsForPath(items_.at(index.row())))
            {
                return KactusColors::REGULAR_TEXT;
            }
            else
            {
                return KactusColors::ERROR;
            }
        }

        else if (role == Qt::DecorationRole && !items_.isEmpty())
        {
            if (directoryExistsForPath(items_.at(index.row())) == false)
            {
                return QIcon(QPixmap(":/resources/Res/exclamation.png"));
            }
            else
            {
                return QVariant();
            }
        }

        // other than fore ground role use the base class implementation
        else
        {
            return ListManagerModel::data(index, role);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: dirlistmanagermodel::directoryExistsForItem()
    //-----------------------------------------------------------------------------
    bool DirListManagerModel::directoryExistsForPath(QString const& relativePath) const
    {
        // Changed: 08.12.2026 — A component XML path means Global Library REPO_* under that file's directory.
        QString absDirPath;
        if (!_ComponentXmlPath.isEmpty())
        {
            absDirPath = AL_Comm::Props::ResolveGlobalLibraryRepoMacroFilePath(_ComponentXmlPath, relativePath);
        }
        else
        {
            absDirPath = AL_Comm::Props::ResolveRepoMacroFilePath(relativePath);
        }
        if (absDirPath.isEmpty())
        {
            absDirPath = General::getAbsolutePath(basePath_, relativePath);
        }

        return QFileInfo(absDirPath).exists();
    }

}; // end of 'namespace AL_UI'
