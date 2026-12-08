#pragma once
 
#ifndef GENERATORPLUGIN_TOOLS_SUPPORT_20240618
#define GENERATORPLUGIN_TOOLS_SUPPORT_20240618  1
#endif

//#ifndef PLUGIN_TOOLS_SUPPORT_20240905
//#define PLUGIN_TOOLS_SUPPORT_20240905  0
//#endif

#include <AL_MainWindow/BuildOptionsH.h>
#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/Common/graphicsItems/ConnectionEndpoint.h>
#include <UI/DrawingBoard/DrawingBoard.h>   /*class AL_UI::DrawingBoard;*/

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
#include <UI/SchematicEditor/SchematicDesignDiagramColorProfileTestDialog.h>
#include <UI/SchematicEditor/SchematicEditorWidget.h>
#endif


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

#include <AL_Interface/Model.h>
#include <AL_Interface/View.h>

#include "WorkspaceSettings.h"

class MetroTitleBar;
class MetroWindowResizeFilter;
class MetroProgressController;
class QActionGroup;
class QMenu;

namespace AL_MainWindow
{
    class DesignTabSession;

    class AL_MAINWINDOW_EXPORT MainWindow : public QMainWindow
    {
        Q_OBJECT

    public:
        MainWindow(QApplication* app,
            QSharedPointer<AL_Interface::ModelMain> modelMain,
            //AL_KactusAPI::ProjectDesignHandler* project,
            //AL_AwmApi::ProjectLibraryHandler* projectLibrary,
            //AL_AwmApi::FPGAHandler* fpga,
            //AL_KactusAPI::GlobalLibraryHandler* library,
            //MessageMediator* messageChannel,
            QWidget* parent);
        ~MainWindow();

        /*!
         * Close every open design/document tab (primary + detached).
         * Added: 09.09.2026
         *
         * Used before Open/Close/Import/New Project. Returns false if the user
         * cancels a dirty-document prompt (project op must abort).
         *
         * @return True when all documents were closed.
         */
        Q_INVOKABLE bool TryCloseAllOpenDocuments();

        /*!
         * Port Map search across open component editors when the component VLNV is unknown.
         * Added: 12.10.2026
         *
         * Called from Window via invokeMethod. DesignTabSession stays in this module.
         *
         * @return True when a matching Bus IF Port Map was shown.
         */
        Q_INVOKABLE bool TryNavigateBusInterfacePortMapOnOpenEditors(
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName);

        /*!
         * Port Map navigation on a detached host that already shows the component.
         * Added: 12.10.2026
         *
         * Called from Window via invokeMethod when the primary board does not show the VLNV.
         *
         * @return True when a detached host handled the navigation.
         */
        Q_INVOKABLE bool TryNavigateDetachedHostComponentPortMap(
            VLNV const& componentVlnv,
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName);

    private:
        Ui::MainWindow* ui;

        QSharedPointer<AL_Interface::ModelMain> _ModelMain;
        QSharedPointer<AL_Interface::MainMenuBar> _MainMenuBar;
        QSharedPointer<AL_Interface::View> _MainToolBar;
        QSharedPointer<AL_Interface::View> _RightToolBar;
        
        AL_KactusAPI::ProjectDesignHandler* projectHandler_;  //! The instance that manages the IP-Xact project
        AL_AwmApi::ProjectLibraryHandler* projectLibraryHandler_;  //! The instance that manages the project library
        AL_AwmApi::FPGAHandler* fpgaHandler_;  //! The instance that manages the FPGA files
        AL_KactusAPI::GlobalLibraryHandler* libraryHandler_; //! The instance that manages the IP-Xact library
        AL_UI::DrawingBoard* _DrawingBoard;  //! Contains the open documents as each in it's own tab.
        DesignTabSession* _DesignTabSession = nullptr;
        DockWidget::Handler* dockHandler_;  //! The dock widget handler.

        //! Settings for workspaces.
        WorkspaceSettings workspace_;

