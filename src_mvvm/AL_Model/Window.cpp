#include <AL_Model/BuildOptions.h>
#include <AL_Sim/Header.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXActModels/Sdc.h>
#include <UI/Common/DesignDiagram.h>
#include <UI/Common/DesignWidget.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Client/Utils/TestBench.h>
#include <AL_Model/Window.h>
#include <AL_Theme/Widgets/Dialogs/MetroMessageDialog.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>
#include <KactusAPI/GlobalLibraryHandler.h>
#include <KactusAPI/ProjectDesignHandler.h>
#include <UI/Editor/ComponentEditor/ComponentEditor.h>
#include <UI/Common/AwmFileDialog.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorShellContext.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorByProjectDesign.h>
#include <UI/Editor/ComponentEditorEx/ComponentEditorEx.h>
#include <UI/Settings/FileTypeSettingsDialog.h>
#include <UI/Settings/SettingsDialog.h>
#include <UI/Editor/TextEditor/TextEditorSyntaxHighlighter.h>
#include <UI/Dialogs/TestCaseSelectDialog/MetroTestCaseSelectDialog.h>
#include <UI/Dialogs/SimRegressionSelectDialog/MetroSimRegressionSelectDialog.h>
#include <UI/Dialogs/SelectDesignView/SelectDesignView.h>
#include <UI/Dialogs/MakeTestBenchOptionDialog/MetroMakeTestBenchOptionDialog.h>
#include <UI/Dialogs/SdcPortMapDialog/MetroSdcPortMapDialog.h>
#include <UI/Dialogs/GenerateTopSdc/MetroGenerateTopSdcDialog.h>
#include <UI/Dialogs/SelectTestBenchDialog/MetroSelectTestBenchDialog.h>

namespace AL_Model
{
    namespace
    {
        // Ask MainWindow to close all design tabs (primary + detached). Added: 09.09.2026
        bool TryCloseAllOpenDocuments(QWidget* mainWindow)
        {
            if (mainWindow == nullptr)
            {
                return true;
            }

            bool closed = false;
            if (!QMetaObject::invokeMethod(
                    mainWindow,
                    "TryCloseAllOpenDocuments",
                    Qt::DirectConnection,
                    Q_RETURN_ARG(bool, closed)))
            {
                return true;
            }
            return closed;
        }

        // Ask MainWindow to scan open editors when the component VLNV is unknown. Added: 12.10.2026
        bool TryNavigateBusInterfacePortMapOnOpenEditors(
            QWidget* mainWindow,
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName)
        {
            if (mainWindow == nullptr)
            {
                return false;
            }

            bool navigated = false;
            if (!QMetaObject::invokeMethod(
                    mainWindow,
                    "TryNavigateBusInterfacePortMapOnOpenEditors",
                    Qt::DirectConnection,
                    Q_RETURN_ARG(bool, navigated),
                    Q_ARG(QString, busInterfaceName),
                    Q_ARG(QString, abstractionVlnv),
                    Q_ARG(QString, logicalPortName)))
            {
                return false;
            }
            return navigated;
        }

        // Ask MainWindow to open Port Map on a detached host. Added: 12.10.2026
        bool TryNavigateDetachedHostComponentPortMap(
            QWidget* mainWindow,
            VLNV const& componentVlnv,
            QString const& busInterfaceName,
            QString const& abstractionVlnv,
            QString const& logicalPortName)
        {
            if (mainWindow == nullptr)
            {
                return false;
            }

            bool navigated = false;
            if (!QMetaObject::invokeMethod(
                    mainWindow,
                    "TryNavigateDetachedHostComponentPortMap",
                    Qt::DirectConnection,
                    Q_RETURN_ARG(bool, navigated),
                    Q_ARG(VLNV, componentVlnv),
                    Q_ARG(QString, busInterfaceName),
                    Q_ARG(QString, abstractionVlnv),
                    Q_ARG(QString, logicalPortName)))
            {
                return false;
            }
            return navigated;
        }

        //! HTTP user-manual home URL for Help / User Manual menu. Added: 22.09.2026
        QString const kUserManualUrl =
            QStringLiteral("http://10.10.10.224:19829/user-manual/aworldmagic/");

        //-----
        // Function: PathIsUnderDirectory()
        // Date: 05.10.2026
        // True when filePath is the directory or a file inside it.
        //-----
        bool PathIsUnderDirectory(QString const& filePath, QString const& directory)
        {
            QString const cleanFile = QDir::cleanPath(filePath);
            QString const cleanDir = QDir::cleanPath(directory);
            if (cleanFile.isEmpty() || cleanDir.isEmpty())
            {
                return false;
            }

            if (cleanFile.compare(cleanDir, Qt::CaseInsensitive) == 0)
            {
                return true;
            }

            QString const prefix = cleanDir.endsWith(QLatin1Char('/'))
                ? cleanDir
                : cleanDir + QLatin1Char('/');
            return cleanFile.startsWith(prefix, Qt::CaseInsensitive);
        }

        //-----
        // Function: ActivateTabByIdentifyingVlnv()
        // Date: 12.10.2026
        // Focus an open tab whose identifying VLNV matches. Avoids AL_MainWindow utility
        // so Model does not link MainWindow.
        //-----
        bool ActivateTabByIdentifyingVlnv(AL_UI::DrawingBoard* board, VLNV const& vlnv)
        {
            if (board == nullptr || !vlnv.isValid())
            {
                return false;
            }

            for (int i = 0; i < board->count(); ++i)
            {
                AL_UI::TabDocument* document = dynamic_cast<AL_UI::TabDocument*>(board->widget(i));
                if (document != nullptr && document->getIdentifyingVLNV() == vlnv)
                {
                    board->setCurrentIndex(i);
                    return true;
                }
            }

            return false;
        }

        //-----
        // Function: TextEditorKindForPath()
        // Date: 05.10.2026
        // Global Library locations win over the project library directory.
        // Any other path is a project-design text file.
        //-----
        AL_UI::TabDocument::WhatWindowIsThis TextEditorKindForPath(QString const& filePath)
        {
            QStringList glibDirs = AwmProperties::Inst()->getDir_GlobalLibrary_LocationList();
            glibDirs.append(AwmProperties::Inst()->getDir_GlobalLibrary_Default());
            for (QString const& dir : glibDirs)
            {
                if (PathIsUnderDirectory(filePath, dir))
                {
                    return AL_UI::TabDocument::GLOBAL_LIBRARY_TEXTEDITOR;
                }
            }

            QSharedPointer<AL_Comm::Props::Project::Default_awm const> project =
                AwmProperties::Inst()->Project_Default_awm();
            if (!project.isNull() && PathIsUnderDirectory(filePath, project->library()))
            {
                return AL_UI::TabDocument::PROJECT_LIBRARY_TEXTEDITOR;
            }

            return AL_UI::TabDocument::PROJECT_DESIGN_TEXTEDITOR;
        }

        //-----
        // Function: DrawingBoardOfActiveWindow()
        // Date: 14.10.2026
        // Save Current writes the DrawingBoard hosted by the active top-level window.
        // A torn-off ComponentEditor lives on that board, not on the primary board.
        //-----
        AL_UI::DrawingBoard* DrawingBoardOfActiveWindow(AL_UI::DrawingBoard* primaryBoard)
        {
            QWidget* activeWindow = QApplication::activeWindow();
            if (activeWindow != nullptr)
            {
                AL_UI::DrawingBoard* board = activeWindow->findChild<AL_UI::DrawingBoard*>();
                if (board != nullptr && board->window() == activeWindow)
                {
                    return board;
                }
            }

            return primaryBoard;
        }

