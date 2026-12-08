//-----------------------------------------------------------------------------
// File: Handler.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 10.10.2017
//
// Description:
// Manages the dockable widgets for the main window.
//-----------------------------------------------------------------------------
#pragma once

#include <AL_MainWindow/BuildOptionsH.h>

#ifndef USE_AWMWIDGET
#define USE_AWMWIDGET 1
#endif // USE_AWMWIDGET

#ifndef USE_CONFIGURATIONWINDOW
#define USE_CONFIGURATIONWINDOW 0
#endif // USE_CONFIGURATIONWINDOW

#ifndef USE_CONNECTIONWINDOW
#define USE_CONNECTIONWINDOW 1
#endif // USE_CONNECTIONWINDOW

#ifndef USE_ADHOC_WINDOW
#define USE_ADHOC_WINDOW 0
#endif // USE_ADHOC_WINDOW

#ifndef USE_DESIGNPARAMETERSWINDOW
#define USE_DESIGNPARAMETERSWINDOW 0
#endif // USE_DESIGNPARAMETERSWINDOW









#include <UI/Widgets/TabDocument/TabDocument.h>
#include <UI/HWDesign/HWDesignWidget.h>
#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
#include <UI/HWDesign/HWDesignWidgetEx.h>
#endif
#include <UI/Common/graphicsItems/ConnectionEndpoint.h>

#include <AL_Interface/Model.h>
#include <AL_Interface/View.h>
#include <AL_MainWindow/AWMWidget.h>
#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>

#define TEMP_RightToolBarWidgetMap_USE

namespace AL_MainWindow
{

    namespace DockWidget
    {
        //-----------------------------------------------------------------------------
        //! Manages the dockable widgets for the main window.
        //-----------------------------------------------------------------------------
        class Handler : public QObject
        {
            Q_OBJECT

        private:
            AL_KactusAPI::ProjectDesignHandler* _ProjectDesignHandler;
            AL_AwmApi::ProjectLibraryHandler* _ProjectLibraryHandler;
            AL_AwmApi::FPGAHandler* fpgaHandler_;
            AL_KactusAPI::GlobalLibraryHandler* _GlobalLibraryHandler;

            QSharedPointer<AL_Interface::ModelMain> _ModelMain;
            QString _DockWindowStyleString;
            AL_UI::DrawingBoard* _DesignTab;
            QMap<EMainMenu, QSharedPointer<RightToolBar::Base>> _RightToolBarWidgetMap;
            
            //! The widget containing library navigation.
            AWMWidget* _LeftTreeWidget;

            //DesingerShell Window/Dock
            QSharedPointer<AL_Interface::View> _TextAreaDesingerShell;
            QDockWidget* _DesignerShellDock;
            //! True while Designer Shell close is waiting to delete the dock. Added: 07.11.2026
            bool _DesignerShellDestroyPending;

            //Log Window/LogDock
            QSharedPointer<AL_Interface::View> _TextAreaLog;
            QDockWidget* _LogDock;
            //! True while Log Window close is waiting to delete the dock. Added: 07.11.2026
            bool _LogDestroyPending;
            

        private:
            void setupDockWidgets(QSharedPointer<AL_Interface::ModelMain> modelMain); //Setup the dock widgets.

        public:

            /*!
             *  The constructor.
             *
             *      @param [in] library         The used IP-XACT library.
             *      @param [in] messageChannel  The message channel for notifications and errors.
             *      @param [in] leftToolbar     The left side toolbar in mainwindow.
             *      @param [in] rightToolbar    The right side toolbar in mainwindow.
             *      @param [in] parent          The main window.
             */
            Handler(QSharedPointer<AL_Interface::ModelMain> modelMain,
                AL_KactusAPI::ProjectDesignHandler* project,
                AL_AwmApi::ProjectLibraryHandler* projectLibrary,
                AL_AwmApi::FPGAHandler* fpga,
                AL_KactusAPI::GlobalLibraryHandler* library,
                MessageMediator* messageChannel,
                QMainWindow* parent,
                AL_UI::DrawingBoard* designTab
            );
            void Init(AL_UI::DrawingBoard* designTab);

            /*!
             *  The destructor.
             */
            virtual ~Handler() = default;

