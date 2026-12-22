#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/NameGenerationPolicy.h>

#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>


#include <Plugins/VerilogGenerator/VerilogGenerator.h>

#include <UI/ToolBar/DesignRightToolBar.h>
#include <UI/Settings/SettingsUpdater.h>
#include <UI/Common/DesignWidgetFactoryImplementation.h>
#include <UI/Editor/AbstractionDefinitionEditorEx2/AbstractionDefinitionEditor.h>
#include <UI/Editor/BusDefinitionEditorEx2/BusDefinitionEditor.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorShellContext.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorEx.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorByProjectDesign.h>
#include <UI/Dialogs/newObjectDialog/NewObjectDialog.h>
#include <UI/Common/graphicsItems/ComponentItem.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>
#include <UI/DrawingBoard/DrawingBoard.h>
#include <UI/Editor/ComponentEditor/ComponentEditor.h>
#include <UI/Dialogs/ProjectSettingsDialog/ProjectSettingsDialog.h>
#include <UI/Dialogs/LibrarySettingsDialog/LibrarySettingsDialog.h>
#include <UI/Dialogs/propertyPageDialog/PropertyPageDialog.h>
#include <UI/Dialogs/NewDesignDialog/NewDesignDialog.h>
#include <UI/Dialogs/NewIODialog/NewIODialog.h>
#include <UI/Dialogs/NewIPDialog/NewIPDialog.h>
#include <UI/Dialogs/NewDesignExDialog/NewDesignExDialog.h>
#include <UI/Dialogs/NewProjectDialog/MetroNewProjectDialog.h>
#include <UI/Dialogs/RenameVLNVDialog/MetroRenameVLNVDialog.h>
#include <UI/Dialogs/CopyLibraryDialog/MetroCopyLibraryDialog.h>
#include <UI/Dialogs/CopyGLibToPrjLib/MetroCopyGLibComponentToPrjLib.h>
#include <UI/Dialogs/CopyGLibToPrjLib/MetroCopyGLibBusToPrjLib.h>
#include <UI/Dialogs/CopyPrjDesign/MetroCopyPrjDesignDialog.h>
#include <UI/Dialogs/CopyProgressDialog/CopyProgressDialog.h>
#include <UI/Widgets/ProgressWidget/ProgressWidget.h>

#include <UI/NewPages/NewCatalogPage.h>
#include <UI/NewPages/NewComponentPage.h>
#include <UI/NewPages/NewDesignPage.h>
#include <UI/NewPages/NewSWComponentPage.h>
#include <UI/NewPages/NewSWDesignPage.h>
#include <UI/NewPages/NewSystemPage.h>
#include <UI/NewPages/NewComDefinitionPage.h>
#include <UI/NewPages/NewApiDefinitionPage.h>
#include <UI/NewPages/NewBusDefinitionPage.h>
#include <UI/NewPages/NewProjectPage.h>
#include <UI/wizards/ComponentWizard/ComponentWizard.h>
#include <UI/HWDesign/HWDesignWidget.h>
#include <UI/WelcomeScreen.h>

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
#include <UI/HWDesign/HWDesignWidgetEx.h>
#endif

#include <Common/Behavior/Base.hpp>

#include <AL_Interface/Model.h>
#include <AL_Factory/Mvvm.h>

#include <AL_MainWindow/utility.h>
#include <AL_MainWindow/SettingManager.h>
#include <AL_MainWindow/DockWidget/Handler.h>
#include <AL_MainWindow/MultiWindow/DesignTabSession.h>
#include <AL_MainWindow/MultiWindow/DesignTabHostWindow.h>
#include <AL_MainWindow/MainWindow.h>

#include <AL_Theme/AwmThemeCatalog.h>
#include <AL_Theme/AwmThemeManager.h>
#include <AL_Theme/Widgets/MetroTitleBar.h>
#include <AL_Theme/Widgets/MetroWindowResizeFilter.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AL_Theme/Widgets/Dialogs/MetroBusyDialog.h>


namespace AL_MainWindow
{

    MainWindow::MainWindow(QApplication* app,
                           QSharedPointer<AL_Interface::ModelMain> modelMain,
                           //AL_KactusAPI::ProjectDesignHandler* project,
                           //AL_AwmApi::ProjectLibraryHandler* projectLibrary,
                           //AL_AwmApi::FPGAHandler* fpga,
                           //AL_KactusAPI::GlobalLibraryHandler* library,
                           //MessageMediator* messageChannel,
                           QWidget *parent)
        : QMainWindow(parent),
          _ModelMain(modelMain),
          _MainMenuBar(AL_Factory::Mvvm::MainMenuBar(modelMain, app, this)),
          _MainToolBar(AL_Factory::Mvvm::MainToolBar(modelMain, this)),
          _RightToolBar(AL_Factory::Mvvm::RightToolBar(modelMain, this)),
          projectHandler_(modelMain->ModelProject()->GetProjectDesignHandler().get()),
          projectLibraryHandler_(modelMain->ModelProject()->GetProjectLibraryHandler().get()),
          fpgaHandler_(modelMain->ModelFpga()->GetFpgaHandler().get()),
          libraryHandler_(modelMain->ModelGlobalLibrary()->GetGlobalLibraryHandler().get()),
          messageChannel_(modelMain->MessageMediator().data()),
          
    //      designRightToolBar_(new DesignRightToolBar()),
          dockHandler_ (new DockWidget::Handler(modelMain, projectHandler_,
                                              projectLibraryHandler_,
                                              fpgaHandler_,
                                              libraryHandler_,
                                              messageChannel_,
                                              this, NULL)),

          workspace_(this, dockHandler_),
          _MetroTitleBar(nullptr),
          _ResizeFilter(nullptr),
          _ThemeMenu(nullptr),
          _AccentMenu(nullptr),
          _FontMenu(nullptr),
          _ThemeActionGroup(new QActionGroup(this)),
          _AccentActionGroup(new QActionGroup(this)),
          _FontFamilyActionGroup(new QActionGroup(this)),
          _FontPointSizeActionGroup(new QActionGroup(this)),
          _GlowColor(AwmThemeCatalog::DefaultAccentColorHex())
    {
        this->setWindowTitle(QString("AWorld Magic \u2122 "));
        // Changed: 13.10.2026 — Debug builds use a logo copy with a bold white D
        // so the window icon is distinct from Release.
#ifdef _DEBUG
        setWindowIcon(QIcon(QStringLiteral(":/resources/Res/asicland_logo1_debug.png")));
#else
        setWindowIcon(QIcon(QStringLiteral(":/resources/Res/asicland_logo1.png")));
#endif
        // Changed: 27.08.2026 — Frameless Metro TitleBar chrome replaces WidgetSetup_MainTitleBar stylesheet.
        this->SetupChrome();
        this->SetupThemeMenus();
        this->RefreshThemeMenus();
        this->RefreshChromeTheme();
        _ResizeFilter = new MetroWindowResizeFilter(this, this);
        connect(AwmThemeManager::Inst(), &AwmThemeManager::signalThemeChanged,
                this, &MainWindow::slotThemeChanged);
        
        connect(AwmSignal::GetInst(), &AwmSignal::signalMenuActionChecked, this, &MainWindow::slotMenuActionChecked);
        connect(AwmSignal::GetInst(), &AwmSignal::signalMenuActionUnChecked, this, &MainWindow::slotMenuActionUnChecked);
        connect(AwmSignal::GetInst(), &AwmSignal::signalMenuActionClick, this, &MainWindow::slotMenuActionClick);
        connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramModeChanged, this, &MainWindow::slotDesignDiagramModeChanged);
        
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectNewProject, this, &MainWindow::slotWindowDialogProjectNewProject);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectLibraryCopy, this, &MainWindow::slotWindowDialogProjectLibraryCopy);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectLibraryDelete, this, &MainWindow::slotWindowDialogProjectLibraryDelete);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogChangeVLNV, this, &MainWindow::slotWindowDialogChangeVLNV);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogCopyGLibComponentToPrjLib, this, &MainWindow::slotWindowDialogCopyGLibComponentToPrjLib);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogCopyGLibBusToPrjLib, this, &MainWindow::slotWindowDialogCopyGLibBusToPrjLib);
        // Changed: 15.09.2026 — Host MetroCopyPrjDesignDialog for Copy to Design.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogCopyToDesign, this, &MainWindow::slotWindowDialogCopyToDesign);
        // Changed: 16.11.2026 — TestCase Select connects moved to AL_Model::Window.
        // Changed: 12.10.2026 — Port Map navigation is Window::slotGlobalLibraryRequestNavigateComponentBusInterfacePortMap.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestNavigateBusDefinitionAbstraction,
            this, &MainWindow::slotGlobalLibraryRequestNavigateBusDefinitionAbstraction);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectLibraryRequestNavigateComponentBusInterfacePortMap,
            this, &MainWindow::slotProjectLibraryRequestNavigateComponentBusInterfacePortMap);
        // Added: 04.11.2026 — Project Design Port Map / Abstraction Type log double-click.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectDesignRequestNavigateComponentBusInterfacePortMap,
            this, &MainWindow::slotProjectDesignRequestNavigateComponentBusInterfacePortMap);
        // Added: 04.09.2026 — App-wide Busy card hosted on MainWindow.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowBusyDialogShow,
            this, &MainWindow::slotWindowBusyDialogShow);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowBusyDialogHide,
            this, &MainWindow::slotWindowBusyDialogHide);
        // Changed: 18.09.2026 — View Show Welcome Screen (activate existing tab if open).
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowViewShowWelcomeScreen,
            this, &MainWindow::slotWindowViewShowWelcomeScreen);
        // Added: 18.09.2026 — View Close All Tabs (Welcome included).
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowViewCloseAllTabs,
            this, &MainWindow::slotWindowViewCloseAllTabs);
                
    
        //setupDrawBoard();
        _DrawingBoard = new AL_UI::DrawingBoard();
        _DrawingBoard->setMovable(true);
        _DrawingBoard->setTabsClosable(true);
               
        
        connect(_DrawingBoard, &AL_UI::DrawingBoard::lastDocumentClosed, this, &MainWindow::slotLastDocumentClosed, Qt::UniqueConnection);
        connect(_DrawingBoard, &AL_UI::DrawingBoard::currentChanged, this, &MainWindow::onDrawingBoardCurrentChanged, Qt::UniqueConnection);
        connect(_DrawingBoard, &AL_UI::DrawingBoard::documentContentChanged, this, &MainWindow::updateMenuStrip, Qt::UniqueConnection);
        connect(_DrawingBoard, &AL_UI::DrawingBoard::documentEditStateChanged, this, &MainWindow::updateMenuStrip, Qt::UniqueConnection);

        dockHandler_->Init(_DrawingBoard);

        setupVisibilitySetting();
        
        connectDockHandler();

        setupAndConnectProjectHandler();
        setupAndConnectProjectLibraryHandler();
        setupAndConnectFPGAHandler();
        setupAndConnectLibraryHandler();

    //    setStatusBar(statusBar_);

        // some actions need the editors so set them up before the actions
        setupActions();

        // Restore program settings.
        restoreSettings();
        // Changed: 22.12.2026 — restoreState can leave QML toolbars collapsed; show them again.
        if (QToolBar* mainToolBar = this->findChild<QToolBar*>(QStringLiteral("AwmMainToolBar")))
        {
            mainToolBar->show();
        }
        if (QToolBar* rightToolBar = this->findChild<QToolBar*>(QStringLiteral("AwmRightToolBar")))
        {
            rightToolBar->show();
        }

        // don't display empty editors
        updateWindows();

        QSplitter* mainSplit = new QSplitter(this);
        mainSplit->addWidget(dockHandler_->getLibraryWidget());
        mainSplit->addWidget(_DrawingBoard);
        mainSplit->setSizes(QList<int>() << 170 << 600);

        setCentralWidget(mainSplit);

        slotWindowViewShowWelcomeScreen();


    
        modelMain->RegisterMainWindow(this, _DrawingBoard);

        // Changed: 07.11.2026 — Append QTabBar#AwmBottomDockTabBar rules so bottom
        // dock name tabs are compact and dark. Design-document QTabBar::tab rules stay.
        // In your main window or application initialization
        QString tabBarStyle = R"(
            QTabBar::tab {
                background: #f0f0f0;
                color: #333333;
                border: 1px solid #c0c0c0;
                border-bottom: 1px solid #c0c0c0;
                padding: 6px 12px;
                margin-left: 1px;
                margin-right: 1px;
                margin-top: 0px;
                margin-bottom: 2px;
                border-top-left-radius: 2px;
                border-top-right-radius: 2px;
                border-bottom-left-radius: 8px;
                border-bottom-right-radius: 8px;
                min-width: 60px;
                font-weight: 500;
            }
            QTabBar::tab:selected {
                background: white;
                color: #000000;
                border-left: 1px solid #222222;
                border-right: 1px solid #222222;
                border-bottom: 1px solid #222222;
                font-weight: 600;
            }
            QTabBar::tab:hover:!selected {
                background: #e8e8e8;
                color: #0066cc;
            }
            QTabBar::tab:first{
                margin - left: 10;
            }

            QTabBar::tab : last{
                margin - right: 0;
            }

            QTabBar#AwmBottomDockTabBar {
                background: #252526;
                border: none;
            }
            QTabBar#AwmBottomDockTabBar::tab {
                background: #2d2d30;
                color: #b0b0b0;
                border: none;
                border-top: none;
                border-right: none;
                border-bottom: none;
                border-left: none;
                border-radius: 0px;
                border-top-left-radius: 0px;
                border-top-right-radius: 0px;
                border-bottom-left-radius: 0px;
                border-bottom-right-radius: 0px;
                padding: 2px 8px;
                margin: 0px;
                margin-left: 0px;
                margin-right: 0px;
                margin-top: 0px;
                margin-bottom: 0px;
                min-width: 0px;
                font-size: 9pt;
                font-weight: 400;
            }
            QTabBar#AwmBottomDockTabBar::tab:selected {
                background: #1e1e1e;
                color: #ffffff;
                border: none;
                border-top: none;
                border-right: none;
                border-bottom: none;
                border-left: none;
                font-weight: 400;
            }
            QTabBar#AwmBottomDockTabBar::tab:hover:!selected {
                background: #3e3e40;
                color: #ffffff;
            }
        )";
        this->setStyleSheet(tabBarStyle);


#if 1 //def __AL_AWM_MODIFY__
        // Restore window geometry
        QSettings settings;
        restoreGeometry(settings.value("geometry").toByteArray());
        restoreState(settings.value("AwmWindowState").toByteArray());
        // Changed: 22.12.2026 — AwmWindowState restore runs after restoreSettings; show toolbars again.
        if (QToolBar* mainToolBar = this->findChild<QToolBar*>(QStringLiteral("AwmMainToolBar")))
        {
            mainToolBar->show();
        }
        if (QToolBar* rightToolBar = this->findChild<QToolBar*>(QStringLiteral("AwmRightToolBar")))
        {
            rightToolBar->show();
        }
