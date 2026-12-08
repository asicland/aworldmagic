//-----------------------------------------------------------------------------
// File: AWMWidget.h
//-----------------------------------------------------------------------------
// Project: AWM
// Author: H.G.P
// Date: 04.06.2024
//
// Description:
// Widget for Project & IP-XACT library widgets.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/Widgets/componentPreviewBox/ComponentPreviewBox.h>
#include <UI/Dialogs/TableViewDialog/TableViewDialog.h>
#include <UI/ItemExporter.h>
#include <UI/FPGATreeWidget/FPGATreeWidget.h>

#include <AWorldMagicAPI/LibraryFilter.h>

#include <AL_Interface/View.h>
#include <AL_Interface/Model.h>

namespace AL_MainWindow
{
    //-----------------------------------------------------------------------------
    //! Widget for holding all IP-XACT library widgets.
    //-----------------------------------------------------------------------------
    class AWMWidget : public QWidget
    {
        Q_OBJECT
    public:

        /*! The constructor.
         *
         *      @param [in] library    The IP-XACT library interface.
         *      @param [in] parent     The parent widget.
        */
        explicit AWMWidget(QSharedPointer<AL_Interface::ModelMain> modelMain,
                           AL_KactusAPI::ProjectDesignHandler* project,
                           AL_AwmApi::ProjectLibraryHandler* projectLibrary,
                           AL_AwmApi::FPGAHandler *fpga,
                           AL_KactusAPI::GlobalLibraryHandler* library,
                           QWidget* parent = 0);

        //! The destructor.
        virtual ~AWMWidget() = default;

        /*! Gets the handle for library access.
         *
         *      @return     The library access handle.
        */
        AL_KactusAPI::GlobalLibraryHandler* getLibraryHandler() const;

    public:
        void onImportProject_Console(QString const& fileDest, QString const& filePath, QString const& fileName);
        void onExportProject_Console(QString const& fileDest, QString const& filePath, QString const& fileName);

    signals:
        // Changed: 14.10.2026 — AWM signal prefix. QWidget does not declare these signals.
        void signalInputMessage(QString const&);
        void signalNoticeMessage(QString const&);
        void signalErrorMessage(QString const&);
        void signalUndefinedMessage(QString const&);

        // Changed: 14.10.2026 — Renamed from createAbsDef. AWM signal prefix.
        //! Signal that user wants to create a new abstraction definition for given bus definition.
        void signalCreateAbsDef(VLNV const& busDefVLNV, const QString& directory);

        // Changed: 14.10.2026 — Renamed from createBus. AWM signal prefix.
        //! Signal that user wants to create a new bus with given vlnv
        void signalCreateBus(VLNV const& vlnv, const QString& directory);

        // Changed: 14.10.2026 — Renamed from createComponent. AWM signal prefix.
        //! Signal that user wants to create a new component with given vlnv
        void signalCreateComponent(AL_IPXACTModels::KactusAttribute::ProductHierarchy, AL_IPXACTModels::KactusAttribute::Firmness, QVector<AL_IPXACTModels::TagData> tags,
            VLNV const& vlnv, const QString& directory);