            /*!
             * Destroy Designer Shell or Log Window after the title-bar close button.
             * Added: 07.11.2026
             *
             * QDockWidget::closeEvent only hides the dock. This filter stops that
             * close and deletes the dock on the next turn.
             */
            bool eventFilter(QObject* watched, QEvent* event) override;

            //! No copying. No Assignment.
            Handler(const Handler& other) = delete;
            Handler& operator=(const Handler& other) = delete;

            QWidget* getLibraryWidget() { return (QWidget*)_LeftTreeWidget; }


            /*!
             *  Setup the visibility actions for the visibility menu.
             *
             *      @param [in] visibilityMenu  The visibility menu.
             */
            void setupVisibilityActionMenu(QMenu& visibilityMenu);

            /*!
             *  Get the project handler created by the library widget.
             *
             *      @return The library handler.
             */
            AL_KactusAPI::ProjectDesignHandler* getProjectHandler() const;

            /*!
             *  Get the project handler created by the library widget.
             *
             *      @return The library handler.
             */
            AL_AwmApi::ProjectLibraryHandler* getProjectLibraryHandler() const;

            /*!
             *  Get the project handler created by the library widget.
             *
             *      @return The library handler.
             */
            AL_AwmApi::FPGAHandler* getFPGAHandler() const;

            /*!
             *  Get the library handler created by the library widget.
             *
             *      @return The library handler.
             */
            AL_KactusAPI::GlobalLibraryHandler* getLibraryHandler() const;

            /*!
             *  Load the visibilities for the dockable items.
             *
             *      @param [in] settings    Settings containing the visibilities for the dockable items.
             */
            void loadVisiblities(QSettings const& settings);

            /*!
             *  Save settings for dock widget visibilities.
             *
             *      @param [in] settings    The settings.
             */
            void saveVisibilitySettings(QSettings& settings) const;

            /*!
             *  Set filter settings for the library.
             *
             *      @param [in] settings    Settings containing the library filters.
             */
            void loadFilterSettings(QSettings& settings);

            /*!
             *  Save settings for dock widget filters.
             *
             *      @param [in] settings    The settings.
             */
            void saveFilterSettings(QSettings& settings) const;

            //! Apply the current application settings to widgets.
            void applySettings();

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)

             void clearItemSelectionEx(AL_UI::HWDesignWidgetEx* designWidget);

#endif
            /*!
             *  Clear the item selection in design.
             *
             *      @param [in] designWidget    Design widget containing the HW design.
             */
            void clearItemSelection(AL_UI::HWDesignWidget* designWidget);

            /*!
             *  Update the visibility of the dock widgets.
             *
             *      @param [in] tabCount            Number of items in the tab queue.
             *      @param [in] currentTabWidget    The currently active tab widget.
             */
            void updateWindows(QWidget* currentTabWidget);

            /*!
             *  Update the visibility of the selected dock widget.
             *
             *      @param [in] currentTabWidget    The currently active tab widget.
             *      @param [in] windowType          Type selected dock widget.
             *      @param [in] dock                The selected dock widget.
             */
            void updateWindowAndControlVisibility(QWidget* currentTabWidget,
                AL_UI::TabDocument::SupportedWindows windowType, QDockWidget* dock);

            
            /*!
             *  Connect the dock widget visibility controls.
             */
            void connectVisibilityControls();

            /*!
             *  Disconnect the dock widget visibility controls.
             */
            void disconnectVisibilityControls();

            /*!
             *  Set visibility for the supported window types.
             *
             *      @param [in] currentTabWidget    The currently active tab widget.
             *      @param [in] type                Type of the selected dock widget.
             *      @param [in] show                The new visibility value.
             */
            void setWindowVisibilityForSupportedWindow(QWidget* currentTabWidget,
                AL_UI::TabDocument::SupportedWindows type, bool show);

            /*!
             *  Set the visibility for the selected dock widget.
             *
             *      @param [in] windowType  The type of the selected dock widget.
             *      @param [in] show        The new visibility value.
             */
            void setWindowVisibility(AL_UI::TabDocument::SupportedWindows windowType, bool show);

            /*!
             *  Change the locking status of the dock widgets.
             *
             *      @param [in] doc     The currently active tab document.
             *      @param [in] locked  The new lock value.
             */
            void changeProtection(AL_UI::TabDocument* doc, bool locked);

