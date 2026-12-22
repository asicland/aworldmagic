#include <AL_View/BuildOptions.h>
#include <AL_View/Main/MenuBar.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <QSignalBlocker>

namespace AL_View
{
    namespace Main
    {
        MenuBar::MenuBar(QSharedPointer<AL_Interface::ViewModel> viewModel,
            QApplication* app, QMainWindow* wnd)
            : _ViewModel(viewModel)
        {
            Setup_MenuBar(app, wnd);

            connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectManualReloadDone,
                this, &MenuBar::slotProjectManualReloadDone);

            connect(AwmSignal::GetInst(), &AwmSignal::signalMenuRequestChecked,
                this, &MenuBar::slotMenuRequestChecked);
        }

        void MenuBar::Setup_MenuBar(QApplication* app, QMainWindow* wnd)
        {
            QMenuBar* menuBar = wnd->menuBar();

            Setup_SubMenu_File(menuBar, wnd, app);
            Setup_SubMenu_GlobalLibrary(menuBar, wnd);
            Setup_SubMenu_Prject(menuBar, wnd);
            Setup_SubMenu_Simulation(menuBar, wnd);
            Setup_SubMenu_Synthesis(menuBar, wnd);
            // Changed: 11.09.2026 — Replace System with View (Appearance) + Help.
            Setup_SubMenu_View(menuBar, wnd);
            Setup_SubMenu_Help(menuBar, wnd);
        }

