//-----------------------------------------------------------------------------
// File: FileFilter.cpp
//-----------------------------------------------------------------------------
// Project: AMW
// Author: P.HG
// Date: 04.06.2024
//
// Description:
// The class that does the filtering and sorting of items for the library tree view.
//-----------------------------------------------------------------------------
#include <AL_Model/BuildOptions.h>
#include "FileFilter.h"

namespace AL_Model
{
    namespace Project
    {
        namespace Model
        {

            //-----------------------------------------------------------------------------
            // Function: FileFilter::FileFilter()
            //-----------------------------------------------------------------------------
            FileFilter::FileFilter(QObject* parent) :
                QSortFilterProxyModel(parent)
                , _FileModel(new FileModel(this))
                , _ProjectPath("")
            {
                m_filters << "v" << "vh" << "sv" << "f" << "c" << "h" << "sdc" << "tcl" << "py" << "bit" << "xml" << "txt" << "log";
                this->setSourceModel(_FileModel.get());

                connect(_FileModel.get(), &QFileSystemModel::directoryLoaded, this, [this](const QString& path) {
                    if (_ProjectPath.isEmpty())
                        return;
                    if (QDir(path).canonicalPath() == QDir(_ProjectPath).canonicalPath())
                        emit rootIndexChanged();
                });
            }


            //-----------------------------------------------------------------------------
            // Function: FileFilter::filterAcceptsRow()
            //-----------------------------------------------------------------------------
            bool FileFilter::filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const
            {
                QString rootPath = _ProjectPath;
                if (rootPath.isEmpty())
                    return false;

                QModelIndex itemIndex = sourceModel()->index(sourceRow, 0, sourceParent);

                //    return true;

                QString filePath = sourceModel()->data(itemIndex, QFileSystemModel::FilePathRole).toString();

                QFileInfo fileInfo(filePath);

                // Directory: allow if it is _LastProjectPath, an ancestor of it, or a subdir of it
                if (fileInfo.isDir()) {

                    for (auto skipPath : _SkipPathList) {
                        if (skipPath == filePath) {
                            return false;
                        }
                    }

                    QString canonicalPath = QDir(filePath).canonicalPath();
                    QString canonicalProject = QDir(rootPath).canonicalPath();

                    // Normalize: no trailing slash so "path/" and "path" compare equal
                    if (canonicalPath.endsWith(QLatin1Char('/')) && canonicalPath.length() > 1)
                        canonicalPath.chop(1);
                    if (canonicalProject.endsWith(QLatin1Char('/')) && canonicalProject.length() > 1)
                        canonicalProject.chop(1);

                    ALOGD("filePath=" << filePath);

                    if (canonicalPath.isEmpty() || canonicalProject.isEmpty())
                        return false;

                    // Same dir, ancestor of project (e.g. /, C:, .../parent), or subdir of project.
                    // Linux root "/" must use prefix "/" — canonicalPath + '/' would become "//".
                    const QString ancestorPrefix = (canonicalPath == QLatin1String("/"))
                        ? QLatin1String("/")
                        : canonicalPath + QLatin1Char('/');

                    return canonicalPath == canonicalProject
                        || canonicalProject.startsWith(ancestorPrefix)
                        || canonicalPath.startsWith(canonicalProject + QLatin1Char('/'));
                }

                QString fileName = fileInfo.fileName();
                if (fileName.compare("Makefile", Qt::CaseInsensitive) == 0
                    || fileName.compare("Make.rules", Qt::CaseInsensitive) == 0)
                    return true;

                // if file extension is match with filter,  it will be allowd
                return m_filters.contains(fileInfo.suffix(), Qt::CaseInsensitive);
            }

            void FileFilter::ChangeProjectPath(const QString& prjPath)
            {
                _ProjectPath = prjPath;
                _FileModel->setRootPath(prjPath);

                _SkipPathList.clear();
                _SkipPathList.append(_ProjectPath + "/sh");
                _SkipPathList.append(_ProjectPath + "/temp");
                _SkipPathList.append(_ProjectPath + "/output");

                emit rootIndexChanged();
                // Qt delivers this signal to connected receivers. In QML, TreeView has rootIndex bound to
                // ModelData.rootIndex; when this signal is emitted, the binding re-evaluates and calls
                // rootIndex() to get the new index. The TreeView then refreshes and displays only the
                // subtree under the new project path.
            }

            QModelIndex FileFilter::rootIndex() const
            {
                QString rootPath = _ProjectPath;
                if (rootPath.isEmpty()) {
                    ALOGD("[FileFilter::rootIndex] _ProjectPath is empty -> invalid QModelIndex");
                    return QModelIndex();
                }

                const QFileInfo pathInfo(rootPath);
                const QString canonicalPath = QDir(rootPath).canonicalPath();
                const QString rootPathFromModel = _FileModel->rootPath();

                QModelIndex sourceIndex = _FileModel->index(rootPath);
                if (!sourceIndex.isValid()) {
                    ALOGD("[FileFilter::rootIndex] sourceIndex invalid"
                        << " rootPath=" << rootPath
                        << " exists=" << pathInfo.exists()
                        << " isDir=" << pathInfo.isDir()
                        << " canonicalPath=" << canonicalPath
                        << " fileModel.rootPath=" << rootPathFromModel);
                    return QModelIndex();
                }

                const QModelIndex proxyIndex = mapFromSource(sourceIndex);
                if (!proxyIndex.isValid()) {
                    ALOGD("[FileFilter::rootIndex] mapFromSource invalid"
                        << " rootPath=" << rootPath
                        << " sourceRow=" << sourceIndex.row()
                        << " sourceColumn=" << sourceIndex.column());
                    return QModelIndex();
                }

                ALOGD("[FileFilter::rootIndex] ok"
                    << " rootPath=" << rootPath
                    << " canonicalPath=" << canonicalPath
                    << " proxyRow=" << proxyIndex.row()
                    << " proxyColumn=" << proxyIndex.column());
                return proxyIndex;
            }

        } // end of 'namespace Model'

    } // end of 'namespace Project'

} //end of 'namespace AL_ViewModel'