            /*!
             *  Get the design parameter reference tree finder.
             *
             *      @return The design parameter reference tree finder.
             */
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder> getDesignAndInstanceParameterFinder() const;

            /*!
             *  Get the design parameter finder.
             *
             *      @return The design parameter finder.
             */
            QSharedPointer<AL_KactusAPI::ListParameterFinder> getDesignParameterFinder() const;

            /*!
             *  Refresh the design document.
             *
             *      @param [in] currentTabWidget    The currently active tab widget.
             */
            void refreshDesignDocument(QWidget* currentTabWidget);

            /*!
             *  Setup the design parameter finder.
             *
             *      @param [in] newDesign   The design of the currently active design tab document.
             */
            void setupDesignParameterFinder(QSharedPointer<AL_IPXACTModels::Design> newDesign);

        signals:

            //#if LOG_OUT_SUPPORT_20240104 == 1

            //    void inputMessage_LogOut(QString const& message);

            //    /*!
            //     *  Transfers notice messages between the main window and the message log out console.
            //     *
            //     *      @param [in] message     The notice message.
            //     */
            //    void noticeMessage_LogOut(QString const& message);

            //    /*!
            //     *  Transfers error messages between the main window and the message log out console.
            //     *
            //     *      @param [in] message     The error message.
            //     */
            //    void errorMessage_LogOut(QString const& message);

            //#endif // LOG_OUT_SUPPORT_20240104

                /*!
                 *  Transfers design change information from the main window to the dock widgets.
                 */
            void designChanged();

            /*!
             *  Transfers the visibility change in the selected dock widget type to main window in order to receive
             *  required tab document data.
             *
             *      @param [in] type    Type of the selected dock widget.
             *      @param [in] show    Value for the display of the dock widget.
             */
            void adjustVisibilityInWindow(AL_UI::TabDocument::SupportedWindows type, bool show);

            void generateIntegrityReport();

            void importProject();
            void exportProject();

            void reloadLibrary();
            void reloadProject();
            void reloadProjectLibrary();
            void openSchematic(VLNV const&);
            void refreshSchematic(VLNV const&);
            void closeSchematic(VLNV const&);
            void closeAllSchematic();
            void openFile(QString);
            void requestSave();
            void requestSaveAll();
            void requestImportProject(QString, QString, QString);
            void requestExportProject(QString, QString, QString);

            //void inputMessage(QString const&);
            //void noticeMessage(QString const&);
            //void errorMessage(QString const&);
            //void undefinedMessage(QString const&);

            void statusMessage(QString const&);

        private slots:

            /*!
             *  Handles the action for the visibility of the output dock widget.
             *
             *      @param [in] show    Value for the visibility of the output dock widget.
             */
            void onOutputAction(bool show);

            /*!
             *  Handles the action for the visibility of the console dock widget.
             *
             *      @param [in] show    Value for the visibility of the output dock widget.
             */
            void onConsoleAction(bool show);

            /*!
             *  Handles the action for the visibility of the report dock widget.
             *
             *      @param [in] show    Value for the visibility of the output dock widget.
             */
            void onReportAction(bool show);

            /*!
             *  Handles the action for the visibility of the context help dock widget.
             *
             *      @param [in] show    Value for the visibility of the context help dock widget.
             */
             //    void onContextHelpAction(bool show);

                 /*!
                  *  Handles the action for the visibility of the library dock widget.
                  *
                  *      @param [in] show    Value for the visibility of the library dock widget.
                  */
            void onLibraryAction(bool show);

            /*!
             *  Handles the action for the visibility of the design configuration dock widget.
             *
             *      @param [in] show    Value for the visibility of the design configuration dock widget.
             */
            void onConfigurationAction(bool show);

            /*!
             *  Handles the action for the visibility of the system details dock widget.
             *
             *      @param [in] show    Value for the visibility of the system details dock widget.
             */
            void onSystemDetailsAction(bool show);

            /*!
             *  Handles the action for the visibility of the connection editor dock widget.
             *
             *      @param [in] show    Value for the visibility of the connection editor dock widget.
             */
            void onConnectionAction(bool show);

            /*!
            *  Handles the action for the visibility of the vendor extension editor dock widget.
            *
            *      @param [in] show    Value for the visibility of the vendor extension editor dock widget.
            */
            void onVendorExtensionVisibilityAction(bool show);

