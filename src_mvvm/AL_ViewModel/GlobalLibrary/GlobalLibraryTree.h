#pragma once


#include <AL_ViewModel/Base.h>


namespace AL_ViewModel
{
    class AL_VIEWMODEL_EXPORT GlobalLibraryTree : public Base
    {
        Q_OBJECT

    private:
        QObject* _QmlObject;

    public:
        explicit GlobalLibraryTree(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject *parent);

        virtual const QAbstractItemModel* GetModelData() override;
        virtual void SetupSignal(QObject* qmlObject) override;
        
    signals:
        void signalRunComponentWizard(const VLNV& vlnv);

    public slots:
        void slotLeafItemClicked(int row, int column, QVariant modelData);
        void slotLeafItemDoubleClicked(int row, int column, QVariant modelData);
        void slotCreateIORequested(int row, int column, QVariant modelData);   //Create NewBus(IO)
        void slotCreateIPRequested(int row, int column, QVariant modelData);   //Create NewHwComp(IP)
        /*!
         * Request open of a Global Library XML in the internal editor or OS app.
         * Added: 08.10.2026
         *
         * @param [in] row Tree row of the selected leaf.
         * @param [in] column Tree column of the selected leaf.
         * @param [in] modelData QModelIndex of the selected leaf.
         * @param [in] xmlKind 0 document, 1 bus abstraction.
         * @param [in] openExternally True opens with the OS default application.
         */
        void slotOpenLibraryXmlRequested(int row, int column, QVariant modelData, int xmlKind, bool openExternally);
        void slotOpenVlnvRequested(int row, int column, QVariant modelData); 
        void slotDeleteVlnvRequested(int row, int column, QVariant modelData);
        void slotOpenContainingFolderRequested(int row, int column, QVariant modelData);
        // Changed: 05.10.2026 — Folder nodes call OpenContainingFolder directly; no path signal.
        void slotOpenFolderRequested(int row, int column, QVariant modelData);
        void slotOpenComponentWizard(int row, int column, QVariant modelData);
        /*!
         * Request bulk Component Export.xlsx for the selected Global VLNV.
         * Added: 09.09.2026
         */
        void slotExportComponentToExcel(int row, int column, QVariant modelData);
        /*!
         * Request bulk Component Import from Export.xlsx for the selected Global VLNV.
         * Added: 09.09.2026
         */
        void slotImportComponentFromExcel(int row, int column, QVariant modelData);
        /*!
         * Request ZIP export of the selected Component VLNV and used Bus/AbsDef folders.
         * Added: 13.09.2026
         */
        void slotExportComponentToZip(int row, int column, QVariant modelData);
        /*!
         * Request ZIP import into Global Library from a user-selected archive.
         * Added: 13.09.2026
         */
        void slotImportFromZip();
        /*!
         * Open the Component copy-confirm dialog for the selected Global VLNV.
         * Added: 01.09.2026
         */
        void slotCopyComponentToProjectLibrary(int row, int column, QVariant modelData);
        /*!
         * Open the Bus copy-confirm dialog for the selected Global VLNV.
         * Added: 01.09.2026
         */
        void slotCopyBusToProjectLibrary(int row, int column, QVariant modelData);
        /*!
         * Request Copy Component to Global Library for the selected VLNV.
         * Added: 13.09.2026
         */
        void slotCopyComponentToGlobalLibrary(int row, int column, QVariant modelData);
        /*!
         * Request Copy Bus to Global Library for the selected VLNV.
         * Added: 13.09.2026
         */
        void slotCopyBusToGlobalLibrary(int row, int column, QVariant modelData);
        /*!
         * Request Copy to Project Library for all Components/Buses under a vendor folder.
         * Added: 14.09.2026
         *
         * Ignores library/name folders. C++ checks LibraryItem::Level::VENDOR.
         */
        void slotCopyVendorToProjectLibrary(int row, int column, QVariant modelData);
        void slotDragStarted(int row, int column, QVariant modelData);
        /*!
         * Copy one field of the selected Global Library leaf onto the clipboard.
         * Added: 19.10.2026
         *
         * kind is vlnv, name, xmlPath, or folderPath. The text is built by
         * AL_Comm::Utils::CopyVlnvFieldToClipboard. The document path is
         * GlobalLibraryHandler::getPath().
         *
         * @param [in] row       Unused. Kept for the QML tree signal shape.
         * @param [in] column    Unused. Kept for the QML tree signal shape.
         * @param [in] modelData QModelIndex of the leaf.
         * @param [in] kind      Which field to copy.
         */
        void slotCopyLeafToClipboardRequested(int row, int column, QVariant modelData, QString const& kind);
        /*!
         * Expand and select the given VLNV in the G-Lib QML tree.
         * Added: 14.09.2026
         *
         * @param [in] vlnv Component VLNV to reveal after New IP.
         */
        void slotRevealVlnv(const VLNV& vlnv);
    };
};
