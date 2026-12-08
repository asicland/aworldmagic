//-----------------------------------------------------------------------------
// File: FileFilter.h
//-----------------------------------------------------------------------------
// Project: AMW
// Author: P.HG
// Date: 04.06.2024
//
// Description:
// The class that does the filtering and sorting of items for the library tree view.
//-----------------------------------------------------------------------------
#pragma once

#include <AWorldMagicAPI/LibraryFilter.h>

#include <AL_Model/Project/Model/FileModel.h>

namespace AL_Model
{
    namespace Project
    {
        namespace Model
        {
            //-----------------------------------------------------------------------------
            //! The class that does the filtering and sorting of items for the library tree view.
            //-----------------------------------------------------------------------------
            class FileFilter : public QSortFilterProxyModel
            {
                Q_OBJECT
                    Q_PROPERTY(QModelIndex rootIndex READ rootIndex NOTIFY rootIndexChanged)

            private:
                QStringList m_filters;
                QStringList _SkipPathList;
                QSharedPointer<FileModel> _FileModel;
                QString _ProjectPath;

            public:

                /*! The constructor
                 *
                 *      @param [in]  handler    The instance that manages the library.
                 *      @param [in]  parent     The owner of this widget.
                 *
                */
                FileFilter(QObject* parent = nullptr);

                //! The destructor
                virtual ~FileFilter() = default;

                //! No copying
                FileFilter(const FileFilter& other) = delete;

                //! No assignment
                FileFilter& operator=(const FileFilter& other) = delete;

            protected:

                /*! Checks if the row should be shown in the view or not.
                 *
                 *      @param [in]  sourceRow      Specifies the row number of the item
                 *      @param [in]  sourceParent   Specifies the parent of the item.
                 *
                 *      @return True if item is shown, otherwise false.
                */
                virtual bool filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const override final;

            public:
                void ChangeProjectPath(const QString& prjPath);

                QModelIndex rootIndex() const;

            signals:
                void rootIndexChanged();

            };

        } // end of 'namespace Model'

    } // end of 'namespace Project'

} // end of 'namespace AL_ViewModel'