/*
 *      Created on: 11.1.2024
 *      Author: P.H.G
 *      Filename: ProjectTreeView.h
 *      Project: AWM
 *      Description :
 *          Exports the selected library items.
 */
#pragma once

#include <UI/BuildOptionsH.h>
#include <UI/Dialogs/ProjectSelectionDialog/ProjectSelectionListItem.h>

using FileList = QVector<QFileInfo>;



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Exports the selected library items.
    //-----------------------------------------------------------------------------
    class AL_UI_EXPORT ProjectExporter : public QObject
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] libraryAccess       Access to the library.
         *      @param [in] dialogParentWidget  Parent widget for the export dialog.
         *      @param [in] parent              The parent object.
         */
        ProjectExporter(AL_KactusAPI::LibraryInterface* libraryAccess,
            QWidget* dialogParentWidget, QObject* parent = nullptr);

        /*!
         *  The destructor.
         */
        virtual ~ProjectExporter() = default;

        //! No copying. No assignment.
        ProjectExporter(const ProjectExporter &other) = delete;
        ProjectExporter &operator=(const ProjectExporter &other) = delete;

        /*!
         * True while a ZIP pack is running (Busy dialog).
         * Added: 14.09.2026
         */
        bool IsBusy() const { return _PackInProgress || (_PackWatcher && _PackWatcher->isRunning()); }

        void requestExportProject(QString const& fileDest, QString const& filePath, QString const& filename);

    public slots:

        /*!
         *  Export a library item and it's subitems to a new location.
         *
         *      @param [in] vlnv    VLNV tag that identifies the top item to export.
         */
        void onExportItem(VLNV const& vlnv);

        /*!
         *  Export a group of items to a new location
         *
         *      @param [in] vlnvs   QList containing the VLNVs that are to be exported.
         */
        void onExportItems(const QString& name, const QList<VLNV> vlnvs);

        void onExportItem();

        void onExportProject();

    
    private:

        //! Struct for collecting document statistics e.g. in export.
        struct DocumentStatistics
        {
            int fileCount = 0;
            int documentCount = 0;
        };

        struct InputSelection
        {
            bool yesToAll = false;
            bool noToAll = false;
        };

        void compressFiles(const QStringList &inputFileNames, const QString &outputFileName);

        /*!
         *  Export the selected objects.
         *
         *      @param [in] exportedItems       The selected items to be exported.
         *      @param [in] destinationPath     The export destination path.
         *
         *      @return The count of the exported items in a pair of 1. VLNVs and 2. files.
         */
    //    DocumentStatistics exportSelectedObjects(QVector<ProjectSelectionListItem*> const& exportedItems,
    //        QString const& destinationPath, const QString& sourcePath);
        DocumentStatistics exportSelectedObjects(QString const& destinationPath, const QString& sourcePath, const QString& filename);

        /*!
         *  Get the selected exported files of the current component.
         *
         *      @param [in] componentIndex  Index of the selected component.
         *      @param [in] exportedItems   List of all the selected export items.
         *
         *      @return List of the exported files of the current component.
         */
        QVector<ProjectSelectionListItem const*> getExportedFilesForComponent(int const& componentIndex,
            QVector<ProjectSelectionListItem*> const& exportedItems) const;

        /*!
         *  Export the selected component document.
         *
         *      @param [in] component               The selected component.
         *      @param [in] exportedComponentFiles  Selected files to be exported with the component.
         *      @param [in] destinationFolder       Destination folder for the export.
         *      @param [in] handledFiles            List of exported files.
         *      @param [in] selections              Selections for overwriting existing files.
         *      @param [in] exportStatistics        Export statistics.
         *
         *      @return True, if the export was a success, false otherwise.
         */
        bool exportComponent(QSharedPointer<AL_IPXACTModels::Component> component,
            QVector<ProjectSelectionListItem const*> exportedComponentFiles, QDir const& destinationFolder,
            FileList& handledFiles, InputSelection & selections, DocumentStatistics& exportStatistics);

        /*!
         *  Change the path of the selected file.
         *
         *      @param [in] file                    The selected file.
         *      @param [in] containingFileSet       File set containing the file.
         *      @param [in] originalComponent       The original component.
         *      @param [in] originalComponentPath   Path to the original component.
         *      @param [in] destinationFolder       Destination folder for the export.
         */
        void changeFilePath(QSharedPointer<AL_IPXACTModels::File> file, QSharedPointer<AL_IPXACTModels::FileSet> containingFileSet,
            QSharedPointer<AL_IPXACTModels::Component> originalComponent, QString const& originalComponentPath,
            QDir const& destinationFolder);

        /*!
         *  Export the selected VLNV object.
         *
         *      @param [in] destinationFolder   Destination folder for the export.
         *      @param [in] vlnv                VLNV of the exported item.
         *      @param [in] handledFiles        List of the files that have been handled.
         *      @param [in] selections          Container for yes/no to all status.
         *
         *      @return True, if the selected VLNV object was exported, false otherwise.
         */
        bool exportObject(QDir const& destinationFolder, VLNV const& vlnv, FileList& handledFiles,
            InputSelection &selections);
    
        /*!
         *  Copy a single file.
         *
         *      @param [in] itemType                Type of the copied file.
         *      @param [in] source                  The source file to be copied
         *      @param [in] containingVLNV          VLNV of the containing document.
         *      @param [in/out] targetDirectory     The directory where the file is copied to.
         *      @param [in/out] handledFiles        List of files that have been copied
         *      @param [in/out] yesToAll            Info if user has selected "yes to all" to overwrite
         *      @param [in/out] noToAll             Info is user has selected "No to all" to overwrite
         *
         *      @return True, if the file was copied, false otherwise.
         */
        bool copyFile(ProjectSelectionListItem::ItemType itemType, QFileInfo const& source, VLNV const& containingVLNV,
            QDir& targetDirectory, FileList& handledFiles, InputSelection& selections);

        /*!
         *  Set the action for overwriting an existing file.
         *
         *      @param [in] targetFileName  Name of the selected file.
         *      @param [in] selections      Selections made for overwriting an existing file.
         *
         *      @return True, if the existing file is to be overwritten, false otherwise.
         */
        bool setActionForExistingFile(QString const& targetFileName, InputSelection& selections) const;

        /*!
         *  Create the export message.
         *
         *      @param [in] vlnvCount           The amount of exported VLNV items.
         *      @param [in] fileCount           The amount of exported files.
         *      @param [in] destinationPath     The export destination.
         *
         *      @return The constructed export message.
         */
        QString createExportMessage(DocumentStatistics const& exportStatistics, QString const& destinationPath) const;

        /*!
         * Password card, Busy, then Concurrent PackNamedFolder into zipPath.
         * Added: 14.09.2026
         * Changed: 15.09.2026 — First argument is the full .zip path from Save dialog.
         */
        void StartPack(QString const& zipPath, QString const& sourcePath, QString const& folderName);

        //! Worker result for Project Export ZIP. Added: 14.09.2026
        struct PackResult
        {
            bool success = false;
            QString errorMessage;
            QString zipPath;
        };

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

    
        //! Access to the library.
        AL_KactusAPI::LibraryInterface* libraryAccess_;

        //! Parent widget for the export dialog.
        QWidget* dialogParentWidget_;

        //! Watcher for tar+zip pack on a worker thread. Added: 14.09.2026
        QFutureWatcher<PackResult>* _PackWatcher;
        //! True while Export ZIP Busy is shown. Added: 14.09.2026
        bool _PackInProgress;

    signals:
        //! Emitted when a pack job ends or the user cancels. Added: 14.09.2026
        void signalExportFinished(bool success);

    private slots:
        /*!
         * Hide Busy and show Export success or error.
         * Added: 14.09.2026
         */
        void slotPackFinished();
    };

}; // end of 'namespace AL_UI'