        void MenuBar::Setup_SubMenu_File(QMenuBar* menuBar, QMainWindow* wnd, QApplication* app)
        {
            QMenu* menu = menuBar->addMenu(QObject::tr("&File"));

            // Changed: 11.09.2026 — Save first, Manual Reload mid, Quit last (was Quit-first).
            QAction* action = new QAction(QObject::tr("&Save Current"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_save.svg"));
            action->setData(QVariant::fromValue(EMainMenu::File_Save_Current));
            _ViewModel->SetupSignal(action);
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::Key_S));
            menu->addAction(action);

            action = new QAction(QObject::tr("&Save All"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_save.svg"));
            action->setData(QVariant::fromValue(EMainMenu::File_Save_All));
            _ViewModel->SetupSignal(action);
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier |  Qt::Key_S));
            menu->addAction(action);

            menu->addSeparator();

            // Changed: 11.09.2026 — Moved from System (command, not Options).
            action = new QAction(QObject::tr("&Manual Reload"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_system_manual_reload.svg"));
            action->setData(QVariant::fromValue(EMainMenu::File_Manual_Reload));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);

            menu->addSeparator();

            action = new QAction(QObject::tr("&Quit"), wnd);
            action->setShortcut(QKeySequence::Quit);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_quit.svg"));
            QObject::connect(action, &QAction::triggered, app, &QApplication::quit);
            menu->addAction(action);
        }

        void MenuBar::Setup_SubMenu_GlobalLibrary(QMenuBar* menuBar, QMainWindow* wnd)
        {
            QAction* action;
            // Changed: 11.09.2026 — Drop hyphen in top-level title.
            QMenu* menu = menuBar->addMenu(QObject::tr("&Global Library"));

            Setup_SubMenu_GlobalLibrary_New(menu, wnd);
            menu->addSeparator();

            action = new QAction(QObject::tr("&Configure"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_global_library_configure.svg"));
            action->setData(QVariant::fromValue(EMainMenu::GlobalLibrary_Configure));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);
        }

        void MenuBar::Setup_SubMenu_GlobalLibrary_New(QMenu* menu, QMainWindow* wnd)
        {
            // New menu with submenu
            QAction* newAction = new QAction(QObject::tr("&New"), wnd);
            newAction->setIcon(QIcon(":/icon/Resource/main_menubar_project_new.svg"));
            QMenu* newSubMenu = new QMenu(wnd);
            newAction->setMenu(newSubMenu);

            // Changed: 09.09.2026 — Global New IO/IP: Ctrl+Alt+O/I (Project New uses Ctrl+Shift+O/I).
            // Changed: 09.09.2026 — List IP before IO (match Project New sibling order intent).
            QAction* action = newSubMenu->addAction(QObject::tr("IP"));
            action->setIcon(QIcon(":/icon/Resource/symbol_ip.svg"));
            action->setData(QVariant::fromValue(EMainMenu::GlobalLibrary_New_IP));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::AltModifier | Qt::Key_I));
            action->setEnabled(true);
            _ViewModel->SetupSignal(action);

            action = newSubMenu->addAction(QObject::tr("IO"));
            action->setIcon(QIcon(":/icon/Resource/symbol_io.svg"));
            action->setData(QVariant::fromValue(EMainMenu::GlobalLibrary_New_IO));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::AltModifier | Qt::Key_O));
            action->setEnabled(true);
            _ViewModel->SetupSignal(action);

            menu->addAction(newAction);
        }

        void MenuBar::Setup_SubMenu_Prject(QMenuBar* menuBar, QMainWindow* wnd)
        {
            QAction* action;
            QMenu* menu = menuBar->addMenu(QObject::tr("&Project"));


            Setup_SubMenu_Prject_New(menu, wnd);

            menu->addSeparator();

            action = new QAction(QObject::tr("&Open Project"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_open.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_Open_Project));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);

            action = new QAction(QObject::tr("&Close Project"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_close.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_Close_Project));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);

            menu->addSeparator();

            action = new QAction(QObject::tr("&Import Project"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_import.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_Import_Project));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);

            action = new QAction(QObject::tr("&Export Project"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_export.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_Export_Project));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);

            menu->addSeparator();
                        
            action = new QAction(QObject::tr("&Configure"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_project_configure.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_Configure));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);

            action = new QAction(QObject::tr("&Remove Project"), wnd);
            action->setData(QVariant::fromValue(EMainMenu::Project_Remove_Project));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);
        }

        void MenuBar::Setup_SubMenu_Prject_New(QMenu* menu, QMainWindow* wnd)
        {
            // New menu with submenu
            QAction* newAction = new QAction(QObject::tr("&New"), wnd);
            newAction->setIcon(QIcon(":/icon/Resource/main_menubar_project_new.svg"));
            QMenu* newSubMenu = new QMenu(wnd);
            newAction->setMenu(newSubMenu);

            // Changed: 08.09.2026 — Add Project/Design/IP/IO icons; Design/IP/IO shortcuts
            // (Ctrl+Shift+D/P/O). Project keeps Ctrl+Shift+N; IP/IO icons match Global-Library New.
            // Changed: 08.09.2026 — Project Ctrl+Shift+P; IP Ctrl+Shift+I (was N / P).
            QAction* action = newSubMenu->addAction(QObject::tr("Project"));
            action->setIcon(QIcon(":/icon/Resource/kactus2/soc.png"));
            action->setData(QVariant::fromValue(EMainMenu::Project_New_Project));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_P));
            _ViewModel->SetupSignal(action);

            newSubMenu->addSeparator();

            // Changed: 25.08.2026 — Enable Project New IP/IO as siblings after Design (Project Library only).
            action = newSubMenu->addAction(QObject::tr("Design"));
            action->setIcon(QIcon(":/icon/Resource/kactus2/hw-design.png"));
            action->setData(QVariant::fromValue(EMainMenu::Project_New_Design));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_D));
            _ViewModel->SetupSignal(action);

            // Added: 27.10.2026 — Design Wrapper follows Design. No shortcut.
            action = newSubMenu->addAction(QObject::tr("Design Wrapper"));
            action->setIcon(QIcon(":/icon/Resource/kactus2/hw-design.png"));
            action->setData(QVariant::fromValue(EMainMenu::Project_New_Design_Wrapper));
            _ViewModel->SetupSignal(action);

            action = newSubMenu->addAction(QObject::tr("IP"));
            action->setIcon(QIcon(":/icon/Resource/symbol_ip.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_New_IP));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_I));
            _ViewModel->SetupSignal(action);

            action = newSubMenu->addAction(QObject::tr("IO"));
            action->setIcon(QIcon(":/icon/Resource/symbol_io.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_New_IO));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_O));
            _ViewModel->SetupSignal(action);

            // Added: 18.10.2026 — Project > New > BusAbsDef (Ctrl+Shift+A). Does not change New IO.
            action = newSubMenu->addAction(QObject::tr("BusAbsDef"));
            action->setIcon(QIcon(":/icon/Resource/symbol_busabsdef.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Project_New_BusAbsDef));
            action->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_A));
            _ViewModel->SetupSignal(action);

            menu->addAction(newAction);
        }

        //-----
        // Function: MenuBar::Setup_SubMenu_Simulation()
        // Changed: 20.11.2026 — Make Tb Option is a submenu: FileSync Option and Delete TestBench.
        // Changed: 20.11.2026 — Windows draws a separator under Make Tb Option, before Build All TestCase.
        // Changed: 20.11.2026 — Windows places Sync Files and Force Sync Files under Verilog List,
        // with a separator after Force Sync Files.
        // Changed: 20.11.2026 — Windows adds Sync Files and Force Sync Files after Make Tb Option.
        // Changed: 20.11.2026 — Windows inserts Make Tb Option (Shift+F8) under Make TestBench.
        // Changed: 14.10.2026 — Generate Verilog List is the Verilog List submenu
        // (Generate F11, Open in AWM Ctrl+F11, Open Externally Shift+F11).
        // Changed: 13.09.2026 — Explicit order with icons (match Synthesis menu pattern).
        //-----
        void MenuBar::Setup_SubMenu_Simulation(QMenuBar* menuBar, QMainWindow* wnd)
        {
            QMenu* menu = menuBar->addMenu(QObject::tr("&Simulation"));
            _SimulationMenu = menu;

            struct SimulationMenuItem
            {
                EMainMenu MenuId;
                QString Text;
                QString IconPath;
                QKeySequence Shortcut;
                bool AddSeparatorAfter;
            };

            const SimulationMenuItem items[] = {
#if (AWM_OS == AWM_OS_WIN)
                {
                    EMainMenu::Simulation_Make_TestBench,
                    QObject::tr("Make &TestBench"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg"),
                    QKeySequence(Qt::Key_F8),
                    false
                },
                {
                    EMainMenu::Simulation_Make_TestBench_Option,
                    QObject::tr("Make Tb Option"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg"),
                    QKeySequence(Qt::ShiftModifier | Qt::Key_F8),
                    // Changed: 20.11.2026 — Separator under Make Tb Option, before the build commands.
                    true
                },
#else
                {
                    EMainMenu::Simulation_Make_TestBench,
                    QObject::tr("Make &TestBench"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg"),
                    QKeySequence(Qt::Key_F8),
                    true
                },
#endif
                {
                    EMainMenu::Simulation_Build_All_TestCase,
                    QObject::tr("Build All TestCase"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_build_all.svg"),
                    QKeySequence(Qt::Key_F7),
                    false
                },
                {
                    EMainMenu::Simulation_Select_Build_TestCase,
                    QObject::tr("Select/Build TestCase"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_build_select.svg"),
                    QKeySequence(Qt::ShiftModifier | Qt::Key_F7),
                    false
                },
                {
                    EMainMenu::Simulation_Build_Current_TestCase,
                    QObject::tr("Build Current TestCase"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_build_current.svg"),
                    QKeySequence(Qt::ControlModifier | Qt::Key_F7),
                    true
                },
                // Changed: 19.11.2026 — Hide Regression All TestCase (F9). The menu item stays in source.
                //{
                //    EMainMenu::Simulation_Regression_All_TestCase,
                //    QObject::tr("Regression All TestCase"),
                //    QStringLiteral(":/icon/Resource/main_menubar_simulation_regression_all.svg"),
                //    QKeySequence(Qt::Key_F9),
                //    false
                //},
                {
                    EMainMenu::Simulation_Regression_Select_TestCase,
                    QObject::tr("Regression Select TestCase"),
                    QStringLiteral(":/icon/Resource/main_menubar_simulation_regression_select.svg"),
                    QKeySequence(Qt::ShiftModifier | Qt::Key_F9),
                    // Changed: 19.11.2026 — Separator follows Regression Select now that Regression Current is hidden.
                    true
                },
                // Changed: 19.11.2026 — Hide Regression Current TestCase (Ctrl+F9). The menu item stays in source.
                //{
                //    EMainMenu::Simulation_Regression_Current_TestCase,
                //    QObject::tr("Regression Current TestCase"),
                //    QStringLiteral(":/icon/Resource/main_menubar_run_simulate.svg"),
                //    QKeySequence(Qt::ControlModifier | Qt::Key_F9),
                //    true
                //},
                {
                    EMainMenu::Simulation_Generate_Verilog_List,
                    QObject::tr("Verilog List"),
                    QStringLiteral(":/icon/Resource/main_menubar_synthesis_generate_verilog_list.svg"),
                    QKeySequence(),
                    false
                },
                {
                    EMainMenu::Simulation_Break_All,
                    QObject::tr("Break All"),
                    QStringLiteral(":/icon/Resource/main_menubar_synthesis_break.svg"),
                    QKeySequence(Qt::Key_F10),
                    false
                },
            };

            // Changed: 20.11.2026 — FileSync Option stays Windows-only. Delete TestBench is on both.
            auto addMakeTbOptionSubMenu = [this, menu, wnd]()
            {
                QMenu* subMenu = menu->addMenu(QObject::tr("Make Tb Option"));
                subMenu->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
#if (AWM_OS == AWM_OS_WIN)
                QAction* fileSyncAction = new QAction(QObject::tr("FileSync Option"), wnd);
                fileSyncAction->setData(QVariant::fromValue(EMainMenu::Simulation_Make_TestBench_Option));
                fileSyncAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
                fileSyncAction->setShortcut(QKeySequence(Qt::ShiftModifier | Qt::Key_F8));
                _SimulationActionsByMenuId.insert(EMainMenu::Simulation_Make_TestBench_Option, fileSyncAction);
                _ViewModel->SetupSignal(fileSyncAction);
                subMenu->addAction(fileSyncAction);
#endif
                QAction* deleteAction = new QAction(QObject::tr("Delete TestBench"), wnd);
                deleteAction->setData(QVariant::fromValue(EMainMenu::Simulation_Delete_TestBench));
                deleteAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
                _SimulationActionsByMenuId.insert(EMainMenu::Simulation_Delete_TestBench, deleteAction);
                _ViewModel->SetupSignal(deleteAction);
                subMenu->addAction(deleteAction);
            };

#if (AWM_OS == AWM_OS_WIN)
            // Changed: 20.11.2026 — Inserted under Verilog List, with a separator after Force Sync Files.
            // Windows Sync Files and Force Sync Files follow Make Tb Option. Added: 20.11.2026
            auto addSyncSubMenu = [this, menu, wnd](const QString& title, bool force)
            {
                QMenu* subMenu = menu->addMenu(title);
                subMenu->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));

                struct SyncMenuRow
                {
                    EMainMenu Id;
                    QString Text;
                };
                const SyncMenuRow rows[] = {
                    {
                        force ? EMainMenu::Simulation_FileSyncForce_All : EMainMenu::Simulation_FileSync_All,
                        QObject::tr("All repositories")
                    },
                    {
                        force ? EMainMenu::Simulation_FileSyncForce_Awm : EMainMenu::Simulation_FileSync_Awm,
                        QObject::tr("AWM files")
                    },
                    {
                        force ? EMainMenu::Simulation_FileSyncForce_Design : EMainMenu::Simulation_FileSync_Design,
                        QObject::tr("Design files")
                    },
                    {
                        force ? EMainMenu::Simulation_FileSyncForce_Sim : EMainMenu::Simulation_FileSync_Sim,
                        QObject::tr("Simulation files")
                    },
                    {
                        force ? EMainMenu::Simulation_FileSyncForce_Tool : EMainMenu::Simulation_FileSync_Tool,
                        QObject::tr("Tool files")
                    },
                };
                for (const SyncMenuRow& row : rows)
                {
                    QAction* syncAction = new QAction(row.Text, wnd);
                    syncAction->setData(QVariant::fromValue(row.Id));
                    syncAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
                    _SimulationActionsByMenuId.insert(row.Id, syncAction);
                    _ViewModel->SetupSignal(syncAction);
                    subMenu->addAction(syncAction);
                }
            };
#endif

            for (const SimulationMenuItem& item : items)
            {
                // Changed: 20.11.2026 — Make Tb Option opens FileSync Option and Delete TestBench.
                if (item.MenuId == EMainMenu::Simulation_Make_TestBench_Option)
                {
                    addMakeTbOptionSubMenu();
                }
                // Changed: 14.10.2026 — Parent has no shortcut. Children own F11 / Ctrl+F11 / Shift+F11.
                else if (item.MenuId == EMainMenu::Simulation_Generate_Verilog_List)
                {
                    QMenu* verilogListMenu = menu->addMenu(item.Text);
                    verilogListMenu->setIcon(QIcon(item.IconPath));

                    QAction* generateAction = new QAction(QObject::tr("Generate"), wnd);
                    generateAction->setData(QVariant::fromValue(EMainMenu::Simulation_Generate_Verilog_List));
                    generateAction->setShortcut(QKeySequence(Qt::Key_F11));
                    _SimulationActionsByMenuId.insert(EMainMenu::Simulation_Generate_Verilog_List, generateAction);
                    _ViewModel->SetupSignal(generateAction);
                    verilogListMenu->addAction(generateAction);
                    verilogListMenu->addSeparator();

                    QAction* openInAwmAction = new QAction(QObject::tr("Open in AWM"), wnd);
                    openInAwmAction->setData(QVariant::fromValue(EMainMenu::Simulation_Verilog_List_Open_In_Awm));
                    openInAwmAction->setShortcut(QKeySequence(Qt::ControlModifier | Qt::Key_F11));
                    _SimulationActionsByMenuId.insert(EMainMenu::Simulation_Verilog_List_Open_In_Awm, openInAwmAction);
                    _ViewModel->SetupSignal(openInAwmAction);
                    verilogListMenu->addAction(openInAwmAction);

                    QAction* openExternallyAction = new QAction(QObject::tr("Open Externally"), wnd);
                    openExternallyAction->setData(QVariant::fromValue(EMainMenu::Simulation_Verilog_List_Open_Externally));
                    openExternallyAction->setShortcut(QKeySequence(Qt::ShiftModifier | Qt::Key_F11));
                    _SimulationActionsByMenuId.insert(EMainMenu::Simulation_Verilog_List_Open_Externally, openExternallyAction);
                    _ViewModel->SetupSignal(openExternallyAction);
                    verilogListMenu->addAction(openExternallyAction);
#if (AWM_OS == AWM_OS_WIN)
                    // Changed: 20.11.2026 — Sync Files and Force Sync Files follow Verilog List.
                    addSyncSubMenu(QObject::tr("Sync Files"), false);
                    addSyncSubMenu(QObject::tr("Force Sync Files"), true);
                    menu->addSeparator();
#endif
                }
                else
                {
                    QAction* action = new QAction(item.Text, wnd);
                    action->setData(QVariant::fromValue(item.MenuId));
                    action->setIcon(QIcon(item.IconPath));
                    if (!item.Shortcut.isEmpty())
                    {
                        action->setShortcut(item.Shortcut);
                    }
                    _SimulationActionsByMenuId.insert(item.MenuId, action);
                    _ViewModel->SetupSignal(action);
                    menu->addAction(action);
#if (AWM_OS != AWM_OS_WIN)
                    // Changed: 20.11.2026 — Linux has no FileSync Option. Delete TestBench
                    // still sits under Make Tb Option.
                    if (item.MenuId == EMainMenu::Simulation_Make_TestBench)
                    {
                        addMakeTbOptionSubMenu();
                    }
#endif
                }
                if (item.AddSeparatorAfter)
                {
                    menu->addSeparator();
                }
            }

            SetProjectVersionMenuEnabled(_SimulationMenu, false);
        }


        //-----
        // Function: MenuBar::Setup_SubMenu_Synthesis()
        // Changed: 15.12.2026 — Rename SDC to Generate, move Generate Verilog List under it,
        // add make all and make only, replace Run Synthesis with make syn, sync after make only.
        // Changed: 13.09.2026 — Explicit order with Generate Verilog List and Generate SDC.
        // Changed: 23.11.2026 — Windows inserts Sync Files and Force Sync Files before Break.
        //-----
        void MenuBar::Setup_SubMenu_Synthesis(QMenuBar* menuBar, QMainWindow* wnd)
        {
            QMenu* menu = menuBar->addMenu(QObject::tr("&Synthesis"));
            _SynthesisMenu = menu;

            const QString generateIconPath =
                QStringLiteral(":/icon/Resource/main_menubar_synthesis_generate_sdc.svg");
            const QString runIconPath =
                QStringLiteral(":/icon/Resource/main_menubar_run_synthesis.svg");

            // Generate submenu: Verilog list and TOP SDC. Added: 15.12.2026
            QMenu* generateMenu = menu->addMenu(QObject::tr("Generate"));
            generateMenu->setIcon(QIcon(generateIconPath));

            QAction* verilogListAction = new QAction(QObject::tr("Generate Verilog List"), wnd);
            verilogListAction->setData(QVariant::fromValue(EMainMenu::Synthesis_Generate_Verilog_List));
            verilogListAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_synthesis_generate_verilog_list.svg")));
            verilogListAction->setShortcut(QKeySequence(Qt::ControlModifier | Qt::Key_F6));
            _ViewModel->SetupSignal(verilogListAction);
            generateMenu->addAction(verilogListAction);

            QAction* topSdcAction = new QAction(QObject::tr("Generate TOP SDC"), wnd);
            topSdcAction->setData(QVariant::fromValue(EMainMenu::Synthesis_SDC_Generate_Top));
            topSdcAction->setIcon(QIcon(generateIconPath));
            topSdcAction->setShortcut(QKeySequence(Qt::ShiftModifier | Qt::Key_F6));
            _ViewModel->SetupSignal(topSdcAction);
            generateMenu->addAction(topSdcAction);

            menu->addSeparator();

            QAction* makeAllAction = new QAction(QObject::tr("make all"), wnd);
            makeAllAction->setData(QVariant::fromValue(EMainMenu::Synthesis_Make_All));
            makeAllAction->setIcon(QIcon(runIconPath));
            _ViewModel->SetupSignal(makeAllAction);
            menu->addAction(makeAllAction);

            // make only submenu. make syn reuses Synthesis_Run_Synthesis. Added: 15.12.2026
            QMenu* makeOnlyMenu = menu->addMenu(QObject::tr("make only"));
            makeOnlyMenu->setIcon(QIcon(runIconPath));

            struct MakeOnlyRow
            {
                EMainMenu MenuId;
                QString Text;
                QKeySequence Shortcut;
            };
            const MakeOnlyRow makeOnlyRows[] = {
                { EMainMenu::Synthesis_Make_Sdc_Prep, QObject::tr("make sdc_prep"), QKeySequence() },
                { EMainMenu::Synthesis_Make_Sdc_Audit, QObject::tr("make sdc_audit"), QKeySequence() },
                { EMainMenu::Synthesis_Make_Sdc_Lift, QObject::tr("make sdc_lift"), QKeySequence() },
                { EMainMenu::Synthesis_Make_Sdc_All, QObject::tr("make sdc_all"), QKeySequence() },
                { EMainMenu::Synthesis_Make_Vc_Sdc, QObject::tr("make vc_sdc"), QKeySequence() },
                { EMainMenu::Synthesis_Run_Synthesis, QObject::tr("make syn"), QKeySequence(Qt::Key_F6) },
                { EMainMenu::Synthesis_Make_Sta, QObject::tr("make sta"), QKeySequence() },
                { EMainMenu::Synthesis_Make_Vc_Static, QObject::tr("make vc_static"), QKeySequence() },
            };
            for (const MakeOnlyRow& row : makeOnlyRows)
            {
                QAction* action = new QAction(row.Text, wnd);
                action->setData(QVariant::fromValue(row.MenuId));
                action->setIcon(QIcon(runIconPath));
                if (!row.Shortcut.isEmpty())
                {
                    action->setShortcut(row.Shortcut);
                }
                _ViewModel->SetupSignal(action);
                makeOnlyMenu->addAction(action);
            }

#if (AWM_OS == AWM_OS_WIN)
            // Changed: 15.12.2026 — Sync menus sit after make only, before Break.
            // Changed: 14.12.2026 — Each submenu has All repositories, AWM files, Design files,
            // Tool files, Synthesis files, then Flow Files. Simulation files are omitted.
            // Changed: 23.11.2026 — Each submenu has one item, Synthesis files.
            auto addSyncSubMenu = [this, menu, wnd](const QString& title, bool force)
            {
                QMenu* subMenu = menu->addMenu(title);
                subMenu->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));

                struct SyncMenuRow
                {
                    EMainMenu Id;
                    QString Text;
                };
                // Shared repository rows placed before Synthesis files. Added: 14.12.2026
                const SyncMenuRow rows[] = {
                    {
                        force ? EMainMenu::Synthesis_FileSyncForce_All : EMainMenu::Synthesis_FileSync_All,
                        QObject::tr("All repositories")
                    },
                    {
                        force ? EMainMenu::Synthesis_FileSyncForce_Awm : EMainMenu::Synthesis_FileSync_Awm,
                        QObject::tr("AWM files")
                    },
                    {
                        force ? EMainMenu::Synthesis_FileSyncForce_Design : EMainMenu::Synthesis_FileSync_Design,
                        QObject::tr("Design files")
                    },
                    {
                        force ? EMainMenu::Synthesis_FileSyncForce_Tool : EMainMenu::Synthesis_FileSync_Tool,
                        QObject::tr("Tool files")
                    },
                };
                for (const SyncMenuRow& row : rows)
                {
                    QAction* repoAction = new QAction(row.Text, wnd);
                    repoAction->setData(QVariant::fromValue(row.Id));
                    repoAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
                    _ViewModel->SetupSignal(repoAction);
                    subMenu->addAction(repoAction);
                }

                // Sync Files or Force Sync Files id for the impl item. Added: 23.11.2026
                const EMainMenu menuId = force
                    ? EMainMenu::Synthesis_FileSyncForce_Impl
                    : EMainMenu::Synthesis_FileSync_Impl;
                QAction* syncAction = new QAction(QObject::tr("Synthesis files"), wnd);
                syncAction->setData(QVariant::fromValue(menuId));
                syncAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
                _ViewModel->SetupSignal(syncAction);
                subMenu->addAction(syncAction);

                // Sync Files or Force Sync Files id for the flow item. Added: 14.12.2026
                const EMainMenu flowMenuId = force
                    ? EMainMenu::Synthesis_FileSyncForce_Flow
                    : EMainMenu::Synthesis_FileSync_Flow;
                QAction* flowAction = new QAction(QObject::tr("Flow Files"), wnd);
                flowAction->setData(QVariant::fromValue(flowMenuId));
                flowAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_simulation_make_testbench.svg")));
                _ViewModel->SetupSignal(flowAction);
                subMenu->addAction(flowAction);
            };

            menu->addSeparator();
            addSyncSubMenu(QObject::tr("Sync Files"), false);
            addSyncSubMenu(QObject::tr("Force Sync Files"), true);
            menu->addSeparator();
#endif

            QAction* breakAction = new QAction(QObject::tr("Break"), wnd);
            breakAction->setData(QVariant::fromValue(EMainMenu::Synthesis_Break));
            breakAction->setIcon(QIcon(QStringLiteral(":/icon/Resource/main_menubar_synthesis_break.svg")));
            breakAction->setShortcut(QKeySequence(Qt::ShiftModifier | Qt::Key_F10));
            _ViewModel->SetupSignal(breakAction);
            menu->addAction(breakAction);

            SetProjectVersionMenuEnabled(_SynthesisMenu, false);
        }

        //-----
        // Function: MenuBar::Setup_SubMenu_View()
        // Date: 11.09.2026
        // Changed: 18.09.2026 — Close All Tabs after Show Welcome (Ctrl+Shift+F4).
        // Changed: 18.09.2026 — Show Welcome Screen at the top (Ctrl+Shift+W).
        // Changed: 07.11.2026 — Designer Shell and Log Window above Show Welcome Screen.
        // Show Console + Appearance shell (Theme/Accent/Font filled by MainWindow).
        //-----
        void MenuBar::Setup_SubMenu_View(QMenuBar* menuBar, QMainWindow* wnd)
        {
            QMenu* menu = menuBar->addMenu(QObject::tr("&View"));

            // Changed: 07.11.2026 — Recreate a missing Designer Shell (Ctrl+Alt+D).
            // Ctrl+Shift+D remains Project / New / Design.
            QAction* designerShellAction = new QAction(QObject::tr("Designer Shell"), wnd);
            designerShellAction->setIcon(QIcon(":/icon/Resource/main_menubar_view_designer_shell.svg"));
            designerShellAction->setData(QVariant::fromValue(EMainMenu::View_ShowDesignerShell));
            designerShellAction->setShortcut(QKeySequence(Qt::ControlModifier | Qt::AltModifier | Qt::Key_D));
            _ViewModel->SetupSignal(designerShellAction);
            menu->addAction(designerShellAction);

            // Changed: 07.11.2026 — Recreate a missing Log Window (Ctrl+Alt+L).
            QAction* logWindowAction = new QAction(QObject::tr("Log Window"), wnd);
            logWindowAction->setIcon(QIcon(":/icon/Resource/main_menubar_view_log_window.svg"));
            logWindowAction->setData(QVariant::fromValue(EMainMenu::View_ShowLogWindow));
            logWindowAction->setShortcut(QKeySequence(Qt::ControlModifier | Qt::AltModifier | Qt::Key_L));
            _ViewModel->SetupSignal(logWindowAction);
            menu->addAction(logWindowAction);

            // Changed: 18.09.2026 — Show Welcome Screen; activate existing tab in MainWindow.
            QAction* welcomeAction = new QAction(QObject::tr("Show Welcome Screen"), wnd);
            welcomeAction->setIcon(QIcon(":/icon/Resource/main_menubar_view_show_welcome.svg"));
            welcomeAction->setData(QVariant::fromValue(EMainMenu::View_ShowWelcomeScreen));
            welcomeAction->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_W));
            _ViewModel->SetupSignal(welcomeAction);
            menu->addAction(welcomeAction);

            // Changed: 18.09.2026 — Close All Tabs; MainWindow TryCloseAllOpenDocuments.
            QAction* closeAllAction = new QAction(QObject::tr("Close All Tabs"), wnd);
            closeAllAction->setIcon(QIcon(":/icon/Resource/main_menubar_view_close_all_tabs.svg"));
            closeAllAction->setData(QVariant::fromValue(EMainMenu::View_CloseAllTabs));
            closeAllAction->setShortcut(QKeySequence(Qt::ControlModifier | Qt::ShiftModifier | Qt::Key_F4));
            _ViewModel->SetupSignal(closeAllAction);
            menu->addAction(closeAllAction);
            menu->addSeparator();

#if (AWM_OS == AWM_OS_WIN)
            QAction* action = new QAction(QObject::tr("Show Console"), wnd);
            action->setData(QVariant::fromValue(EMainMenu::View_Show_Console));
            action->setCheckable(true);
            action->setChecked(false);
            _ShowConsoleAction = action;
            _ViewModel->SetupSignal(action);
            menu->addAction(action);
            menu->addSeparator();
#endif

            // MainWindow::SetupThemeMenus attaches Theme/Accent/Font here. Added: 11.09.2026
            QMenu* appearanceMenu = menu->addMenu(QObject::tr("&Appearance"));
            appearanceMenu->setObjectName(QStringLiteral("MetroAppearanceMenu"));
        }

        //-----
        // Function: MenuBar::Setup_SubMenu_Help()
        // Date: 11.09.2026
        // About (moved from System).
        // Changed: 22.09.2026 — User Manual above About; disabled on Linux build.
        //-----
        void MenuBar::Setup_SubMenu_Help(QMenuBar* menuBar, QMainWindow* wnd)
        {
            QMenu* menu = menuBar->addMenu(QObject::tr("&Help"));

            QAction* action = new QAction(QObject::tr("User &Manual"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_system_help.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Help_User_Manual));
            _ViewModel->SetupSignal(action);
#ifdef Q_OS_LINUX
            action->setEnabled(false);
#endif
            menu->addAction(action);

            action = new QAction(QObject::tr("&About"), wnd);
            action->setIcon(QIcon(":/icon/Resource/main_menubar_system_about.svg"));
            action->setData(QVariant::fromValue(EMainMenu::Help_About));
            _ViewModel->SetupSignal(action);
            menu->addAction(action);
        }

        void MenuBar::SetProjectVersionMenuEnabled(QMenu* menu, bool enabled)
        {
            if (menu == nullptr)
            {
                return;
            }

            menu->menuAction()->setEnabled(enabled);
            for (QAction* action : menu->actions())
            {
                action->setEnabled(enabled);
                // Changed: 14.10.2026 — Disable Verilog List children with the Simulation menu
                // so F11 shortcuts do not run while the menu is disabled.
                if (QMenu* subMenu = action->menu())
                {
                    SetProjectVersionMenuEnabled(subMenu, enabled);
                }
            }
        }

        void MenuBar::UpdateSimulationSynthesisMenusForProjectVersion()
        {
            bool const isV1 = AwmProperties::Inst()->Project_Default()->eProjectVersionType()
                == EProjectVersionType::Ver_1;

            SetProjectVersionMenuEnabled(_SimulationMenu, isV1);
            SetProjectVersionMenuEnabled(_SynthesisMenu, isV1);
        }

        void MenuBar::slotProjectManualReloadDone()
        {
            UpdateSimulationSynthesisMenusForProjectVersion();
        }

        void MenuBar::slotMenuRequestChecked(EMainMenu menuId, bool flag, quintptr toolBarHostId)
        {
            if (toolBarHostId != 0) {
                return;
            }

            if (menuId != EMainMenu::View_Show_Console || _ShowConsoleAction == nullptr) {
                return;
            }

            const QSignalBlocker blocker(_ShowConsoleAction);
            _ShowConsoleAction->setChecked(flag);
        }

    } // end of 'namespace Main'

} // end of 'namespace AL_View'