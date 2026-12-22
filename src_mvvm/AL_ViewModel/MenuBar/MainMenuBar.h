#pragma once

#include <AL_ViewModel/Base.h>


namespace AL_ViewModel
{
    class AL_VIEWMODEL_EXPORT MainMenuBar : public Base
    {
        Q_OBJECT

    public:
        explicit MainMenuBar(QSharedPointer<AL_Interface::ModelMain> modelMain, QObject* parent);

        virtual const QAbstractItemModel* GetModelData();
        virtual void SetupSignal(QObject* qmlObject);

    private slots:
        
        void slotFileSaveCurrent();
        void slotFileSaveAll();

        void slotGlobalLibraryNewIO();
        void slotGlobalLibraryNewComponentAddRequest();
        void slotGlobalLibraryConfigure();
        
        void slotProjectNewProject();
        void slotProjectNewIO();
        void slotProjectNewIP();
        void slotProjectNewDesign();
        /*!
         * Open the Project New Design Wrapper dialog.
         * Added: 27.10.2026
         */
        void slotProjectNewDesignWrapper();
        /*!
         * Open the Project New BusAbsDef dialog.
         * Added: 18.10.2026
         */
        void slotProjectNewBusAbsDef();
        void slotProjectOpen();
        void slotProjectClose();
        void slotProjectImport();
        void slotProjectExport();
        void slotProjectConfigure();
        void slotProjectRemove();
        void slotSimulationStart();
        void slotSimulationStop();
        void slotSimulationSyncRemoteProject();
        void slotSimulationMakeTestBench();
        /*!
         * Open the Make TestBench option dialog.
         * Added: 20.11.2026
         */
        void slotSimulationMakeTestBenchOption();
        /*!
         * Open the test-bench select card to delete remote benches.
         * Added: 20.11.2026
         */
        void slotSimulationDeleteTestBench();
        /*!
         * Emit the file-sync signal for a Sync Files or Force Sync Files item.
         * Added: 20.11.2026
         */
        void slotSimulationFileSyncMenu();
        void slotSimulationTestCaseBuildAll();
        void slotSimulationTestCaseBuild();
        void slotSimulationTestCaseBuildCurrent();
        // Changed: 19.11.2026 — Regression All and Regression Current menu slots are hidden.
        //void slotSimulationTestCaseRegressionAll();
        void slotSimulationTestCaseRegression();
        //void slotSimulationTestCaseRegressionCurrent();
        void slotSimulationGenerateVerilogList();
        /*!
         * Open system_rtl.f in the internal text editor.
         * Added: 14.10.2026
         */
        void slotSimulationOpenVerilogListInAwm();
        /*!
         * Open system_rtl.f with the OS default application.
         * Added: 14.10.2026
         */
        void slotSimulationOpenVerilogListExternally();
        void slotSimulationBreak();
        
        void slotSynthesisAnalyze();
        void slotSynthesisElaborate();
        void slotSynthesisCompile();
        void slotSynthesisBreak();
        void slotSynthesis_make_syn();
        void slotSynthesis_generate_syn_list_f();
        void slotSynthesis_GenerateSdc();
        void slotSynthesis_GenerateTopSdc();
        //! Synthesis / make all. Added: 15.12.2026
        void slotSynthesisMakeAll();
        //! Synthesis / make only / make sdc_prep. Added: 15.12.2026
        void slotSynthesisMakeSdcPrep();
        //! Synthesis / make only / make sdc_audit. Added: 15.12.2026
        void slotSynthesisMakeSdcAudit();
        //! Synthesis / make only / make sdc_lift. Added: 15.12.2026
        void slotSynthesisMakeSdcLift();
        //! Synthesis / make only / make sdc_all. Added: 15.12.2026
        void slotSynthesisMakeSdcAll();
        //! Synthesis / make only / make vc_sdc. Added: 15.12.2026
        void slotSynthesisMakeVcSdc();
        //! Synthesis / make only / make sta. Added: 15.12.2026
        void slotSynthesisMakeSta();
        //! Synthesis / make only / make vc_static. Added: 15.12.2026
        void slotSynthesisMakeVcStatic();
        void slotSynthesisFileSync();


        void slotFileManualReload();
        void slotSystemEditTextFile();
        void slotSystemPreference();
        void slotSystemHelp();
        void slotHelpAbout();
        //! Help / User Manual menu. Added: 22.09.2026
        void slotHelpUserManual();
        void slotViewShowConsole(bool bShow);
        //! View / Show Welcome Screen. Added: 18.09.2026
        void slotViewShowWelcomeScreen();
        //! View / Close All Tabs. Added: 18.09.2026
        void slotViewCloseAllTabs();
        //! View / Designer Shell. Added: 07.11.2026
        void slotViewShowDesignerShell();
        //! View / Log Window. Added: 07.11.2026
        void slotViewShowLogWindow();
        // Changed: 14.12.2026 — All repositories, AWM, Design, and Tool emit the Simulation signals.
        // Changed: 14.12.2026 — Flow Files emits the flow sync signals.
        /*!
         * Emit the synthesis file-sync signal for Sync Files or Force Sync Files.
         * Added: 23.11.2026
         */
        void slotSynthesisFileSyncMenu();
    };

};

