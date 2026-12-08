#pragma once


#include <AL_ViewModel/Base.h>
#include <AL_ViewModel/Project/DesignFilter.h>

namespace AL_ViewModel
{
    namespace Project
    {
        class AL_VIEWMODEL_EXPORT Design : public Base
        {
            Q_OBJECT

        private:
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
            QSharedPointer<DesignFilter> _Filter;
            QObject* _QmlObject; 

        public:
            explicit Design(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

            virtual const QAbstractItemModel* GetModelData();
            virtual void SetupSignal(QObject* qmlObject);

        signals:
            void signalRunComponentWizard(const VLNV& vlnv);

        private slots:
            void slotLeafItemClicked(int row, int column, QVariant modelData);
            void slotOpenComponentRequested(int row, int column, QVariant modelData);   //Create NewBus(IO)
            void slotOpenHwDesignRequested(int row, int column, QVariant modelData);   //Create NewHwComp(IP)
            void slotOpenHwDesignExRequested(int row, int column, QVariant modelData); // NOTE : Dev Feature
            void slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem);
            /*!
             * Request open of a Project Design XML in the internal editor or OS app.
             * Added: 08.10.2026
             *
             * @param [in] row Tree row of the selected leaf.
             * @param [in] column Tree column of the selected leaf.
             * @param [in] modelData QModelIndex of the selected leaf.
             * @param [in] xmlKind 0 component, 1 design, 2 design configuration.
             * @param [in] openExternally True opens with the OS default application.
             */
            void slotOpenDesignXmlRequested(int row, int column, QVariant modelData, int xmlKind, bool openExternally);
            void slotOpenContainingFolderRequested(int row, int column, QVariant modelData);
            void slotOpenFolderRequested(int row, int column, QVariant modelData);
            void slotNewDesignRequested(int row, int column, QVariant modelData);
            void slotGenerateVerilogRequested(int row, int column, QVariant modelData);
            /*!
             * Request open of the generated Verilog in the internal editor or OS app.
             * Added: 14.10.2026
             *
             * Converts the leaf index to a VLNV and emits
             * signalProjectDesignRequestOpenVerilog. Path checks stay in the Model.
             *
             * @param [in] row Tree row of the selected leaf.
             * @param [in] column Tree column of the selected leaf.
             * @param [in] modelData QModelIndex of the selected leaf.
             * @param [in] openExternally True opens with the OS default application.
             */
            void slotOpenVerilogRequested(int row, int column, QVariant modelData, bool openExternally);
            /*!
             * Open Copy to Design VLNV dialog for the selected Project Design Component.
             * Added: 15.09.2026
             */
            void slotCopyToDesignRequested(int row, int column, QVariant modelData);
            /*!
             * Request Delete this Design for the selected Project Design Component.
             * Added: 17.09.2026
             */
            void slotDeleteThisDesignRequested(int row, int column, QVariant modelData);
            /*!
             * Request bulk Component Export.xlsx for the selected Project Design VLNV.
             * Added: 14.09.2026
             */
            void slotExportComponentToExcel(int row, int column, QVariant modelData);
            /*!
             * Request bulk Component Import from Excel for the selected Project Design VLNV.
             * Added: 14.09.2026
             */
            void slotImportComponentFromExcel(int row, int column, QVariant modelData);
            // Changed: 06.11.2026 — kind projectPath copies the open project root and ignores the leaf.
            /*!
             * Copy one field of the selected Project Design leaf onto the clipboard.
             * Added: 19.10.2026
             *
             * kind is vlnv, name, xmlPath, folderPath, or projectPath. vlnv, name,
             * xmlPath, and folderPath are built by CopyVlnvFieldToClipboard. The
             * document path is ProjectDesignHandler::getPath(). projectPath copies
             * the open project directory and ignores the leaf.
             *
             * @param [in] row       Unused. Kept for the QML tree signal shape.
             * @param [in] column    Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             * @param [in] kind      Which field to copy.
             */
            void slotCopyLeafToClipboardRequested(int row, int column, QVariant modelData, QString const& kind);
            void signalSimulationBuildAndRunAllTestCase(int row, int column, QVariant modelData);
            void slotSimulationTestCaseBuildSelectDlg(int row, int column, QVariant modelData);
            void slotSimulationTestCaseBuildAll(int row, int column, QVariant modelData);
            void slotSimulationTestCaseRegressionSelectDlg(int row, int column, QVariant modelData);
            // Changed: 19.11.2026 — Regression All TestCase is hidden. The slot stays in source.
            //void slotSimulationTestCaseRegressionAll(int row, int column, QVariant modelData);
            void slotSimulationMakeTestBench(int row, int column, QVariant modelData);
            void slotSimulationSyncRemoteProject(int row, int column, QVariant modelData);
            void slotAwmPropProjectDefaultChanged(const QString& newPath);
            /*!
             * Start a VLNV drag from a Project Design leaf for HW Design drop.
             * Added: 22.10.2026
             *
             * The payload is QMimeData image data, the same form as Project Library
             * leaf drag. HW Design instantiates the component when the library
             * hierarchy allows it.
             *
             * @param [in] row Unused. Kept for the QML tree signal shape.
             * @param [in] column Unused. Kept for the QML tree signal shape.
             * @param [in] modelData QModelIndex of the leaf.
             */
            void slotDragStarted(int row, int column, QVariant modelData);
        };

    }

};