            /*!
             *  Handles the action for the visibility of the interface editor dock widget.
             *
             *      @param [in] show    Value for the visibility of the interface editor dock widget.
             */
            void onInterfaceAction(bool show);

            /*!
             *  Handles the action for the visibility of the component instance dock widget.
             *
             *      @param [in] show    Value for the visibility of the component instance dock widget.
             */
            void onInstanceAction(bool show);

            /*!
             *  Handles the action for the visibility of the design parameters editor dock widget.
             *
             *      @param [in] show    Value for the visibility of the design parameters editor dock widget.
             */
            void onDesignParametersAction(bool show);

            /*!
             *  Handles the action for the visibility of the ad hoc port editor dock widget.
             *
             *      @param [in] show    Value for the visibility of the ad hoc port editor dock widget.
             */
            void onAdHocEditorAction(bool show);

            /*!
             *  Handles the change for the dock position.
             *
             *      @param [in] area    The area where the dock has been positioned.
             */
            void onDockLocationChanged(Qt::DockWidgetArea area);
                       


        public slots:
            void onImportProject_Console(QString const&, QString const&, QString const&);
            void onExportProject_Console(QString const&, QString const&, QString const&);


            void onReportNoticeMessage(QString const&);
            void onReportErrorMessage(QString const&);
            void onReportUndefinedMessage(QString const&);

        private:
            void SetupDesignShellDockAndWindow();
            void SetupLogDockAndWindow(QSharedPointer<AL_Interface::ModelMain> modelMain);
            void SetupLeftTreeDockAndWindow(QSharedPointer<AL_Interface::ModelMain> modelMain);

            /*!
             * Track a bottom dock and install its close filter.
             * Added: 07.11.2026
             *
             * Reuses the visibility QAction created the first time this window type is registered.
             *
             * @param [in] windowType Console or output window type.
             * @param [in] dock Dock created for that window.
             */
            void AttachBottomDock(AL_UI::TabDocument::SupportedWindows windowType, QDockWidget* dock);

            /*!
             * Place a newly created bottom dock.
             * Added: 07.11.2026
             *
             * A lone dock fills the bottom area. When the other dock is alive, the new
             * dock is tabified above it with the name tab on the south edge.
             *
             * @param [in] created Dock that was just constructed.
             * @param [in] other The other bottom dock, or nullptr when it is not open.
             */
            void PlaceCreatedBottomDock(QDockWidget* created, QDockWidget* other);

            /*!
             * Delete one bottom dock and its QML view.
             * Added: 07.11.2026
             *
             * The shared pointer is reset before the dock is deleted. A remaining
             * sibling is placed alone across the bottom area.
             *
             * @param [in] windowType Console or output window type.
             * @param [in,out] dock Dock pointer cleared by this call.
             * @param [in,out] view View released before the dock is deleted.
             */
            void DestroyBottomDock(AL_UI::TabDocument::SupportedWindows windowType,
                QDockWidget*& dock, QSharedPointer<AL_Interface::View>& view);

            /*!
             * Make the only remaining bottom dock fill the area without a name tab.
             * Added: 07.11.2026
             */
            void ExpandSoleBottomDock();

            /*!
             *  Setup the design parameters editor dock widget.
             */
            void setupDesignParametersEditor();


            /*!
             *  Setup the ad hoc port editor dock widget.
             */
            void setupAdHocEditor();

            /*!
             *  Setup the design configuration editor dock widget.
             */
            void setupConfigurationEditor();

            /*!
             *  Setup the system details editor dock widget.
             */
            void setupSystemDetailsEditor();


            /*!
            *  Setup the vendor extension editor dock widget.
            */
            void setupVendorExtensionEditor();

            /*!
             *  Check if the selected window type is supported by the currently active tab widget.
             *
             *      @param [in] tabCount            Number of items in the tab queue.
             *      @param [in] currentTabWidget    The currently active tab widget.
             *      @param [in] windowType          Type of the selected window.
             *
             *      @return True, if the window type is supported by the active document, false otherwise.
             */
            bool isSupportedWindowType(QWidget* currentTabWidget,
                AL_UI::TabDocument::SupportedWindows windowType) const;

            /*!
             *  Get the supported windows for the currently active tab widget.
             *
             *      @param [in] currentTabWidget    The currently active tab widget.
             *
             *      @return The currently supported dock widgets.
             */
            unsigned int currentlySupportedWindows(QWidget* currentTabWidget) const;