        //-----
        // Function: AllOpenDrawingBoards()
        // Date: 14.10.2026
        // Save All visits every top-level window that hosts a DrawingBoard, including tear-off hosts.
        //-----
        QList<AL_UI::DrawingBoard*> AllOpenDrawingBoards(AL_UI::DrawingBoard* primaryBoard)
        {
            QList<AL_UI::DrawingBoard*> boards;
            const QWidgetList topLevelWidgets = QApplication::topLevelWidgets();
            for (QWidget* widget : topLevelWidgets)
            {
                if (widget == nullptr)
                {
                    continue;
                }

                AL_UI::DrawingBoard* board = widget->findChild<AL_UI::DrawingBoard*>();
                if (board == nullptr || board->window() != widget || boards.contains(board))
                {
                    continue;
                }

                boards.append(board);
            }

            if (primaryBoard != nullptr && !boards.contains(primaryBoard))
            {
                boards.append(primaryBoard);
            }

            return boards;
        }

        namespace Local
        {
        //-----
        // Function: Local::OpenDesignWidget()
        // Date: 10.12.2026
        // Finds the open design tab whose diagram holds this design object.
        //-----
        AL_UI::DesignWidget* OpenDesignWidget(
            AL_UI::DrawingBoard* primaryBoard,
            QSharedPointer<AL_IPXACTModels::Design> const& design)
        {
            if (design.isNull())
            {
                return nullptr;
            }

            for (AL_UI::DrawingBoard* board : AllOpenDrawingBoards(primaryBoard))
            {
                if (board == nullptr)
                {
                    continue;
                }

                for (int index = 0; index < board->count(); ++index)
                {
                    auto* designWidget = dynamic_cast<AL_UI::DesignWidget*>(board->widget(index));
                    if (designWidget == nullptr || designWidget->getDiagram() == nullptr)
                    {
                        continue;
                    }

                    if (designWidget->getDiagram()->getDesign() == design)
                    {
                        return designWidget;
                    }
                }
            }

            return nullptr;
        }

        //-----
        // Function: Local::DocumentOf()
        // Date: 14.12.2026
        // Read a document from the design cache, then the project library.
        //-----
        QSharedPointer<AL_IPXACTModels::Document const> DocumentOf(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& libraryHandler,
            VLNV const& vlnv)
        {
            if (!vlnv.isValid())
            {
                return QSharedPointer<AL_IPXACTModels::Document const>();
            }

            if (!designHandler.isNull() && designHandler->containsInDesignCache(vlnv))
            {
                return designHandler->getModelReadOnly(vlnv);
            }

            if (!libraryHandler.isNull() && libraryHandler->contains(vlnv))
            {
                return libraryHandler->getModelReadOnly(vlnv);
            }

            return QSharedPointer<AL_IPXACTModels::Document const>();
        }

        //-----
        // Function: Local::ViewDesignVlnv()
        // Date: 14.12.2026
        // Design VLNV of the selected view. A design configuration follows getDesignRef().
        //-----
        VLNV ViewDesignVlnv(
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& libraryHandler,
            VLNV const& componentVlnv,
            QString const& viewName)
        {
            QSharedPointer<AL_IPXACTModels::Component const> const component =
                DocumentOf(designHandler, libraryHandler, componentVlnv)
                    .dynamicCast<AL_IPXACTModels::Component const>();
            if (component.isNull())
            {
                return VLNV();
            }

            VLNV const hierRef = component->getHierRef(viewName);
            QSharedPointer<AL_IPXACTModels::Document const> const document =
                DocumentOf(designHandler, libraryHandler, hierRef);
            QSharedPointer<AL_IPXACTModels::DesignConfiguration const> const configuration =
                document.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
            if (!configuration.isNull())
            {
                return configuration->getDesignRef();
            }

            if (document.dynamicCast<AL_IPXACTModels::Design const>().isNull())
            {
                return VLNV();
            }

            return hierRef;
        }

        //-----
        // Function: Local::OpenDesignWidgetByVlnv()
        // Date: 14.12.2026
        // Finds the open design tab whose diagram design has this VLNV.
        //-----
        AL_UI::DesignWidget* OpenDesignWidgetByVlnv(
            AL_UI::DrawingBoard* primaryBoard,
            VLNV const& vlnv)
        {
            if (!vlnv.isValid())
            {
                return nullptr;
            }

            for (AL_UI::DrawingBoard* board : AllOpenDrawingBoards(primaryBoard))
            {
                if (board == nullptr)
                {
                    continue;
                }

                for (int index = 0; index < board->count(); ++index)
                {
                    auto* designWidget = dynamic_cast<AL_UI::DesignWidget*>(board->widget(index));
                    if (designWidget == nullptr || designWidget->getDiagram() == nullptr)
                    {
                        continue;
                    }

                    QSharedPointer<AL_IPXACTModels::Design> const openDesign =
                        designWidget->getDiagram()->getDesign();
                    if (!openDesign.isNull() && openDesign->getVlnv() == vlnv)
                    {
                        return designWidget;
                    }
                }
            }

            return nullptr;
        }

        //-----
        // Function: Local::ProjectBrowseStartDir()
        // Date: 22.12.2026
        // Return an existing Open/Remove Project start folder. Create AMagic/project
        // when missing so the native dialog does not fall back to the ClickOnce cwd.
        //-----
        QString ProjectBrowseStartDir()
        {
            QString const location = AwmProperties::Inst()->getDir_AMagic_project();
            if (!location.isEmpty() && QDir(location).exists())
            {
                return location;
            }

            if (!location.isEmpty())
            {
                QDir().mkpath(location);
            }
            if (!location.isEmpty() && QDir(location).exists())
            {
                return location;
            }

            QString const dataRoot = AwmConst::Inst()->GetAwmDataRootPath();
            if (!dataRoot.isEmpty() && QDir(dataRoot).exists())
            {
                return dataRoot;
            }

            QString const documentsPath =
                QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
            if (!documentsPath.isEmpty() && QDir(documentsPath).exists())
            {
                return documentsPath;
            }

            return QDir::homePath();
        }
        }
    }