        MessageMediator* messageChannel_;
        QTimer* _DispatcherTimer;

        //! MahApps-style custom title bar. Added: 27.08.2026
        MetroTitleBar* _MetroTitleBar;
        //! Edge resize helper for frameless chrome. Added: 27.08.2026
        MetroWindowResizeFilter* _ResizeFilter;
        //! Theme submenu under View → Appearance. Changed: 11.09.2026 — Was top-level. Added: 27.08.2026
        QMenu* _ThemeMenu;
        //! Accent submenu under View → Appearance. Changed: 11.09.2026 — Was top-level. Added: 27.08.2026
        QMenu* _AccentMenu;
        //! Font submenu under View → Appearance. Changed: 11.09.2026 — Was top-level. Added: 27.08.2026
        QMenu* _FontMenu;
        //! Exclusive Light/Dark actions. Added: 27.08.2026
        QActionGroup* _ThemeActionGroup;
        //! Exclusive Accent actions. Added: 27.08.2026
        QActionGroup* _AccentActionGroup;
        //! Exclusive Font family actions. Added: 27.08.2026
        QActionGroup* _FontFamilyActionGroup;
        //! Exclusive Font point-size actions. Added: 27.08.2026
        QActionGroup* _FontPointSizeActionGroup;
        //! Accent glow pen color (active/inactive). Added: 27.08.2026
        QColor _GlowColor;
        //! Single Busy card hosted via AwmSignal2 Show/Hide. Added: 04.09.2026
        QPointer<MetroProgressController> _BusyDialog;

    signals:
        void inputMessage(QString const&);
        void noticeMessage(QString const&);
        void errorMessage(QString const&);
        void undefinedMessage(QString const&);

    private slots:
        void slotQTimerExpire();

        /*!
         * Refresh app Theme QSS and Metro chrome after Theme/Accent change.
         * Added: 27.08.2026
         */
        void slotThemeChanged();

        /*!
         * Switch to Light base theme.
         * Added: 27.08.2026
         */
        void slotSelectLightTheme();

        /*!
         * Switch to Dark base theme.
         * Added: 27.08.2026
         */
        void slotSelectDarkTheme();

        /*!
         * Switch Accent from a menu action.
         * Added: 27.08.2026
         */
        void slotSelectAccent(QAction* action);

        /*!
         * Switch app UI font family from a menu action.
         * Added: 27.08.2026
         */
        void slotSelectFontFamily(QAction* action);

        /*!
         * Switch app UI font point size from a menu action.
         * Added: 27.08.2026
         */
        void slotSelectFontPointSize(QAction* action);

        void onDrawingBoardCurrentChanged(int index);

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
        void onClearItemSelectionEx();
#endif		

        //! Handler for design widget's clearItemSelection signal.
        void onClearItemSelection();

        //! Handler for signals that inform that design has changed.
        void onDesignChanged();

        /*!
         *  Update the instance editor, when the design document is refreshed.
         */
        void onDesignDocumentRefreshed();

        /*!
         *  Adjust the visibility of the selected dock widget.
         *
         *      @param [in] type    Type of the selected dock widget.
         *      @param [in] show    New value for the visibility of the dock widget.
         */
        void onAdjustVisibilityInWindow(AL_UI::TabDocument::SupportedWindows type, bool show);



    public slots:

        bool OutputLogNoticeMessage(QByteArray result);
        bool OutputLogErrorMessage(QByteArray result);


        void onCreateNewDesignEx(); //AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1

        /*!
         *  Open bus to be edited.
         *
         *      @param [in] busDefVLNV      Identifies the bus definition.
         */
        void openBus(const VLNV& busDefVLNV);

        void openAbsDef(const VLNV& absDefVLNV);

        void onOpenBus(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef);
        void onOpenAbsDef(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef);

