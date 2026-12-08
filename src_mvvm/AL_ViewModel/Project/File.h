#pragma once


#include <AL_ViewModel/Base.h>

namespace AL_ViewModel
{
    namespace Project
    {
        class AL_VIEWMODEL_EXPORT File : public Base
        {
            Q_OBJECT

        private:
            QObject* _QmlObject;
            QSharedPointer<QSortFilterProxyModel> _Filter;

        public:
            explicit File(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

            virtual const QAbstractItemModel* GetModelData();
            virtual void SetupSignal(QObject* qmlObject);

        private:
            QString ConvertToPathFileName(QVariant modelData);

        private slots:
            void slotLeafItemClicked(int row, int column, QVariant modelData);
            /*!
             * Start a file-URL drag for a Prj-File leaf so FileSet Files can add it.
             * Added: 23.11.2026
             *
             * The payload is text/uri-list with one local file URL. Directories are ignored.
             * FilesModel::dropMimeData stores the path as $(REPO_*) or an XML-relative path.
             *
             * @param [in] row       Unused. Kept for the QML tree signal shape.
             * @param [in] column    Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             */
            void slotDragStarted(int row, int column, QVariant modelData);
            void slotAwmPropProjectDefaultChanged(const QString& newPath);
            void slotOpenFolderRequested(int row, int column, QVariant modelData);
            void slotRevealTestCase(const QString& tcName);
            /*!
             * Reveal an absolute folder/file path in the Prj-File tree.
             * Added: 13.09.2026
             *
             * @param [in] absolutePathUnderProject Absolute path under Project_Default()->Dir().
             */
            void slotRevealPath(const QString& absolutePathUnderProject);

            /*!
             * Copy a Prj-File leaf path onto the clipboard.
             * Added: 16.10.2026
             *
             * kind is fullPath, fileName, relativePath, or folderPath.
             * Relative Path uses Project_Default()->Dir() as the base.
             * The text is built by AL_Comm::Utils::CopyPathToClipboard.
             *
             * @param [in] row       Unused. Kept for the QML tree signal shape.
             * @param [in] column    Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             * @param [in] kind      Which path form to copy.
             */
            void slotCopyPathToClipboardRequested(int row, int column, QVariant modelData, QString const& kind);

        }; // end of 'class AL_VIEWMODEL_EXPORT File : public Base'

    }; //end of 'namespace Project'

}; // end of 'namespace AL_ViewModel'