        // Changed: 14.10.2026 — Renamed from createDesignForExistingComponent. AWM signal prefix.
        //! Signal that user wants to create a new design for the given component.
        void signalCreateDesignForExistingComponent(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createApiDef. AWM signal prefix.
        //! Signal that user wants to create a new API definition with given vlnv
        void signalCreateApiDef(VLNV const& vlnv, const QString& directory);

        // Changed: 14.10.2026 — Renamed from createComDef. AWM signal prefix.
        //! Signal that user wants to create a new COM definition with given vlnv
        void signalCreateComDef(VLNV const& vlnv, const QString& directory);

        // Changed: 14.10.2026 — Renamed from createSWDesign. AWM signal prefix.
        //! Signal that user wants to create a new SW design for the given component.
        void signalCreateSWDesign(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from createSystemDesign. AWM signal prefix.
        //! Signal that user wants to create a new system design for the given component.
        void signalCreateSystemDesign(VLNV const& vlnv);

        // Changed: 14.10.2026 — Renamed from statusMessage. AWM signal prefix.
        void signalStatusMessage(QString const& message);

        // Changed: 14.10.2026 — Renamed from importItem and exportItem. AWM signal prefix.
        void signalImportItem();
        void signalExportItem();

        // Changed: 14.10.2026 — Renamed from importProject and exportProject. AWM signal prefix.
        void signalImportProject();
        void signalExportProject();

        // Changed: 14.10.2026 — Renamed from previewSelected. AWM signal prefix.
        //! Emitted when a library item identifying single vlnv is selected.
        void signalPreviewSelected(AL_KactusAPI::LibraryInterface* lh, const VLNV& vlnv);

        // Changed: 14.10.2026 — Renamed from createNewBus. AWM signal prefix.
        //! Create new I/O
        void signalCreateNewBus();

        // Changed: 14.10.2026 — Renamed from createNewHWComponent. AWM signal prefix.
        //! Create new IP
        void signalCreateNewHWComponent();

        // Changed: 14.10.2026 — Renamed from projectSearch. AWM signal prefix.
        void signalProjectSearch();

    public slots:

        /*!
         *  Shows errors about the library item with the given VLNV.
         *
         *      @param [in] vlnv The VLNV of the library item.
         */
        // Changed: 14.10.2026 — Renamed from onShowErrors. AWM slot prefix. QWidget does not declare this slot.
        void slotShowErrors(VLNV const& vlnv);

        /*! Create a new item for given vlnv.
     *
     * The type of the vlnv defines the type of the object to create.
     * After creating the object an editor for it is opened.
     *
     *      @param [in] vlnv Identifies the object to create
     *
    */
        // Changed: 14.10.2026 — Renamed from onCreateNewItem. AWM slot prefix.
        void slotCreateNewItem(VLNV const& vlnv);

        /*! Create a new abstraction definition for given bus definition.
     *
     *      @param [in] busDefVLNV Identifies the bus definition to create the abs def for.
     *
    */
    //    void onCreateAbsDef_Design(VLNV const& busDefVLNV);
        void onCreateAbsDef_ProjectLibrary(VLNV const& busDefVLNV);
        void onCreateAbsDef_Library(VLNV const& busDefVLNV);

        /*! Create new design with given vlnv.
         *
         *      @param [in] vlnv The vlnv that identifies
    //    navigationTabs->addTab(treeWidget_, tr("VLNV Tree")); the design.
         *
        */
        // Changed: 14.10.2026 — Renamed from onCreateDesign. AWM slot prefix.
        void slotCreateDesign(VLNV const& vlnv);

        //!  Shows a report of all errors within the library items.
        void onGenerateIntegrityReport();

        void onCloseIntegrityReport();

        // Changed: 14.10.2026 — Renamed from onRemoveVLNV. AWM slot prefix.
        void slotRemoveVLNV(const QList<VLNV>);

        void onChangeProject();

        //void onImportProject();
        //void onExportProject();

        /*!
         * Sets the component that will be visualized.
         *
         *		@param [in] vlnv The vlnv of the component. If vlnv does not belong
         *		to component then the preview box is cleared.
         */
        void setComponent_Design(const VLNV& vlnv);

        /*!
         * Sets the component that will be visualized.
         *
         *		@param [in] vlnv The vlnv of the component. If vlnv does not belong
         *		to component then the preview box is cleared.
         */
        void setComponent_ProjectLibrary(const VLNV& vlnv);

        /*!
         * Sets the component that will be visualized.
         *
         *		@param [in] vlnv The vlnv of the component. If vlnv does not belong
         *		to component then the preview box is cleared.
         */
        void setComponent_Library(const VLNV& vlnv);
    
    private:
        //! No copying
        AWMWidget(const AWMWidget& other);

        //! No assignment
        AWMWidget& operator=(const AWMWidget& other);

        //! Sets the widget layout.
        void setupLayout();

        //-----------------------------------------------------------------------------
        //! Data
        //-----------------------------------------------------------------------------
        //! The instance to manage desgin access.
        AL_KactusAPI::ProjectDesignHandler* _ProjectDesignHandler;

        //! The instance to manage project library access.
        AL_AwmApi::ProjectLibraryHandler *_ProjectLibraryHandler;

        //! The instance to manage FPGA files access.
        AL_AwmApi::FPGAHandler *fpgaHandler_;

        //! The instance to manage library access.
        AL_KactusAPI::GlobalLibraryHandler* libraryHandler_;

        //ProjectExporter projectExporter_;
        //ProjectImporter projectImporter_;

        AL_UI::ItemExporter itemExporter_;

        //Project Widget
        QSharedPointer<AL_Interface::View> _ProjectDesignWidget_;
        QSharedPointer<AL_Interface::View> _ProjectLibraryTreeWidget;
        QSharedPointer<AL_Interface::View> _ProjectFileWidget;


        //! The widget containing the project library items in a tree-like view.
        //AL_UI::FPGATreeWidget* fpgaTreeWidget_;

        //! The widget containing the library items in a tree-like view.
        QSharedPointer<AL_Interface::View> libraryTreeWidget_;

        //! The widget that contains the component preview.
        AL_UI::ComponentPreviewBox* previewWidget_;

        //! Widget for showing integrity report on-demand.
        AL_UI::TableViewDialog* integrityWidget_;

        bool hidePreview_;

        QTabWidget* _PackageTabs;

    private slots:
        void slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem);
        void slotWindowActivateProjectDesignTab();
        void slotWindowActivateProjectLibraryTab();
        void slotWindowActivateProjectFileTab();
        void slotWindowActivateGlobalLibraryTab();

    };

}; // end of 'namespace AL_UI'