    Window::Window(QMainWindow* pMainWindow,
        AL_UI::DrawingBoard* designTab,
        QSharedPointer<AL_Interface::ModelGlobalLibrary> modelGlobalLibrary,
        QSharedPointer<AL_Interface::ModelProject> modelProject
        )
        : _pMainWindow(pMainWindow)
        , _ActiveDesignTab(designTab)
        ,_ModelGlobalLibrary(modelGlobalLibrary)
        ,_ModelProject(modelProject)
    {
        QStringList args = QApplication::arguments();
        if (args.size() > 1) {
            _VersionStr = args[1];
        }
        else {

#if (AWM_OS==AWM_OS_WIN)
            _VersionStr = "for Windows Asicland";
#elif (AWM_PLATFORM==AWM_PLATFORM_CENTOS7)
            _VersionStr = "for CentOS7 Asicland";
#elif (AWM_PLATFORM==AWM_PLATFORM_ROCKY8)
            _VersionStr = "for Rocky8 Asicland";
#elif (AWM_PLATFORM==AWM_PLATFORM_UBUNTU22)
            _VersionStr = "for Ubuntu22 Asicland";
#else
#error "Select Platform" 
#endif
        }
        
        //Global Library
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogGlobalLibraryNewIO, this, &Window::slotWindowDialogGlobalLibraryNewBus);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogGlobalLibraryNewIP, this, &Window::slotWindowDialogGlobalLibraryNewIP);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogGlobalLibrarySetting, this, &Window::slotWindowDialogGlobalLibrarySetting);
        
        //Project
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectNewIO, this, &Window::slotWindowDialogProjectNewIO);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectNewIP, this, &Window::slotWindowDialogProjectNewIP);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectNewDesign, this, &Window::slotWindowDialogProjectNewDesign);
        // Added: 27.10.2026 — Project > New > Design Wrapper.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectNewDesignWrapper, this, &Window::slotWindowDialogProjectNewDesignWrapper);
        // Added: 18.10.2026 — Project > New > BusAbsDef.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectNewBusAbsDef, this, &Window::slotWindowDialogProjectNewBusAbsDef);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectRemove, this, &Window::slotWindowDialogProjectRemove);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectOpen, this, &Window::slotWindowDialogProjectOpen);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectClose, this, &Window::slotWindowDialogProjectClose);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectImport, this, &Window::slotWindowDialogProjectImport);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectExport, this, &Window::slotWindowDialogProjectExport);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectSetting, this, &Window::slotWindowDialogProjectSetting);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectFpga, this, &Window::slotWindowDialogProjectFpga);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogProjectSynthesis, this, &Window::slotWindowDialogProjectSynthesis);
        // Changed: 16.11.2026 — TestCase Select cards are hosted here, not on MainWindow.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSimulationTestCaseBuildSelect, this, &Window::slotWindowDialogCompileTestCaseSelect);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSimulationTestCaseRegressionSelect, this, &Window::slotWindowDialogSimulationTestCaseRegressionSelect);
        // Added: 17.11.2026 — Select Design View runs before system_rtl.f and Make TestBench.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSimulationMakeTestBenchSelectVlnvAndView, this, &Window::slotWindowDialogSimulationMakeTestBenchSelectVlnvAndView);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSimulationMakeTestBenchOption, this, &Window::slotWindowDialogSimulationMakeTestBenchOption);
        // Added: 10.12.2026 — Port maps sdc button opens the SDC card.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSdcPortMap, this, &Window::slotWindowDialogSdcPortMap);
        // Added: 10.12.2026 — Synthesis / SDC / Generate TOP SDC.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSdcGenerateTop, this, &Window::slotWindowDialogSdcGenerateTop);
        // Added: 15.12.2026 — Chip Select Design View before synthesis make targets.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeSyn, this, &Window::slotWindowDialogSynthesisMakeSyn);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisGenerateVerilogList, this, &Window::slotWindowDialogSynthesisGenerateVerilogList);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeAll, this, &Window::slotWindowDialogSynthesisMakeAll);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeVcSdc, this, &Window::slotWindowDialogSynthesisMakeVcSdc);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeSta, this, &Window::slotWindowDialogSynthesisMakeSta);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeVcStatic, this, &Window::slotWindowDialogSynthesisMakeVcStatic);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeSdcPrep, this, &Window::slotWindowDialogSynthesisMakeSdcPrep);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeSdcAudit, this, &Window::slotWindowDialogSynthesisMakeSdcAudit);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeSdcLift, this, &Window::slotWindowDialogSynthesisMakeSdcLift);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSynthesisMakeSdcAll, this, &Window::slotWindowDialogSynthesisMakeSdcAll);
        // Added: 20.11.2026 — Delete TestBench opens the select card.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSimulationDeleteTestBench, this, &Window::slotWindowDialogSimulationDeleteTestBench);
        
        //System
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSystemPreference, this, &Window::slotWindowDialogSystemPreference);
        // Changed: 05.10.2026 — settings file_types -gui opens the File Types dialog.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSettingsFileTypes, this, &Window::slotWindowDialogSettingsFileTypes);
        // Added: 05.10.2026 — settings all -gui opens the full Settings dialog.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSettingsAll, this, &Window::slotWindowDialogSettingsAll);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogSystemHelp, this, &Window::slotWindowDialogSystemHelp);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogHelpAbout, this, &Window::slotWindowDialogHelpAbout);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowDialogHelpUserManual, this, &Window::slotWindowDialogHelpUserManual);
        // Added: 09.09.2026 — Menu/ToolBar Manual Reload closes tabs via Window before App reload.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowFileManualReload, this, &Window::slotWindowFileManualReload);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowFileSaveCurrent, this, &Window::slotWindowFileSaveCurrentDesign);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowFileSaveAll, this, &Window::slotWindowFileSaveAll);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowFileSaveAs, this, &Window::slotWindowFileSaveAs);
                
        connect(AwmProperties::Inst(), &AwmProperties::signalAwmPropProjectDefaultChanged, this, &Window::slotAwmPropCurrentProjectChanged);


        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsMessageBoxPopUpInfo, this, &Window::slotWindowsMessageBoxPopUpInfo);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsMessageBoxPopUpError, this, &Window::slotWindowsMessageBoxPopUpError);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsMessageBoxPopUpWarning, this, &Window::slotWindowsMessageBoxPopUpWarning);

        // Added: 12.10.2026 — Project Open Component SSOT (HW Design, trees, onEditItem, Port Map).
        // Changed: 12.10.2026 — Signals live on AwmSignal, not AwmSignal2.
        connect(AwmSignal::GetInst(), &AwmSignal::signalOpenComponent_ProjectDesign, this, &Window::slotOpenComponent_ProjectDesign);
        connect(AwmSignal::GetInst(), &AwmSignal::signalOpenComponent_ProjectLibrary, this, &Window::slotOpenComponent_ProjectLibrary);
        // Added: 12.10.2026 — Global Open Component and Port Map navigation live on Window.
        connect(AwmSignal::GetInst(), &AwmSignal::signalOpenComponent_GlobalLibrary, this, &Window::slotOpenComponent_GlobalLibrary);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalGlobalLibraryRequestNavigateComponentBusInterfacePortMap,
            this, &Window::slotGlobalLibraryRequestNavigateComponentBusInterfacePortMap);

        //TextEditor
        connect(AwmSignal::GetInst(), &AwmSignal::signalOpenTextEditor, this, &Window::slotOpenTextEditor);
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowTextEditorGotoLine, this, &Window::slotTextEditorGotoLine);

        // Changed: 04.09.2026 — Hide the MainWindow Busy card when Library+Design reload finishes.
        connect(AwmSignal2::GetInst(), &AwmSignal2::signalProjectManualReloadDone, this, []() {
            emit AwmSignal2::GetInst()->signalWindowBusyDialogHide();
        });

        // Changed: 27.08.2026 — Apply Version/Project title once at Window setup (MetroTitleBar follows windowTitleChanged).
        if (_pMainWindow)
        {
            _pMainWindow->setWindowTitle(GetWindowTitleString());
        }
    }

    AL_UI::DrawingBoard* Window::ActiveDesignTab()
    {
        Q_ASSERT(_ActiveDesignTab != nullptr);
        return _ActiveDesignTab;
    }

    void Window::SetActiveDesignTab(AL_UI::DrawingBoard* designTab)
    {
        _ActiveDesignTab = designTab;
    }

    QString Window::GetWindowTitleString()
    {
        QString projectLocation = AwmProperties::Inst()->Project_Default()->Dir();
        if (projectLocation.length() == 0) {
            projectLocation = "Project is not selected";
        }
        //this->GetMainWindow()->setWindowTitle("AWorld Magic " + _VersionStr + "    Project=[" + projectLocation + "]");
        return QString("AWorld Magic \u2122 ") + _VersionStr + "    Project=[" + projectLocation + "]";
    }

    void Window::slotWindowDialogGlobalLibraryNewBus()
    {
        // Changed: 25.08.2026 — Explicit Global target (default unchanged).
        AL_UI2::NewIODialog dialog(ELibraryTarget::Global);
        
        /*connect(&dialog,
            SIGNAL(createBus(VLNV const&)),
            _ModelGlobalLibrary.get(),
            SLOT(slotNewBus(VLNV const&)),
            Qt::UniqueConnection);
        */
        dialog.exec();

        /*disconnect(&dialog,
            SIGNAL(createBus(VLNV const&)),
            _ModelGlobalLibrary.get(),
            SLOT(slotNewBus(VLNV const&)));*/

    }

    void Window::slotWindowDialogGlobalLibraryNewIP()
    {
        // Changed: 31.08.2026 — MetroNewIPDialog with Global suggestion DB and create path.
        // Changed: 25.08.2026 — Explicit Global target (default unchanged).
        AL_UI2::MetroNewIPDialog::Exec(_pMainWindow, ELibraryTarget::Global);
    }

    void Window::slotWindowDialogGlobalLibrarySetting()
    {
        QSettings settings;
        AL_UI::LibrarySettingsDialog dialog(settings, _pMainWindow);
        dialog.exec();
    }

    void Window::slotWindowDialogProjectSetting()
    {
        AL_UI2::ProjectSettingsDialog dialog(_pMainWindow);
        dialog.exec();
    }

    void Window::slotWindowDialogProjectNewProject()
    {
        //AL_UI::NewProjectDialog dialog;
        //dialog.exec();
    }

    void Window::slotWindowDialogProjectNewIO()
    {
        // Changed: 25.08.2026 — Open NewIODialog targeting Project Library; require open project.
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("New I/O"),
                QStringLiteral("No project is open."));
            return;
        }

        AL_UI2::NewIODialog dialog(ELibraryTarget::Project);
        dialog.exec();
    }

    void Window::slotWindowDialogProjectNewIP()
    {
        // Changed: 31.08.2026 — Exec(_pMainWindow, ELibraryTarget::Project) for suggestion DB.
        // Changed: 31.08.2026 — MetroNewIPDialog via MetroWidgetDialog (no DIM).
        // Changed: 25.08.2026 — Open NewIPDialog targeting Project Library; require open project.
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("New IP"),
                QStringLiteral("No project is open."));
            return;
        }

        AL_UI2::MetroNewIPDialog::Exec(_pMainWindow, ELibraryTarget::Project);
    }

    //-----
    // Function: Window::slotWindowDialogProjectNewBusAbsDef()
    // Date: 18.10.2026
    // Require an open project, then show MetroNewBusAbsDefDialog.
    //-----
    void Window::slotWindowDialogProjectNewBusAbsDef()
    {
        if (AwmProperties::Inst()->Project_Default()->Dir().isEmpty())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("New BusAbsDef"),
                QStringLiteral("No project is open."));
            return;
        }

        AL_UI2::MetroNewBusAbsDefDialog::Exec(_pMainWindow);
    }

    void Window::slotWindowDialogProjectNewDesign(VLNV vlnv)
    {
        // Changed: 17.09.2026 — MetroNewDesignDialog via MetroWidgetDialog (New IP style).
        AL_UI2::MetroNewDesignDialog::Exec(_pMainWindow, vlnv);
    }

    //-----
    // Function: Window::slotWindowDialogProjectNewDesignWrapper()
    // Changed: 27.10.2026 — Forward sourceComponentVlnv so a context-menu VLNV
    // prefills and locks the Project Library column.
    // Date: 27.10.2026
    // Open the Design Wrapper card. Project-open is checked on Create.
    //-----
    void Window::slotWindowDialogProjectNewDesignWrapper(VLNV const& sourceComponentVlnv)
    {
        AL_UI2::MetroNewDesignWrapperDialog::Exec(_pMainWindow, sourceComponentVlnv);
    }

    //-----
    // Function: Window::slotWindowDialogCompileTestCaseSelect()
    // Date: 16.11.2026
    // Metro card returns checked names. Emit the build signal here.
    // Moved from MainWindow so the dialog lives with the other window cards.
    //-----
    void Window::slotWindowDialogCompileTestCaseSelect(const VLNV& vlnv)
    {
        QAbstractItemModel const* model = nullptr;
        if (_ModelProject)
        {
            model = _ModelProject->GetSimulatonTestCaseModel().get();
        }

        QStringList names;
        if (!AL_UI2::MetroTestCaseSelectDialog::Exec(_pMainWindow, model, &names))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseBuild(names, vlnv);
    }

    //-----
    // Function: Window::slotWindowDialogSimulationTestCaseRegressionSelect()
    // Changed: 19.11.2026 — Open MetroSimRegressionSelectDialog. The selected
    // test-bench name is passed with the checked test-case names.
    // Date: 16.11.2026
    // Metro card returns checked names. Emit the regression signal here.
    // Moved from MainWindow so the dialog lives with the other window cards.
    //-----
    void Window::slotWindowDialogSimulationTestCaseRegressionSelect(const VLNV& vlnv)
    {
        QStringList testBenchNames;
        QAbstractItemModel const* model = nullptr;
        // Keep the model alive while the card snapshots its rows. Added: 19.11.2026
        QSharedPointer<QAbstractItemModel> testCaseModel;
        if (_ModelProject)
        {
            testBenchNames = AL_Behavior::Client::Utils::TestBench::ListEx1(
                _ModelProject->GetSimConfigTestBench(),
                _ModelProject->GetSimConfigToolServer());
            testCaseModel = _ModelProject->GetSimulatonTestCaseModel();
            model = testCaseModel.get();
        }

        QString selectedTestBench;
        QStringList names;
        if (!AL_UI2::MetroSimRegressionSelectDialog::Exec(
                _pMainWindow,
                testBenchNames,
                model,
                &selectedTestBench,
                &names))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseRegression(
            names,
            selectedTestBench,
            vlnv);
    }

    //-----
    // Function: Window::slotWindowDialogSimulationMakeTestBenchSelectVlnvAndView()
    // Date: 17.11.2026
    // Select Design View runs before system_rtl.f and Make TestBench.
    // Cancel emits neither signal, so make_tb does not start.
    //-----
    void Window::slotWindowDialogSimulationMakeTestBenchSelectVlnvAndView(bool isOnlyGenSystemF)
    {
        // Select Design View result. Cleared when the card is canceled. Added: 17.11.2026
        VLNV selectedVlnv;
        QString selectedView;
        // Generate Verilog checkbox. Cancel leaves this false. Added: 08.12.2026
        bool generateVerilog = false;
        if (!AL_UI2::SelectDesignViewSystem(_pMainWindow, &selectedVlnv, &selectedView, &generateVerilog))
        {
            return;
        }

        // Changed: 18.11.2026 — Pass the project system_rtl.f path into the generate signal.
        
        if (!isOnlyGenSystemF)
        {
            emit AwmSignal2::GetInst()->signalProjectDesignSimulationMakeTestBench(
                selectedVlnv,
                selectedView,
                generateVerilog, 
                QDateTime::currentDateTime()
                );
        }
        else
        {
            emit AwmSignal2::GetInst()->signalProjectDesignSimulationGenerateVerilogList(
                selectedVlnv,
                selectedView,
                generateVerilog,
                AwmProperties::Inst()->Project_Default_awm()->simulation_testbench__system_rtl_f(),
                nullptr);
        }
    }

    //-----
    // Function: Window::slotWindowDialogSimulationMakeTestBenchOption()
    // Changed: 22.12.2026 — GitHub Release does not open the FileSync option card.
    // Date: 20.11.2026
    // Opens the Make TestBench option card. OK stores the four file-sync flags.
    //-----
    void Window::slotWindowDialogSimulationMakeTestBenchOption()
    {
    }

    //-----
    // Function: Window::slotWindowDialogSdcPortMap()
    // Changed: 14.12.2026 — Read and write awm:sdc on the TOP design. Mark that tab when it is open.
    // Changed: 10.12.2026 — Use the diagram design from the click. Do not call FindDesign.
    // Changed: 10.12.2026 — Load the stored facade before the card. The same instance is not saved.
    // Changed: 10.12.2026 — Apply the Facade to the open design and mark that tab modified.
    // Changed: 10.12.2026 — After OK, ALOGD the Facade through DebugPrint.
    // Changed: 10.12.2026 — Keep the Facade returned by the SDC card. Cancel yields null.
    // Date: 10.12.2026
    // Opens the SDC port-map card. OK logs enabled fields inside the dialog.
    //-----
    void Window::slotWindowDialogSdcPortMap(
        AL_IPXACTModels::ComponentInstance* componentInstance,
        QString const& logicalPort,
        QString const& physicalPort,
        QSharedPointer<AL_IPXACTModels::Design> const& design)
    {
        // Changed: 10.12.2026 — A click with no diagram design does not open the card.
        if (design.isNull())
        {
            ALOGD(QStringLiteral("SDC design was not found."));
            return;
        }

        Q_ASSERT(!_ModelProject.isNull());

        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler = _ModelProject->GetProjectDesignHandler();
        
        Q_ASSERT(!designHandler.isNull());

        QSharedPointer<AL_Behavior::IPXActModels::Sdc> const sdcBehavior = AL_Behavior::IPXActModels::Factory::CreateSdc(designHandler);
        Q_ASSERT(!sdcBehavior.isNull());

        // Changed: 14.12.2026 — Keep the clicked design for the root path. Copy the open TOP awm:sdc before reading.
        QSharedPointer<AL_IPXACTModels::Design> const topDesign = sdcBehavior->FindSdcDesign(design);
        AL_UI::DesignWidget* topWidget = nullptr;
        QSharedPointer<AL_IPXACTModels::Design> liveTop;
        if (!topDesign.isNull())
        {
            topWidget = Local::OpenDesignWidgetByVlnv(_ActiveDesignTab, topDesign->getVlnv());
            if (topWidget != nullptr && topWidget->getDiagram() != nullptr)
            {
                liveTop = topWidget->getDiagram()->getDesign();
            }
        }

        if (!liveTop.isNull() && !topDesign.isNull() && liveTop.data() != topDesign.data())
        {
            sdcBehavior->CopySdc(liveTop, topDesign);
        }

        QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const current =
            sdcBehavior->ReadPortMap(design, componentInstance, logicalPort, physicalPort);

        // Changed: 11.12.2026 — The card shows FacadeOnePhysicalPin. Cancel is null. An unchanged OK returns current.
        // Changed: 10.12.2026 — The card shows current. Cancel is null. An unchanged OK returns current.
        QSharedPointer<AL_Sim::SDC::Property_in_DesignXml::FacadeOnePhysicalPin> const sdcProperty =
            AL_UI2::MetroSdcPortMapDialog::Exec(
                _pMainWindow, componentInstance, logicalPort, physicalPort, current);
        if (sdcProperty.isNull() || sdcProperty == current)
        {
            return;
        }

        // Changed: 10.12.2026 — Print the Facade. Each stored row prints itself.
        sdcProperty->DebugPrint();

        // Changed: 14.12.2026 — Write awm:sdc on the TOP design. Mark the TOP tab when it is open.
        AL_UI::DesignWidget* designWidget = Local::OpenDesignWidget(_ActiveDesignTab, design);
        if (designWidget == nullptr)
        {
            ALOGD(QStringLiteral("SDC design tab is not open."));
            return;
        }

        if (sdcBehavior->ApplyPortMap(design, componentInstance, sdcProperty))
        {
            // Changed: 14.12.2026 — Keep the open TOP design in step with the stored awm:sdc.
            if (!liveTop.isNull() && !topDesign.isNull() && liveTop.data() != topDesign.data())
            {
                sdcBehavior->CopySdc(topDesign, liveTop);
            }

            if (topWidget != nullptr)
            {
                topWidget->slotSetModified(true);
            }
            else
            {
                designWidget->slotSetModified(true);
            }
        }
    }

    //-----
    // Function: Window::slotWindowDialogSdcGenerateTop()
    // Changed: 14.12.2026 — Copy the open TOP design awm:sdc onto the cache design before writing [name].sdc.
    // Date: 10.12.2026
    // Chip design-view card, then write [name].sdc. Cancel writes nothing.
    //-----
    void Window::slotWindowDialogSdcGenerateTop()
    {
        VLNV selectedVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::Exec(_pMainWindow, &selectedVlnv, &selectedView))
        {
            return;
        }

        if (_ModelProject.isNull())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Generate TOP SDC"),
                QStringLiteral("No project is open."));
            return;
        }

        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler =
            _ModelProject->GetProjectDesignHandler();
        if (designHandler.isNull())
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Generate TOP SDC"),
                QStringLiteral("Project design handler is not available."));
            return;
        }

        QSharedPointer<AL_Behavior::IPXActModels::Sdc> const sdcBehavior =
            AL_Behavior::IPXActModels::Factory::CreateSdc(designHandler);
        // Changed: 14.12.2026 — Use the open TOP diagram awm:sdc when that tab is a different object from the cache.
        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const libraryHandler =
            _ModelProject->GetProjectLibraryHandler();
        VLNV const designVlnv = Local::ViewDesignVlnv(
            designHandler, libraryHandler, selectedVlnv, selectedView);
        if (designVlnv.isValid() && designHandler->containsInDesignCache(designVlnv))
        {
            QSharedPointer<AL_IPXACTModels::Design> const cachedDesign =
                designHandler->getModelReadOnly(designVlnv)
                    .dynamicCast<AL_IPXACTModels::Design const>()
                    .constCast<AL_IPXACTModels::Design>();
            AL_UI::DesignWidget* const topWidget =
                Local::OpenDesignWidgetByVlnv(_ActiveDesignTab, designVlnv);
            QSharedPointer<AL_IPXACTModels::Design> liveTop;
            if (topWidget != nullptr && topWidget->getDiagram() != nullptr)
            {
                liveTop = topWidget->getDiagram()->getDesign();
            }

            if (!liveTop.isNull() && !cachedDesign.isNull() && liveTop.data() != cachedDesign.data())
            {
                sdcBehavior->CopySdc(liveTop, cachedDesign);
            }
        }

        QString errorMessage;
        if (!sdcBehavior->GenerateTopSdc(
                _ModelProject->GetProjectLibraryHandler(),
                selectedVlnv,
                selectedView,
                &errorMessage))
        {
            emit AwmSignal2::GetInst()->signalWindowsMessageBoxPopUpError(
                QStringLiteral("Generate TOP SDC"),
                errorMessage.isEmpty()
                    ? QStringLiteral("Could not write the SDC file.")
                    : errorMessage);
        }
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeSyn()
    // Date: 15.12.2026
    // Select Design View for Synthesis, then emit make syn.
    //-----
    void Window::slotWindowDialogSynthesisMakeSyn()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSynthesis(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeSyn(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisGenerateVerilogList()
    // Date: 15.12.2026
    // Select Design View for Synthesis, then emit Generate Verilog List.
    //-----
    void Window::slotWindowDialogSynthesisGenerateVerilogList()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSynthesis(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisGenerateVerilogList(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeAll()
    // Date: 15.12.2026
    // Select Design View for Synthesis, then emit make all.
    //-----
    void Window::slotWindowDialogSynthesisMakeAll()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSynthesis(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeAll(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeVcSdc()
    // Date: 15.12.2026
    // Select Design View for Synthesis, then emit make vc_sdc.
    //-----
    void Window::slotWindowDialogSynthesisMakeVcSdc()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSynthesis(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeVcSdc(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeSta()
    // Date: 15.12.2026
    // Select Design View for Synthesis, then emit make sta.
    //-----
    void Window::slotWindowDialogSynthesisMakeSta()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSynthesis(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeSta(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeVcStatic()
    // Date: 15.12.2026
    // Select Design View for Synthesis, then emit make vc_static.
    //-----
    void Window::slotWindowDialogSynthesisMakeVcStatic()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSynthesis(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeVcStatic(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeSdcPrep()
    // Date: 15.12.2026
    // Select Design View for SDC, then emit make sdc_prep.
    //-----
    void Window::slotWindowDialogSynthesisMakeSdcPrep()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSdc(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeSdcPrep(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeSdcAudit()
    // Date: 15.12.2026
    // Select Design View for SDC, then emit make sdc_audit.
    //-----
    void Window::slotWindowDialogSynthesisMakeSdcAudit()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSdc(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeSdcAudit(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeSdcLift()
    // Date: 15.12.2026
    // Select Design View for SDC, then emit make sdc_lift.
    //-----
    void Window::slotWindowDialogSynthesisMakeSdcLift()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSdc(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeSdcLift(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSynthesisMakeSdcAll()
    // Date: 15.12.2026
    // Select Design View for SDC, then emit make sdc_all.
    //-----
    void Window::slotWindowDialogSynthesisMakeSdcAll()
    {
        VLNV chipVlnv;
        QString selectedView;
        if (!AL_UI2::MetroGenerateTopSdcDialog::ExecForSdc(_pMainWindow, &chipVlnv, &selectedView))
        {
            return;
        }
        emit AwmSignal2::GetInst()->signalProjectDesignSynthesisMakeSdcAll(chipVlnv, selectedView);
    }

    //-----
    // Function: Window::slotWindowDialogSimulationDeleteTestBench()
    // Date: 20.11.2026
    // Opens the select card. OK emits the checked names for deletion.
    // Cancel emits nothing.
    //-----
    void Window::slotWindowDialogSimulationDeleteTestBench()
    {
        QStringList names;
        if (_ModelProject)
        {
            names = AL_Behavior::Client::Utils::TestBench::ListEx1(
                _ModelProject->GetSimConfigTestBench(),
                _ModelProject->GetSimConfigToolServer());
        }

        // Checked remote test-bench names. Cleared when the card is canceled. Added: 20.11.2026
        QStringList selectedNames;
        if (!AL_UI2::MetroSelectTestBenchDialog::Exec(
                _pMainWindow,
                names,
                &selectedNames,
                QStringLiteral("Select Delete TestBench")))
        {
            return;
        }

        emit AwmSignal2::GetInst()->signalProjectDesignSimulationDeleteTestBench(selectedNames);
    }

    void Window::slotWindowDialogProjectRemove()
    {
        // Changed: 22.12.2026 — Use an existing start folder so a missing AMagic/project
        // does not open the ClickOnce current directory.
        QString location = Local::ProjectBrowseStartDir();
        QFileDialog browseDialog(_pMainWindow, tr("Select proejct folder to remove"), location);
        browseDialog.setFileMode(QFileDialog::Directory);
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(browseDialog);
        if (browseDialog.exec() == QDialog::Accepted)
        {
            QStringList selectedFiles = browseDialog.selectedFiles();

            if (!selectedFiles.isEmpty())
            {
                QString selectedProejctFolder = selectedFiles.first();
                emit AwmSignal2::GetInst()->signalProjectRemove(selectedProejctFolder);
            }
        }
    }

    void Window::slotWindowDialogProjectOpen()
    {
        // Changed: 22.12.2026 — Use an existing start folder so a missing AMagic/project
        // does not open the ClickOnce current directory.
        QString location = Local::ProjectBrowseStartDir();
        QFileDialog browseDialog(_pMainWindow, tr("Select proejct folder to open"), location);
        browseDialog.setFileMode(QFileDialog::Directory);
        // Changed: 13.09.2026 — Windows native file dialog; Linux Qt dialog with nav icons.
        AL_UI::AwmFileDialog::ApplyPlatformPolicy(browseDialog);
        if (browseDialog.exec() == QDialog::Accepted)
        {
            QStringList selectedFiles = browseDialog.selectedFiles();

            if (!selectedFiles.isEmpty())
            {
                // Changed: 09.09.2026 — Close open documents before switching project.
                if (!TryCloseAllOpenDocuments(_pMainWindow))
                {
                    return;
                }

                QString selectedProejctFolder = selectedFiles.first();
                AwmProperties::Inst()->setDir_Project_Default(selectedProejctFolder);

                // Changed: 04.09.2026 — MainWindow hosts Busy via AwmSignal2 Show/Hide.
                emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
                    QStringLiteral("Open Project"),
                    QStringLiteral("Loading project..."));

                emit AwmSignal2::GetInst()->signalProjectManualReloadRun();
            }
        }
    }

    void Window::slotWindowDialogProjectClose()
    {
        // Changed: 09.09.2026 — Close open documents before clearing the default project.
        if (!TryCloseAllOpenDocuments(_pMainWindow))
        {
            return;
        }

        AwmProperties::Inst()->clearDir_Project_Default();
        emit AwmSignal2::GetInst()->signalProjectManualReloadRun();
    }

    void Window::slotWindowDialogProjectImport()
    {
        // Changed: 14.09.2026 — Keep ProjectImporter alive for Concurrent ZIP unpack.
        // Changed: 15.09.2026 — Do not close tabs before the file dialog; Close-then-Open
        // runs only after a successful unpack via signalImportReadyToOpen.
        AL_KactusAPI::GlobalLibraryHandler* library = _ModelGlobalLibrary->GetGlobalLibraryHandler().get();
        if (_ProjectImporter.isNull())
        {
            _ProjectImporter.reset(new AL_UI::ProjectImporter(library, _pMainWindow, this));
            connect(_ProjectImporter.get(), &AL_UI::ProjectImporter::signalImportReadyToOpen,
                this, &Window::slotProjectImportReadyToOpen);
        }
        if (_ProjectImporter->IsBusy())
        {
            return;
        }

        _ProjectImporter->onImportProject();
    }

    //-----
    // Function: Window::slotProjectImportReadyToOpen()
    // Date: 15.09.2026
    // Close open documents, set project dirs, Busy, then Manual Reload (same as Open).
    //-----
    void Window::slotProjectImportReadyToOpen(QString const& projectPath)
    {
        if (projectPath.isEmpty() || !QDir(projectPath).exists())
        {
            return;
        }
        if (!TryCloseAllOpenDocuments(_pMainWindow))
        {
            return;
        }

        AwmProperties::Inst()->setDir_Project_All(projectPath, projectPath, projectPath);

        emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
            QStringLiteral("Open Project"),
            QStringLiteral("Loading project..."));

        emit AwmSignal2::GetInst()->signalProjectManualReloadRun();
    }

    void Window::slotWindowDialogProjectExport()
    {
        // Changed: 14.09.2026 — Keep ProjectExporter alive for Concurrent ZIP pack.
        AL_KactusAPI::GlobalLibraryHandler* library = _ModelGlobalLibrary->GetGlobalLibraryHandler().get();
        if (_ProjectExporter.isNull())
        {
            _ProjectExporter.reset(new AL_UI::ProjectExporter(library, _pMainWindow, this));
        }
        if (_ProjectExporter->IsBusy())
        {
            return;
        }

        _ProjectExporter->onExportProject();
    }

    //-----
    // Function: Window::slotWindowFileSaveCurrentDesign()
    // Changed: 14.10.2026 — Save the DrawingBoard of the active window so a
    // torn-off ComponentEditor is written. _ActiveDesignTab stays the primary board.
    //-----
    void Window::slotWindowFileSaveCurrentDesign()
    {
        //emit inputMessage("save");
        // Changed: 14.10.2026 — Resolve the board from the active top-level window.
        AL_UI::DrawingBoard* board = DrawingBoardOfActiveWindow(_ActiveDesignTab);
        if (board == nullptr)
        {
            return;
        }

        board->saveCurrentDocument();
    }

    //-----
    // Function: Window::slotWindowFileSaveAll()
    // Changed: 14.10.2026 — Save every open DrawingBoard, including tear-off hosts.
    //-----
    void Window::slotWindowFileSaveAll()
    {
        //emit inputMessage("Save All");
        // Changed: 14.10.2026 — Include torn-off hosts, not only the primary board.
        const QList<AL_UI::DrawingBoard*> boards = AllOpenDrawingBoards(_ActiveDesignTab);
        for (AL_UI::DrawingBoard* board : boards)
        {
            if (board == nullptr)
            {
                continue;
            }

            board->saveAll();
        }
    }

    //-----
    // Function: Window::slotWindowFileSaveAs()
    // Changed: 14.10.2026 — Save As uses the active window's DrawingBoard.
    //-----
    void Window::slotWindowFileSaveAs()
    {
        //emit inputMessage("save As");
        // Changed: 14.10.2026 — Resolve the board from the active top-level window.
        AL_UI::DrawingBoard* board = DrawingBoardOfActiveWindow(_ActiveDesignTab);
        if (board == nullptr)
        {
            return;
        }

        board->saveCurrentDocumentAs();
    }

    void Window::slotAwmPropCurrentProjectChanged(const QString& prjPath)
    {
        _pMainWindow->setWindowTitle(this->GetWindowTitleString());
    }
    
    void Window::slotWindowDialogProjectSynthesis()
    {

    }
    
    void Window::slotWindowDialogProjectFpga()
    {

    }

    void Window::slotWindowDialogSystemPreference()
    {

    }

    //-----
    // Function: Window::slotWindowDialogSettingsFileTypes()
    // Date: 05.10.2026
    // Show the File Types settings page. OK writes QSettings used by Run file.
    //-----
    void Window::slotWindowDialogSettingsFileTypes()
    {
        AL_UI2::FileTypeSettingsDialog dialog(_pMainWindow);
        dialog.exec();
    }

    //-----
    // Function: Window::slotWindowDialogSettingsAll()
    // Changed: 05.10.2026 — Open SettingsDialog here. OK applies settings on the
    // registered DrawingBoard. MainWindow::onOpenSettings is removed.
    // Date: 05.10.2026
    // settings all -gui reuses MainWindow::onOpenSettings (full dialog, apply on OK).
    //-----
    void Window::slotWindowDialogSettingsAll()
    {
        AL_UI2::SettingsDialog dialog(_pMainWindow);
        if (dialog.exec() == QDialog::Accepted && _ActiveDesignTab != nullptr)
        {
            _ActiveDesignTab->applySettings();
        }
    }

    void Window::slotWindowDialogSystemHelp()
    {

    }

    //-----
    // Function: Window::slotWindowDialogHelpUserManual()
    // Date: 22.09.2026
    // Open HTTP user-manual in default browser (Windows only; Linux menu disabled).
    //-----
    void Window::slotWindowDialogHelpUserManual()
    {
#ifndef Q_OS_LINUX
        QDesktopServices::openUrl(QUrl(kUserManualUrl));
#endif
    }

    //-----
    // Function: Window::slotWindowFileManualReload()
    // Date: 09.09.2026
    // Close open documents first; on success show Busy and run App Manual Reload.
    //-----
    void Window::slotWindowFileManualReload()
    {
        // Changed: 09.09.2026 — Abort reload if user cancels dirty-document close prompts.
        if (!TryCloseAllOpenDocuments(_pMainWindow))
        {
            return;
        }

        emit AwmSignal2::GetInst()->signalWindowBusyDialogShow(
            QStringLiteral("Manual Reload"),
            QStringLiteral("Reloading..."));
        emit AwmSignal::GetInst()->signalAppManualReloadRun();
    }

    void Window::slotWindowDialogHelpAbout()
    {
        AL_UI::SplashScreen *splashScreen;
        splashScreen = new AL_UI::SplashScreen(AL_KactusAPI::VersionHelper::createVersionString());

        splashScreen->setAttribute(Qt::WA_DeleteOnClose);  // Primary deletion mechanism

        splashScreen->setWindowFlags(splashScreen->windowFlags() & ~(Qt::WindowStaysOnTopHint | Qt::X11BypassWindowManagerHint));
        splashScreen->move(_pMainWindow->mapToGlobal(_pMainWindow->rect().center() - splashScreen->rect().center()));
        splashScreen->setWindowModality(Qt::ApplicationModal);
        splashScreen->show();
        splashScreen->showMessage("");

        //With Qt::WA_DeleteOnClose:
        //When close() is called(mouse / key press), Qt should delete the object automatically.
        //    This is the standard Qt pattern and should work.
    }
        
    //-----
    // Function: Window::slotWindowsMessageBoxPopUpInfo()
    // Changed: 15.09.2026 — MetroMessageDialog::ShowInfo instead of QMessageBox::information.
    //-----
    void Window::slotWindowsMessageBoxPopUpInfo(const QString& title, const QString& message)
    {
        MetroMessageDialog::ShowInfo(_pMainWindow, title, message);
    }

    //-----
    // Function: Window::slotWindowsMessageBoxPopUpError()
    // Changed: 15.09.2026 — MetroMessageDialog::ShowError instead of QMessageBox::critical.
    //-----
    void Window::slotWindowsMessageBoxPopUpError(const QString& title, const QString& message)
    {
        MetroMessageDialog::ShowError(_pMainWindow, title, message);
    }

    //-----
    // Function: Window::slotWindowsMessageBoxPopUpWarning()
    // Changed: 15.09.2026 — MetroMessageDialog::ShowWarningOk instead of QMessageBox::warning.
    //-----
    void Window::slotWindowsMessageBoxPopUpWarning(const QString& title, const QString& message)
    {
        MetroMessageDialog::ShowWarningOk(_pMainWindow, title, message);
    }

    //-----
    // Function: Window::slotOpenTextEditor()
    // Changed: 05.10.2026 — Set WhatWindowIsThis from the file path before the tab opens.
    //-----
    void Window::slotOpenTextEditor(QString filePath, int lineNo, int columnNo)
    {
        for (int i = 0; i < _ActiveDesignTab->count(); i++)
        {
            AL_UI::TextEditorSyntaxHighlighter* document = dynamic_cast<AL_UI::TextEditorSyntaxHighlighter*>(_ActiveDesignTab->widget(i));

            if (document != nullptr) {
                if (document->getDocumentName() == filePath)
                {
                    _ActiveDesignTab->setCurrentIndex(i);

                    if (lineNo > 0) {
                        document->gotoLineTextDocument(lineNo);
                    }
                    else {
                        document->setFocus(Qt::OtherFocusReason);
                    }

                    return;
                }
            }
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        AL_UI::TextEditorSyntaxHighlighter* textEditor = new AL_UI::TextEditorSyntaxHighlighter(_pMainWindow);
        textEditor->loadFile(filePath, 0, 0);
        // Changed: 05.10.2026 — Kind follows Global Library, project library, then project design.
        textEditor->SetWhatWindowIsThis(TextEditorKindForPath(filePath));
        _ActiveDesignTab->addAndOpenDocument_Console(textEditor);

        QApplication::restoreOverrideCursor();

        if (lineNo > 0) {
            textEditor->gotoLineTextDocument(lineNo);
        }
        else {
            textEditor->setFocus(Qt::OtherFocusReason);
        }
        
    }

    void Window::slotTextEditorGotoLine(int lineNum)
    {
        _ActiveDesignTab->gotoLineCurrentTextDocument(lineNum);
    }

    //-----
    // Function: Window::slotOpenComponent_ProjectDesign()
    // Date: 12.10.2026
    // Opens ComponentEditorByProjectDesign. Existing tab is activated by identifying VLNV.
    // Editor openDesign/openBus/openAbsDef stay on MainWindow slots (string connect).
    //-----
    void Window::slotOpenComponent_ProjectDesign(const VLNV& vlnv)
    {
        if (ActivateTabByIdentifyingVlnv(_ActiveDesignTab, vlnv))
        {
            return;
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> designHandler = _ModelProject->GetProjectDesignHandler();
        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler = _ModelProject->GetProjectLibraryHandler();

        QSharedPointer<AL_IPXACTModels::Component> component;
        if (!designHandler.isNull() && designHandler->contains(vlnv))
        {
            component = designHandler->getModel(vlnv).dynamicCast<AL_IPXACTModels::Component>();
        }

        if (component.isNull() || designHandler.isNull() || libraryHandler.isNull() || _ActiveDesignTab == nullptr)
        {
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectDesign,
                ELogType::Error,
                tr("[ ERROR ] | Open | VLNV %1 was not found in the project design").arg(vlnv.toString()));
            QApplication::restoreOverrideCursor();
            return;
        }

        AL_UI::ComponentEditorByProjectDesign* editor = new AL_UI::ComponentEditorByProjectDesign(
            designHandler.data(), libraryHandler.data(), component, _pMainWindow);

        if (_pMainWindow != nullptr)
        {
            connect(editor, SIGNAL(openDesign(const VLNV&, const QString&)),
                _pMainWindow, SLOT(onOpenDesign_Project(const VLNV&, const QString&)), Qt::UniqueConnection);
            connect(editor, SIGNAL(openBus(const VLNV&)),
                _pMainWindow, SLOT(openBus(const VLNV&)), Qt::UniqueConnection);
            connect(editor, SIGNAL(openAbsDef(const VLNV&)),
                _pMainWindow, SLOT(openAbsDef(const VLNV&)), Qt::UniqueConnection);
        }

        _ActiveDesignTab->addAndOpenDocument(editor);
        QApplication::restoreOverrideCursor();
    }

    //-----
    // Function: Window::slotOpenComponent_ProjectLibrary()
    // Date: 12.10.2026
    // Opens ComponentEditorEx. openDesign stays wired to the historical 2-arg slot name
    // that MainWindow does not implement (same no-op as the previous connect).
    //-----
    void Window::slotOpenComponent_ProjectLibrary(const VLNV& vlnv)
    {
        if (ActivateTabByIdentifyingVlnv(_ActiveDesignTab, vlnv))
        {
            return;
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler = _ModelProject->GetProjectLibraryHandler();

        QSharedPointer<AL_IPXACTModels::Component> component;
        if (!libraryHandler.isNull() && libraryHandler->contains(vlnv))
        {
            component = libraryHandler->getModel(vlnv).dynamicCast<AL_IPXACTModels::Component>();
        }

        if (component.isNull() || libraryHandler.isNull() || _ActiveDesignTab == nullptr)
        {
            emit AwmSignal::GetInst()->signalLogWork(
                EWorkType::Design_ProjectLibaray,
                ELogType::Error,
                tr("[ ERROR ] | Open | VLNV %1 was not found in the project library").arg(vlnv.toString()));
            QApplication::restoreOverrideCursor();
            return;
        }

        AL_UI::ComponentEditorEx* editor = new AL_UI::ComponentEditorEx(
            libraryHandler.data(), component, _pMainWindow);

        if (_pMainWindow != nullptr)
        {
            connect(editor, SIGNAL(openDesign(const VLNV&, const QString&)),
                _pMainWindow, SLOT(onOpenComponent_ProjectLibrary(const VLNV&, const QString&)), Qt::UniqueConnection);
            connect(editor, SIGNAL(openBus(const VLNV&)),
                _pMainWindow, SLOT(openBus(const VLNV&)), Qt::UniqueConnection);
            connect(editor, SIGNAL(openAbsDef(const VLNV&)),
                _pMainWindow, SLOT(openAbsDef(const VLNV&)), Qt::UniqueConnection);
        }

        _ActiveDesignTab->addAndOpenDocument(editor);
        QApplication::restoreOverrideCursor();
    }

    //-----
    // Function: Window::slotOpenComponent_GlobalLibrary()
    // Date: 12.10.2026
    // Moved from MainWindow::openComponent_GlobalLibrary. Missing VLNVs stay silent.
    //-----
    void Window::slotOpenComponent_GlobalLibrary(const VLNV& vlnv)
    {
        if (ActivateTabByIdentifyingVlnv(_ActiveDesignTab, vlnv))
        {
            return;
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler;
        if (!_ModelGlobalLibrary.isNull())
        {
            libraryHandler = _ModelGlobalLibrary->GetGlobalLibraryHandler();
        }

        QSharedPointer<AL_IPXACTModels::Component> component;
        if (!libraryHandler.isNull() && libraryHandler->contains(vlnv))
        {
            component = libraryHandler->getModel(vlnv).dynamicCast<AL_IPXACTModels::Component>();
        }

        if (component.isNull() || libraryHandler.isNull() || _ActiveDesignTab == nullptr)
        {
            QApplication::restoreOverrideCursor();
            return;
        }

        AL_UI::ComponentEditor* editor = new AL_UI::ComponentEditor(
            libraryHandler.data(), component, _pMainWindow);

        if (_pMainWindow != nullptr)
        {
            connect(editor, SIGNAL(openDesign(const VLNV&, const QString&)),
                _pMainWindow, SLOT(openDesign(const VLNV&, const QString&)), Qt::UniqueConnection);
            connect(editor, SIGNAL(openBus(const VLNV&)),
                _pMainWindow, SLOT(openBus(const VLNV&)), Qt::UniqueConnection);
            connect(editor, SIGNAL(openAbsDef(const VLNV&)),
                _pMainWindow, SLOT(openAbsDef(const VLNV&)), Qt::UniqueConnection);
        }

        _ActiveDesignTab->addAndOpenDocument(editor);
        QApplication::restoreOverrideCursor();
    }

    //-----
    // Function: Window::slotGlobalLibraryRequestNavigateComponentBusInterfacePortMap()
    // Date: 12.10.2026
    // Moved from MainWindow. Detached-host and unknown-VLNV scans stay on MainWindow.
    //-----
    void Window::slotGlobalLibraryRequestNavigateComponentBusInterfacePortMap(
        const VLNV& componentVlnv,
        const QString& busInterfaceName,
        const QString& abstractionVlnv,
        const QString& logicalPortName)
    {
        if (!componentVlnv.isValid())
        {
            if (TryNavigateBusInterfacePortMapOnOpenEditors(
                    _pMainWindow, busInterfaceName, abstractionVlnv, logicalPortName)
                && _pMainWindow != nullptr)
            {
                _pMainWindow->raise();
                _pMainWindow->activateWindow();
            }
            return;
        }

        if (ActivateTabByIdentifyingVlnv(_ActiveDesignTab, componentVlnv))
        {
            QWidget* editorTab = _ActiveDesignTab->currentWidget();
            if (AL_UI::NavigateToBusInterfacePortMap(
                    editorTab, busInterfaceName, abstractionVlnv, logicalPortName))
            {
                if (_pMainWindow != nullptr)
                {
                    _pMainWindow->raise();
                    _pMainWindow->activateWindow();
                }
                return;
            }
        }

        if (TryNavigateDetachedHostComponentPortMap(
                _pMainWindow, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName))
        {
            return;
        }

        slotOpenComponent_GlobalLibrary(componentVlnv);

        QTimer::singleShot(0, this, [this, componentVlnv, busInterfaceName, abstractionVlnv, logicalPortName]() {
            if (!ActivateTabByIdentifyingVlnv(_ActiveDesignTab, componentVlnv))
            {
                return;
            }

            QWidget* editorTab = _ActiveDesignTab != nullptr ? _ActiveDesignTab->currentWidget() : nullptr;
            if (AL_UI::NavigateToBusInterfacePortMap(
                    editorTab, busInterfaceName, abstractionVlnv, logicalPortName)
                && _pMainWindow != nullptr)
            {
                _pMainWindow->raise();
                _pMainWindow->activateWindow();
            }
        });
    }

#if 0
    void Window::slotOpenTextEditorC(QString filePath, int lineNo, int columnNo)
    {
        for (int i = 0; i < _DesignTab->count(); i++)
        {
            AL_UI::TextEditorC* document = dynamic_cast<AL_UI::TextEditorC*>(_DesignTab->widget(i));
            if (document != nullptr) {

                if (document->getDocumentName() == filePath)
                {
                    _DesignTab->setCurrentIndex(i);
                    return;
                }
            }
            
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        AL_UI::TextEditorC* textEditor = new AL_UI::TextEditorC(_pMainWindow);
        textEditor->loadFile(filePath, lineNo, columnNo);
        //_DesignTab->addAndOpenDocument_Console(textEditor);
        _DesignTab->addAndOpenDocument(textEditor);
        QApplication::restoreOverrideCursor();
         
    }

    void Window::slotOpenTextEditorV(QString filePath, int lineNo, int columnNo)
    {
        for (int i = 0; i < _DesignTab->count(); i++)
        {
            AL_UI::TextEditorV* document = dynamic_cast<AL_UI::TextEditorV*>(_DesignTab->widget(i));
            if (document != nullptr) {
                if (document->getDocumentName() == filePath)
                {
                    _DesignTab->setCurrentIndex(i);
                    return;
                }
            }
        }

        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        AL_UI::TextEditorV* textEditor = new AL_UI::TextEditorV(_pMainWindow);
        textEditor->loadFile(filePath, lineNo, columnNo);
        //_DesignTab->addAndOpenDocument_Console(textEditor);
        _DesignTab->addAndOpenDocument(textEditor);
        QApplication::restoreOverrideCursor();

    }
#endif

} // end of 'namespace AL_Model'
