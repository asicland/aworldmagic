#include <AL_MainWindow/BuildOptions.h>
#include <AL_MainWindow/MainWindow.h>
#include <AL_Signal2/AwmSignal2.h>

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



#include <UI/Common/graphicsItems/ComponentItem.h>
#include <UI/Common/graphicsItems/ConnectionEndpoint.h>
#include <UI/Editor/ComponentEditor/ComponentEditor.h>
#include <UI/Editor/ComponentEditor/parameterReferenceTree/ParameterReferenceTreeWindow.h>
//#include <editors/common/DesignParameterReferenceTree/DesignParameterReferenceCounter.h>
//#include <editors/common/DesignParameterReferenceTree/DesignParameterReferenceTree.h>
#include <UI/Common/ComponentInstanceEditor/ComponentInstanceEditor.h>

#if USE_CONFIGURATIONWINDOW == 1
#include <editors/common/ConfigurationEditor/ConfigurationEditor.h>
#endif // #if USE_CONFIGURATIONWINDOW == 1

#if USE_CONNECTIONWINDOW == 1
//#include <editors/common/ConnectionEditor/ConnectionEditor.h>
#include <UI/Common/ConnectionEditor/ConnectionEditor.h>
#endif // #if USE_CONNECTIONWINDOW == 1

//#include <editors/common/VendorExtensionEditor/VendorExtensionsEditor.h>

#include <UI/HWDesign/HWDesignWidget.h>
#include <UI/HWDesign/HWDesignDiagram.h>

#if USE_ADHOC_WINDOW == 1
#include <UI/HWDesign/AdHocItem.h>
#include <UI/HWDesign/AdhocEditor/AdhocEditor.h>
#endif // #if USE_ADHOC_WINDOW == 1

//#include <editors/SystemDesign/SystemDesignWidget.h>
//#include <editors/SystemDesign/SystemDetailsEditor/SystemDetailsEditor.h>


//#include <AL_MainWindow/AWMWidget.h>
#include <AL_MainWindow/DockWidget/Handler.h>
#include <AL_Factory/Mvvm.h>

namespace AL_MainWindow
{
    namespace DockWidget
    {
        namespace
        {
            // Changed: 07.11.2026 — Close is 3/4 of the previous 2x size (3/2 of the
            // style default). Float uses that same size and sits immediately left of close.
            // Doubles the Designer Shell / Log Window title-bar close button.
            // Added: 07.11.2026
            class BottomDockChromeStyle : public QProxyStyle
            {
            public:
                int pixelMetric(PixelMetric metric, const QStyleOption* option, const QWidget* widget) const override
                {
                    const int value = QProxyStyle::pixelMetric(metric, option, widget);
                    if (widget != nullptr
                        && (widget->objectName() == QLatin1String("qt_dockwidget_closebutton")
                            || widget->objectName() == QLatin1String("qt_dockwidget_floatbutton"))
                        && (metric == PM_SmallIconSize || metric == PM_DockWidgetTitleBarButtonMargin))
                    {
                        return value * 3 / 2;
                    }
                    return value;
                }

                QRect subElementRect(SubElement subElement, const QStyleOption* option, const QWidget* widget) const override
                {
                    if (subElement == SE_DockWidgetCloseButton)
                    {
                        return ScaleTitleButton(QProxyStyle::subElementRect(subElement, option, widget));
                    }

                    if (subElement == SE_DockWidgetFloatButton)
                    {
                        const QRect closeScaled = ScaleTitleButton(
                            QProxyStyle::subElementRect(SE_DockWidgetCloseButton, option, widget));
                        QRect rect = QProxyStyle::subElementRect(subElement, option, widget);
                        if (rect.isNull() || closeScaled.isNull())
                        {
                            return rect;
                        }

                        // Same box as close, packed against its left edge.
                        rect.setWidth(closeScaled.width());
                        rect.setHeight(closeScaled.height());
                        rect.moveRight(closeScaled.left() - 1);
                        rect.moveCenter(QPoint(rect.center().x(), closeScaled.center().y()));
                        return rect;
                    }

                    if (subElement == SE_DockWidgetTitleBarText)
                    {
                        const QRect closeBase = QProxyStyle::subElementRect(SE_DockWidgetCloseButton, option, widget);
                        const QRect floatBase = QProxyStyle::subElementRect(SE_DockWidgetFloatButton, option, widget);
                        const QRect closeScaled = ScaleTitleButton(closeBase);
                        QRect rect = QProxyStyle::subElementRect(subElement, option, widget);
                        if (!rect.isNull() && !closeScaled.isNull())
                        {
                            int extra = closeScaled.width() - closeBase.width();
                            if (!floatBase.isNull())
                            {
                                extra += closeScaled.width() - floatBase.width();
                            }
                            rect.setRight(qMax(rect.left(), rect.right() - extra));
                        }
                        return rect;
                    }

                    return QProxyStyle::subElementRect(subElement, option, widget);
                }

                //-----
                // Function: BottomDockChromeStyle::polish()
                // Date: 07.11.2026
                // QStyleSheetStyle paints the dock title with WindowText and ignores
                // the color on QDockWidget::title, so the title stays white on #1e1e1e.
                //-----
                void polish(QWidget* widget) override
                {
                    QProxyStyle::polish(widget);
                    if (qobject_cast<QDockWidget*>(widget) == nullptr)
                    {
                        return;
                    }

                    QPalette palette = widget->palette();
                    palette.setColor(QPalette::WindowText, QColor(QStringLiteral("#ffffff")));
                    widget->setPalette(palette);
                }

            private:
                // 3/2 of the style rect, right edge and vertical center unchanged.
                static QRect ScaleTitleButton(const QRect& rect)
                {
                    if (rect.isNull())
                    {
                        return rect;
                    }

                    const int right = rect.right();
                    const int centerY = rect.center().y();
                    QRect scaled = rect;
                    scaled.setWidth(qMax(1, rect.width() * 3 / 2));
                    scaled.setHeight(qMax(1, rect.height() * 3 / 2));
                    scaled.moveRight(right);
                    scaled.moveCenter(QPoint(scaled.center().x(), centerY));
                    return scaled;
                }
            };

            // One shared style for both bottom docks. Added: 07.11.2026
            QStyle* BottomDockChromeStyleInstance()
            {
                static BottomDockChromeStyle* style = nullptr;
                if (style == nullptr)
                {
                    style = new BottomDockChromeStyle();
                    style->setParent(QCoreApplication::instance());
                }
                return style;
            }

            // Bottom dock name tabs only. Design-document tabs live under the central widget.
            // Added: 07.11.2026
            void ApplyBottomDockTabFont(QMainWindow* mainWindow)
            {
                if (mainWindow == nullptr)
                {
                    return;
                }

                const QFont baseFont = mainWindow->font();
                QFont tabFont = baseFont;
                if (baseFont.pointSizeF() > 0)
                {
                    tabFont.setPointSizeF(baseFont.pointSizeF() * 0.75);
                }
                else if (baseFont.pixelSize() > 0)
                {
                    tabFont.setPixelSize(qMax(1, qRound(baseFont.pixelSize() * 0.75)));
                }

                // Dock name tabs are main-window children. Document tabs sit under the central widget.
                QWidget* central = mainWindow->centralWidget();
                const QList<QTabBar*> tabBars = mainWindow->findChildren<QTabBar*>();
                for (QTabBar* tabBar : tabBars)
                {
                    if (central != nullptr && central->isAncestorOf(tabBar))
                    {
                        continue;
                    }

                    // Changed: 07.11.2026 — Marks dock name tabs for the VS2022 rule
                    // QTabBar#AwmBottomDockTabBar. Design-document tabs are not renamed.
                    tabBar->setObjectName(QStringLiteral("AwmBottomDockTabBar"));
                    tabBar->setFont(tabFont);
                }
            }