#endif

        _DispatcherTimer = new QTimer(this);
        _DispatcherTimer->setInterval(1); // 10 millisecond
        //connect(_DispatcherTimer, &QTimer::timeout, this, &MainWindow::slotQTimerExpire);
        connect(_DispatcherTimer, SIGNAL(timeout()), AwmSignal::GetInst(), SIGNAL(signalSystemDispatchTimer()));

        _DispatcherTimer->start();


        _DesignTabSession = new DesignTabSession(_DrawingBoard, _ModelMain, this);
    }

    MainWindow::~MainWindow()
    {
        //delete ui;
    }

    void MainWindow::slotQTimerExpire()
    {
        //ALOGD("");
        
    }

    //-----
    // Function: MainWindow::slotWindowBusyDialogShow()
    // Date: 04.09.2026
    // Host MetroBusyDialog on this window; replace an already-open card.
    //-----
    void MainWindow::slotWindowBusyDialogShow(const QString& title, const QString& message)
    {
        if (_BusyDialog)
        {
            _BusyDialog->Close();
            _BusyDialog.clear();
        }
        MetroDialogSettings progressSettings;
        progressSettings.ColorScheme = EMetroDialogColorScheme::Theme;
        progressSettings.AnimateShow = false;
        progressSettings.AnimateHide = false;
        _BusyDialog = MetroBusyDialog::ShowBusy(this, title, message, progressSettings);
    }

    //-----
    // Function: MainWindow::slotWindowBusyDialogHide()
    // Date: 04.09.2026
    // Close the hosted Busy card when present.
    //-----
    void MainWindow::slotWindowBusyDialogHide()
    {
        if (_BusyDialog)
        {
            _BusyDialog->Close();
            _BusyDialog.clear();
        }
    }

    // Changed: 31.08.2026 — MetroNewProjectDialog via sample Dialogs QDialog (no DIM).
    void MainWindow::slotWindowDialogProjectNewProject()
    {
        AL_UI2::MetroNewProjectDialog::Exec(this);
    }


    //-----
    // Function: MainWindow::slotWindowDialogProjectLibraryCopy()
    // Changed: 26.10.2026 — Open MetroCopyLibraryDialog instead of the QML Copy Library dialog.
    //-----
    void MainWindow::slotWindowDialogProjectLibraryCopy(const VLNV& srcVlnv)
    {
        AL_UI2::MetroCopyLibraryDialog::Exec(this, srcVlnv);
    }

    //-----
    // Function: MainWindow::slotWindowDialogProjectLibraryDelete()
    // Changed: 01.09.2026 — MetroMessageDialog Yes/No instead of QMessageBox.
    // Changed: 11.09.2026 — Wider content column so long VLNV display strings fit.
    // Changed: 14.09.2026 — Confirm via MetroMessageDialog::ShowWarning.
    // Confirm Project Library VLNV delete, then emit the delete request.
    //-----
    void MainWindow::slotWindowDialogProjectLibraryDelete(const VLNV& srcVlnv)
    {
        QString const vlnvDisplay = srcVlnv.toDisplayString();
        EMessageDialogResult const result = MetroMessageDialog::ShowWarning(
            this,
            QStringLiteral("Warning : Delete this VLNV"),
            QString("Are you sure you want to delete '%1'?\n\nThis action cannot be undone.").arg(vlnvDisplay),
            QStringLiteral("Yes"),
            QStringLiteral("No"));

        if (result == EMessageDialogResult::Affirmative)
        {
            emit AwmSignal2::GetInst()->signalProjectLibraryRequestDeleteLibrary(srcVlnv);
        }
    }

    //-----
    // Function: MainWindow::slotWindowDialogChangeVLNV()
    // Date: 31.08.2026
    // Changed: 31.08.2026 — Exec(owner, currentVlnv, source) only; dialog loads candidates.
    // Changed: 05.11.2026 — Exec MetroRenameVLNVDialog. The card emits the typed rename signal.
    // Host MetroRenameVLNVDialog for the selected VLNV and tree source.
    //-----
    void MainWindow::slotWindowDialogChangeVLNV(const VLNV& currentVlnv, EVlnvTreeSource source)
    {
        AL_UI2::MetroRenameVLNVDialog::Exec(this, currentVlnv, source);
    }

    //-----
    // Function: MainWindow::slotWindowDialogCopyGLibComponentToPrjLib()
    // Date: 01.09.2026
    // Changed: 11.09.2026 — Block with Metro Error when no project is loaded.
    // Host MetroCopyGLibComponentToPrjLib for Global Component copy.
    //-----
    void MainWindow::slotWindowDialogCopyGLibComponentToPrjLib(const VLNV& srcVlnv)
    {
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            MetroMessageDialog::ShowError(
                this,
                QStringLiteral("Error"),
                QStringLiteral(
                    "No project is loaded.\n"
                    "Open or create a project before copying from Global Library to the Project Library."));
            return;
        }
        AL_UI2::MetroCopyGLibComponentToPrjLib::Exec(this, srcVlnv);
    }

    //-----
    // Function: MainWindow::slotWindowDialogCopyGLibBusToPrjLib()
    // Date: 01.09.2026
    // Changed: 11.09.2026 — Block with Metro Error when no project is loaded.
    // Host MetroCopyGLibBusToPrjLib for Global Bus copy.
    //-----
    void MainWindow::slotWindowDialogCopyGLibBusToPrjLib(const VLNV& srcVlnv)
    {
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            MetroMessageDialog::ShowError(
                this,
                QStringLiteral("Error"),
                QStringLiteral(
                    "No project is loaded.\n"
                    "Open or create a project before copying from Global Library to the Project Library."));
            return;
        }
        AL_UI2::MetroCopyGLibBusToPrjLib::Exec(this, srcVlnv);
    }

    //-----
    // Function: MainWindow::slotWindowDialogCopyToDesign()
    // Date: 15.09.2026
    // Host MetroCopyPrjDesignDialog; on Copy emit Project Design Copy to Design request.
    //-----
    void MainWindow::slotWindowDialogCopyToDesign(const VLNV& srcVlnv)
    {
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            MetroMessageDialog::ShowError(
                this,
                QStringLiteral("Error"),
                QStringLiteral(
                    "No project is loaded.\n"
                    "Open or create a project before copying a Project Design."));
            return;
        }

        VLNV destVlnv;
        if (!AL_UI2::MetroCopyPrjDesignDialog::Exec(this, srcVlnv, &destVlnv))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignRequestCopyToDesign(srcVlnv, destVlnv);
    }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
    void MainWindow::onClearItemSelectionEx()
    {
        AL_UI::HWDesignWidgetEx* designWidget = dynamic_cast<AL_UI::HWDesignWidgetEx*>(_DrawingBoard->currentWidget());

        dockHandler_->clearItemSelectionEx(designWidget);
    }