        /*!
         *  Opens a HW design.
         *
         *      @param [in] vlnv           The VLNV of the top-level component.
         *      @param [in] viewName       The name of the view to open.
         */
        void onOpenDesign_Project(VLNV const& vlnv = VLNV(), QString const& viewName = QString());
        void onOpenDesign_ProjectEx(VLNV const& vlnv = VLNV(), QString const& viewName = QString()); //AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1
        void onOpenDesign_Console(VLNV const& vlnv = VLNV(), QString const& viewName = QString());
        void onRefreshDesign_Console(VLNV const& vlnv = VLNV(), QString const& viewName = QString());
        void onCloseDesign_Console(VLNV const& vlnv = VLNV(), QString const& viewName = QString());

        /*!
         *  Open bus to be edited.
         *
         *      @param [in] busDefVLNV      Identifies the bus definition.
         */
        void onOpenBus_Project(const VLNV& busDefVLNV);

        void onOpenAbsDef_Project(const VLNV& absDefVLNV);

        /*!
         *  Open bus to be edited.
         *
         *      @param [in] busDefVLNV      Identifies the bus definition.
         */
        void onOpenBus_projectLibrary(const VLNV& busDefVLNV);

        void onOpenAbsDef_projectLibrary(const VLNV& absDefVLNV);

        void onOpenBus_projectLibrary(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef);
        void onOpenAbsDef_projectLibrary(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef);

        /*!
         *  Open component editor to edit a component details.
         *
         *      @param [in] vlnv           Identifies the component to edit.
         */
        void onCopyVLNV_projectLibrary(const VLNV& vlnv);


        /*!
         *  Open FPGA file.
         *
         *      @param [in] viewName       The file path of the FPGA to open.
         */
        void onOpenFPGA(QString const& filePath);

        //! Called when user closes the last design tab.
        // Changed: 18.09.2026 — Renamed from onLastDocumentClosed; do not reopen Welcome.
        void slotLastDocumentClosed();

        
        /*!
         *  Search the file system for new IP-Xact projects.
         *
         *  This slot is called when user clicks to search for IP-Xact files.6
         */
        void onProjectLibrarySearch();

        /*!
         *  Search the file system for new IP-Xact projects.
         *
         *  This slot is called when user clicks to search for IP-Xact files.6
         */
        void onProjectSearch();
        
        /*!
         *  Creates a new component to the library.
         *
         *      @param [in] prodHier    The product hierarchy attribute.
         *      @param [in] firmness	The firmness attribute.
         *      @param [in] tags        Document tags.
         *      @param [in] vlnv        The component's VLNV.
         *      @param [in] directory   The directory where to save the component.
         *
         *      @remarks The component editor is opened automatically after successful creation.
         */

        //void createComponent(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
         //   QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv, QString const& directory);

        /*!
         *  Creates a new design.
         *
         *      @param [in] prodHier    The product hierarchy attribute.
         *      @param [in] firmness	The firmness attribute.
         *      @param [in] tags        Document tags.
         *      @param [in] vlnv        The component's VLNV.
         *      @param [in] directory   The directory where to save the component.
         *
         *      @remarks The HW design editor is opened automatically after successful creation.
         */
        void createDesign(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
            QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv, QString const& directory);

        /*!
         *  Creates a new bus definition and abstraction definition
         *
         *      @param [in] vlnv        The vlnv for the bus definition
         *      @param [in] directory   The directory where to save the bus definition and abstraction definition.
         */
        void createBus(VLNV const& vlnv, QString const& directory);


        /*!
         *  Creates a new design for an existing component.
         *
         *      @param [in] vlnv        The component's VLNV.
         *
         *      @remarks The HW design editor is opened automatically after successful creation.
         */
        void createDesignForExistingComponent(VLNV const& vlnv);

        void unlockNewlyCreatedDocument(VLNV const& vlnv);

