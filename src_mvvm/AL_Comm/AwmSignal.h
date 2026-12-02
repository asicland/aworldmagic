#pragma once

#include <AL_Comm/AwmClass.h>


class AL_COMM_EXPORT AwmSignal : public QObject {

	Q_OBJECT

	
public:
	static void CreateInst(QApplication* app);
	static AwmSignal* GetInst();

	// Set when the application is closing; background library scans should exit promptly.
	static bool IsApplicationShuttingDown();
	static void RequestApplicationShutdown();

public:
	AwmSignal(QApplication* app);

public:
	bool eventFilter(QObject* obj, QEvent* event) override;
	
public:
	void RegisterQObject(QObject* pObject);
	void UnRegisterQObject(QObject* pObject);

	/*!
	 * Check exactly one MainToolBar draw-mode button (or none).
	 * Added: 14.09.2026
	 *
	 * Select / Connect / Interface / Draft / OffPage / Label are mutually exclusive.
	 * When drawModeSupported is false, all six are unchecked.
	 *
	 * @param [in] mode Active diagram draw mode.
	 * @param [in] toolBarHostId Toolbar window id (board/view window()).
	 * @param [in] drawModeSupported False to clear all draw-mode checks.
	 */
	void RequestDrawModeToolButtons(EDrawMode mode, quintptr toolBarHostId, bool drawModeSupported);

signals:
	//System
	void signalSystemDispatchTimer();

	////////////////////////////////////////////////////
	//Log
	///////////////////////////////////////////////////

	//Basic
	void signalLogApp(const QString& msg);
	void signalLogAppStringList(const QStringList& stringList);
	void signalLogNotice(const QString& msg);
	void signalLogError(const QString& msg);
	void signalLogUndefined(const QString& msg);

	//Python
	void signalLogPythonStringList(const QStringList& stringList);
	void signalLogPython(const QString& msg);
	
	//Simulator
	void signalLogSimulator(const QString& msg);
	void signalLogSimulatorCompile(const QString& msg);
	void signalLogSimulatorRun(const QString& msg);
	void signalLogSimulatorMakeTestBench(const QString& msg);
	void signalLogSimulatorSyncRemoteProject(const QString& msg);
	void signalLogSimulatorBuildAndRunTestCase(const QString& msg);
		
	//Global Library
	void signalLogWork(EWorkType workType, ELogType logType, const QString& msg);
	void signalLogWorkList(EWorkType workType, ELogType logType, const QStringList& msgs);
	void signalLogWork(const QList<AwmLog>& logs);
	
	////////////////////////////////////////////////////
	//Application
	///////////////////////////////////////////////////
	void signalAppPreInitDone();
	void signalAppPostInitDone();
	void signalAppManualReloadRun();
	void signalAppAboutToQuit();
	
	////////////////////////////////////////////////////
	//FPGA
	////////////////////////////////////////////////////
	void signalFpgaManualReloadRun();
	void signalFpgaManualReloadDone(bool);
		
	////////////////////////////////////////////////////
	//MenuBar
	////////////////////////////////////////////////////
	void signalMenuRequestEnabled(EMainMenu menuId, bool flag, quintptr toolBarHostId);
	void signalMenuRequestChecked(EMainMenu menuId, bool flag, quintptr toolBarHostId);
	// Changed: 04.11.2026 — toolBarHostId is the toolbar QMainWindow. 0 keeps
	// existing callers on the primary board. Draw-mode checks use it so a
	// tear-off toolbar changes only that window's current design.
	void signalMenuActionChecked(EMainMenu menuId, quintptr toolBarHostId = 0);
	void signalMenuActionUnChecked(EMainMenu menuId, quintptr toolBarHostId = 0);
	// Changed: 02.11.2026 — toolBarHostId is the toolbar QMainWindow. 0 is the primary board.
	void signalMenuActionClick(EMainMenu menuId, quintptr toolBarHostId);

	////////////////////////////////////////////////////
	//DesignWidget
	////////////////////////////////////////////////////
	void signalDesignWidgetZoomChanged();
	void signalDesignDiagramModeChanged(EDrawMode oldMode, EDrawMode newMode);

	////////////////////////////////////////////////////
	//DesignDiagram
	////////////////////////////////////////////////////
	void signalDesignDiagramNotifyUserComponentSelected(QObject *diagram, QObject* componentItem);
	void signalDesignDiagramNotifyUserInterfaceSelected(QObject *diagram, QObject* port);
	void signalDesignDiagramNotifyUserConnectionSelected(QObject* diagram, QObject* connection);

	////////////////////////////////////////////////////
	//Help URL
	////////////////////////////////////////////////////
	void signalHelpUrlRequested(QString const& url); // Emitted when a help page should be changed in the context help window.


	////////////////////////////////////////////////////
	//System
	////////////////////////////////////////////////////
	void signalSystemDeleteThisObject(QObject* object, const QString& desc);


	////////////////////////////////////////////////////
	//TextEditor
	////////////////////////////////////////////////////
	void signalOpenTextEditor(QString pathFileName, int lineNo, int columnNo);
	
	////////////////////////////////////////////////////
	//Simulation
	////////////////////////////////////////////////////
	void signalSimulationTestCaseBuildDone(QString tcName, QString buildLogPathFileName);
	void signalSimulationTestCaseBuildSelectTc(QString tcName);
	void signalSimulationMakeTestBenchDone(QString buildLogPathFileName);
	void signalSimulationTestCaseRegressionDone(QString tcName, QString buildLogPathFileName);
	void signalSimulationTestCaseRegressionSelectTc(QString tcName);

	////////////////////////////////////////////////////
	//Synthesis
	////////////////////////////////////////////////////
	void signalSynthesisAnalyzeDone(QString localLogPathFileName);


	////////////////////////////////////////////////////
	//VerilogGenerate
	////////////////////////////////////////////////////
	void signalVerilogGenerateFinish(bool isSuccess, const VLNV& vlnv, const QString& outPathName);

	// Added: 12.10.2026 — Open a Project Design component (ComponentEditorByProjectDesign).
	// Receiver: Window::slotOpenComponent_ProjectDesign.
	void signalOpenComponent_ProjectDesign(const VLNV& vlnv);
	// Added: 12.10.2026 — Open a Project Library component (ComponentEditorEx).
	// Receiver: Window::slotOpenComponent_ProjectLibrary.
	void signalOpenComponent_ProjectLibrary(const VLNV& vlnv);
	// Added: 12.10.2026 — Open a Global Library component (ComponentEditor).
	// Receiver: Window::slotOpenComponent_GlobalLibrary.
	void signalOpenComponent_GlobalLibrary(const VLNV& vlnv);

public slots:
	void slotSignalMonitor();
};