#endif	

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onClearItemSelection()
    //-----------------------------------------------------------------------------
    void MainWindow::onClearItemSelection()
    {
        AL_UI::HWDesignWidget* designWidget = dynamic_cast<AL_UI::HWDesignWidget*>(_DrawingBoard->currentWidget());

        dockHandler_->clearItemSelection(designWidget);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onDesignChanged()
    //-----------------------------------------------------------------------------
    void MainWindow::onDesignChanged()
    {
        // find the currently open editor
        QWidget* widget = _DrawingBoard->currentWidget();

        // if editor was found
        if (widget)
        {
            AL_UI::DesignWidget* editor = dynamic_cast<AL_UI::DesignWidget*>(widget);

            // if editor is design widget then set it to be modified.
            if (editor)
            {
                // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
                editor->slotSetModified(true);
                updateMenuStrip();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onDesignDocumentRefreshed()
    //-----------------------------------------------------------------------------
    void MainWindow::onDesignDocumentRefreshed()
    {
        dockHandler_->refreshDesignDocument(_DrawingBoard->currentWidget());
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onAdjustVisibilityInWindow()
    //-----------------------------------------------------------------------------
    void MainWindow::onAdjustVisibilityInWindow(AL_UI::TabDocument::SupportedWindows type, bool show)
    {
        int tabCount = _DrawingBoard->count();
        QWidget* currentWidget = nullptr;
        if (tabCount > 0)
        {
            currentWidget = _DrawingBoard->currentWidget();
        }

        dockHandler_->setWindowVisibilityForSupportedWindow(currentWidget, type, show);
    }

    //-----
    // Function: MainWindow::slotWindowViewShowWelcomeScreen()
    // Date: 18.09.2026
    // Activate an existing Welcome tab; otherwise create one on the primary board.
    // Changed: 18.09.2026 — Renamed from onOpenWelcomeWindow; skip duplicate tabs.
    //-----
    void MainWindow::slotWindowViewShowWelcomeScreen()
    {
        if (_DesignTabSession != nullptr && _DesignTabSession->ActivateExistingWelcome())
        {
            return;
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        AL_UI::WelcomeScreen* welcomeScreen = new AL_UI::WelcomeScreen(this);

        _DrawingBoard->addAndOpenDocument(welcomeScreen);

        QApplication::restoreOverrideCursor();
    }

    //-----
    // Function: MainWindow::slotWindowViewCloseAllTabs()
    // Date: 18.09.2026
    // Close every tab including Welcome; dirty Cancel leaves remaining tabs open.
    //-----
    void MainWindow::slotWindowViewCloseAllTabs()
    {
        TryCloseAllOpenDocuments();
    }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
    //-----------------------------------------------------------------------------
    // Function: MainWindow::onCreateNewDesignEx()
    // NOTE : Dev Feature
    //-----------------------------------------------------------------------------
    void MainWindow::onCreateNewDesignEx()
    {
        AL_UI2::NewDesignExDialog dialog;

        connect(&dialog, SIGNAL(createDesign(VLNV const&)), this, SLOT(onCreateDesignEx(VLNV const&)), Qt::UniqueConnection);

        dialog.exec();
    }
#endif	

    //-----------------------------------------------------------------------------
    // Function: mainwindow::openBus()
    // Changed: 04.09.2026 — Open AL_UI_BUSDEF_EDITOR::BusDefinitionEditor (Ex2) instead of AL_UI.
    //-----------------------------------------------------------------------------
    void MainWindow::openBus(const VLNV& busDefVLNV)
    {
        if (isOpen(busDefVLNV) || !busDefVLNV.isValid())
        {
            return;
        }

        // Check if the bus editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == busDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        // Editor for given vlnv was not yet open so create one for it
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef;

        if (libraryHandler_->contains(busDefVLNV) &&
            libraryHandler_->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION)
        {
            busDef = libraryHandler_->getModel(busDefVLNV).dynamicCast<AL_IPXACTModels::BusDefinition>();
        }
        else
        {
            emit errorMessage(tr("[ ERROR ] | Open | Bus definition %1 was not found in the library").arg(busDefVLNV.toString()));
            return;
        }

        // Changed: 04.09.2026 — Ex2 Bus Definition editor (DLL / AL_UI_BUSDEF_EDITOR).
        auto* editor = new AL_UI_BUSDEF_EDITOR::BusDefinitionEditor(this, libraryHandler_, busDef);

        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::openAbsDef()
    // Changed: 04.09.2026 — Open AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor (Ex2).
    //-----------------------------------------------------------------------------
    void MainWindow::openAbsDef(const VLNV& absDefVLNV)
    {
        if (isOpen(absDefVLNV) || !absDefVLNV.isValid())
        {
            return;
        }

        // Check if the abstraction editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == absDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;

        if (absDefVLNV.isValid())
        {
            if (libraryHandler_->contains(absDefVLNV) &&
                libraryHandler_->getDocumentType(absDefVLNV) == VLNV::ABSTRACTIONDEFINITION)
            {
                absDef = libraryHandler_->getModel(absDefVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition>();
            }
            else
            {
                emit errorMessage(tr("[ ERROR ] | Open | Abstraction definition %1 was not found in the library").arg(
                    absDefVLNV.toString()));
                return;
            }
        }


        // Changed: 04.09.2026 — Ex2 Abstraction Definition editor (DLL / AL_UI_ABSDEF_EDITOR).
        auto* editor = new AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor(this, libraryHandler_, absDef);

        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenBus()
    // Changed: 04.09.2026 — Open Ex2 BusDefinitionEditor (AL_UI_BUSDEF_EDITOR).
    // Changed: 03.09.2026 — Open BusDefinitionEditor only (separate from AbsDef).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenBus(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef)
    {
        Q_UNUSED(absDefVLNV);
        Q_UNUSED(disableBusDef);

        if (isOpen(busDefVLNV) || !busDefVLNV.isValid())
        {
            return;
        }

        // Check if the bus editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == busDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef;

        if (libraryHandler_->contains(busDefVLNV) &&
            libraryHandler_->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION)
        {
            busDef = libraryHandler_->getModel(busDefVLNV).dynamicCast<AL_IPXACTModels::BusDefinition>();
        }
        else
        {
            emit errorMessage(tr("[ ERROR ] | Open | Bus definition %1 was not found in the library").arg(busDefVLNV.toString()));
            return;
        }

        // Changed: 04.09.2026 — Ex2 Bus Definition editor (DLL / AL_UI_BUSDEF_EDITOR).
        auto* editor = new AL_UI_BUSDEF_EDITOR::BusDefinitionEditor(this, libraryHandler_, busDef);
        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenAbsDef()
    // Changed: 04.09.2026 — Open Ex2 AbstractionDefinitionEditor (AL_UI_ABSDEF_EDITOR).
    // Changed: 03.09.2026 — Open AbstractionDefinitionEditor only (separate from BusDef).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenAbsDef(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef)
    {
        Q_UNUSED(busDefVLNV);
        Q_UNUSED(disableBusDef);

        if (isOpen(absDefVLNV) || !absDefVLNV.isValid())
        {
            return;
        }

        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == absDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;

        if (libraryHandler_->contains(absDefVLNV) &&
            libraryHandler_->getDocumentType(absDefVLNV) == VLNV::ABSTRACTIONDEFINITION)
        {
            absDef = libraryHandler_->getModel(absDefVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition>();
        }
        else
        {
            emit errorMessage(tr("[ ERROR ] | Open | Abstraction definition %1 was not found in the library").arg(
                absDefVLNV.toString()));
            return;
        }

        // Changed: 04.09.2026 — Ex2 Abstraction Definition editor (DLL / AL_UI_ABSDEF_EDITOR).
        auto* editor = new AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor(this, libraryHandler_, absDef);
        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: onOpenDesign_Project()
    // Changed: 26.11.2026 — Early return with error when design VLNV is invalid so
    // getDesign is never called with an empty hierarchy reference.
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenDesign_Project(VLNV const& vlnv, QString const& viewName)
    {
        // The vlnv must always be for a component.
        Q_ASSERT(projectHandler_->getDocumentType(vlnv) == VLNV::COMPONENT);

        QSharedPointer<AL_IPXACTModels::Component> comp = projectHandler_->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();

        // Check if the design is already open.
        VLNV refVLNV = comp->getHierRef(viewName);
        VLNV designVLNV = projectHandler_->getDesignVLNV(refVLNV);
        if (!designVLNV.isValid())
        {
            emit errorMessage(tr(
                "[ ERROR ] | Open | Component %1 view \"%2\" has no valid design reference. "
                "Cannot open HW Design.")
                .arg(vlnv.toString(), viewName));
            return;
        }

        if (isOpen(designVLNV) || hasInvalidReferences(comp->getHierRefs(), vlnv, projectHandler_))
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::Design> newDesign = projectHandler_->getDesign(designVLNV);
        dockHandler_->setupDesignParameterFinder(newDesign);

        AL_UI::DesignWidgetFactoryImplementation factory(projectHandler_,
                                                  projectLibraryHandler_,
                                                  dockHandler_->getDesignAndInstanceParameterFinder(),
                                                  dockHandler_->getDesignParameterFinder());

        AL_UI::DesignWidget* designWidget = factory.makeHWDesignWidget(this);

        // open the design in the designWidget
        designWidget->setDesign(vlnv, viewName);

        // if the design could not be opened
        if (designWidget->getOpenDocument().isEmpty())
        {
            delete designWidget;
            return;
        }

        connect(designWidget, SIGNAL(destroyed(QObject*)), this, SLOT(onClearItemSelection()), Qt::UniqueConnection);

        // Changed: 27.10.2026 — openDesign had no MainWindow slot. Child HW-Design
        // double-click emits this signal; onOpenDesign_Project opens the tab.
        connect(designWidget, SIGNAL(openDesign(const VLNV&, const QString&)),
            this, SLOT(onOpenDesign_Project(const VLNV&, const QString&)));
        // Changed: 12.10.2026 — Project HW Design Open Component is classified in
        // ComponentDesignDiagram::openInComponentEditor and opened by Window slots.
        connect(designWidget, SIGNAL(openBus(VLNV const&)),
            this, SLOT(openBus(VLNV const&)), Qt::UniqueConnection);

        
    //    connect(designWidget, SIGNAL(connectionSelected(GraphicsConnection*)),
    //        this, SLOT(onConnectionSelected(GraphicsConnection*)), Qt::UniqueConnection);

        connect(designWidget, SIGNAL(clearItemSelection()), this, SLOT(onClearItemSelection()), Qt::UniqueConnection);

        connect(designWidget, SIGNAL(refreshed()), this, SLOT(onDesignDocumentRefreshed()), Qt::UniqueConnection);

        _DrawingBoard->addAndOpenDocument(designWidget);
    }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
    //-----------------------------------------------------------------------------
    // Function: onOpenDesign_Project()
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenDesign_ProjectEx(VLNV const& vlnv, QString const& viewName)
    {
#if 0
        AL_UI::SchematicEditorWidget* editorDocument = new AL_UI::SchematicEditorWidget(this);

        if (editorDocument == nullptr)
        {
            return;
        }

        AL_UI::SchematicDl1OpenContext dl1Context;
        dl1Context.componentVlnv = vlnv;
        dl1Context.viewName = viewName;
        dl1Context.projectLibrary = projectHandler_;
        editorDocument->setDl1OpenContext(dl1Context);

        if (!editorDocument->initializeEditorDocument())
        {
            delete editorDocument;

            return;
        }

        connect(editorDocument, SIGNAL(signalActionDesignDiagramBlockOpened(const VLNV&)), this, SLOT(openSchematicComponentDetail(const VLNV&)), Qt::UniqueConnection);

        _DrawingBoard->addAndOpenDocument(editorDocument);

        if (!editorDocument->activateEditorDocument())
        {

        }
#endif
    }
#endif	

    //-----------------------------------------------------------------------------
    // Function: onOpenDesign_Console()
    // Changed: 26.11.2026 — Early return with error when design VLNV is invalid
    // (same guard as onOpenDesign_Project).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenDesign_Console(VLNV const& vlnv, QString const& viewName)
    {
        // The vlnv must always be for a component.
        Q_ASSERT(projectHandler_->getDocumentType(vlnv) == VLNV::COMPONENT);
        QSharedPointer<AL_IPXACTModels::Component> comp = projectHandler_->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();

        // Check if the design is already open.
        VLNV refVLNV = comp->getHierRef(viewName);
        VLNV designVLNV = projectHandler_->getDesignVLNV(refVLNV);

        if (!designVLNV.isValid())
        {
            emit errorMessage(tr(
                "[ ERROR ] | Open | Component %1 view \"%2\" has no valid design reference. "
                "Cannot open HW Design.")
                .arg(vlnv.toString(), viewName));
            return;
        }

        if (isOpen(designVLNV) || hasInvalidReferences(comp->getHierRefs(), vlnv, projectHandler_))
        {
            return;
        }

        QSharedPointer<AL_IPXACTModels::Design> newDesign = projectHandler_->getDesign(designVLNV);
        dockHandler_->setupDesignParameterFinder(newDesign);

        AL_UI::DesignWidgetFactoryImplementation factory(projectHandler_,
                                                  projectLibraryHandler_,
                                                  dockHandler_->getDesignAndInstanceParameterFinder(),
                                                  dockHandler_->getDesignParameterFinder());
        AL_UI::DesignWidget* designWidget = factory.makeHWDesignWidget(this);

        // open the design in the designWidget
        designWidget->setDesign(vlnv, viewName);

        // if the design could not be opened
        if (designWidget->getOpenDocument().isEmpty())
        {
            delete designWidget;
            return;
        }

        connect(designWidget, SIGNAL(destroyed(QObject*)), this, SLOT(onClearItemSelection()), Qt::UniqueConnection);
        // Changed: 27.10.2026 — Same missing openDesign slot as onOpenDesign_Project.
        // Nested opens from a console design stay on the console board.
        connect(designWidget, SIGNAL(openDesign(const VLNV&, const QString&)),
            this, SLOT(onOpenDesign_Console(const VLNV&, const QString&)));
        // Changed: 12.10.2026 — Project HW Design Open Component is classified in
        // ComponentDesignDiagram::openInComponentEditor and opened by Window slots.
        connect(designWidget, SIGNAL(openBus(VLNV const&)),
            this, SLOT(openBus(VLNV const&)), Qt::UniqueConnection);
        
        //  connect(designWidget, SIGNAL(connectionSelected(GraphicsConnection*)),
    //        this, SLOT(onConnectionSelected(GraphicsConnection*)), Qt::UniqueConnection);
        connect(designWidget, SIGNAL(clearItemSelection()), this, SLOT(onClearItemSelection()), Qt::UniqueConnection);
        connect(designWidget, SIGNAL(refreshed()), this, SLOT(onDesignDocumentRefreshed()), Qt::UniqueConnection);

        _DrawingBoard->addAndOpenDocument_Console(designWidget);
    }



    //-----------------------------------------------------------------------------
    // Function: onRefreshDesign_Console()
    //-----------------------------------------------------------------------------
    void MainWindow::onRefreshDesign_Console(VLNV const& vlnv, QString const& viewName)
    {
        // The vlnv must always be for a component.
        Q_ASSERT(projectHandler_->getDocumentType(vlnv) == VLNV::COMPONENT);
        QSharedPointer<AL_IPXACTModels::Component> comp = projectHandler_->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();

        // Check if the design is already open.
        VLNV refVLNV = comp->getHierRef(viewName);
        VLNV designVLNV = projectHandler_->getDesignVLNV(refVLNV);

        if (!isOpen(designVLNV))
        {
            return;
        }

        if (isOpen(designVLNV) || hasInvalidReferences(comp->getHierRefs(), vlnv, projectHandler_))
        {
            // close();
            for (int i = 0; i < _DrawingBoard->count(); i++)
            {
                AL_UI::TabDocument* document = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

                // if the document is already open is some tab
                if (document && document->getIdentifyingVLNV() == designVLNV)
                {
                    _DrawingBoard->refreshCurrentDocument();
                }
            }
        }
    }



    //-----------------------------------------------------------------------------
    // Function: onCloseDesign_Console()
    //-----------------------------------------------------------------------------
    void MainWindow::onCloseDesign_Console(VLNV const& vlnv, QString const& viewName)
    {
        // The vlnv must always be for a component.
        Q_ASSERT(projectHandler_->getDocumentType(vlnv) == VLNV::COMPONENT);
        QSharedPointer<AL_IPXACTModels::Component> comp = projectHandler_->getModel(vlnv).staticCast<AL_IPXACTModels::Component>();

        // Check if the design is already open.
        VLNV refVLNV = comp->getHierRef(viewName);
        VLNV designVLNV = projectHandler_->getDesignVLNV(refVLNV);

        if (isOpen(designVLNV) || hasInvalidReferences(comp->getHierRefs(), vlnv, projectHandler_))
        {
            // close();
            for (int i = 0; i < _DrawingBoard->count(); i++)
            {
                AL_UI::TabDocument* document = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));
                // if the document is already open is some tab
                if (document && document->getIdentifyingVLNV() == designVLNV)
                {
                    _DrawingBoard->closeAndRemoveDocument_Console(i);

                    emit noticeMessage("[ SYSTEM ] | Close | Design closed.");
                }
            }
        }
    }

    
    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenBus_Project()
    // Changed: 04.09.2026 — Open Ex2 BusDefinitionEditor (AL_UI_BUSDEF_EDITOR).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenBus_Project(const VLNV& busDefVLNV)
    {
        if (isOpen(busDefVLNV) || !busDefVLNV.isValid())
        {
            return;
        }

        // Check if the bus editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == busDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        // Editor for given vlnv was not yet open so create one for it
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef;

        if (projectHandler_->contains(busDefVLNV) &&
            projectHandler_->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION)
        {
            busDef = projectHandler_->getModel(busDefVLNV).dynamicCast<AL_IPXACTModels::BusDefinition>();
        }
        else
        {
            emit errorMessage(tr("[ ERROR ] | Open | Bus definition %1 was not found in the library").arg(busDefVLNV.toString()));
            return;
        }

        // Changed: 04.09.2026 — Ex2 Bus Definition editor (DLL / AL_UI_BUSDEF_EDITOR).
        auto* editor = new AL_UI_BUSDEF_EDITOR::BusDefinitionEditor(this, projectHandler_, busDef);

        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenAbsDef_Project()
    // Changed: 04.09.2026 — Open Ex2 AbstractionDefinitionEditor (AL_UI_ABSDEF_EDITOR).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenAbsDef_Project(const VLNV& absDefVLNV)
    {
        if (isOpen(absDefVLNV) || !absDefVLNV.isValid())
        {
            return;
        }

        // Check if the abstraction editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == absDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;

        if (absDefVLNV.isValid())
        {
            if (projectHandler_->contains(absDefVLNV) &&
                projectHandler_->getDocumentType(absDefVLNV) == VLNV::ABSTRACTIONDEFINITION)
            {
                absDef = projectHandler_->getModel(absDefVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition>();
            }
            else
            {
                emit errorMessage(tr("[ ERROR ] | Open | Abstraction definition %1 was not found in the library").arg(
                    absDefVLNV.toString()));
                return;
            }
        }


        // Changed: 04.09.2026 — Ex2 Abstraction Definition editor (DLL / AL_UI_ABSDEF_EDITOR).
        auto* editor = new AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor(this, projectHandler_, absDef);

        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenBus_projectLibrary()
    // Changed: 04.09.2026 — Open Ex2 BusDefinitionEditor (AL_UI_BUSDEF_EDITOR).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenBus_projectLibrary(const VLNV& busDefVLNV)
    {
        if (isOpen(busDefVLNV) || !busDefVLNV.isValid())
        {
            return;
        }

        // Check if the bus editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == busDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        // Editor for given vlnv was not yet open so create one for it
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef;

        if (projectLibraryHandler_->contains(busDefVLNV) &&
            projectLibraryHandler_->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION)
        {
            busDef = projectLibraryHandler_->getModel(busDefVLNV).dynamicCast<AL_IPXACTModels::BusDefinition>();
        }
        else
        {
    //        emit errorMessage(tr("[ ERROR ] | Open | Bus definition %1 was not found in the library").arg(busDefVLNV.toString()));
            return;
        }

        // Changed: 04.09.2026 — Ex2 Bus Definition editor (DLL / AL_UI_BUSDEF_EDITOR).
        auto* editor = new AL_UI_BUSDEF_EDITOR::BusDefinitionEditor(this, projectLibraryHandler_, busDef);

        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenAbsDef_projectLibrary()
    // Changed: 04.09.2026 — Open Ex2 AbstractionDefinitionEditor (AL_UI_ABSDEF_EDITOR).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenAbsDef_projectLibrary(const VLNV& absDefVLNV)
    {
        if (isOpen(absDefVLNV) || !absDefVLNV.isValid())
        {
            return;
        }

        // Check if the abstraction editor is already open and activate it.
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == absDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;

        if (absDefVLNV.isValid())
        {
            if (projectLibraryHandler_->contains(absDefVLNV) &&
                projectLibraryHandler_->getDocumentType(absDefVLNV) == VLNV::ABSTRACTIONDEFINITION)
            {
                absDef = projectLibraryHandler_->getModel(absDefVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition>();
            }
            else
            {
    //            emit errorMessage(tr("[ ERROR ] | Open | Abstraction definition %1 was not found in the library").arg(
    //                absDefVLNV.toString()));
                return;
            }
        }

        // Changed: 04.09.2026 — Ex2 Abstraction Definition editor (DLL / AL_UI_ABSDEF_EDITOR).
        auto* editor = new AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor(this, projectLibraryHandler_, absDef);

        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenBus_projectLibrary()
    // Changed: 04.09.2026 — Open Ex2 BusDefinitionEditor (AL_UI_BUSDEF_EDITOR).
    // Changed: 03.09.2026 — Open BusDefinitionEditor only (separate from AbsDef).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenBus_projectLibrary(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef)
    {
        Q_UNUSED(absDefVLNV);
        Q_UNUSED(disableBusDef);

        if (isOpen(busDefVLNV) || !busDefVLNV.isValid())
        {
            return;
        }

        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == busDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef;

        if (projectLibraryHandler_->contains(busDefVLNV) &&
            projectLibraryHandler_->getDocumentType(busDefVLNV) == VLNV::BUSDEFINITION)
        {
            busDef = projectLibraryHandler_->getModel(busDefVLNV).dynamicCast<AL_IPXACTModels::BusDefinition>();
        }
        else
        {
            return;
        }

        // Changed: 04.09.2026 — Ex2 Bus Definition editor (DLL / AL_UI_BUSDEF_EDITOR).
        auto* editor = new AL_UI_BUSDEF_EDITOR::BusDefinitionEditor(this, projectLibraryHandler_, busDef);
        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onOpenAbsDef_projectLibrary()
    // Changed: 04.09.2026 — Open Ex2 AbstractionDefinitionEditor (AL_UI_ABSDEF_EDITOR).
    // Changed: 03.09.2026 — Open AbstractionDefinitionEditor only (separate from BusDef).
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenAbsDef_projectLibrary(const VLNV& busDefVLNV, const VLNV& absDefVLNV, bool disableBusDef)
    {
        Q_UNUSED(busDefVLNV);
        Q_UNUSED(disableBusDef);

        if (isOpen(absDefVLNV) || !absDefVLNV.isValid())
        {
            return;
        }

        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* editor = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (editor && editor->getDocumentVLNV() == absDefVLNV)
            {
                _DrawingBoard->setCurrentIndex(i);
                return;
            }
        }

        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;

        if (projectLibraryHandler_->contains(absDefVLNV) &&
            projectLibraryHandler_->getDocumentType(absDefVLNV) == VLNV::ABSTRACTIONDEFINITION)
        {
            absDef = projectLibraryHandler_->getModel(absDefVLNV).staticCast<AL_IPXACTModels::AbstractionDefinition>();
        }
        else
        {
            emit errorMessage(tr("[ ERROR ] | Open | Abstraction definition %1 was not found in the library").arg(
                absDefVLNV.toString()));
            return;
        }

        // Changed: 04.09.2026 — Ex2 Abstraction Definition editor (DLL / AL_UI_ABSDEF_EDITOR).
        auto* editor = new AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor(this, projectLibraryHandler_, absDef);
        _DrawingBoard->addAndOpenDocument(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onCopyVLNV_projectLibrary()
    //-----------------------------------------------------------------------------
    void MainWindow::onCopyVLNV_projectLibrary(VLNV const& vlnv)
    {
        QString location = AwmProperties::Inst()->getDir_GlobalLibrary_Default();

        QString sourcePath = QString("%1/%2/%3/%4/%5").arg( location )
                .arg( vlnv.getVendor() )
                .arg( vlnv.getLibrary() )
                .arg( vlnv.getName() )
                .arg( vlnv.getVersion() );

        location = AwmProperties::Inst()->Project_Default()->Dir();

        location = location + "/library";

        QString destinationPath = QString("%1/%2/%3/%4/%5").arg( location )
                .arg( vlnv.getVendor() )
                .arg( vlnv.getLibrary() )
                .arg( vlnv.getName() )
                .arg( vlnv.getVersion() );


        bool bRet = Utility::copyDirectoryContents(sourcePath, destinationPath);

        if (bRet) {
            onProjectLibrarySearch();

            emit inputMessage("copylib " + vlnv.getVendor() + " " + vlnv.getLibrary() + " " + vlnv.getName() + " " + vlnv.getVersion());

            emit noticeMessage("[ SYSTEM ] | Copy Library | Selected library has been copied.");
        }

        else {
            emit errorMessage("[ ERROR ] | Copy Library | Something is wrong.");
        }

    //    QFileInfo fileInfo(sourcePath);

    //    if (fileInfo.isDir()) {
    //        copyDirectoryRecursively(sourcePath, destinationPath);
    //    }
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::onOpenFPGA()
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenFPGA(QString const& filePath)
    {
#if 0
        for (int i = 0; i < _DrawingBoard->count(); i++)
        {
            AL_UI::TabDocument* document = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->widget(i));

            if (document && document->getDocumentName() == filePath)
            {
                _DrawingBoard->setCurrentIndex(i);

                return;
            }

            else
            {
                QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

                AL_UI::TextEditor* textEditor = new AL_UI::TextEditor(this);
                textEditor->loadFile(filePath);

                _DrawingBoard->addAndOpenDocument(textEditor);

                QApplication::restoreOverrideCursor();

                return;
            }
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        AL_UI::TextEditor* textEditor = new AL_UI::TextEditor(this);
        textEditor->loadFile(filePath);

        _DrawingBoard->addAndOpenDocument(textEditor);

        QApplication::restoreOverrideCursor();
#endif
    }

    //-----
    // Function: MainWindow::slotLastDocumentClosed()
    // Changed: 18.09.2026 — Renamed from onLastDocumentClosed. Do not recreate Welcome;
    // View / Show Welcome Screen opens it on demand.
    //-----
    void MainWindow::slotLastDocumentClosed()
    {
        updateWindows();
    }

    void MainWindow::onDrawingBoardCurrentChanged(int index)
    {
        AL_UI::DrawingBoard* board = qobject_cast<AL_UI::DrawingBoard*>(sender());
        if (board == nullptr) {
            board = _DrawingBoard;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->widget(index));
        // update the menu
        if (doc)
        {
            updateWindows();
        }

        // Changed: 15.10.2026 — This call is the main DrawingBoard, so isSenderMainWindow is true.
        Utility::slotDelegateDrawingBoardCurrentDocumentChanged(_DrawingBoard, index, true);
    }
    
    //-----------------------------------------------------------------------------
    // Function: mainwindow::onProjectSearch()
    //
    //-----------------------------------------------------------------------------
    void MainWindow::onProjectSearch()
    {
        QApplication::setOverrideCursor(Qt::WaitCursor);
        //projectHandler_->SearchForIPXactFiles();
        //projectLibraryHandler_->SearchForIPXactFiles();
        //fpgaHandler_->searchForFPGAFiles();
        //libraryHandler_->SearchForIPXactFiles();
        QApplication::restoreOverrideCursor();

    #ifdef __AL_AWM_MODIFY__
    //    this->al_setWindowTitleWithProjectLocation();
    #endif
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::onProjectLibrarySearch()
    //
    //----------------------------------------------------------------------------
    void MainWindow::onProjectLibrarySearch()
    {
        QApplication::setOverrideCursor(Qt::WaitCursor);
        //projectLibraryHandler_->SearchForIPXactFiles();
        QApplication::restoreOverrideCursor();
    }
        
    
    //-----------------------------------------------------------------------------
    // Function: mainwindow::createComponent()
    //-----------------------------------------------------------------------------
    //void MainWindow::createComponent(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
    //    QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv, QString const& directory)
    //{
    //    Q_ASSERT(vlnv.isValid());

    //    // Create a component.
    //    QSharedPointer<AL_IPXACTModels::Component> component = QSharedPointer<AL_IPXACTModels::Component>(new AL_IPXACTModels::Component(vlnv));

    //    // Set Kactus attributes.
    //    component->setHierarchy(prodHier);
    //    component->setFirmness(firmness);
    //    component->setTags(tags);
    //    component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);

    //    component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

    //    // Create the file.
    //    if (!libraryHandler_->writeModelToFile(directory, component))
    //    {
    //        emit errorMessage("[ ERROR ] | Create | Something is wrong.");
    //        return;
    //    }

    //    runComponentWizard(component, directory);

    //    // Open the component editor.
    //    openComponent(vlnv);

    //    unlockNewlyCreatedDocument(vlnv);
    //}

    //-----------------------------------------------------------------------------
    // Function: mainwindow::createDesign()
    //-----------------------------------------------------------------------------
    void MainWindow::createDesign(AL_IPXACTModels::KactusAttribute::ProductHierarchy prodHier, AL_IPXACTModels::KactusAttribute::Firmness firmness,
        QVector<AL_IPXACTModels::TagData> tags, VLNV const& vlnv, QString const& directory)
    {
        Q_ASSERT(vlnv.isValid());

    
        VLNV designVLNV(VLNV::DESIGN, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".design", vlnv.getVersion());
        VLNV desConfVLNV(VLNV::DESIGNCONFIGURATION, vlnv.getVendor(), vlnv.getLibrary(),
            vlnv.getName().remove(".comp") + ".designcfg", vlnv.getVersion());

        // Create a component and a hierarchical view .
        QSharedPointer<AL_IPXACTModels::Component> component(new AL_IPXACTModels::Component(vlnv));

        // Set Kactus2 attributes.
        component->setHierarchy(prodHier);
        component->setFirmness(firmness);
        component->setTags(tags);

        component->setImplementation(AL_IPXACTModels::KactusAttribute::HW);
        component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        QSharedPointer<AL_IPXACTModels::View> newHierarchicalView(new AL_IPXACTModels::View());
        newHierarchicalView->setName(AL_Comm::NameGenerationPolicy::hierarchicalViewName());

        QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> tempReference (new AL_IPXACTModels::ConfigurableVLNVReference(desConfVLNV));

        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> hierarchicalInstantiation
            (new AL_IPXACTModels::DesignConfigurationInstantiation(desConfVLNV.getName() + "_" + desConfVLNV.getVersion()));
        hierarchicalInstantiation->setDesignConfigurationReference(tempReference);

        newHierarchicalView->setDesignConfigurationInstantiationRef(hierarchicalInstantiation->name());

        component->getDesignConfigurationInstantiations()->append(hierarchicalInstantiation);
        component->getViews()->append(newHierarchicalView);

        QStringList viewNames = component->getHierViews();
        Q_ASSERT(!viewNames.isEmpty());

        // Create the files.
        QString currentPath = QDir::currentPath();

    #ifdef __AL_AWM_MODIFY__
        QString workingDirectory = AwmProperties::Inst()->Project_Default()->Dir();
    #else
        QString workingDirectory = SettingManager::getDefaultProjectLocation();
    #endif

        QString scriptDirectory = workingDirectory + "/script";

        QDir::setCurrent(workingDirectory);

        QString test = QDir::currentPath();

        QStringList arguments;

        QProcess *process;

        process = new QProcess(this);

         process->start("/bin/csh", QStringList() << "-c" << "source setprj");

        if (process->waitForFinished(-1)) {
            QByteArray result = process->readAllStandardOutput();
            qDebug() << "Command output:" << result;
        }
        else {
            QByteArray error = process->readAllStandardError();
            qDebug() << "Error output:" << error;
        }

        bool bRet = false;
        QString program;
        program = workingDirectory + "/bin/awsh";


        arguments.append("python2");
        arguments.append(scriptDirectory + "/hw_design_gen_by_tony/script_gen.py");
        arguments.append("-vendor");
    //    arguments.append(pri.getName());
        arguments.append(vlnv.getVendor());
        arguments.append("-lib-name");
        //    arguments.append("platform");
        arguments.append(vlnv.getLibrary());
        arguments.append("-module-name");
    //    arguments.append(pri.getName());
        arguments.append(vlnv.getName());
        arguments.append("-version");
    //    arguments.append(pri.getVersion());
        arguments.append(vlnv.getVersion());

        process->setWorkingDirectory(workingDirectory);

        process->start(program, arguments);

        if (process->waitForFinished(-1)) {
            bRet = true;
            QByteArray result = process->readAllStandardOutput();
            qDebug() << "Command output:" << result;

            emit inputMessage("create ip " + vlnv.getVendor() + " " + vlnv.getLibrary() + " " + vlnv.getName() + " " + vlnv.getVersion());
        }
        else {
            bRet = false;
            QByteArray error = process->readAllStandardError();
            qDebug() << "Error output:" << error;
        }

        delete process;

        QDir::setCurrent(currentPath);

        if (bRet)
        {
            emit AwmSignal::GetInst()->signalAppManualReloadRun();
    

            // Open the design.
            onOpenDesign_Project(vlnv, viewNames.first());

            unlockNewlyCreatedDocument(vlnv);

            emit noticeMessage("[ SYSTEM ] | Create | IP has been created.");
        }

        else
        {
            emit errorMessage("[ ERROR ] | Create | Something is wrong.");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::createBus()
    //-----------------------------------------------------------------------------
    void MainWindow::createBus(VLNV const& vlnv, QString const& directory)
    {
        Q_ASSERT(vlnv.isValid());
        Q_ASSERT(!directory.isEmpty());

        // create the vlnvs that identify the bus definition and abstraction definition
        VLNV busVLNV = vlnv;
        busVLNV.setType(VLNV::BUSDEFINITION);

        Q_ASSERT(!libraryHandler_->contains(busVLNV));

        VLNV absVLNV = busVLNV;

        // remove the possible .busDef from the end of the name field
        QString absDefName = busVLNV.getName();
        absDefName = absDefName.remove(".busDef", Qt::CaseInsensitive);

        absVLNV.setName(absDefName + ".absDef");
        absVLNV.setType(VLNV::ABSTRACTIONDEFINITION);

        // by default the abs def and bus def are saved to same directory
        QString absDirectory = directory;

        if (libraryHandler_->contains(absVLNV))
        {
            VLNV newAbsDefVLNV;

            if (!AL_UI::NewObjectDialog::saveAsDialog(this, libraryHandler_, absVLNV, newAbsDefVLNV, absDirectory,
                "Set VLNV for abstraction definition"))
            {
                // if user canceled
                return;
            }
            // save the created abstraction definition vlnv
            absVLNV = newAbsDefVLNV;
        }

        // Create a bus definition.
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef = QSharedPointer<AL_IPXACTModels::BusDefinition>(new AL_IPXACTModels::BusDefinition());
        busDef->setVlnv(busVLNV);
        busDef->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        // Create the file for the bus definition.
        bool success = true;

        if (!libraryHandler_->writeModelToFile(directory, busDef))
        {
            success = false;
        }

        // create an abstraction definition
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = QSharedPointer<AL_IPXACTModels::AbstractionDefinition>(new AL_IPXACTModels::AbstractionDefinition());
        absDef->setVlnv(absVLNV);
        absDef->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        // set reference from abstraction definition to bus definition
        absDef->setBusType(busVLNV);

        // create the file for the abstraction definition
        if (!libraryHandler_->writeModelToFile(absDirectory, absDef))
        {
            success = false;
        }

        if (success)
        {
            emit inputMessage("create io " + vlnv.getVendor() + " " + vlnv.getLibrary() + " " + vlnv.getName() + " " + vlnv.getVersion());

            // Open the bus editor.
            openBus(busVLNV);

            unlockNewlyCreatedDocument(busVLNV);

            emit noticeMessage("[ SYSTEM ] | Create | IP has been created.");
        }
        else
        {
            emit errorMessage("[ ERROR ] | Create | Something is wrong.");
        }
    }


    bool MainWindow::OutputLogNoticeMessage(QByteArray result)
    {
        //---------- Output Log --------
        QString outputStr = QString::fromUtf8(result);
        QStringList stringList = outputStr.split("\n");
        QList<QString> outputList = stringList;

        // 출력 결과 확인
        for (const QString &line : outputList) {
            emit noticeMessage(line);
        }

        return true;
    }

    bool MainWindow::OutputLogErrorMessage(QByteArray result)
    {
        //---------- Output Log --------
        QString outputStr = QString::fromUtf8(result);
        QStringList stringList = outputStr.split("\n");
        QList<QString> outputList = stringList;

        // 출력 결과 확인
        for (const QString &line : outputList) {
            emit noticeMessage(line);
        }

        return true;
    }


    //-----------------------------------------------------------------------------
    // Function: MainWindow::createDesignForExistingComponent()
    //-----------------------------------------------------------------------------
    void MainWindow::createDesignForExistingComponent(VLNV const& vlnv)
    {
        Q_ASSERT(projectHandler_->contains(vlnv));
        Q_ASSERT(projectHandler_->getDocumentType(vlnv) == VLNV::COMPONENT);

        // Retrieve the component to which the design will be created.
        QSharedPointer<AL_IPXACTModels::Document> libComp = projectHandler_->getModel(vlnv);
        QSharedPointer<AL_IPXACTModels::Component> component = libComp.staticCast<AL_IPXACTModels::Component>();

        // Ask the user the VLNV, target path and view name.
        AL_UI2::NewDesignDialog dialog(projectHandler_, component, AL_IPXACTModels::KactusAttribute::HW, this);
        dialog.setVLNV(VLNV(VLNV::DESIGN, component->getVlnv().getVendor(), component->getVlnv().getLibrary(), "", ""));

        QSettings settings;
        QStringList suggestions = settings.value("Policies/HWViewNames").toStringList();
        dialog.setViewNameSuggestions(suggestions);
        component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        QString baseViewName = "";
        QString viewName = "";

        if (!suggestions.isEmpty())
        {
            baseViewName = suggestions.first();

            viewName = baseViewName;
            unsigned int runningNumber = 1;

            for (QSharedPointer<AL_IPXACTModels::View> view : *component->getViews())
            {
                if (view->name() == viewName)
                {
                    ++runningNumber;
                    viewName = baseViewName + QString::number(runningNumber);
                }
            }
        }

        dialog.setViewName(viewName);

        if (dialog.exec() == QDialog::Rejected)
        {
            return;
        }

        // Create the view.
        QSharedPointer<AL_IPXACTModels::View> view (new AL_IPXACTModels::View(dialog.getViewName()));

        VLNV designConfigVLNV = dialog.getDesignConfVLNV();
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> hierarchyInstantiation
            (new AL_IPXACTModels::DesignConfigurationInstantiation(AL_Comm::NameGenerationPolicy::designConfigurationInstantiationName(dialog.getQualifierName())));
        hierarchyInstantiation->setDesignConfigurationReference(
            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>( new AL_IPXACTModels::ConfigurableVLNVReference( designConfigVLNV ) ) );

        view->setDesignConfigurationInstantiationRef(hierarchyInstantiation->name());

        component->getViews()->append(view);
        component->getDesignConfigurationInstantiations()->append(hierarchyInstantiation);

        // Create the design and design configuration objects.
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf(new AL_IPXACTModels::DesignConfiguration(dialog.getDesignConfVLNV()));
        designConf->setDesignRef(dialog.getDesignVLNV());
        designConf->setDesignConfigImplementation(AL_IPXACTModels::KactusAttribute::HW);
        designConf->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        QSharedPointer<AL_IPXACTModels::Design> newDesign = QSharedPointer<AL_IPXACTModels::Design>(new AL_IPXACTModels::Design(dialog.getDesignVLNV()));
        newDesign->setDesignImplementation(AL_IPXACTModels::KactusAttribute::HW);
        newDesign->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

        newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
            "IO", AL_IPXACTModels::ColumnTypes::IO, 0, AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH)));
        newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
            "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
        newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
            "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
        newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(new AL_IPXACTModels::ColumnDesc(
            "Components", AL_IPXACTModels::ColumnTypes::COMPONENTS, 0, AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));

        projectHandler_->beginSave();

        bool success = true;

        if (!projectHandler_->writeModelToFile(dialog.getPath(), newDesign))
        {
            success = false;
        }

        if (!projectHandler_->writeModelToFile(dialog.getPath(), designConf))
        {
            success = false;
        }

        if (!projectHandler_->writeModelToFile(component))
        {
            success = false;
        }

        projectHandler_->endSave();

        if (success)
        {
            // Open the design.
            onOpenDesign_Project(vlnv, view->name());

            unlockNewlyCreatedDocument(vlnv);

        }
        else
        {
            emit errorMessage("[ ERROR ] | Create | Error saving files to disk.");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::unlockNewlyCreatedDocument()
    //-----------------------------------------------------------------------------
    void MainWindow::unlockNewlyCreatedDocument(VLNV const& vlnv)
    {
        AL_UI::TabDocument* document = dynamic_cast<AL_UI::TabDocument*>(_DrawingBoard->currentWidget());
        if (document && document->getIdentifyingVLNV() == vlnv)
        {
            document->setProtection(false);
        }
    }

    //-----
    // Function: MainWindow::ActionDesignVerilogGeneratorRun()
    // Changed: 02.11.2026 — Use the toolbar window's DrawingBoard. A missing
    // document returns without running the generator.
    //-----
    //-----------------------------------------------------------------------------
    // Function: MainWindow::runGenerator()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void MainWindow::ActionDesignVerilogGeneratorRun(AL_UI::DrawingBoard* board)
    {
        if (board == nullptr)
        {
            return;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        if (doc == nullptr)
        {
            return;
        }

        // Inform user that unsaved changes must be saved before continuing.
        if (doc->isModified())
        {
            // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
            if (MetroMessageDialog::ShowYesNo(
                this,
                tr("The document %1 has unsaved changes and needs to be "
                "saved before generators can be run. Save and continue?").arg(doc->getDocumentName()),
                QString()) == EMessageDialogResult::Negative || !doc->save())
            {
                return;
            }
        }

        // Retrieve the library component.
        VLNV compVLNV = doc->getDocumentVLNV();
        VLNV desVLNV = doc->getIdentifyingVLNV();
        QString viewName;

        // if the design is supported by the document type
        AL_UI::DesignWidget* desWidget = qobject_cast<AL_UI::DesignWidget*>(doc);
        if (desWidget)
        {
            // the vlnvs must be for different objects
            Q_ASSERT(compVLNV != desVLNV);

            // find the design config is one exists
            viewName = desWidget->getOpenViewName();
        }

        // Retrieve the plugin pointer from the action.
        AL_Plugins::VerilogGenerator * verilogGenerator = new AL_Plugins::VerilogGenerator(projectHandler_, projectLibraryHandler_, messageChannel_, AL_KactusAPI::VersionHelper::createVersionString(), this);
        verilogGenerator->runGenerator(compVLNV, viewName);

        // Refresh the document.
        doc->refresh();
    }

    #if DIAGRAM_TOOLS_SUPPORT_20240104 == 1

    //-----------------------------------------------------------------------------
    // Function: onDrawModeChanged()
    // Changed: 04.11.2026 — Drop primary-board cursor updates. DesignWidget::setMode
    // sets the cursor on the design that changed mode, including a tear-off host.
    // Changed: 14.09.2026 — Draw-mode icon sync moved to DesignDiagram::setMode (correct hostId).
    //-----------------------------------------------------------------------------
    void MainWindow::slotDesignDiagramModeChanged(EDrawMode oldMode, EDrawMode newMode)
    {
        Q_UNUSED(oldMode);
        Q_UNUSED(newMode);
    }



    //-----------------------------------------------------------------------------
    // Function: MainWindow::onOpenSchematic()
    //-----------------------------------------------------------------------------
    void MainWindow::onOpenSchematic(VLNV const& vlnv)
    {
        onOpenDesign_Console(vlnv, "hierarchical");
    }



    //-----------------------------------------------------------------------------
    // Function: MainWindow::onRefreshSchematic()
    //-----------------------------------------------------------------------------
    void MainWindow::onRefreshSchematic(VLNV const& vlnv)
    {
        onRefreshDesign_Console(vlnv, "hierarchical");
    }



    //-----------------------------------------------------------------------------
    // Function: MainWindow::onCloseSchematic()
    //-----------------------------------------------------------------------------
    void MainWindow::onCloseSchematic(VLNV const& vlnv)
    {
        onCloseDesign_Console(vlnv, "hierarchical");
    }

    //-----------------------------------------------------------------------------
    // Function: drawModeChange()
    // Changed: 04.11.2026 — Apply the draw mode to the toolbar window's current
    // tab. Host id 0 stays on the primary board.
    //-----------------------------------------------------------------------------
    void MainWindow::slotMenuActionChecked(EMainMenu menuId, quintptr toolBarHostId)
    {
        // Changed: 04.11.2026 — Tear-off toolbars name their own window. Do not
        // read the primary board when the check came from a detached host.
        AL_UI::DrawingBoard* board = Utility::DrawingBoardForToolBarHost(toolBarHostId, _DrawingBoard);
        if (board == nullptr)
        {
            return;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        if (doc == nullptr)
        {
            return;
        }

        if (menuId == EMainMenu::Design_Tool_Select)
        {
            doc->setMode(EDrawMode::MODE_SELECT);
        }
        else if (menuId == EMainMenu::Design_Interconnection_Tool)
        {
            doc->setMode(EDrawMode::MODE_CONNECT);
        }
        else if (menuId == EMainMenu::Design_Interface_Tool)
        {
            doc->setMode(EDrawMode::MODE_INTERFACE);
        }
        else if (menuId == EMainMenu::Design_Drafting_Tool)
        {
            doc->setMode(EDrawMode::MODE_DRAFT);
        }
        else if (menuId == EMainMenu::Design_Toggle_Off_Page_Tool)
        {
            doc->setMode(EDrawMode::MODE_TOGGLE_OFFPAGE);
        }
        else if (menuId == EMainMenu::Design_Label)
        {
            doc->setMode(EDrawMode::MODE_LABEL);
        }
    }

    //-----
    // Function: MainWindow::slotMenuActionUnChecked()
    // Changed: 04.11.2026 — Return the toolbar window's design to MODE_SELECT
    // and refresh that window's icons. Host id 0 stays on the primary board.
    // Date: 14.09.2026
    // Unchecking a draw-mode tool returns to MODE_SELECT and re-checks Select.
    //-----
    void MainWindow::slotMenuActionUnChecked(EMainMenu menuId, quintptr toolBarHostId)
    {
        bool const isDrawModeTool =
            menuId == EMainMenu::Design_Tool_Select
            || menuId == EMainMenu::Design_Interconnection_Tool
            || menuId == EMainMenu::Design_Interface_Tool
            || menuId == EMainMenu::Design_Drafting_Tool
            || menuId == EMainMenu::Design_Toggle_Off_Page_Tool
            || menuId == EMainMenu::Design_Label;
        if (!isDrawModeTool)
        {
            return;
        }

        // Changed: 04.11.2026 — Tear-off uncheck must not reset the primary board.
        AL_UI::DrawingBoard* board = Utility::DrawingBoardForToolBarHost(toolBarHostId, _DrawingBoard);
        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(
            board != nullptr ? board->currentWidget() : nullptr);
        if (doc != nullptr && (doc->getFlags() & AL_UI::TabDocument::DOC_DRAW_MODE_SUPPORT))
        {
            doc->setMode(EDrawMode::MODE_SELECT);
        }
        // setMode is a no-op when already SELECT; still restore the Select icon.
        // Changed: 04.11.2026 — Icon host is the toolbar window, not always MainWindow.
        quintptr const iconHostId = toolBarHostId != 0
            ? toolBarHostId
            : reinterpret_cast<quintptr>(this);
        AwmSignal::GetInst()->RequestDrawModeToolButtons(
            EDrawMode::MODE_SELECT,
            iconHostId,
            doc != nullptr && (doc->getFlags() & AL_UI::TabDocument::DOC_DRAW_MODE_SUPPORT));
    }

    //-----
    // Function: MainWindow::slotMenuActionClick()
    // Changed: 02.11.2026 — Design clicks use the toolbar window's DrawingBoard.
    // Host id 0 stays on the primary board.
    //-----
    void MainWindow::slotMenuActionClick(EMainMenu menuId, quintptr toolBarHostId)
    {
        // Changed: 02.11.2026 — Tear-off toolbars name their own window. Do not
        // read the primary board when the click came from a detached host.
        AL_UI::DrawingBoard* board = Utility::DrawingBoardForToolBarHost(toolBarHostId, _DrawingBoard);

        switch (menuId)
        {
            case EMainMenu::Design_Verilog_Generator:
                this->ActionDesignVerilogGeneratorRun(board);
                break;

            case EMainMenu::Design_Add_Column:
            {
                AL_UI::DesignWidget* editor = dynamic_cast<AL_UI::DesignWidget*>(
                    board != nullptr ? board->currentWidget() : nullptr);
                if (editor != nullptr)
                {
                    editor->addColumn();
                }
                break;
            }

            case EMainMenu::Design_Zoom_In:
                this->ActionDesignZoomIn(board);
                break;

            case EMainMenu::Design_Zoom_Out:
                this->ActionDesignZoomOut(board);
                break;

            case EMainMenu::Design_Zoom_Original:
                this->ActionDesignZoomOriginal(board);
                break;

            case EMainMenu::Design_Fit_Document_to_View:
                this->ActionDesignFitDocumenttoView(board);
                break;

            default:
                break;
        }
    }

    #endif

    #if PROTECTION_TOOLS_SUPPORT_20240104 == 1

    //-----------------------------------------------------------------------------
    // Function: onProtectionChanged()
    //-----------------------------------------------------------------------------
    void MainWindow::onProtectionChanged(bool locked)
    {
        if (locked)
        {
            actProtect_->setIcon(QIcon(":resources/Res/protection-locked.png"));
            actProtect_->setText(tr("Locked (Ctrl+L)"));
        }
        else
        {
            actProtect_->setIcon(QIcon(":resources/Res/protection-unlocked.png"));
            actProtect_->setText(tr("Unlocked (Ctrl+L)"));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: changeProtection()
    // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
    //-----------------------------------------------------------------------------
    void MainWindow::changeProtection(bool locked)
    {
        TabDocument* doc = static_cast<TabDocument*>(_DrawingBoard->currentWidget());

        // if there is no currently selected tab
        if (!doc)
        {
            return;
        }

        VLNV docVLNV = doc->getDocumentVLNV();
        Q_ASSERT(docVLNV.isValid());

        // if user set the document to be locked and it has been modified
        if (locked)
        {
            if (doc->isModified())
            {
                // ask user if he wants to save the changes made to document
                // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
                if (MetroMessageDialog::ShowYesNo(
                    this,
                    tr("The document has been modified. The changes need to be saved before the "
                    "document can be locked. Save changes and continue?"),
                    QString()) == EMessageDialogResult::Negative || !doc->save())
                {
                    actProtect_->setChecked(false);
                    return;
                }
            }
            // lock the document
            doc->setProtection(locked);
        }

        //If user wants to unlock the document.
        else
        {
            // The list containing tabs for the same document.
            QVector<TabDocument*> otherDocs;

            // If the same document has been edited in another editor.
            TabDocument* docToSave = 0;

            for (int i = 0; i < _DrawingBoard->count(); i++)
            {
                TabDocument* otherDoc = static_cast<TabDocument*>(_DrawingBoard->widget(i));
                Q_ASSERT(otherDoc);

                // if the other document is for the same component
                if (otherDoc != doc && otherDoc->getDocumentVLNV() == docVLNV)
                {
                    otherDocs.append(otherDoc);

                    // If there is a document that is not locked and has been modified.
                    if (!otherDoc->isProtected() && otherDoc->isModified())
                    {
                        // there should only be one doc at a time that can be modified
                        Q_ASSERT(!docToSave);

                        // this was the document that was modified
                        docToSave = otherDoc;
                    }
                }
            }

            // if there was document that was unlocked and modified
            if (docToSave)
            {
                // Ask the user if he wants to save and switch locks.
                // Changed: 14.09.2026 — Metro ShowYesNo, not QMessageBox.
                if (MetroMessageDialog::ShowYesNo(
                    this,
                    tr("The document is being edited in another tab and has unsaved changes. Changes need to be saved "
                       "before this tab can be unlocked. Save changes and switch locks?"),
                    QString()) == EMessageDialogResult::Negative)
                {
                    actProtect_->setChecked(true);
                    return;
                }

                // if the document could not be saved
                if (!docToSave->save())
                {
                    return;
                }
            }

            bool previouslyUnlocked = doc->isPreviouslyUnlocked();

            // User wanted to unlock this doc so go through other documents to see if they were unlocked.
            for (TabDocument* otherDoc : otherDocs)
            {
                otherDoc->setProtection(true);

                if (otherDoc->isPreviouslyUnlocked())
                {
                    previouslyUnlocked = true;
                }
            }

            if (!previouslyUnlocked)
            {
                QString message = tr("Are you sure you want to unlock the document?\n");
                QString detailMsg = "";

                // If edited document was component and has been instantiated in other components, print them.
                if (docVLNV.isValid() && libraryHandler_->getDocumentType(docVLNV) == VLNV::COMPONENT)
                {
                    QList<VLNV> list;
                    int refCount = libraryHandler_->getOwners(list, docVLNV);
                    if (refCount > 0)
                    {
                        message += tr("Changes to the document can affect %1 other documents.").arg(refCount);

                        detailMsg += tr("The component has been instantiated in the following %1 component(s):\n").arg(
                            refCount);
                        for (VLNV const& owner : list)
                        {
                            detailMsg += "* " + owner.toString() + "\n";
                        }
                    }
                    else
                    {
                        message += tr("Changes to the document can affect other documents. ");
                    }
                }
                else
                {
                    message += tr("Changes to the document can affect other documents. ");
                }

                message += "If you choose yes, this will not be asked next time for this document.";

                // Changed: 14.09.2026 — Metro ShowYesNo; former QMessageBox details are the body.
                if (MetroMessageDialog::ShowYesNo(this, message, detailMsg) == EMessageDialogResult::Negative)
                {
                    actProtect_->setChecked(true);
                    return;
                }
            }

            // mark the other documents also unlocked to keep the unlock history in sync.
            for (TabDocument* otherDoc : otherDocs)
            {
                otherDoc->setPreviouslyUnlocked();
            }

            // Unlock the document.
            doc->setProtection(locked);
        }

        dockHandler_->changeProtection(doc, locked);

        // Clear the item selection since the current instance is no longer valid.
        onClearItemSelection();

        onProtectionChanged(locked);

        updateMenuStrip();
    }

    #endif
    //-----------------------------------------------------------------------------
    // Function: updateMenuStrip()
    //-----------------------------------------------------------------------------
    void MainWindow::updateMenuStrip()
    {
        Utility::slotDelegateDrawingBoardDocumentContentChanged(_DrawingBoard);
    }

    //-----------------------------------------------------------------------------
    // Function: onUpdateZoomTools()
    //-----------------------------------------------------------------------------
    void MainWindow::onUpdateZoomTools()
    {
        Utility::UpdateZoomTools(_DrawingBoard);
    }

    //-----------------------------------------------------------------------------
    // Function: ActionDesignZoomIn()
    // Changed: 02.11.2026 — Zoom the toolbar window's document and refresh that window's tools.
    //-----------------------------------------------------------------------------
    void MainWindow::ActionDesignZoomIn(AL_UI::DrawingBoard* board)
    {
        if (board == nullptr)
        {
            return;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        if (doc == nullptr || (doc->getFlags() & AL_UI::TabDocument::DOC_ZOOM_SUPPORT) == 0)
        {
            return;
        }

        doc->setZoomLevel(doc->getZoomLevel() + 10);
        Utility::UpdateZoomTools(board);
    }

    //-----------------------------------------------------------------------------
    // Function: ActionDesignZoomOut()
    // Changed: 02.11.2026 — Zoom the toolbar window's document and refresh that window's tools.
    //-----------------------------------------------------------------------------
    void MainWindow::ActionDesignZoomOut(AL_UI::DrawingBoard* board)
    {
        if (board == nullptr)
        {
            return;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        if (doc == nullptr || (doc->getFlags() & AL_UI::TabDocument::DOC_ZOOM_SUPPORT) == 0)
        {
            return;
        }

        doc->setZoomLevel(doc->getZoomLevel() - 10);
        Utility::UpdateZoomTools(board);
    }

    //-----------------------------------------------------------------------------
    // Function: ActionDesignZoomOriginal()
    // Changed: 02.11.2026 — Zoom the toolbar window's document and refresh that window's tools.
    //-----------------------------------------------------------------------------
    void MainWindow::ActionDesignZoomOriginal(AL_UI::DrawingBoard* board)
    {
        if (board == nullptr)
        {
            return;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        if (doc == nullptr || (doc->getFlags() & AL_UI::TabDocument::DOC_ZOOM_SUPPORT) == 0)
        {
            return;
        }

        doc->setZoomLevel(100);
        Utility::UpdateZoomTools(board);
    }

    //-----------------------------------------------------------------------------
    // Function: ActionDesignFitDocumenttoView()
    // Changed: 02.11.2026 — Fit the toolbar window's document and refresh that window's tools.
    //-----------------------------------------------------------------------------
    void MainWindow::ActionDesignFitDocumenttoView(AL_UI::DrawingBoard* board)
    {
        if (board == nullptr)
        {
            return;
        }

        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(board->currentWidget());
        if (doc == nullptr || (doc->getFlags() & AL_UI::TabDocument::DOC_ZOOM_SUPPORT) == 0)
        {
            return;
        }

        doc->fitInView();
        Utility::UpdateZoomTools(board);
    }
        
    //-----------------------------------------------------------------------------
    // Function: MainWindow::setupVisibilitySetting()
    //-----------------------------------------------------------------------------
    void MainWindow::setupVisibilitySetting()
    {
        if (QSettings().value("Visible/Console").isNull())
        {
            QSettings().setValue("Visible/Console", true);
        }

        if (QSettings().value("Visible/Log").isNull())
        {
            QSettings().setValue("Visible/Log", true);
        }

        //if (QSettings().value("Visible/Report").isNull())
       // {
         //   QSettings().setValue("Visible/Report", true);
       // }
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::setupAndConnectProjectHandler()
    //-----------------------------------------------------------------------------
    void MainWindow::setupAndConnectProjectHandler()
    {
        connect(projectHandler_, SIGNAL(openDesign(const VLNV&, const QString&)),
            this, SLOT(onOpenDesign_Project(const VLNV&, const QString&)));

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
        connect(projectHandler_, SIGNAL(openDesignEx(const VLNV&, const QString&)),
            this, SLOT(onOpenDesign_ProjectEx(const VLNV&, const QString&)));
#endif			

        // Changed: 12.10.2026 — openComponent is Window::slotOpenComponent_ProjectDesign.
        connect(projectHandler_, SIGNAL(openBus(const VLNV&)),
            this, SLOT(onOpenBus_Project(const VLNV&)), Qt::UniqueConnection);

        connect(projectHandler_, SIGNAL(openAbsDef(const VLNV&)),
            this, SLOT(onOpenAbsDef_Project(const VLNV&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::setupAndConnectProjectLibraryHandler()
    //-----------------------------------------------------------------------------
    void MainWindow::setupAndConnectProjectLibraryHandler()
    {
        // Changed: 12.10.2026 — openComponent is Window::slotOpenComponent_ProjectLibrary.
        connect(projectLibraryHandler_, SIGNAL(openBus(const VLNV&, const VLNV&, bool)),
            this, SLOT(onOpenBus_projectLibrary(const VLNV&, const VLNV&, bool)), Qt::UniqueConnection);

        connect(projectLibraryHandler_, SIGNAL(openBus(const VLNV&)),
            this, SLOT(onOpenBus_projectLibrary(const VLNV&)), Qt::UniqueConnection);

        connect(projectLibraryHandler_, SIGNAL(openAbsDef(const VLNV&, const VLNV&, bool)),
            this, SLOT(onOpenAbsDef_projectLibrary(const VLNV&, const VLNV&, bool)), Qt::UniqueConnection);

        connect(projectLibraryHandler_, SIGNAL(openAbsDef(const VLNV&)),
            this, SLOT(onOpenAbsDef_projectLibrary(const VLNV&)), Qt::UniqueConnection);

        connect(projectLibraryHandler_, SIGNAL(copyVLNV(const VLNV&)),
            this, SLOT(onCopyVLNV_projectLibrary(const VLNV&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::setupAndConnectFPGAHandler()
    //-----------------------------------------------------------------------------
    void MainWindow::setupAndConnectFPGAHandler()
    {
        connect(fpgaHandler_, SIGNAL(openFPGA(QString const&)),
            this, SLOT(onOpenFPGA(QString const&)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::setupAndConnectLibraryHandler()
    //-----------------------------------------------------------------------------
    void MainWindow::setupAndConnectLibraryHandler()
    {
        connect(libraryHandler_, SIGNAL(openDesign(const VLNV&, const QString&)),
            this, SLOT(openDesign(const VLNV&, const QString&)));

        // Changed: 12.10.2026 — signalOpenComponent_GlobalLibrary is connected in Window.

    //    connect(libraryHandler_, SIGNAL(openSWDesign(const VLNV&, QString const&)),
    //        this, SLOT(openSWDesign(const VLNV&, QString const&)), Qt::UniqueConnection);
    //    connect(libraryHandler_, SIGNAL(openSystemDesign(const VLNV&, QString const&)),
    //        this, SLOT(openSystemDesign(const VLNV&, QString const&)), Qt::UniqueConnection);

        connect(libraryHandler_, SIGNAL(openBus(const VLNV&)),
            this, SLOT(openBus(const VLNV&)), Qt::UniqueConnection);

        connect(libraryHandler_, SIGNAL(openAbsDef(const VLNV&)),
            this, SLOT(openAbsDef(const VLNV&)), Qt::UniqueConnection);

        connect(libraryHandler_, SIGNAL(openBus(const VLNV&, const VLNV&, bool)),
            this, SLOT(onOpenBus(const VLNV&, const VLNV&, bool)), Qt::UniqueConnection);

        connect(libraryHandler_, SIGNAL(openAbsDef(const VLNV&, const VLNV&, bool)),
            this, SLOT(onOpenAbsDef(const VLNV&, const VLNV&, bool)), Qt::UniqueConnection);

    //    connect(libraryHandler_, SIGNAL(openComDefinition(const VLNV&)),
    //        this, SLOT(openComDefinition(const VLNV&)), Qt::UniqueConnection);
    //    connect(libraryHandler_, SIGNAL(openApiDefinition(const VLNV&)),
    //        this, SLOT(openApiDefinition(const VLNV&)), Qt::UniqueConnection);

    //    connect(libraryHandler_, SIGNAL(openApiDefinition(const VLNV&)),
    //        this, SLOT(openApiDefinition(const VLNV&)), Qt::UniqueConnection);

    
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::connectDockHandler()
    //-----------------------------------------------------------------------------
    void MainWindow::connectDockHandler()
    {
        connect(this, SIGNAL(inputMessage(QString const&)), dockHandler_, SIGNAL(inputMessage(QString const&)));
        connect(this, SIGNAL(noticeMessage(QString const&)), dockHandler_, SIGNAL(noticeMessage(QString const&)));
        connect(this, SIGNAL(errorMessage(QString const&)), dockHandler_, SIGNAL(errorMessage(QString const&)));
        connect(this, SIGNAL(undefinedMessage(QString const&)), dockHandler_, SIGNAL(undefinedMessage(QString const&)));
    
        connect(dockHandler_, SIGNAL(designChanged()), this, SLOT(onDesignChanged()), Qt::UniqueConnection);

    ////    connect(dockHandler_, SIGNAL(statusMessage(QString const&)),
    ////        statusBar_, SLOT(showMessage(QString const&)));
    ///

        // Connect Signal from Console
        connect(dockHandler_, SIGNAL(reloadLibrary()), this, SLOT(onLibrarySearch()));
        connect(dockHandler_, SIGNAL(reloadProject()), this, SLOT(onProjectSearch()));
        connect(dockHandler_, SIGNAL(reloadProjectLibrary()), this, SLOT(onProjectLibrarySearch()));
        connect(dockHandler_, SIGNAL(openSchematic(VLNV const&)), this, SLOT(onOpenSchematic(VLNV const&)));
        connect(dockHandler_, SIGNAL(refreshSchematic(VLNV const&)), this, SLOT(onRefreshSchematic(VLNV const&)));
        connect(dockHandler_, SIGNAL(closeSchematic(VLNV const&)), this, SLOT(onCloseSchematic(VLNV const&)));
        connect(dockHandler_, SIGNAL(requestSave()), this, SLOT(saveCurrentDocument()));
        connect(dockHandler_, SIGNAL(requestSaveAll()), this, SLOT(saveAll()));
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::hasInvalidReferences()
    //-----------------------------------------------------------------------------
    bool MainWindow::hasInvalidReferences(QList<VLNV> hierRefs, VLNV const& referencingVlnv, AL_KactusAPI::LibraryInterface* lh)
    {
        bool invalidReferences = false;
        for (VLNV const& ref : hierRefs)
        {
            // if the hierarchy referenced object is not found in library
            if (!lh->contains(ref))
            {
                emit errorMessage(tr("[ ERROR ] | Invalid References | Component %1 has hierarchical reference to object %2,"
                    " which is not found in library. Component is not valid and can not "
                    "be opened in design view. Edit component with component editor to "
                    "remove invalid references.").arg(referencingVlnv.toString(":")).arg(ref.toString(":")));
                invalidReferences = true;
            }

            // if the reference is to a wrong object type
            else if (lh->getDocumentType(ref) != VLNV::DESIGN &&
                lh->getDocumentType(ref) != VLNV::DESIGNCONFIGURATION)
            {
                emit errorMessage(tr("[ ERROR ] | Invalid References | Component %1 has hierarchical reference to object %2,"
                    " which is not design or design configuration. Component is not valid and"
                    " can not be opened in design view. Edit component with component editor to"
                    " remove invalid references.").arg(referencingVlnv.toString(":")).arg(ref.toString(":")));
                invalidReferences = true;
            }

            // if the reference is for a design configuration then check that also
            // the design is found
            else if (lh->getDocumentType(ref) == VLNV::DESIGNCONFIGURATION)
            {
                VLNV designVLNV = lh->getDesignVLNV(ref);

                QSharedPointer<AL_IPXACTModels::Document> libComp2 = lh->getModel(ref);
                QSharedPointer<AL_IPXACTModels::DesignConfiguration> desConf = libComp2.staticCast<AL_IPXACTModels::DesignConfiguration>();
                VLNV refToDesign = desConf->getDesignRef();

                // if the referenced design was not found in the library
                if (!designVLNV.isValid())
                {
                    emit errorMessage(tr("[ ERROR ] | Invalid References | Component %1 has hierarchical reference to object %2, "
                        "which is design configuration and references to design %3. This "
                        "design is not found in library so component can not be opened in "
                        "design view. Edit component with component editor to remove invalid references").arg(
                        referencingVlnv.toString(":"), ref.toString(":"), refToDesign.toString(":")));
                    invalidReferences = true;
                }
            }
        }

        return invalidReferences;
    }


    //-----------------------------------------------------------------------------
    // Function: MainWindow::isOpen()
    //-----------------------------------------------------------------------------
    bool MainWindow::isOpen(VLNV const& vlnv) const
    {
        if (!vlnv.isValid())
        {
            return false;
        }

        return Utility::ActivateTabDocumentByVlnv(_DrawingBoard, vlnv);
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::slotProjectLibraryRequestNavigateComponentBusInterfacePortMap()
    // Changed: 12.10.2026 — Open via signalOpenComponent_ProjectLibrary
    // (Window::slotOpenComponent_ProjectLibrary) before the focus timer.
    // Added: 24.08.2026 — Same flow as Global PortMap navigate, but opens via
    // onOpenComponent_ProjectLibrary (ComponentEditorEx + projectLibraryHandler_).
    // Changed: 10.09.2026 — Invalid VLNV falls back to open-tab Port Map navigation.
    //-----------------------------------------------------------------------------
    void MainWindow::slotProjectLibraryRequestNavigateComponentBusInterfacePortMap(
        VLNV const& componentVlnv,
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        // Changed: 10.09.2026 — When comp VLNV is unknown/invalid, try open CompEditor tabs by busIF.
        if (!componentVlnv.isValid()) {
            if (_DesignTabSession != nullptr
                && _DesignTabSession->TryNavigateBusInterfacePortMapOnOpenEditors(
                    busInterfaceName, abstractionVlnv, logicalPortName)) {
                raise();
                activateWindow();
            }
            return;
        }

        const auto navigateOnPrimaryBoard = [&]() -> bool {
            if (!Utility::ActivateTabDocumentByVlnv(_DrawingBoard, componentVlnv)) {
                return false;
            }

            QWidget* editorTab = _DrawingBoard->currentWidget();
            return AL_UI::NavigateToBusInterfacePortMap(
                editorTab, busInterfaceName, abstractionVlnv, logicalPortName);
        };

        if (navigateOnPrimaryBoard()) {
            raise();
            activateWindow();
            return;
        }

        if (_DesignTabSession != nullptr) {
            if (DesignTabHostWindow* host =
                    _DesignTabSession->FindDetachedHostContainingVlnv(componentVlnv)) {
                host->NavigateComponentBusInterfacePortMap(
                    componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
                return;
            }
        }

        // Changed: 12.10.2026 — Direct connection; the editor tab exists when emit returns.
        emit AwmSignal::GetInst()->signalOpenComponent_ProjectLibrary(componentVlnv);

        QTimer::singleShot(0, this, [this, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName]() {
            if (!Utility::ActivateTabDocumentByVlnv(_DrawingBoard, componentVlnv)) {
                return;
            }

            QWidget* editorTab = _DrawingBoard->currentWidget();
            if (AL_UI::NavigateToBusInterfacePortMap(
                    editorTab, busInterfaceName, abstractionVlnv, logicalPortName)) {
                raise();
                activateWindow();
            }
        });
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::slotProjectDesignRequestNavigateComponentBusInterfacePortMap()
    // Date: 04.11.2026
    // Same tab search as the Project Library slot. A missing tab opens
    // ComponentEditorByProjectDesign via signalOpenComponent_ProjectDesign.
    //-----------------------------------------------------------------------------
    void MainWindow::slotProjectDesignRequestNavigateComponentBusInterfacePortMap(
        VLNV const& componentVlnv,
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (!componentVlnv.isValid()) {
            if (_DesignTabSession != nullptr
                && _DesignTabSession->TryNavigateBusInterfacePortMapOnOpenEditors(
                    busInterfaceName, abstractionVlnv, logicalPortName)) {
                raise();
                activateWindow();
            }
            return;
        }

        const auto navigateOnPrimaryBoard = [&]() -> bool {
            if (!Utility::ActivateTabDocumentByVlnv(_DrawingBoard, componentVlnv)) {
                return false;
            }

            QWidget* editorTab = _DrawingBoard->currentWidget();
            return AL_UI::NavigateToBusInterfacePortMap(
                editorTab, busInterfaceName, abstractionVlnv, logicalPortName);
        };

        if (navigateOnPrimaryBoard()) {
            raise();
            activateWindow();
            return;
        }

        if (_DesignTabSession != nullptr) {
            if (DesignTabHostWindow* host =
                    _DesignTabSession->FindDetachedHostContainingVlnv(componentVlnv)) {
                host->NavigateComponentBusInterfacePortMap(
                    componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
                return;
            }
        }

        emit AwmSignal::GetInst()->signalOpenComponent_ProjectDesign(componentVlnv);

        QTimer::singleShot(0, this, [this, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName]() {
            if (!Utility::ActivateTabDocumentByVlnv(_DrawingBoard, componentVlnv)) {
                return;
            }

            QWidget* editorTab = _DrawingBoard->currentWidget();
            if (AL_UI::NavigateToBusInterfacePortMap(
                    editorTab, busInterfaceName, abstractionVlnv, logicalPortName)) {
                raise();
                activateWindow();
            }
        });
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::slotGlobalLibraryRequestNavigateBusDefinitionAbstraction()
    // Changed: 04.09.2026 — FocusLogicalPort via Ex2 AL_UI_ABSDEF_EDITOR editor.
    // Changed: 03.09.2026 — Open/focus AbstractionDefinitionEditor; FocusLogicalPort via Abs editor.
    // Changed: 20.08.2026 — Require only absDef VLNV. If the referenced bus definition is
    // missing from Global Library, open AbstractionDefinitionEditor via openAbsDef()
    // instead of onOpenBus(), which would abort without showing the absDef.
    //-----------------------------------------------------------------------------
    void MainWindow::slotGlobalLibraryRequestNavigateBusDefinitionAbstraction(
        VLNV const& busDefVlnv,
        VLNV const& absDefVlnv,
        QString const& logicalPortName)
    {
        if (!absDefVlnv.isValid()) {
            return;
        }

        const auto navigateOnCurrentTab = [&]() -> bool {
            QWidget* editorTab = _DrawingBoard->currentWidget();
            // Changed: 04.09.2026 — Ex2 AbsDef editor for logical-port focus.
            auto* absEditor = dynamic_cast<AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor*>(editorTab);
            if (!absEditor) {
                return false;
            }

            absEditor->FocusLogicalPort(logicalPortName);
            return true;
        };

        if (Utility::ActivateTabDocumentByVlnv(_DrawingBoard, absDefVlnv)) {
            navigateOnCurrentTab();
            raise();
            activateWindow();
            return;
        }

        // Prefer opening the AbsDef editor directly for logical-port navigation. Added: 03.09.2026
        openAbsDef(absDefVlnv);

        QTimer::singleShot(0, this, [this, absDefVlnv, logicalPortName, busDefVlnv]() {
            Q_UNUSED(busDefVlnv);
            if (!Utility::ActivateTabDocumentByVlnv(_DrawingBoard, absDefVlnv)) {
                return;
            }

            QWidget* editorTab = _DrawingBoard->currentWidget();
            // Changed: 04.09.2026 — Ex2 AbsDef editor for logical-port focus.
            auto* absEditor = dynamic_cast<AL_UI_ABSDEF_EDITOR::AbstractionDefinitionEditor*>(editorTab);
            if (absEditor) {
                absEditor->FocusLogicalPort(logicalPortName);
            }
            raise();
            activateWindow();
        });
    }

    //-----------------------------------------------------------------------------
    // Function: restoreSettings()
    //-----------------------------------------------------------------------------
    void MainWindow::restoreSettings()
    {
        workspace_.restoreSettings();
    //    updateWorkspaceMenu();
    //    actWorkspaces_->setText(workspace_.getCurrentWorkspace());

        dockHandler_->applySettings();

        // Changed: 22.12.2026 — Workspace restoreState must not leave the QML toolbars hidden.
        if (QToolBar* mainToolBar = this->findChild<QToolBar*>(QStringLiteral("AwmMainToolBar")))
        {
            mainToolBar->show();
        }
        if (QToolBar* rightToolBar = this->findChild<QToolBar*>(QStringLiteral("AwmRightToolBar")))
        {
            rightToolBar->show();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: saveSettings()
    //-----------------------------------------------------------------------------
    void MainWindow::saveSettings()
    {
        workspace_.saveSettings();
    }

    //-----------------------------------------------------------------------------
    // Function: loadWorkspace()
    //-----------------------------------------------------------------------------
    void MainWindow::loadWorkspace(QString const& workspaceName)
    {
        workspace_.loadWorkspace(workspaceName);

        updateWindows();
    }

    //-----------------------------------------------------------------------------
    // Function: updateWorkspaceMenu()
    //-----------------------------------------------------------------------------
    //void MainWindow::updateWorkspaceMenu()
    //{
    //    workspace_.updateWorkspaceMenu(&workspaceMenu_);
    //}

    //-----------------------------------------------------------------------------
    // Function: mainwindow::setupActions()
    //-----------------------------------------------------------------------------
    void MainWindow::setupActions()
    {
        connectVisibilityControls();
    }
    
    //-----------------------------------------------------------------------------
    // Function: mainwindow::updateWindows()
    //-----------------------------------------------------------------------------
    void MainWindow::updateWindows()
    {
        dockHandler_->updateWindows(_DrawingBoard->currentWidget());
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::connectVisibilityControls()
    //-----------------------------------------------------------------------------
    void MainWindow::connectVisibilityControls()
    {
        connect(dockHandler_, SIGNAL(adjustVisibilityInWindow(AL_UI::TabDocument::SupportedWindows, bool)),
            this, SLOT(onAdjustVisibilityInWindow(AL_UI::TabDocument::SupportedWindows, bool)));
        dockHandler_->connectVisibilityControls();
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::disconnectVisibilityControls()
    //-----------------------------------------------------------------------------
    void MainWindow::disconnectVisibilityControls()
    {
        disconnect(dockHandler_, SIGNAL(adjustVisibilityInWindow(TabDocument::SupportedWindows, bool)),
            this, SLOT(onAdjustVisibilityInWindow(TabDocument::SupportedWindows, bool)));
        dockHandler_->disconnectVisibilityControls();
    }

    //-----------------------------------------------------------------------------
    // Function: MainWindow::runComponentWizard()
    //-----------------------------------------------------------------------------
    void MainWindow::runComponentWizard(QSharedPointer<AL_IPXACTModels::Component> component, QString const& directory)
    {
        // Open the component wizard.
        AL_UI::ComponentWizard wizard(component, directory, projectHandler_, libraryHandler_, this);

        QString styleSheet("*[mandatoryField=\"true\"] { background-color: LemonChiffon; }");
        wizard.setStyleSheet(styleSheet);

        if (wizard.exec() == QDialog::Accepted)
        {
            // Save wizard changes.
            if (!libraryHandler_->writeModelToFile(wizard.getComponent()))
            {
                emit errorMessage("Error saving file to disk.");
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::setPluginVisibilities()
    //-----------------------------------------------------------------------------
    void MainWindow::setPluginVisibilities()
    {
        AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(_DrawingBoard->currentWidget());

        // Enable/disable the plugin generator actions based on the component being edited in the document.
        VLNV compVLNV;
        VLNV desVLNV;
        QSharedPointer<AL_IPXACTModels::Component const> component;
        QSharedPointer<AL_IPXACTModels::Design const> design;
        QSharedPointer<AL_IPXACTModels::DesignConfiguration const> designConfiguration;

        if (doc)
        {
            compVLNV = doc->getDocumentVLNV();
            desVLNV = doc->getIdentifyingVLNV();
            QSharedPointer<AL_IPXACTModels::Document const> libComp = libraryHandler_->getModelReadOnly(compVLNV);
            component = libComp.dynamicCast<AL_IPXACTModels::Component const>();

            if (component)
            {
                // if the design is supported by the document type
                AL_UI::DesignWidget* desWidget = qobject_cast<AL_UI::DesignWidget*>(doc);
                if (desWidget)
                {
                    // design is the object that identifies the editor
                    QSharedPointer<AL_IPXACTModels::Document const> libDes = libraryHandler_->getModelReadOnly(desVLNV);
                    design = libDes.dynamicCast<AL_IPXACTModels::Design const>();

                    // find the design config is one exists
                    QString viewName = desWidget->getOpenViewName();

                    // The name must exist!
                    Q_ASSERT(!viewName.isEmpty());

                    VLNV desConfVLNV;

                    // the implementation defines where to search for the hierarchy ref
                    switch (desWidget->getImplementation())
                    {
                    case AL_IPXACTModels::KactusAttribute::HW:
                    case AL_IPXACTModels::KactusAttribute::SW:
                        {
                            desConfVLNV = component->getHierRef(viewName);
                            break;
                        }
                    case AL_IPXACTModels::KactusAttribute::Implementation::SYSTEM:
                        {
                            desConfVLNV = component->getHierSystemRef(viewName);
                            break;
                        }
                    default:
                        {
                            Q_ASSERT(false);
                            return;
                        }
                    }

                    // if the hierarchy ref is not directly to the design but design config is in between
                    if (desConfVLNV.isValid() && desConfVLNV != desVLNV)
                    {
                         QSharedPointer<AL_IPXACTModels::Document const> libDesConf = libraryHandler_->getModelReadOnly(desConfVLNV);
                         designConfiguration = libDesConf.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
                    }
                }
            }
        }

    }

    //-----
    // Function: MainWindow::TryCloseAllOpenDocuments()
    // Date: 09.09.2026
    // Close primary + detached design tabs; remove empty detached hosts on success.
    // Changed: 18.09.2026 — CloseAll treats Welcome as a normal tab.
    // Changed: 15.09.2026 — Success when only Welcome remains (closeAll skips WELCOME).
    //-----
    bool MainWindow::TryCloseAllOpenDocuments()
    {
        Q_ASSERT(_DesignTabSession != nullptr);
        if (!_DesignTabSession->CloseAllDocuments())
        {
            return false;
        }

        if (!_DesignTabSession->IsDesignTabDocumentCountZero())
        {
            return false;
        }

        _DesignTabSession->CloseAllDetachedHosts();
        return true;
    }

    //-----
    // Function: MainWindow::TryNavigateBusInterfacePortMapOnOpenEditors()
    // Date: 12.10.2026
    // Thin wrapper so Window can scan open editors without linking DesignTabSession.
    //-----
    bool MainWindow::TryNavigateBusInterfacePortMapOnOpenEditors(
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (_DesignTabSession == nullptr)
        {
            return false;
        }

        return _DesignTabSession->TryNavigateBusInterfacePortMapOnOpenEditors(
            busInterfaceName, abstractionVlnv, logicalPortName);
    }

    //-----
    // Function: MainWindow::TryNavigateDetachedHostComponentPortMap()
    // Date: 12.10.2026
    // Thin wrapper: find a detached host for the VLNV and open its Port Map.
    //-----
    bool MainWindow::TryNavigateDetachedHostComponentPortMap(
        VLNV const& componentVlnv,
        QString const& busInterfaceName,
        QString const& abstractionVlnv,
        QString const& logicalPortName)
    {
        if (_DesignTabSession == nullptr)
        {
            return false;
        }

        DesignTabHostWindow* host = _DesignTabSession->FindDetachedHostContainingVlnv(componentVlnv);
        if (host == nullptr)
        {
            return false;
        }

        host->NavigateComponentBusInterfacePortMap(
            componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: closeEvent()
    // Changed: 09.09.2026 — Use TryCloseAllOpenDocuments (includes primary board).
    //-----------------------------------------------------------------------------
    void MainWindow::closeEvent(QCloseEvent* event)
    {
        AwmSignal::RequestApplicationShutdown();

#ifdef __AL_AWM_MODIFY__
        QSettings settings;
        settings.setValue("geometry", saveGeometry());
        settings.setValue("AwmWindowState", saveState());
        QMainWindow::closeEvent(event);
#endif

        // disconnect the signals that would otherwise change the window states to be saved.
        disconnectVisibilityControls();

        // Go through all tab documents and ask the user what to do if they are not saved.
        if (!TryCloseAllOpenDocuments())
        {
            event->ignore();
        }
    }

    void MainWindow::changeEvent(QEvent* event)
    {
        /*if (event->type() == QEvent::ActivationChange && isActiveWindow() && _DesignTabSession != nullptr) {
            _DesignTabSession->SetActiveBoard(_DrawingBoard);
        }*/

        QMainWindow::changeEvent(event);

        // Changed: 27.08.2026 — Sync maximize glyph and Accent glow for frameless chrome.
        if (event->type() == QEvent::WindowStateChange && _MetroTitleBar)
        {
            _MetroTitleBar->SetMaximizedVisual(isMaximized());
        }
        else if (event->type() == QEvent::ActivationChange)
        {
            UpdateGlowColor(isActiveWindow());
            update();
        }
    }

    //-----
    // Function: MainWindow::paintEvent()
    // Date: 27.08.2026
    // Changed: 31.08.2026 — Paint only contentsMargins Glow ring; never fill under TabBar.
    // Draws Accent glow border around the frameless window (MahApps GlowBrush).
    //-----
    void MainWindow::paintEvent(QPaintEvent* event)
    {
        QMainWindow::paintEvent(event);

        QMargins const m = contentsMargins();
        if (m.isNull())
        {
            return;
        }

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, false);
        int const w = width();
        int const h = height();
        painter.fillRect(0, 0, w, m.top(), _GlowColor);
        painter.fillRect(0, h - m.bottom(), w, m.bottom(), _GlowColor);
        painter.fillRect(0, m.top(), m.left(), h - m.top() - m.bottom(), _GlowColor);
        painter.fillRect(w - m.right(), m.top(), m.right(), h - m.top() - m.bottom(), _GlowColor);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::hideEvent()
    //-----------------------------------------------------------------------------
    void MainWindow::hideEvent( QHideEvent* event )
    {
        disconnectVisibilityControls();
        QMainWindow::hideEvent(event);
    }

    //-----------------------------------------------------------------------------
    // Function: mainwindow::showEvent()
    //-----------------------------------------------------------------------------
    void MainWindow::showEvent( QShowEvent* event )
    {
        connectVisibilityControls();
        QMainWindow::showEvent(event);
    }


    
    void MainWindow::pythonOutputReaderCb(void* obj, QProcess* process)
    {
        MainWindow *pobj = (MainWindow *)obj;
        pobj->pythonOutputReader(process);
    }

    void MainWindow::pythonOutputReader(QProcess* process)
    {
        while (process->canReadLine())
        {
            QString output = process->readLine();
            QString outputTrimmed = output.replace("\n", "").replace("\r", "");
            if (output != "")
            {
                //consoleTcl->appendUndefinedMessage(outputTrimmed);
                //outputText.append(outputTrimmed);

                //emit inputMessage("create project " + project.getName() + " " + project.getVendor() + " " + project.getVersion());
                emit noticeMessage(outputTrimmed);

                ALOGD("[MainWindow,Py,Log]" << outputTrimmed);
            }
        }
    }

    //-----
    // Function: MainWindow::SetupChrome()
    // Date: 27.08.2026
    // Changed: 31.08.2026 — Accent Glow margins + StatusBar WA_StyledBackground for Accent fill.
    // Installs MetroTitleBar + existing menuBar as menuWidget and Accent StatusBar.
    //-----
    void MainWindow::SetupChrome()
    {
        // Changed: 27.08.2026 — Frameless MahApps-style chrome replaces native title bar.
        setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
        // Changed: 31.08.2026 — Inset layout so Accent Glow is not covered by children.
        setContentsMargins(1, 1, 1, 1);

        auto* topChrome = new QWidget(this);
        topChrome->setObjectName(QStringLiteral("MetroTopChrome"));
        topChrome->setAttribute(Qt::WA_StyledBackground, true);

        auto* topLayout = new QVBoxLayout(topChrome);
        topLayout->setContentsMargins(0, 0, 0, 0);
        topLayout->setSpacing(0);

        _MetroTitleBar = new MetroTitleBar(topChrome);
        _MetroTitleBar->SetTitle(windowTitle());
        _MetroTitleBar->SetIcon(windowIcon());
        // Changed: 27.08.2026 — Keep MetroTitleBar in sync with Version/Project windowTitle updates.
        connect(this, &QWidget::windowTitleChanged, _MetroTitleBar, &MetroTitleBar::SetTitle);
        topLayout->addWidget(_MetroTitleBar);

        // Reparent factory-built menuBar into chrome so File/... menus stay intact.
        QMenuBar* appMenuBar = menuBar();
        appMenuBar->setParent(topChrome);
        appMenuBar->setObjectName(QStringLiteral("MetroAppMenuBar"));
        topLayout->addWidget(appMenuBar);

        setMenuWidget(topChrome);

        statusBar()->setSizeGripEnabled(false);
        // Changed: 31.08.2026 — Fusion needs styled background for Accent StatusBar fill.
        statusBar()->setAttribute(Qt::WA_StyledBackground, true);
        statusBar()->show();
        statusBar()->addWidget(new QLabel(QStringLiteral("AWorld Magic | Ready"), statusBar()));
    }

    //-----
    // Function: MainWindow::SetupThemeMenus()
    // Changed: 31.08.2026 — Attach MahApps-style popups for all menubar menus.
    // Date: 27.08.2026
    // Changed: 27.08.2026 — Adds Font menu (family + point size) beside Theme/Accent.
    // Changed: 11.09.2026 — Nest Theme/Accent/Font under View → Appearance (not top-level).
    //-----
    void MainWindow::SetupThemeMenus()
    {
        // After setMenuWidget(topChrome), menuBar() would create a new empty bar — find the reparented one.
        QMenuBar* appMenuBar = nullptr;
        if (QWidget* chrome = menuWidget())
        {
            appMenuBar = chrome->findChild<QMenuBar*>(QStringLiteral("MetroAppMenuBar"));
        }
        if (!appMenuBar)
        {
            return;
        }

        // Changed: 11.09.2026 — Appearance shell is created by AL_View::MenuBar::Setup_SubMenu_View.
        QMenu* appearanceMenu = appMenuBar->findChild<QMenu*>(QStringLiteral("MetroAppearanceMenu"));
        if (!appearanceMenu)
        {
            return;
        }

        _ThemeMenu = appearanceMenu->addMenu(QStringLiteral("Theme"));
        _ThemeMenu->setObjectName(QStringLiteral("MetroThemeMenu"));
        _AccentMenu = appearanceMenu->addMenu(QStringLiteral("Accent"));
        _AccentMenu->setObjectName(QStringLiteral("MetroAccentMenu"));
        _FontMenu = appearanceMenu->addMenu(QStringLiteral("Font"));

        _ThemeActionGroup->setExclusive(true);
        _AccentActionGroup->setExclusive(true);
        _FontFamilyActionGroup->setExclusive(true);
        _FontPointSizeActionGroup->setExclusive(true);

        auto* lightAction = _ThemeMenu->addAction(QStringLiteral("Light"));
        lightAction->setCheckable(true);
        _ThemeActionGroup->addAction(lightAction);
        connect(lightAction, &QAction::triggered, this, &MainWindow::slotSelectLightTheme);

        auto* darkAction = _ThemeMenu->addAction(QStringLiteral("Dark"));
        darkAction->setCheckable(true);
        _ThemeActionGroup->addAction(darkAction);
        connect(darkAction, &QAction::triggered, this, &MainWindow::slotSelectDarkTheme);

        for (AwmAccentEntry const& accent : AwmThemeCatalog::Accents())
        {
            auto* accentAction = _AccentMenu->addAction(accent.Name);
            accentAction->setCheckable(true);
            accentAction->setData(accent.Name);
            accentAction->setIcon(CreateColorIcon(QColor(accent.ColorHex)));
            _AccentActionGroup->addAction(accentAction);
        }

        connect(_AccentActionGroup, &QActionGroup::triggered, this, &MainWindow::slotSelectAccent);

        QMenu* familyMenu = _FontMenu->addMenu(QStringLiteral("Family"));
        QStringList const installedFamilies = QFontDatabase::families();
        for (QString const& family : AwmThemeCatalog::FontFamilies())
        {
            if (!installedFamilies.contains(family, Qt::CaseInsensitive))
            {
                continue;
            }

            auto* familyAction = familyMenu->addAction(family);
            familyAction->setCheckable(true);
            familyAction->setData(family);
            _FontFamilyActionGroup->addAction(familyAction);
        }
        connect(_FontFamilyActionGroup, &QActionGroup::triggered, this, &MainWindow::slotSelectFontFamily);

        QMenu* sizeMenu = _FontMenu->addMenu(QStringLiteral("Size"));
        for (int pointSize : AwmThemeCatalog::FontPointSizes())
        {
            auto* sizeAction = sizeMenu->addAction(QString::number(pointSize));
            sizeAction->setCheckable(true);
            sizeAction->setData(pointSize);
            _FontPointSizeActionGroup->addAction(sizeAction);
        }
        connect(_FontPointSizeActionGroup, &QActionGroup::triggered, this, &MainWindow::slotSelectFontPointSize);

        AttachAllMenuPopups(appMenuBar);
    }

    //-----
    // Function: MainWindow::AttachMenuPopup()
    // Date: 31.08.2026
    // Moves the popup under the bar item so the open header and menu join.
    //-----
    void MainWindow::AttachMenuPopup(QMenu* menu)
    {
        if (!menu)
        {
            return;
        }

        connect(menu, &QMenu::aboutToShow, this, [this, menu]() {
            QTimer::singleShot(0, this, [this, menu]() {
                QWidget* const chrome = menuWidget();
                QMenuBar* const menuBarWidget = chrome
                    ? chrome->findChild<QMenuBar*>(QStringLiteral("MetroAppMenuBar"))
                    : nullptr;
                if (!menuBarWidget || !menu)
                {
                    return;
                }

                QAction* const barAction = menu->menuAction();
                QRect const itemRect = menuBarWidget->actionGeometry(barAction);
                // MahApps Placement=Bottom, HorizontalOffset=1, VerticalOffset=-2.
                QPoint const pos = menuBarWidget->mapToGlobal(
                    QPoint(itemRect.left() + 1, itemRect.bottom() - 2));
                menu->move(pos);
            });
        });
    }

    //-----
    // Function: MainWindow::AttachAllMenuPopups()
    // Date: 31.08.2026
    // Attach File / Project / View and other top-level menus.
    //-----
    void MainWindow::AttachAllMenuPopups(QMenuBar* menuBar)
    {
        if (!menuBar)
        {
            return;
        }

        for (QAction* action : menuBar->actions())
        {
            if (QMenu* menu = action->menu())
            {
                AttachMenuPopup(menu);
            }
        }
    }

    //-----
    // Function: MainWindow::CreateColorIcon()
    // Changed: 31.08.2026 — No pen when border is unset (MahApps AccentMenuIcon).
    // Date: 27.08.2026
    // Builds a circular swatch icon for Theme/Accent menu items.
    //-----
    QIcon MainWindow::CreateColorIcon(QColor const& fillColor, QColor const& borderColor) const
    {
        QPixmap pixmap(16, 16);
        pixmap.fill(Qt::transparent);

        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing, true);
        if (borderColor.isValid())
        {
            painter.setPen(borderColor);
        }
        else
        {
            painter.setPen(Qt::NoPen);
        }
        painter.setBrush(fillColor);
        painter.drawEllipse(1, 1, 14, 14);

        return QIcon(pixmap);
    }

    //-----
    // Function: MainWindow::RefreshThemeMenus()
    // Date: 27.08.2026
    // Changed: 27.08.2026 — Also syncs Font family/size checkmarks.
    // Syncs Theme/Accent checkmarks and Light/Dark icons with AwmThemeManager.
    //-----
    void MainWindow::RefreshThemeMenus()
    {
        AwmThemeManager* themeManager = AwmThemeManager::Inst();

        for (QAction* action : _ThemeActionGroup->actions())
        {
            if (action->text() == QStringLiteral("Light"))
            {
                action->setChecked(themeManager->BaseTheme() == EBaseTheme::Light);
                action->setIcon(CreateColorIcon(
                    QColor(AwmThemeCatalog::BaseTokens(EBaseTheme::Light).Background),
                    QColor(AwmThemeCatalog::BaseTokens(EBaseTheme::Light).Foreground)));
            }
            else if (action->text() == QStringLiteral("Dark"))
            {
                action->setChecked(themeManager->BaseTheme() == EBaseTheme::Dark);
                action->setIcon(CreateColorIcon(
                    QColor(AwmThemeCatalog::BaseTokens(EBaseTheme::Dark).Background),
                    QColor(AwmThemeCatalog::BaseTokens(EBaseTheme::Dark).Foreground)));
            }
        }

        for (QAction* action : _AccentActionGroup->actions())
        {
            action->setChecked(action->data().toString() == themeManager->AccentName());
        }

        QString const activeFamily = AwmThemeCatalog::ResolveFontFamily(themeManager->FontFamily());
        for (QAction* action : _FontFamilyActionGroup->actions())
        {
            action->setChecked(action->data().toString().compare(activeFamily, Qt::CaseInsensitive) == 0);
        }

        int const activePointSize = AwmThemeCatalog::ResolveFontPointSize(themeManager->FontPointSize());
        for (QAction* action : _FontPointSizeActionGroup->actions())
        {
            action->setChecked(action->data().toInt() == activePointSize);
        }
    }

    //-----
    // Function: MainWindow::RefreshChromeTheme()
    // Date: 27.08.2026
    // Changed: 31.08.2026 — TitleBar + StatusBar use WindowTitleBrush (= Accent) like MahApps.
    // Pushes Theme/Accent tokens into TitleBar and Accent glow.
    //-----
    void MainWindow::RefreshChromeTheme()
    {
        AwmThemeManager* themeManager = AwmThemeManager::Inst();
        QColor const accent(themeManager->AccentColor());
        // MahApps IdealForeground: dark text on light accents (e.g. Yellow), else white.
        QColor const idealForeground =
            (0.2126 * accent.redF() + 0.7152 * accent.greenF() + 0.0722 * accent.blueF()) > 0.55
                ? QColor(Qt::black)
                : QColor(Qt::white);

        if (_MetroTitleBar)
        {
            // MahApps PART_WindowTitleBackground Fill = WindowTitleBrush (= Accent).
            _MetroTitleBar->ApplyThemeColors(accent, idealForeground, accent);
            _MetroTitleBar->SetMaximizedVisual(isMaximized());
        }

        // MahApps StatusBar Background = WindowTitleBrush (Accent); IdealForeground text.
        if (QStatusBar* bar = statusBar())
        {
            bar->setAttribute(Qt::WA_StyledBackground, true);
            bar->setStyleSheet(QStringLiteral(
                "QStatusBar {"
                "  background-color: %1;"
                "  color: %2;"
                "  border: none;"
                "  min-height: 22px;"
                "}"
                "QStatusBar::item { border: none; }"
                "QStatusBar QLabel {"
                "  color: %2;"
                "  background: transparent;"
                "  padding-left: 6px;"
                "}")
                                            .arg(accent.name(), idealForeground.name()));
        }

        UpdateGlowColor(isActiveWindow());
        update();
    }

    //-----
    // Function: MainWindow::UpdateGlowColor()
    // Date: 27.08.2026
    // Sets glow to Accent (active) or darker Accent (inactive NonActiveGlow).
    //-----
    void MainWindow::UpdateGlowColor(bool isActive)
    {
        QColor accent(AwmThemeManager::Inst()->AccentColor());
        _GlowColor = isActive ? accent : accent.darker(160);
    }

    //-----
    // Function: MainWindow::slotThemeChanged()
    // Date: 27.08.2026
    // Re-applies QSS and refreshes Metro chrome after Theme/Accent change.
    //-----
    void MainWindow::slotThemeChanged()
    {
        AwmThemeManager::Inst()->Apply(qApp);
        RefreshThemeMenus();
        RefreshChromeTheme();
    }

    //-----
    // Function: MainWindow::slotSelectLightTheme()
    // Date: 27.08.2026
    // Switches the application base theme to Light.
    //-----
    void MainWindow::slotSelectLightTheme()
    {
        AwmThemeManager::Inst()->SetBaseTheme(EBaseTheme::Light);
    }

    //-----
    // Function: MainWindow::slotSelectDarkTheme()
    // Date: 27.08.2026
    // Switches the application base theme to Dark.
    //-----
    void MainWindow::slotSelectDarkTheme()
    {
        AwmThemeManager::Inst()->SetBaseTheme(EBaseTheme::Dark);
    }

    //-----
    // Function: MainWindow::slotSelectAccent()
    // Date: 27.08.2026
    // Switches Accent from a menu action data name.
    //-----
    void MainWindow::slotSelectAccent(QAction* action)
    {
        if (!action)
        {
            return;
        }

        AwmThemeManager::Inst()->SetAccent(action->data().toString());
    }

    //-----
    // Function: MainWindow::slotSelectFontFamily()
    // Date: 27.08.2026
    // Switches app UI font family; keeps the current point size.
    //-----
    void MainWindow::slotSelectFontFamily(QAction* action)
    {
        if (!action)
        {
            return;
        }

        AwmThemeManager* themeManager = AwmThemeManager::Inst();
        themeManager->SetFont(action->data().toString(), themeManager->FontPointSize());
    }

    //-----
    // Function: MainWindow::slotSelectFontPointSize()
    // Date: 27.08.2026
    // Switches app UI font point size; keeps the current family.
    //-----
    void MainWindow::slotSelectFontPointSize(QAction* action)
    {
        if (!action)
        {
            return;
        }

        AwmThemeManager* themeManager = AwmThemeManager::Inst();
        themeManager->SetFont(themeManager->FontFamily(), action->data().toInt());
    }
    
}