        // Changed: 04.11.2026 — toolBarHostId selects the window whose current tab receives setMode.
        void slotMenuActionChecked(EMainMenu menuId, quintptr toolBarHostId);
        // Changed: 04.11.2026 — Uncheck returns that window's design to MODE_SELECT and refreshes its icons.
        /*!
         * Uncheck of a draw-mode tool returns the diagram to MODE_SELECT.
         * Added: 14.09.2026
         *
         * @param [in] menuId Menu id of the unchecked toolbar button.
         * @param [in] toolBarHostId Toolbar QMainWindow. Zero is the primary board.
         */
        void slotMenuActionUnChecked(EMainMenu menuId, quintptr toolBarHostId);
        // Changed: 02.11.2026 — toolBarHostId selects the window whose current tab receives the click.
        void slotMenuActionClick(EMainMenu menuId, quintptr toolBarHostId);
        // Changed: 04.11.2026 — Cursor is applied by DesignWidget::setMode, not this slot.
        void slotDesignDiagramModeChanged(EDrawMode oldMode, EDrawMode newMode);
        void slotWindowDialogProjectNewProject();
        // Changed: 26.10.2026 — Opens MetroCopyLibraryDialog instead of the QML Copy Library dialog.
        void slotWindowDialogProjectLibraryCopy(const VLNV& srcVlnv);
        void slotWindowDialogProjectLibraryDelete(const VLNV& srcVlnv);
        /*!
         * Open MetroRenameVLNVDialog for the selected VLNV.
         * Added: 31.08.2026
         * Changed: 31.08.2026 — Drop candidate lists; dialog reads the source handler.
         * Changed: 05.11.2026 — Host MetroRenameVLNVDialog (two columns, typed rename signals).
         *
         * @param [in] currentVlnv Selected leaf VLNV (Component or Bus type).
         * @param [in] source Project Design, Project Library, or Global Library.
         */
        void slotWindowDialogChangeVLNV(const VLNV& currentVlnv, EVlnvTreeSource source);
        /*!
         * Open MetroCopyGLibComponentToPrjLib for the selected Global Component.
         * Added: 01.09.2026
         * Changed: 11.09.2026 — ShowError when no project is loaded.
         *
         * @param [in] srcVlnv Global Library Component VLNV.
         */
        void slotWindowDialogCopyGLibComponentToPrjLib(const VLNV& srcVlnv);
        /*!
         * Open MetroCopyGLibBusToPrjLib for the selected Global Bus.
         * Added: 01.09.2026
         * Changed: 11.09.2026 — ShowError when no project is loaded.
         *
         * @param [in] srcVlnv Global Library Bus VLNV.
         */
        void slotWindowDialogCopyGLibBusToPrjLib(const VLNV& srcVlnv);
        /*!
         * Open MetroCopyPrjDesignDialog and request Copy to Design.
         * Added: 15.09.2026
         *
         * @param [in] srcVlnv Source Project Design Component VLNV.
         */
        void slotWindowDialogCopyToDesign(const VLNV& srcVlnv);
        // Changed: 20.08.2026 — Open absDef via openAbsDef() when the referenced busDef is not in Global Library.
        void slotGlobalLibraryRequestNavigateBusDefinitionAbstraction(
            const VLNV& busDefVlnv,
            const VLNV& absDefVlnv,
            const QString& logicalPortName);
        // Added: 24.08.2026 — Mirror Global PortMap log navigation for Project Library (ComponentEditorEx).
        void slotProjectLibraryRequestNavigateComponentBusInterfacePortMap(
            const VLNV& componentVlnv,
            const QString& busInterfaceName,
            const QString& abstractionVlnv,
            const QString& logicalPortName);
        /*!
         * Open a Project Design component port map from a validator log.
         * Added: 04.11.2026
         *
         * Same tab search as the Project Library slot. A missing tab opens
         * ComponentEditorByProjectDesign.
         *
         * @param [in] componentVlnv Component VLNV from the log, or invalid when unknown.
         * @param [in] busInterfaceName Bus interface name.
         * @param [in] abstractionVlnv Abstraction definition text from the log.
         * @param [in] logicalPortName Logical port row to focus.
         */
        void slotProjectDesignRequestNavigateComponentBusInterfacePortMap(
            const VLNV& componentVlnv,
            const QString& busInterfaceName,
            const QString& abstractionVlnv,
            const QString& logicalPortName);

#if PROTECTION_TOOLS_SUPPORT_20240104 == 1

