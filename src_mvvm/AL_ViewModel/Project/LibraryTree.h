#pragma once


#include <AL_ViewModel/Base.h>
#include <AL_ViewModel/Project/LibraryTreeFilter.h>

namespace AL_ViewModel
{
    namespace Project
    {
        class AL_VIEWMODEL_EXPORT LibraryTree : public Base
        {
            Q_OBJECT

        private:
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
            QSharedPointer<LibraryTreeFilter> _Filter;
            QObject* _QmlObject = nullptr; 

            /*!
             * Push project-open state to LibraryTree.qml (avoids QML reading ViewModel props at load).
             * Added: 09.09.2026
             */
            void SyncProjectOpenToQml();

        public:
            explicit LibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

            virtual const QAbstractItemModel* GetModelData();
            virtual void SetupSignal(QObject* qmlObject);

            /*!
             * Whether a project is currently open (Project_Default Dir non-empty).
             * Added: 09.09.2026
             *
             * @return True if project default directory is set.
             */
            bool ProjectOpen() const;

        signals:
            void signalRunComponentWizard(const VLNV& vlnv);

        private slots:
            void slotLeafItemClicked(int row, int column, QVariant modelData);
            void slotLeafItemDoubleClicked(int row, int column, QVariant modelData);
            void slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem);
            /*!
             * Request open of a Project Library XML in the internal editor or OS app.
             * Added: 08.10.2026
             *
             * @param [in] row Tree row of the selected leaf.
             * @param [in] column Tree column of the selected leaf.
             * @param [in] modelData QModelIndex of the selected leaf.
             * @param [in] xmlKind 0 document, 1 bus abstraction.
             * @param [in] openExternally True opens with the OS default application.
             */
            void slotOpenLibraryXmlRequested(int row, int column, QVariant modelData, int xmlKind, bool openExternally);
            void slotOpenContainingFolderRequested(int row, int column, QVariant modelData);
            void slotOpenFolderRequested(int row, int column, QVariant modelData);
            /*!
             * Open Component Wizard for the selected Project Library Component leaf.
             * Added: 02.10.2026
             *
             * Emits signalProjectLibraryComponentWizardRequest (same SSOT as
             * Designer Shell "project component wizard").
             */
            void slotOpenComponentWizard(int row, int column, QVariant modelData);
            void slotDragStarted(int, int, QVariant);
            void slotCopyThisVlnv(int row, int column, QVariant modelData);
            void slotDeleteThisVlnv(int row, int column, QVariant modelData);
            /*!
             * Open the Metro Change VLNV dialog for the selected leaf.
             * Added: 31.08.2026
             * Changed: 31.08.2026 — Emit current VLNV and ProjectLibrary source only;
             * the dialog loads autocomplete from the handler singleton.
             *
             * Uses LibraryItem::getVLNV() so Bus vs Component type is preserved.
             */
            void slotRenameThisVlnv(int row, int column, QVariant modelData);
            /*!
             * Emit Project Library bulk Export.xlsx request for the selected Component.
             * Added: 22.10.2026
             *
             * Ignores non-Component leaves. The Model writes {componentDir}/Export.xlsx.
             *
             * @param [in] row Unused. Kept for the QML tree signal shape.
             * @param [in] column Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             */
            void slotExportComponentToExcel(int row, int column, QVariant modelData);
            /*!
             * Emit Project Library bulk Import from Excel request for the selected Component.
             * Added: 22.10.2026
             *
             * Ignores non-Component leaves. The Model shows the warning and file dialog.
             *
             * @param [in] row Unused. Kept for the QML tree signal shape.
             * @param [in] column Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             */
            void slotImportComponentFromExcel(int row, int column, QVariant modelData);
            // Changed: 06.11.2026 — kind projectPath copies the open project root and ignores the leaf.
            /*!
             * Copy one field of the selected Project Library leaf onto the clipboard.
             * Added: 19.10.2026
             *
             * kind is vlnv, name, xmlPath, folderPath, or projectPath. vlnv, name,
             * xmlPath, and folderPath are built by CopyVlnvFieldToClipboard. The
             * document path is ProjectLibraryHandler::getPath(). Bus and Component
             * types stay as stored. projectPath copies the open project directory
             * and ignores the leaf.
             *
             * @param [in] row       Unused. Kept for the QML tree signal shape.
             * @param [in] column    Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             * @param [in] kind      Which field to copy.
             */
            void slotCopyLeafToClipboardRequested(int row, int column, QVariant modelData, QString const& kind);
            /*!
             * Same as main menu Project > New > IP (signalWindowDialogProjectNewIP).
             * Added: 31.08.2026
             * Changed: 09.09.2026 — No-op when project is closed.
             */
            void slotNewIPRequested();
            /*!
             * Same as main menu Project > New > IO (signalWindowDialogProjectNewIO).
             * Added: 31.08.2026
             * Changed: 09.09.2026 — No-op when project is closed.
             */
            void slotNewIORequested();

            /*!
             * Refresh QML projectOpen after open/close/reload.
             * Added: 09.09.2026
             */
            void slotProjectManualReloadDone();
            /*!
             * Open Design Wrapper for the selected Project Library Component leaf.
             * Added: 27.10.2026
             *
             * Emits signalWindowDialogProjectNewDesignWrapper with LibraryItem::getVLNV().
             * Non-Component leaves are ignored.
             *
             * @param [in] row Unused. Kept for the QML tree signal shape.
             * @param [in] column Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             */
            void slotNewDesignWrapper(int row, int column, QVariant modelData);
            /*!
             * Expand and select a Project Library VLNV after a successful copy.
             * Added: 18.12.2026
             *
             * Calls QML revealItemWithVLNV. Other expanded branches stay expanded.
             *
             * @param [in] vlnv Destination VLNV to focus.
             */
            void slotRevealVlnv(const VLNV& vlnv);
        };
    }

};