            const QMap<AL_UI::TabDocument::SupportedWindows, QString> DOCK_SETTINGS =
            {
                //{ AL_UI::TabDocument::INSTANCEWINDOW, "InstanceVisibility" },
                { AL_UI::TabDocument::CONSOLEWINDOW, "ConsoleVisibility" },
                { AL_UI::TabDocument::OUTPUTWINDOW, "OutputVisibility" },
                //{ AL_UI::TabDocument::REPORTWINDOW, "ReportVisibility" },
            };
        };

        //-----------------------------------------------------------------------------
        // Function: Handler::Handler()
        //-----------------------------------------------------------------------------
        Handler::Handler(QSharedPointer<AL_Interface::ModelMain> modelMain,
                                             AL_KactusAPI::ProjectDesignHandler* project,
                                             AL_AwmApi::ProjectLibraryHandler* projectLibrary,
                                             AL_AwmApi::FPGAHandler* fpga,
                                             AL_KactusAPI::GlobalLibraryHandler* library,
                                             MessageMediator* messageChannel,
                                             QMainWindow* parent,
                                            AL_UI::DrawingBoard* designTab
        ) :
            _ModelMain(modelMain),
            _DesignTab(designTab),
            _ProjectDesignHandler(project),
            _ProjectLibraryHandler(projectLibrary),
            fpgaHandler_(fpga),
            _GlobalLibraryHandler(library),
            messageChannel_(messageChannel),
            _LeftTreeWidget(0),
            _DesignerShellDock(0),
            _DesignerShellDestroyPending(false),
            _LogDock(0),
            _LogDestroyPending(false),
            //ReportWindowDock_(0),
            designParameterFinder_(new AL_KactusAPI::ListParameterFinder()),
            designAndInstancesParameterFinder_(new AL_KactusAPI::MultipleParameterFinder()),
            docks_(),
            visibilityControls_(),
            visibilities_(),
            rightActions_(new QActionGroup(this)),
            mainWindow_(parent)
        {

    #if 0
            _DockWindowStyleString = QString(
                "QDockWidget {"
                "    titlebar-close-icon: url(:resources/Res/close.png);"
                "    titlebar-normal-icon: url(:resources/Res/float.png);"
                "}"
                "QDockWidget::title {"
                "    background-color: #f0f0f0;"
                "    color: #000000;"
                "    padding: 5px;"
                "    font-weight: 600;"
                "    border: none;"
                "}"
                "QDockWidget::close-button, QDockWidget::float-button {"
                "    background-color: transparent;"
                "    border: none;"
                "    padding: 2px;"
                "}"
                "QDockWidget::close-button:hover, QDockWidget::float-button:hover {"
                "    background-color: rgba(255, 255, 255, 0.2);"
                "    border-radius: 3px;"
                "}"
            );
    #else

            // Changed: 07.11.2026 — Title bar matches Designer Shell (#1e1e1e).
            // White glyphs come from dock_title_close.svg and dock_title_float.svg.
            // Changed: 07.11.2026 — close.png and float.png are not in the resource
            // tree. Those titlebar icon URLs replaced the style icons with an empty
            // QIcon, so the title-bar close button had no glyph. Leave the standard icons.
            _DockWindowStyleString = QString(
                "QDockWidget {"
                "    titlebar-close-icon: url(:/icon/Resource/dock_title_close.svg);"
                "    titlebar-normal-icon: url(:/icon/Resource/dock_title_float.svg);"
                "}"
                "QDockWidget::title {"
                "    background-color: #1e1e1e;"
                "    color: #ffffff;"
                "    padding-left: 4px;"
                "    padding-right: 4px;"
                "}"
                "QDockWidget::close-button, QDockWidget::float-button {"
                "    background-color: transparent;"
                "    border: none;"
                "    padding: 2px;"
                "}"
                "QDockWidget::close-button:hover, QDockWidget::float-button:hover {"
                "    background-color: rgba(255, 255, 255, 0.16);"
                "    border-radius: 3px;"
                "}"
            );

    #endif

            rightActions_->setExclusive(true);

            this->SetupDesignShellDockAndWindow();
            // Changed: 07.11.2026 — Startup still places the two docks side by side.
            // View-menu recreation uses PlaceCreatedBottomDock instead.
            mainWindow_->addDockWidget(Qt::BottomDockWidgetArea, _DesignerShellDock);
            this->SetupLogDockAndWindow(modelMain);
            mainWindow_->addDockWidget(Qt::BottomDockWidgetArea, _LogDock);
            //setupReportWindow();
            this->setupDockWidgets(modelMain);

            connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDocumentChanged, this, &Handler::slotWindowsDesignTabDocumentChanged);
            // Changed: 07.11.2026 — View menu creates a missing Designer Shell or Log Window.
            connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowViewShowDesignerShell, this, &Handler::slotWindowViewShowDesignerShell);
            connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowViewShowLogWindow, this, &Handler::slotWindowViewShowLogWindow);

            // Changed: 07.11.2026 — restoreState tabifies the bottom docks after this
            // constructor returns. Name those tab bars on the next event-loop pass.
            QTimer::singleShot(0, this, [this]()
            {
                ApplyBottomDockTabFont(mainWindow_);
            });
        }

        void Handler::Init(AL_UI::DrawingBoard* designTab)
        {
            this->_DesignTab = designTab;

            //Right Tool Bar
            const EMainMenu menuIds[] = {
                //EMainMenu::Design_Context_Help,
                EMainMenu::Design_Component_Instance_Detail,
                EMainMenu::Design_Adhoc_Port_Editor,
                EMainMenu::Design_Configuration_Detail,
                EMainMenu::Design_Interface_Editor,
                EMainMenu::Design_Connection_Editor,
                EMainMenu::Simulation_Select_Build_TestCase,
                EMainMenu::Simulation_Make_TestBench,
                EMainMenu::Simulation_Regression_Select_TestCase,
            };
            for (int i = 0; i < (sizeof(menuIds) / sizeof(menuIds[0])); i++)
            {
                EMainMenu menuId = menuIds[i];
                QSharedPointer<RightToolBar::Base> rightToolbarWidget = RightToolBar::Base::CreateObject(menuId, _ModelMain, mainWindow_, designTab, designParameterFinder_);
                Q_ASSERT(rightToolbarWidget);
                _RightToolBarWidgetMap.insert(menuId, rightToolbarWidget);
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupDockWidgets()
        //-----------------------------------------------------------------------------
        void Handler::setupDockWidgets(QSharedPointer<AL_Interface::ModelMain> modelMain)
        {
            SetupLeftTreeDockAndWindow(modelMain);
            setupDesignParametersEditor();
            setupConfigurationEditor();
    
            docks_ =
            {
                //{ AL_UI::TabDocument::INSTANCEWINDOW, instanceDock_ },
                //{ AL_UI::TabDocument::INTERFACEWINDOW, interfaceDock_ },
        //        { AL_UI::TabDocument::LIBRARYWINDOW, libraryDock_ },
                { AL_UI::TabDocument::CONSOLEWINDOW, _DesignerShellDock },
                { AL_UI::TabDocument::OUTPUTWINDOW, _LogDock },
                //{ AL_UI::TabDocument::REPORTWINDOW, ReportWindowDock_ }
        //        { AL_UI::TabDocument::CONTEXT_HELP_WINDOW, contextHelpDock_ },
            };
        
            // Changed: 07.11.2026 — Same registration as a dock created later from the View menu.
            const QList<AL_UI::TabDocument::SupportedWindows> windowTypes = docks_.keys();
            for (AL_UI::TabDocument::SupportedWindows windowType : windowTypes)
            {
                AttachBottomDock(windowType, docks_.value(windowType));
            }

        }

        //-----------------------------------------------------------------------------
        // Function: Handler::addVisibilityActions()
        //-----------------------------------------------------------------------------
        void Handler::setupVisibilityActionMenu(QMenu& visibilityMenu)
        {
            for (auto const& control : visibilityControls_)
            {
                visibilityMenu.addAction(control);
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::getProjectHandler()
        //-----------------------------------------------------------------------------
        AL_KactusAPI::ProjectDesignHandler* Handler::getProjectHandler() const
        {
            return _ProjectDesignHandler;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::getProjectLibraryHandler()
        //-----------------------------------------------------------------------------
        AL_AwmApi::ProjectLibraryHandler* Handler::getProjectLibraryHandler() const
        {
            return _ProjectLibraryHandler;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::getFPGAHandler()
        //-----------------------------------------------------------------------------
        AL_AwmApi::FPGAHandler* Handler::getFPGAHandler() const
        {
            return fpgaHandler_;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::getLibraryHandler()
        //-----------------------------------------------------------------------------
        AL_KactusAPI::GlobalLibraryHandler* Handler::getLibraryHandler() const
        {
            return _GlobalLibraryHandler;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::loadVisiblities()
        //-----------------------------------------------------------------------------
        void Handler::loadVisiblities(QSettings const& settings)
        {
            for (auto i = DOCK_SETTINGS.cbegin(); i != DOCK_SETTINGS.cend(); ++i)
            {
                const bool VISIBLE = settings.value(i.value(), true).toBool();
                const auto TYPE = i.key();

                visibilities_.insert(TYPE, VISIBLE);
                visibilityControls_[TYPE]->setChecked(VISIBLE);
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::saveVisibilitySettings()
        //-----------------------------------------------------------------------------
        void Handler::saveVisibilitySettings(QSettings& settings) const
        {
            for (auto i = DOCK_SETTINGS.cbegin(); i != DOCK_SETTINGS.cend(); ++i)
            {
                settings.setValue(i.value(), visibilities_.value(i.key()));
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::loadFilterSettings()
        //-----------------------------------------------------------------------------
        void Handler::loadFilterSettings(QSettings& settings)
        {
        //    _LeftTreeWidget->loadFilterSettings(settings);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::saveFilterSettings()
        //-----------------------------------------------------------------------------
        void Handler::saveFilterSettings(QSettings& settings) const
        {
        //    _LeftTreeWidget->saveFilterSettings(settings);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::applySettings()
        //-----------------------------------------------------------------------------
        void Handler::applySettings()
        {
            // Nothing to do.
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::SetupDesignShellDockAndWindow()
        // Changed: 07.11.2026 — Restore the title bar as "Designer Shell".
        // Object name stays "Console" for restoreState. The caller places the dock.
        //-----------------------------------------------------------------------------
        void Handler::SetupDesignShellDockAndWindow()
        {
            if (_DesignerShellDock != nullptr)
            {
                return;
            }

            _DesignerShellDock = new QDockWidget(tr("Designer Shell"), mainWindow_);
            _DesignerShellDock->setVisible(true);
            _DesignerShellDock->setMinimumSize(400, 300);
            _DesignerShellDock->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            _DesignerShellDock->setObjectName(tr("Console"));
        
            _DesignerShellDock->setAllowedAreas(Qt::BottomDockWidgetArea);
            _DesignerShellDock->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
            // Changed: 07.11.2026 — Close button width and height are twice the style default.
            _DesignerShellDock->setStyle(BottomDockChromeStyleInstance());
            _DesignerShellDock->setStyleSheet(_DockWindowStyleString);

            _TextAreaDesingerShell = AL_Factory::Mvvm::TextAreaDesignerShell(_ModelMain, _DesignerShellDock);
            _DesignerShellDock->setWidget(_TextAreaDesingerShell.get());
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::SetupLogDockAndWindow()
        // Changed: 07.11.2026 — Restore the title bar as "Log Window".
        // Object name stays "Output" for restoreState. The caller places the dock.
        //-----------------------------------------------------------------------------
        void Handler::SetupLogDockAndWindow(QSharedPointer<AL_Interface::ModelMain> modelMain)
        {
            if (_LogDock != nullptr)
            {
                return;
            }

            _LogDock = new QDockWidget(tr("Log Window"), mainWindow_);
            _LogDock->setVisible(true);
            _LogDock->setMinimumSize(400, 300);
            _LogDock->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            _LogDock->setObjectName(tr("Output"));
        //    _LogDock->setWindowIcon(QIcon(":resources/Res/log.png"));
        //    _LogDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea);
            _LogDock->setAllowedAreas(Qt::BottomDockWidgetArea);
            _LogDock->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
            // Changed: 07.11.2026 — Close button width and height are twice the style default.
            _LogDock->setStyle(BottomDockChromeStyleInstance());
            _LogDock->setStyleSheet(_DockWindowStyleString);

            _TextAreaLog = AL_Factory::Mvvm::TextAreaLog(modelMain, _LogDock);
            _LogDock->setWidget(_TextAreaLog.get());

            // Changed: 07.11.2026 — UniqueConnection so recreating the log dock does not
            // bind these message relays a second time.
            connect(this, SIGNAL(inputMessage(QString const&)), this, SLOT(onLogInputMessage(QString const&)), Qt::UniqueConnection);
            connect(this, SIGNAL(noticeMessage(QString const&)), this, SLOT(onLogNoticeMessage(QString const&)), Qt::UniqueConnection);
            connect(this, SIGNAL(errorMessage(QString const&)), this, SLOT(onLogErrorMessage(QString const&)), Qt::UniqueConnection);
            connect(this, SIGNAL(undefinedMessage(QString const&)), this, SLOT(onLogUndefinedMessage(QString const&)), Qt::UniqueConnection);

    #if 0 //delete by hthwang 25,12,9
            auto guiChannel =  dynamic_cast<GraphicalMessageMediator*>(messageChannel_);

            if (guiChannel)
            {
                connect(guiChannel, SIGNAL(inputMessage(QString const&)), this, SLOT(onLogInputMessage(QString const&)));
                connect(guiChannel, SIGNAL(noticeMessage(QString const&)), this, SLOT(onLogNoticeMessage(QString const&)));
                connect(guiChannel, SIGNAL(errorMessage(QString const&)), this, SLOT(onLogErrorMessage(QString const&)));
                connect(guiChannel, SIGNAL(undefinedMessage(QString const&)), this, SLOT(onLogUndefinedMessage(QString const&)));
            }
    #endif
            // Force console visible on new messages.
        //    connect(this, SIGNAL(errorMessage(const QString&)), _LogDock, SLOT(show()), Qt::UniqueConnection);

        }

        //-----
        // Function: Handler::AttachBottomDock()
        // Date: 07.11.2026
        // Remember the dock, install the close filter, and keep one visibility action.
        //-----
        void Handler::AttachBottomDock(AL_UI::TabDocument::SupportedWindows windowType, QDockWidget* dock)
        {
            if (dock == nullptr)
            {
                return;
            }

            docks_.insert(windowType, dock);
            dock->removeEventFilter(this);
            dock->installEventFilter(this);

            QAction* viewAction = dock->toggleViewAction();
            viewAction->setIcon(dock->windowIcon());
            viewAction->setCheckable(true);
            connect(viewAction, SIGNAL(toggled(bool)), dock, SLOT(setVisible(bool)), Qt::UniqueConnection);
            connect(dock, SIGNAL(dockLocationChanged(Qt::DockWidgetArea)), this, SLOT(onDockLocationChanged(Qt::DockWidgetArea)), Qt::UniqueConnection);

            if (!visibilityControls_.contains(windowType))
            {
                QAction* visibilityAction = new QAction(this);
                visibilityAction->setText(dock->windowTitle());
                visibilityAction->setCheckable(true);
                visibilityControls_.insert(windowType, visibilityAction);
            }
        }

        //-----
        // Function: Handler::PlaceCreatedBottomDock()
        // Date: 07.11.2026
        // A lone dock fills the bottom. The second dock stacks on it with south name tabs.
        //-----
        void Handler::PlaceCreatedBottomDock(QDockWidget* created, QDockWidget* other)
        {
            if (created == nullptr)
            {
                return;
            }

            if (other == nullptr)
            {
                mainWindow_->addDockWidget(Qt::BottomDockWidgetArea, created);
                created->show();
                created->raise();
                return;
            }

            mainWindow_->setTabPosition(Qt::BottomDockWidgetArea, QTabWidget::South);
            mainWindow_->addDockWidget(Qt::BottomDockWidgetArea, created);
            mainWindow_->tabifyDockWidget(other, created);
            // Changed: 07.11.2026 — Name-tab labels are 3/4 of the main-window font.
            ApplyBottomDockTabFont(mainWindow_);
            created->show();
            created->raise();
        }

        //-----
        // Function: Handler::DestroyBottomDock()
        // Date: 07.11.2026
        // Release the QML view before deleting the dock, then let a lone sibling fill the bottom.
        //-----
        void Handler::DestroyBottomDock(AL_UI::TabDocument::SupportedWindows windowType,
            QDockWidget*& dock, QSharedPointer<AL_Interface::View>& view)
        {
            if (dock == nullptr)
            {
                return;
            }

            docks_.remove(windowType);

            QDockWidget* dying = dock;
            dock = nullptr;

            dying->removeEventFilter(this);
            QWidget* content = view.data();
            if (content != nullptr)
            {
                if (dying->widget() == content)
                {
                    dying->setWidget(nullptr);
                }
                content->setParent(nullptr);
            }
            view.reset();

            mainWindow_->removeDockWidget(dying);
            delete dying;

            ExpandSoleBottomDock();
        }

        //-----
        // Function: Handler::ExpandSoleBottomDock()
        // Date: 07.11.2026
        // Re-dock the only remaining bottom window so its name tab is not left behind.
        //-----
        void Handler::ExpandSoleBottomDock()
        {
            QDockWidget* remaining = nullptr;
            if (_DesignerShellDock != nullptr && _LogDock == nullptr)
            {
                remaining = _DesignerShellDock;
            }
            else if (_LogDock != nullptr && _DesignerShellDock == nullptr)
            {
                remaining = _LogDock;
            }

            if (remaining == nullptr)
            {
                return;
            }

            mainWindow_->removeDockWidget(remaining);
            mainWindow_->addDockWidget(Qt::BottomDockWidgetArea, remaining);
            remaining->show();
            remaining->raise();
        }

        //-----
        // Function: Handler::eventFilter()
        // Changed: 07.11.2026 — Do not swallow Close after the main window is hidden.
        // Quit closes a floating dock while it is still visible; ignoring that Close
        // makes Qt reject Quit, so the process keeps running with no windows.
        // Date: 07.11.2026
        // Title-bar close deletes the dock after this event, instead of hiding it.
        // Application shutdown keeps the default close so the main window can delete its docks.
        //-----
        bool Handler::eventFilter(QObject* watched, QEvent* event)
        {
            // Main window is already hidden when Quit closes a floating dock. Added: 07.11.2026
            const bool mainWindowClosing = mainWindow_ == nullptr || !mainWindow_->isVisible();
            if (event->type() != QEvent::Close
                || QCoreApplication::closingDown()
                || mainWindowClosing)
            {
                return QObject::eventFilter(watched, event);
            }

            if (watched == _DesignerShellDock)
            {
                event->ignore();
                if (!_DesignerShellDestroyPending)
                {
                    _DesignerShellDestroyPending = true;
                    QTimer::singleShot(0, this, &Handler::slotDestroyDesignerShellDock);
                }
                return true;
            }

            if (watched == _LogDock)
            {
                event->ignore();
                if (!_LogDestroyPending)
                {
                    _LogDestroyPending = true;
                    QTimer::singleShot(0, this, &Handler::slotDestroyLogDock);
                }
                return true;
            }

            return QObject::eventFilter(watched, event);
        }

        //-----
        // Function: Handler::slotWindowViewShowDesignerShell()
        // Date: 07.11.2026
        // Ignore the menu when Designer Shell is already open.
        //-----
        void Handler::slotWindowViewShowDesignerShell()
        {
            if (_DesignerShellDock != nullptr)
            {
                return;
            }

            SetupDesignShellDockAndWindow();
            AttachBottomDock(AL_UI::TabDocument::CONSOLEWINDOW, _DesignerShellDock);
            PlaceCreatedBottomDock(_DesignerShellDock, _LogDock);
        }

        //-----
        // Function: Handler::slotWindowViewShowLogWindow()
        // Date: 07.11.2026
        // Ignore the menu when Log Window is already open.
        //-----
        void Handler::slotWindowViewShowLogWindow()
        {
            if (_LogDock != nullptr)
            {
                return;
            }

            SetupLogDockAndWindow(_ModelMain);
            AttachBottomDock(AL_UI::TabDocument::OUTPUTWINDOW, _LogDock);
            PlaceCreatedBottomDock(_LogDock, _DesignerShellDock);
        }

        //-----
        // Function: Handler::slotDestroyDesignerShellDock()
        // Date: 07.11.2026
        // Delete Designer Shell after the title-bar close event has returned.
        //-----
        void Handler::slotDestroyDesignerShellDock()
        {
            _DesignerShellDestroyPending = false;
            DestroyBottomDock(AL_UI::TabDocument::CONSOLEWINDOW, _DesignerShellDock, _TextAreaDesingerShell);
        }

        //-----
        // Function: Handler::slotDestroyLogDock()
        // Date: 07.11.2026
        // Delete Log Window after the title-bar close event has returned.
        //-----
        void Handler::slotDestroyLogDock()
        {
            _LogDestroyPending = false;
            DestroyBottomDock(AL_UI::TabDocument::OUTPUTWINDOW, _LogDock, _TextAreaLog);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::SetupLeftTreeDockAndWindow()
        //-----------------------------------------------------------------------------
        void Handler::SetupLeftTreeDockAndWindow(QSharedPointer<AL_Interface::ModelMain> modelMain)
        {
            _LeftTreeWidget = new AWMWidget(modelMain, _ProjectDesignHandler, _ProjectLibraryHandler, fpgaHandler_, _GlobalLibraryHandler, mainWindow_);
            _LeftTreeWidget->setVisible(true);
            _LeftTreeWidget->setMinimumSize(200, 100);
            _LeftTreeWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            connect(this, SIGNAL(generateIntegrityReport()), _LeftTreeWidget, SLOT(onGenerateIntegrityReport()), Qt::UniqueConnection);
            // Changed: 14.10.2026 — These receivers are not declared, so the old string
            // connects never bound. Left commented so the renamed signals are not
            // looked up by SIGNAL() strings.
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateNewBus, mainWindow_, SLOT(OnCreateNewBus()), Qt::UniqueConnection);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateNewHWComponent, mainWindow_, SLOT(onCreateNewHWComponent()), Qt::UniqueConnection);
            // Changed: 14.10.2026 — createBus exists on MainWindow. mainWindow_ is QMainWindow*.
            connect(_LeftTreeWidget, &AWMWidget::signalCreateBus,
                static_cast<MainWindow*>(mainWindow_), &MainWindow::createBus, Qt::UniqueConnection);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateComponent, mainWindow_, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateAbsDef, mainWindow_, ...);
            connect(_LeftTreeWidget, &AWMWidget::signalCreateDesignForExistingComponent,
                static_cast<MainWindow*>(mainWindow_), &MainWindow::createDesignForExistingComponent, Qt::UniqueConnection);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateComDef, mainWindow_, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateApiDef, mainWindow_, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateSWDesign, mainWindow_, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalCreateSystemDesign, mainWindow_, ...);
            connect(_LeftTreeWidget, &AWMWidget::signalProjectSearch,
                static_cast<MainWindow*>(mainWindow_), &MainWindow::onProjectSearch, Qt::UniqueConnection);
            // connect(_LeftTreeWidget, &AWMWidget::signalInputMessage, this, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalNoticeMessage, this, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalErrorMessage, this, ...);
            // connect(_LeftTreeWidget, &AWMWidget::signalUndefinedMessage, this, ...);
            // Changed: 14.10.2026 — Handler::statusMessage stays. The sender is AWMWidget.
            connect(_LeftTreeWidget, &AWMWidget::signalStatusMessage,
                this, &Handler::statusMessage, Qt::UniqueConnection);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupDesignParametersEditor()
        //-----------------------------------------------------------------------------
        void Handler::setupDesignParametersEditor()
        {
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> formatter(new AL_KactusAPI::ExpressionFormatter(designParameterFinder_));
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> referenceTreeFormatter(
                new AL_KactusAPI::ExpressionFormatter(designAndInstancesParameterFinder_));
            designAndInstancesParameterFinder_->addFinder(designParameterFinder_);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupAdHocEditor()
        //-----------------------------------------------------------------------------
        void Handler::setupAdHocEditor()
        {
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupConfigurationEditor()
        //-----------------------------------------------------------------------------
        void Handler::setupConfigurationEditor()
        {
        
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupSystemDetailsEditor()
        //-----------------------------------------------------------------------------
        void Handler::setupSystemDetailsEditor()
        {
        //    systemDetailsDock_ = new QDockWidget(tr("HW Mapping Details"), mainWindow_);
        //    systemDetailsDock_->setObjectName(tr("HW Mapping Details Editor"));
        //    systemDetailsDock_->setWindowIcon(QIcon(":resources/Res/mapping.png"));
        //    systemDetailsDock_->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
        //    systemDetailsDock_->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable |
        //        QDockWidget::DockWidgetFloatable);

        //    systemDetailsEditor_ = new SystemDetailsEditor(_GlobalLibraryHandler, systemDetailsDock_);
        //    systemDetailsDock_->setWidget(systemDetailsEditor_);
        //    mainWindow_->addDockWidget(Qt::RightDockWidgetArea, systemDetailsDock_);

        //    connect(systemDetailsEditor_, SIGNAL(contentChanged()), this, SIGNAL(designChanged()), Qt::UniqueConnection);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupVendorExtensionEditor()
        //-----------------------------------------------------------------------------
        void Handler::setupVendorExtensionEditor()
        {
        //    extensionDock_ = new QDockWidget(tr("Vendor Extensions (experimental)"), mainWindow_);
        //    extensionDock_->setObjectName(tr("Vendor Extension Editor"));
        //    extensionDock_->setWindowIcon(QIcon(":resources/Res/puzzle.png"));
        //    extensionDock_->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea);
        //    extensionDock_->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable |
        //        QDockWidget::DockWidgetFloatable);

        //    extensionEditor_ = new VendorExtensionsEditor(connectionDock_);
        //    extensionDock_->setWidget(extensionEditor_);
        //    mainWindow_->addDockWidget(Qt::RightDockWidgetArea, extensionDock_);
        }

#if (AL_UI_ASEN_SCHEMATIC_EDITOR_ENABLE==1)
        //-----------------------------------------------------------------------------
        // Function: DockWidgetHandler::clearItemSelectionEx()
        //-----------------------------------------------------------------------------
        void Handler::clearItemSelectionEx(AL_UI::HWDesignWidgetEx* designWidget)
        {

        }
#endif

        //-----------------------------------------------------------------------------
        // Function: Handler::clearItemSelection()
        //-----------------------------------------------------------------------------
        void Handler::clearItemSelection(AL_UI::HWDesignWidget* designWidget)
        {
        
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::updateWindows()
        //-----------------------------------------------------------------------------
        void Handler::updateWindows(QWidget* currentTabWidget)
        {
            for (auto i = docks_.cbegin(); i != docks_.cend(); ++i)
            {
                updateWindowAndControlVisibility(currentTabWidget, i.key(), i.value());
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::updateWindowAndControlVisibility()
        //-----------------------------------------------------------------------------
        void Handler::updateWindowAndControlVisibility(QWidget* currentTabWidget,
            AL_UI::TabDocument::SupportedWindows windowType, QDockWidget* dock)
        {

            if (windowType == AL_UI::TabDocument::SupportedWindows::INSTANCEWINDOW) {
                ALOGD("Break");
            }

            QAction* showAction = dock->toggleViewAction();

            bool allowedToShow = true;// isSupportedWindowType(currentTabWidget, windowType);
            bool wantedToShow = true;// visibilities_.value(windowType);
            bool selected = showAction->isChecked();

            visibilityControls_[windowType]->setVisible(allowedToShow);
            showAction->setVisible(allowedToShow && wantedToShow);
            showAction->setChecked(selected && allowedToShow && wantedToShow);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::isSupportedWindowType()
        //-----------------------------------------------------------------------------
        bool Handler::isSupportedWindowType(QWidget* currentTabWidget,
            AL_UI::TabDocument::SupportedWindows windowType) const
        {
            return currentlySupportedWindows(currentTabWidget) & windowType;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::currentlySupportedWindows()
        //-----------------------------------------------------------------------------
        unsigned int Handler::currentlySupportedWindows(QWidget* currentTabWidget) const
        {
            unsigned int windows = defaultWindows();

            AL_UI::TabDocument* doc = dynamic_cast<AL_UI::TabDocument*>(currentTabWidget);
            if (doc != nullptr)
            {
                windows = doc->getSupportedWindows();
            }

            return windows;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::defaultWindows()
        //-----------------------------------------------------------------------------
        unsigned int Handler::defaultWindows() const
        {
        //    return AL_UI::TabDocument::OUTPUTWINDOW | AL_UI::TabDocument::LIBRARYWINDOW | AL_UI::TabDocument::CONTEXT_HELP_WINDOW;
            //return AL_UI::TabDocument::OUTPUTWINDOW | AL_UI::TabDocument::CONSOLEWINDOW | AL_UI::TabDocument::REPORTWINDOW;
            return AL_UI::TabDocument::OUTPUTWINDOW 
                | AL_UI::TabDocument::CONSOLEWINDOW
                //| AL_UI::TabDocument::INSTANCEWINDOW
                ;
        //    return AL_UI::TabDocument::INSTANCEWINDOW;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::documentChanged()
        //-----------------------------------------------------------------------------
        // Changed: 15.10.2026 — Accept isSenderMainWindow from signalWindowsDesignTabDocumentChanged.
        // Dock repaint stays in the right-toolbar slots.
        void Handler::slotWindowsDesignTabDocumentChanged(QWidget* widget, bool isSenderMainWindow)
        {
            // Changed: 15.10.2026 — Parameter finder does not depend on which window changed the tab.
            (void)isSenderMainWindow;

            AL_UI::TabDocument* doc = dynamic_cast<AL_UI::TabDocument*>(widget);
            Q_ASSERT(doc != nullptr);

            AL_UI::ComponentEditor* componentEditor = dynamic_cast<AL_UI::ComponentEditor*>(doc);
            AL_UI::DesignWidget* designwidget = dynamic_cast<AL_UI::DesignWidget*>(doc);
            
            // set the configuration manager to edit the active design
            if (designwidget)
            {
                QSharedPointer<AL_IPXACTModels::Document> topItem = _ProjectDesignHandler->getModel(doc->getDocumentVLNV());
                QSharedPointer<AL_IPXACTModels::Component> topComponent = topItem.dynamicCast<AL_IPXACTModels::Component>();
                if (topComponent)
                {
                    QSharedPointer<AL_IPXACTModels::Design> design = designwidget->getDiagram()->getDesign();

                    setupDesignParameterFinder(design);
                }
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setupDesignParameterFinder()
        //-----------------------------------------------------------------------------
        void Handler::setupDesignParameterFinder(QSharedPointer<AL_IPXACTModels::Design> newDesign)
        {
            designParameterFinder_->setParameterList(newDesign->getParameters());

            designAndInstancesParameterFinder_->removeAllFinders();
            designAndInstancesParameterFinder_->addFinder(designParameterFinder_);

            if (!newDesign->getComponentInstances()->isEmpty())
            {
                QList<QSharedPointer<const AL_IPXACTModels::Component> > componentsWithFinders;

                for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *newDesign->getComponentInstances())
                {
                    QSharedPointer<const AL_IPXACTModels::Document> referencedDocument;

                    if (_ProjectDesignHandler->contains(*instance->getComponentRef().data()))
                    {
                        referencedDocument = _ProjectDesignHandler->getModelReadOnly(*instance->getComponentRef().data());
                    }
                    else {
                        referencedDocument = _ProjectLibraryHandler->getModelReadOnly(*instance->getComponentRef().data());
                    }

                    if (referencedDocument)
                    {
                        QSharedPointer<const AL_IPXACTModels::Component> instancedComponent =
                            referencedDocument.dynamicCast<const AL_IPXACTModels::Component>();
                        if (instancedComponent && !componentsWithFinders.contains(instancedComponent))
                        {
                            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> instanceFinder(
                                new AL_KactusAPI::ComponentParameterFinder(instancedComponent));
                            designAndInstancesParameterFinder_->addFinder(instanceFinder);

                            componentsWithFinders.append(instancedComponent);
                        }
                    }
                }
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::connectVisibilityControls()
        //-----------------------------------------------------------------------------
        void Handler::connectVisibilityControls()
        {
            bool vis_Console = QSettings().value("Visible/Console").toBool();
            bool vis_Log = QSettings().value("Visible/Log").toBool();
            bool vis_Report = QSettings().value("Visible/Report").toBool();

            emit adjustVisibilityInWindow(AL_UI::TabDocument::CONSOLEWINDOW, vis_Console);
            emit adjustVisibilityInWindow(AL_UI::TabDocument::OUTPUTWINDOW, vis_Log);
            emit adjustVisibilityInWindow(AL_UI::TabDocument::REPORTWINDOW, vis_Report);

            connect(visibilityControls_[AL_UI::TabDocument::CONSOLEWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onConsoleAction(bool)), Qt::UniqueConnection);
            connect(visibilityControls_[AL_UI::TabDocument::OUTPUTWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onOutputAction(bool)), Qt::UniqueConnection);
            connect(visibilityControls_[AL_UI::TabDocument::REPORTWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onReportAction(bool)), Qt::UniqueConnection);
        ////    connect(visibilityControls_[AL_UI::TabDocument::CONTEXT_HELP_WINDOW], SIGNAL(toggled(bool)),
        ////        this, SLOT(onContextHelpAction(bool)), Qt::UniqueConnection);
        //    connect(visibilityControls_[AL_UI::TabDocument::LIBRARYWINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onLibraryAction(bool)), Qt::UniqueConnection);
        #if USE_CONFIGURATIONWINDOW == 1
            connect(visibilityControls_[AL_UI::TabDocument::CONFIGURATIONWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onConfigurationAction(bool)), Qt::UniqueConnection);
        #endif // #if USE_CONFIGURATIONWINDOW == 1
        //    connect(visibilityControls_[AL_UI::TabDocument::SYSTEM_DETAILS_WINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onSystemDetailsAction(bool)), Qt::UniqueConnection);
        #if USE_CONNECTIONWINDOW == 1
            connect(visibilityControls_[AL_UI::TabDocument::CONNECTIONWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onConnectionAction(bool)), Qt::UniqueConnection);
        #endif // #if USE_CONNECTIONWINDOW == 1
            connect(visibilityControls_[AL_UI::TabDocument::INTERFACEWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onInterfaceAction(bool)), Qt::UniqueConnection);
            connect(visibilityControls_[AL_UI::TabDocument::INSTANCEWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onInstanceAction(bool)), Qt::UniqueConnection);
        #if USE_DESIGNPARAMETERSWINDOW == 1
            connect(visibilityControls_[AL_UI::TabDocument::DESIGNPARAMETERSWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onDesignParametersAction(bool)), Qt::UniqueConnection);
        #endif // #if USE_DESIGNPARAMETERSWINDOW == 1
        #if USE_ADHOC_WINDOW == 1
            connect(visibilityControls_[AL_UI::TabDocument::ADHOC_WINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onAdHocEditorAction(bool)), Qt::UniqueConnection);
        #endif // #if USE_ADHOC_WINDOW == 1

        //    connect(visibilityControls_[AL_UI::TabDocument::VENDOREXTENSIONWINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onVendorExtensionVisibilityAction(bool)), Qt::UniqueConnection);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::disconnectVisibilityControls()
        //-----------------------------------------------------------------------------
        void Handler::disconnectVisibilityControls()
        {
            // Changed: 07.11.2026 — A closed dock is deleted, so a missing view is hidden.
            bool vis_Console = _TextAreaDesingerShell != nullptr && _TextAreaDesingerShell->isVisible();
            bool vis_Log = _TextAreaLog != nullptr && _TextAreaLog->isVisible();
            //bool vis_Report = ReportWindow_->isVisible();

            QSettings().setValue("Visible/Console", vis_Console);
            QSettings().setValue("Visible/Log", vis_Log);
            //QSettings().setValue("Visible/Report", vis_Report);

            emit adjustVisibilityInWindow(AL_UI::TabDocument::CONSOLEWINDOW, vis_Console);
            emit adjustVisibilityInWindow(AL_UI::TabDocument::OUTPUTWINDOW, vis_Log);
            //emit adjustVisibilityInWindow(AL_UI::TabDocument::REPORTWINDOW, vis_Report);

            disconnect(visibilityControls_[AL_UI::TabDocument::CONSOLEWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onConsoleAction(bool)));
            disconnect(visibilityControls_[AL_UI::TabDocument::OUTPUTWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onOutputAction(bool)));
            disconnect(visibilityControls_[AL_UI::TabDocument::REPORTWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onReportAction(bool)));
        //    disconnect(visibilityControls_[AL_UI::TabDocument::CONTEXT_HELP_WINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onContextHelpAction(bool)));
        //    disconnect(visibilityControls_[AL_UI::TabDocument::LIBRARYWINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onLibraryAction(bool)));
        #if USE_CONFIGURATIONWINDOW == 1
            disconnect(visibilityControls_[AL_UI::TabDocument::CONFIGURATIONWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onConfigurationAction(bool)));
        #endif // #if USE_CONFIGURATIONWINDOW == 1
        //    disconnect(visibilityControls_[AL_UI::TabDocument::SYSTEM_DETAILS_WINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onSystemDetailsAction(bool)));
        #if USE_CONNECTIONWINDOW == 1
            disconnect(visibilityControls_[AL_UI::TabDocument::CONNECTIONWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onConnectionAction(bool)));
        #endif // #if USE_CONNECTIONWINDOW == 1
            disconnect(visibilityControls_[AL_UI::TabDocument::INTERFACEWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onInterfaceAction(bool)));
            disconnect(visibilityControls_[AL_UI::TabDocument::INSTANCEWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onInstanceAction(bool)));
        #if USE_DESIGNPARAMETERSWINDOW == 1
            disconnect(visibilityControls_[AL_UI::TabDocument::DESIGNPARAMETERSWINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onDesignParametersAction(bool)));
        #endif // #if USE_DESIGNPARAMETERSWINDOW == 1
        #if USE_ADHOC_WINDOW == 1
            disconnect(visibilityControls_[AL_UI::TabDocument::ADHOC_WINDOW], SIGNAL(toggled(bool)),
                this, SLOT(onAdHocEditorAction(bool)));
        #endif // #if USE_ADHOC_WINDOW == 1
        //    disconnect(visibilityControls_[AL_UI::TabDocument::VENDOREXTENSIONWINDOW], SIGNAL(toggled(bool)),
        //        this, SLOT(onVendorExtensionVisibilityAction(bool)));
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onConsoleAction()
        //-----------------------------------------------------------------------------
        void Handler::onConsoleAction( bool show )
        {
            emit adjustVisibilityInWindow(AL_UI::TabDocument::CONSOLEWINDOW, show);

            bool vis_Console = show;

            QSettings().setValue("Visible/Console", vis_Console);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onOutputAction()
        //-----------------------------------------------------------------------------
        void Handler::onOutputAction( bool show )
        {
            emit adjustVisibilityInWindow(AL_UI::TabDocument::OUTPUTWINDOW, show);

            bool vis_Log = show;

            QSettings().setValue("Visible/Log", vis_Log);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onReportAction()
        //-----------------------------------------------------------------------------
        void Handler::onReportAction( bool show )
        {
            emit adjustVisibilityInWindow(AL_UI::TabDocument::REPORTWINDOW, show);

            bool vis_Report = show;

            QSettings().setValue("Visible/Report", vis_Report);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onContextHelpAction()
        //-----------------------------------------------------------------------------
        //void Handler::onContextHelpAction( bool show )
        //{
        //    emit adjustVisibilityInWindow(AL_UI::TabDocument::CONTEXT_HELP_WINDOW, show);
        //}

        //-----------------------------------------------------------------------------
        // Function: Handler::onLibraryAction()
        //-----------------------------------------------------------------------------
        void Handler::onLibraryAction( bool show )
        {
        //    emit adjustVisibilityInWindow(AL_UI::TabDocument::LIBRARYWINDOW, show);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onConfigurationAction()
        //-----------------------------------------------------------------------------
        void Handler::onConfigurationAction( bool show )
        {
        #if USE_CONFIGURATIONWINDOW == 1
            emit adjustVisibilityInWindow(AL_UI::TabDocument::CONFIGURATIONWINDOW, show);
        #endif // #if USE_CONFIGURATIONWINDOW == 1
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onSystemDetailsAction()
        //-----------------------------------------------------------------------------
        void Handler::onSystemDetailsAction( bool show )
        {
        //    emit adjustVisibilityInWindow(AL_UI::TabDocument::SYSTEM_DETAILS_WINDOW, show);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onConnectionAction()
        //-----------------------------------------------------------------------------
        void Handler::onConnectionAction( bool show )
        {
        #if USE_CONNECTIONWINDOW == 1
            emit adjustVisibilityInWindow(AL_UI::TabDocument::CONNECTIONWINDOW, show);
        #endif // #if USE_CONNECTIONWINDOW == 1
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onVendorExtensionVisibilityAction()
        //-----------------------------------------------------------------------------
        void Handler::onVendorExtensionVisibilityAction(bool show)
        {
        //    emit adjustVisibilityInWindow(AL_UI::TabDocument::VENDOREXTENSIONWINDOW, show);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onInterfaceAction()
        //-----------------------------------------------------------------------------
        void Handler::onInterfaceAction( bool show )
        {
            emit adjustVisibilityInWindow(AL_UI::TabDocument::INTERFACEWINDOW, show);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onAdHocEditorAction()
        //-----------------------------------------------------------------------------
        void Handler::onAdHocEditorAction(bool show)
        {
        #if USE_ADHOC_WINDOW == 1
            emit adjustVisibilityInWindow(AL_UI::TabDocument::ADHOC_WINDOW, show);
        #endif // #if USE_ADHOC_WINDOW == 1
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onInstanceAction()
        //-----------------------------------------------------------------------------
        void Handler::onInstanceAction( bool show )
        {
            emit adjustVisibilityInWindow(AL_UI::TabDocument::INSTANCEWINDOW, show);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onDesignParametersAction()
        //-----------------------------------------------------------------------------
        void Handler::onDesignParametersAction(bool show)
        {
        #if USE_DESIGNPARAMETERSWINDOW == 1
            emit adjustVisibilityInWindow(AL_UI::TabDocument::DESIGNPARAMETERSWINDOW, show);
        #endif // #if USE_DESIGNPARAMETERSWINDOW == 1
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::onDockLocationChanged()
        //-----------------------------------------------------------------------------
        void Handler::onDockLocationChanged(Qt::DockWidgetArea area)
        {
            auto const& dock = qobject_cast<QDockWidget*>(sender());
            auto action = dock->toggleViewAction();

            // Changed: 07.11.2026 — A drag that stacks the bottom docks creates the
            // name tab after PlaceCreatedBottomDock, so shrink that label here too.
            Q_UNUSED(action);
            Q_UNUSED(area);
            ApplyBottomDockTabFont(mainWindow_);
        }
        

        void Handler::onImportProject_Console(QString const &fileDest, QString const &filePath, QString const &fileName)
        {
            _LeftTreeWidget->onImportProject_Console(fileDest, filePath, fileName);
        }

        void Handler::onExportProject_Console(QString const &fileDest, QString const &filePath, QString const &fileName)
        {
            _LeftTreeWidget->onExportProject_Console(fileDest, filePath, fileName);
        }


    
        void Handler::onReportNoticeMessage(QString const& message)
        {
            //ReportWindow_->onNoticeMessage(message);
        }



        void Handler::onReportErrorMessage(QString const& message)
        {
            //ReportWindow_->onErrorMessage(message);
        }



        void Handler::onReportUndefinedMessage(QString const& message)
        {
            //ReportWindow_->onUndefinedMessage(message);
        }



        //-----------------------------------------------------------------------------
        // Function: Handler::setWindowVisibilityForSupportedWindow()
        //-----------------------------------------------------------------------------
        void Handler::setWindowVisibilityForSupportedWindow(QWidget* currentTabWidget,
                                                                      AL_UI::TabDocument::SupportedWindows type, bool show)
        {
            if (type == AL_UI::TabDocument::SupportedWindows::REPORTWINDOW) {
                return;
            }

            if (isSupportedWindowType(currentTabWidget, type))
            {
                setWindowVisibility(type, show);
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::setWindowVisibility()
        //-----------------------------------------------------------------------------
        void Handler::setWindowVisibility(AL_UI::TabDocument::SupportedWindows windowType, bool show)
        {
            visibilities_.insert(windowType, show);

            // Changed: 07.11.2026 — Skip a dock that was deleted by its title-bar close button.
            if (!visibilityControls_.contains(windowType) || visibilityControls_.value(windowType) == nullptr)
            {
                return;
            }

            visibilityControls_.value(windowType)->setChecked(show);

            if (!docks_.contains(windowType) || docks_.value(windowType) == nullptr)
            {
                return;
            }

            docks_.value(windowType)->toggleViewAction()->setVisible(true);
            docks_.value(windowType)->setVisible(show);
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::placeActionInToolbar()
        //-----------------------------------------------------------------------------
        void Handler::placeActionInToolbar(QAction* action, Qt::DockWidgetArea area)
        {
        //    if ((area == Qt::LeftDockWidgetArea && leftActions_->actions().contains(action)) ||
        //        (area == Qt::RightDockWidgetArea && rightActions_->actions().contains(action)))
            if ( area == Qt::RightDockWidgetArea && rightActions_->actions().contains(action) )
            {
                return;
            }

        //    leftActions_->removeAction(action);
        //    leftToolbar_->removeAction(action);

            rightActions_->removeAction(action);

            if (area == Qt::LeftDockWidgetArea)
            {
        //        leftActions_->addAction(action);
        //        leftToolbar_->addAction(action);
            }
            else if (area == Qt::RightDockWidgetArea)
            {
                rightActions_->addAction(action);
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::changeProtection()
        //-----------------------------------------------------------------------------
        void Handler::changeProtection(AL_UI::TabDocument* doc, bool locked)
        {
        //    extensionEditor_->setLocked(locked);

            AL_UI::DesignWidget* designwidget = dynamic_cast<AL_UI::DesignWidget*>(doc);
            if (designwidget)
            {
                // update the editors to match the locked state
        #if USE_CONFIGURATIONWINDOW == 1
                configurationEditor_->setLocked(locked);
        #endif // #if USE_CONFIGURATIONWINDOW == 1

#ifndef TEMP_RightToolBarWidgetMap_USE
                instanceEditor_->setProtection(locked);
#endif
        //        designParametersEditor_->setDisabled(locked);

                if (designwidget->getSupportedWindows() & AL_UI::TabDocument::SYSTEM_DETAILS_WINDOW)
                {
        //            systemDetailsEditor_->setLocked(locked);
                }
            }
            else
            {

        #if USE_CONFIGURATIONWINDOW == 1
                configurationEditor_->setLocked(true);
        #endif // #if USE_CONFIGURATIONWINDOW == 1
        //        systemDetailsEditor_->setLocked(true);
            }
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::getDesignAndInstanceParameterFinder()
        //-----------------------------------------------------------------------------
        QSharedPointer<AL_KactusAPI::MultipleParameterFinder> Handler::getDesignAndInstanceParameterFinder() const
        {
            return designAndInstancesParameterFinder_;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::getDesignParameterFinder()
        //-----------------------------------------------------------------------------
        QSharedPointer<AL_KactusAPI::ListParameterFinder> Handler::getDesignParameterFinder() const
        {
            return designParameterFinder_;
        }

        //-----------------------------------------------------------------------------
        // Function: Handler::refreshDesignDocument()
        //-----------------------------------------------------------------------------
        void Handler::refreshDesignDocument(QWidget* currentTabWidget)
        {
            AL_UI::TabDocument* doc = static_cast<AL_UI::TabDocument*>(currentTabWidget);
   
            AL_UI::DesignWidget* designWidget = dynamic_cast<AL_UI::DesignWidget*>(doc);
            if (designWidget)
            {
                QSharedPointer<AL_IPXACTModels::Document> topItem = _ProjectDesignHandler->getModel(doc->getDocumentVLNV());
                QSharedPointer<AL_IPXACTModels::Component> topComponent = topItem.dynamicCast<AL_IPXACTModels::Component>();

#ifndef TEMP_RightToolBarWidgetMap_USE
                instanceEditor_->setContext(topComponent, designWidget->getDiagram()->getEditProvider());
#endif

                QSharedPointer<AL_IPXACTModels::Design> design = designWidget->getDiagram()->getDesign();

        #if USE_DESIGNPARAMETERSWINDOW == 1
                designParametersEditor_->setNewParameters(design->getParameters());
                designParameterTree_->setDesign(design);
                designParameterReferenceCounter_->setDesign(design);
        #endif // #if USE_DESIGNPARAMETERSWINDOW == 1

                setupDesignParameterFinder(design);
            }
        }

    } // end of 'DockWidget

}; // end of 'namespace AL_UI'