    //! Called when the state of the protection button changes.
        void onProtectionChanged(bool locked);

        //! Changes the protection of the current document.
        void changeProtection(bool locked);
#endif

        //! Called when the menu strip needs to be updated.
        void updateMenuStrip();

        //! Called when the zoom has changed.
        void onUpdateZoomTools();

        void onOpenSchematic(VLNV const& vlnv);
        void onRefreshSchematic(VLNV const& vlnv);
        void onCloseSchematic(VLNV const& vlnv);
        
        


    private:
        // Changed: 02.11.2026 — Runs on the toolbar window's board, not always the primary board.
        void ActionDesignVerilogGeneratorRun(AL_UI::DrawingBoard* board);
        // Changed: 02.11.2026 — Zooms the toolbar window's current document.
        void ActionDesignZoomIn(AL_UI::DrawingBoard* board);
        // Changed: 02.11.2026 — Zooms the toolbar window's current document.
        void ActionDesignZoomOut(AL_UI::DrawingBoard* board);
        // Changed: 02.11.2026 — Zooms the toolbar window's current document.
        void ActionDesignZoomOriginal(AL_UI::DrawingBoard* board);
        // Changed: 02.11.2026 — Fits the toolbar window's current document.
        void ActionDesignFitDocumenttoView(AL_UI::DrawingBoard* board);

        void setupVisibilitySetting();
        /*!
         *  Get the project handler from the dock widget handler and connected the necessary signals.
         */
        void setupAndConnectProjectHandler();

        /*!
         *  Get the project handler from the dock widget handler and connected the necessary signals.
         */
        void setupAndConnectProjectLibraryHandler();

        /*!
         *  Get the FPGA handler from the dock widget handler and connected the necessary signals.
         */
        void setupAndConnectFPGAHandler();

        /*!
         *  Get the library handler from the dock widget handler and connected the necessary signals.
         */
        void setupAndConnectLibraryHandler();



        /*!
         *  Connect the necessary signals of the dock widget handler.
         */
        void connectDockHandler();

        //void connectDrawingBoardSignals(AL_UI::DrawingBoard* board);

        /*!
         *  Checks if the given list of VLVNs contain invalid references.
         *
         *      @param [in] hierRefs            The list of VLNVs to check
         *      @param [in] referencingVlnv     The referencing VLNV.
         *
         *      @return True, if at least one invalid reference is found, otherwise false.
         */
        bool hasInvalidReferences(QList<VLNV> hierRefs, VLNV const& referencingVlnv, AL_KactusAPI::LibraryInterface* lh);

        /*!
         *  Check if a document with the given vlnv is already open.
         *
         *      @param [in] vlnv    The vlnv that identifies the document.
         *
         *      @remark If a document with given vlnv is open then the document is shown.
         *
         *      @return True if the document was already open.
         */
        bool isOpen(const VLNV& vlnv) const;

        /*!
         *  Restores the program's settings.
         */
        void restoreSettings();

        /*!
         *  Save the program's settings.
         */
        void saveSettings();

        /*!
         *  Restores the settings for the given workspace.
         *
         *      @param [in] workspaceName The name of the workspace.
         */
        void loadWorkspace(QString const& workspaceName);

        /*!
         *  Updates the workspace menu.
         */
         //    void updateWorkspaceMenu();

             /*!
              *  Set up the actions in the tool bars
              */
        void setupActions();


        /*!
         *  Update the windows menu to contain the supported windows and visibility of the windows.
         */
        void updateWindows();

        /*!
         *  Connects all the visibility controls for windows.
         */
        void connectVisibilityControls();