            /*!
             *  Get the dock widgets that are visible regardless of the currently active tad document.
             *
             *      @return The default dock widgets.
             */
            unsigned int defaultWindows() const;

            //    /*!
            //     *  Set the visibility for the selected dock widget.
            //     *
            //     *      @param [in] windowType  The type of the selected dock widget.
            //     *      @param [in] show        The new visibility value.
            //     */
            //    void setWindowVisibility(TabDocument::SupportedWindows windowType, bool show);


                /*!
                 * Places the visibility control action in the correct toolbar.
                 *
                 *     @param [in] action   The action to place in the toolbar.
                 *     @param [in] area     The area where the related dock widget is located.
                 *
                 *     @return
                 */
            void placeActionInToolbar(QAction* action, Qt::DockWidgetArea area);

            



#if USE_DESIGNPARAMETERSWINDOW == 1
    //! Reference counter for design parameters.
            QSharedPointer<DesignParameterReferenceCounter> designParameterReferenceCounter_;

            //! Editor for design parameters.
            ParameterGroupBox* designParametersEditor_;

            //! Dock widget for the design parameters editor.
            QDockWidget* designParameterDock_;
#endif // #if USE_DESIGNPARAMETERSWINDOW == 1

            //    //! Reference tree containing the design parameter references.
            //    DesignParameterReferenceTree* designParameterTree_;

                //! Parameter finder for design parameters.
            QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder_;

            //! Parameter finder for design parameter reference tree.
            QSharedPointer<AL_KactusAPI::MultipleParameterFinder> designAndInstancesParameterFinder_;



#if USE_ADHOC_WINDOW == 1
            //! Ad hoc editor.
            AdhocEditor* adhocEditor_;

            //! The ad hoc dock widget.
            QDockWidget* adhocDock_;
#endif // #if USE_ADHOC_WINDOW == 1

#if USE_CONFIGURATIONWINDOW == 1
            //! The widget to edit the configuration of designs.
            ConfigurationEditor* configurationEditor_;

            //! The dock widget that contains the configuration editor.
            QDockWidget* configurationDock_;
#endif // #if USE_CONFIGURATIONWINDOW == 1

            //    //! The widget to edit system details.
            //    SystemDetailsEditor* systemDetailsEditor_;

            //    //! The dock widget for the system details editor.
            //    QDockWidget* systemDetailsDock_;




            //    //! The dock widget that contains the vendor extension editor.
            //    QDockWidget* extensionDock_;

            //    //! The editor for vendor extensions.
            //    VendorExtensionsEditor* extensionEditor_;

            //    //! The help window.
            //    HelpWindow* helpWnd_;

                //! All the dock widgets.
            QMap<AL_UI::TabDocument::SupportedWindows, QDockWidget*> docks_;

            //! Visibility control actions for the dock widgets.
            QMap<AL_UI::TabDocument::SupportedWindows, QAction*> visibilityControls_;

            //! Contains the visibility for the windows.
            //! Used to maintain the visibility information when windows are hidden by change of the active document.
            QMap<AL_UI::TabDocument::SupportedWindows, bool> visibilities_;

            //    //! Action group for left side toolbar.
            //    QActionGroup* leftActions_;

                //! Action group for right side toolbar.
            QActionGroup* rightActions_;

            //! The main window that should contain all of the dock widgets constructed in here.
            QMainWindow* mainWindow_;

            MessageMediator* messageChannel_;
        

        private slots:
            // Changed: 15.10.2026 — Accept isSenderMainWindow. This slot does not repaint docks.
            void slotWindowsDesignTabDocumentChanged(QWidget* doc, bool isSenderMainWindow);

            //! Create Designer Shell when the View menu asks and the dock is gone. Added: 07.11.2026
            void slotWindowViewShowDesignerShell();
            //! Create Log Window when the View menu asks and the dock is gone. Added: 07.11.2026
            void slotWindowViewShowLogWindow();
            //! Delete Designer Shell after its title-bar close event. Added: 07.11.2026
            void slotDestroyDesignerShellDock();
            //! Delete Log Window after its title-bar close event. Added: 07.11.2026
            void slotDestroyLogDock();
        };

    }  // end of 'namespace DockWidget'

}; // end of 'namespace AL_UI'