        /*!
         *  Disconnects all the visibility controls for windows.
         */
        void disconnectVisibilityControls();

        /*!
         *  Runs the component editor for the given component.
         *
         *      @param [in] component   The component to run the wizard for.
         *      @param [in] directory   The directory containing the component xml file.
         */
        void runComponentWizard(QSharedPointer<AL_IPXACTModels::Component> component, QString const& directory);

        /*!
         *  Set the visibilities for the plug ins.
         */
        void setPluginVisibilities();

    protected:

        //! Called when the user requests to close the program.
        virtual void closeEvent(QCloseEvent* event);

        //! Called when user i.e minimizes the main window.
        virtual void hideEvent(QHideEvent* event);

        //! Called when user i.e maximizes the main window after it has been minimized.
        virtual void showEvent(QShowEvent* event);

        virtual void changeEvent(QEvent* event) override;

        /*!
         * Draw Accent glow border for frameless Metro chrome.
         * Added: 27.08.2026
         */
        virtual void paintEvent(QPaintEvent* event) override;

    private:
        
        void pythonOutputReader(QProcess* process);
        static void pythonOutputReaderCb(void* obj, QProcess* process);

        /*!
         * Install frameless Metro TitleBar chrome and Theme/Accent menus.
         * Added: 27.08.2026
         * Changed: 27.08.2026 — Replaces WidgetSetup_MainTitleBar light stylesheet.
         */
        void SetupChrome();

        /*!
         * Build Theme/Accent/Font under View → Appearance (MetroAppearanceMenu).
         * Added: 27.08.2026
         * Changed: 31.08.2026 — Attach MahApps-style popups for all menubar menus.
         * Changed: 11.09.2026 — Nest under Appearance instead of top-level menus.
         */
        void SetupThemeMenus();

        /*!
         * Pin a top-level QMenu under its QMenuBar item (MahApps VerticalOffset=-2).
         * Added: 31.08.2026
         */
        void AttachMenuPopup(QMenu* menu);

        /*!
         * Attach every top-level menubar popup (File, Theme, ...).
         * Added: 31.08.2026
         */
        void AttachAllMenuPopups(QMenuBar* menuBar);

        /*!
         * Sync Theme/Accent menu checkmarks with AwmThemeManager.
         * Added: 27.08.2026
         */
        void RefreshThemeMenus();

        /*!
         * Push Theme tokens into TitleBar and Accent glow.
         * Added: 27.08.2026
         */
        void RefreshChromeTheme();

        /*!
         * Update glow color for active/inactive window.
         * Added: 27.08.2026
         */
        void UpdateGlowColor(bool isActive);

        /*!
         * Create a circular color swatch icon for Theme/Accent menus.
         * Added: 27.08.2026
         */
        QIcon CreateColorIcon(QColor const& fillColor, QColor const& borderColor = QColor()) const;

    private slots:
        /*!
         * Show the indeterminate Busy card (replaces an already-open card).
         * Added: 04.09.2026
         *
         * @param [in] title Card title.
         * @param [in] message Status text under the title.
         */
        void slotWindowBusyDialogShow(const QString& title, const QString& message);

        /*!
         * Close the Busy card if one is open.
         * Added: 04.09.2026
         */
        void slotWindowBusyDialogHide();

        /*!
         * Open Welcome or activate an existing Welcome tab.
         * Added: 18.09.2026
         *
         * Replaces onOpenWelcomeWindow. Menu View / Show Welcome Screen and startup both call this.
         */
        void slotWindowViewShowWelcomeScreen();

        /*!
         * Close every open design tab including Welcome (primary + detached).
         * Added: 18.09.2026
         *
         * View / Close All Tabs. Uses TryCloseAllOpenDocuments; dirty Cancel aborts.
         */
        void slotWindowViewCloseAllTabs();
        
    }; // end of 'class AL_MAINWINDOW_EXPORT MainWindow : public QMainWindow'
}; //end of 'namespace AL_MainWindow'
