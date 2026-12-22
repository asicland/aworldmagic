#pragma once

#include <AL_Interface/Behavior.h>

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			class Regression;
			class Synthesis;
			class TestBench;
			class TestCase;
			class ToolServer;
		}
	}

	namespace FileSync
	{
		class Item;
	}
}

namespace AL_KactusAPI
{
    class ProjectHandler;
}

namespace AL_Behavior
{
	namespace Python
	{
		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			static QSharedPointer<AL_Interface::BehaviorPython> CreateProject(const QString& prjName, const QString& designName, const QString verString, ECpuType cpuType);
			static QSharedPointer<AL_Interface::BehaviorPython> CreateProjectDesign(const VLNV& vlnv);
			static QSharedPointer<AL_Interface::BehaviorPython> TestPython();
			//static QSharedPointer<AL_Interface::BehaviorPython> RunSimulation(const QString& prjPathName, const VLNV& vlnv);
			static QSharedPointer<AL_Interface::BehaviorPython> Simulation_Compile(const QString& prjPathName, const VLNV& vlnv, const QStringList tcNameList);
			static QSharedPointer<AL_Interface::BehaviorPython> Simulation_Run(const QString& prjPathName, const VLNV& vlnv, const QStringList tcNameList);
			static QSharedPointer<AL_Interface::BehaviorPython> SimulationMakeTestBench(const QString& prjPathName, const VLNV& vlnv);
			static QSharedPointer<AL_Interface::BehaviorPython> SimulationSyncRemoteProject(const QString& prjPathName, const VLNV& vlnv);
			static QSharedPointer<AL_Interface::BehaviorPython> SimulationBuildAndRunTestCase(const QString& prjPathName, const VLNV& vlnv, const QStringList tcNameList);

			static QSharedPointer<AL_Interface::BehaviorPython> GlobalLibraryNewBus(const VLNV& vlnv);
		};
	}


	namespace Client
	{
		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
				// Changed: 30.11.2026 — Take the tool server stored at project load.
				static QSharedPointer<AL_Interface::BehaviorClient> SimulationSyncRemoteProject(const QString& srvAddr, int srvPortNum, const QString& prjPath, QSharedPointer<QAbstractItemModel> tcSourceModel, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			
			
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> FileDownload(const QString& srvAddr, int srvPortNum, EWorkType eWorkType, const QString& remotePathFileName, const QString& localPathFileName, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> FileUpload(const QString& srvAddr, int srvPortNum, EWorkType eWorkType, const QString& localPathFileName, const QString& remotePathFileName, bool isPrintLog, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 20.11.2026 — Take the sync-item list. Work type, print flag, and paths come from each item.
			/*!
			 * Upload every file in the sync-item list.
			 *
			 * @param [in] srvAddr Server address.
			 * @param [in] srvPortNum Server port.
			 * @param [in] fileSyncItemList Items to upload. An empty list returns a null client.
			 */
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> FileUpload(const QString& srvAddr, int srvPortNum, const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 09.12.2026 — Selects KillAllChildProcess::Base::WSL, LocalWin, LocalLinux, or Remote from tool_server.type.
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> KillAllChildProcess(const QString& srvAddr, int srvPortNum, EWorkType eWorkType, qint32 parentPID, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> SendCommand(const QString& srvAddr, int srvPortNum, EWorkType workType, const QString& cmd, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

			// Changed: 23.11.2026 — Pass the loaded tool-server item into make_tc.
			// Changed: 17.11.2026 — Pass the shared test_case item into make_tc.
			static QSharedPointer<AL_Interface::BehaviorClient> SimulationTestCaseBuild(const QString& srvAddr, int srvPortNum, const VLNV& simulVlnv, const QStringList& tcNameList, QSharedPointer<AL_Sim::Config::Item::TestCase> testCase, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 23.11.2026 — Pass the loaded tool-server item into make_run.
			// Changed: 19.11.2026 — Pass the selected test-bench name into make_run.
			// Changed: 18.11.2026 — Pass the shared regression item into make_run.
			// Changed: 17.11.2026 — Pass the shared test_case item into make_run.
			static QSharedPointer<AL_Interface::BehaviorClient> SimulationTestCaseRegression(const QString& srvAddr, int srvPortNum, const QStringList& tcNameList, const QString& testBenchName, const VLNV& designVlnv, QSharedPointer<AL_Sim::Config::Item::TestCase> testCase, QSharedPointer<AL_Sim::Config::Item::Regression> regression, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> SimulationMakeTestBench(const QString& srvAddr, int srvPortNum, const QString& tbName, bool covEnable, const VLNV& designVlnv, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 23.11.2026 — Pass the loaded tool-server item into make_tb.
			// Changed: 19.11.2026 — Take the app clock as dt. The factory no longer samples currentDateTime().
			// Changed: 17.11.2026 — Pass the shared test_bench item into make_tb.
			// Changed: 16.11.2026 — Pass the remote test_bench.sh_file path into make_tb.
			static QSharedPointer<AL_Interface::BehaviorClient> SimulationMakeTestBench(const QString& srvAddr, int srvPortNum, const VLNV& designVlnv, QSharedPointer<AL_Sim::Config::Item::TestBench> testBench, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer, const QDateTime& dt);


			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> SynthesisAnalyze(const QString& srvAddr, int srvPortNum, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> SynthesisElaborate(const QString& srvAddr, int srvPortNum, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
			// Changed: 30.11.2026 — Take the tool server stored at project load.
			static QSharedPointer<AL_Interface::BehaviorClient> SynthesisCompile(const QString& srvAddr, int srvPortNum, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

			// Changed: 15.12.2026 — Pass synthesisCommand for AWM_SYNTHESIS_COMMAND export.
			// Changed: 24.11.2026 — Take the caller's clock as dt. The factory does not sample currentDateTime().
			// Changed: 24.11.2026 — Pass the loaded synthesis and tool-server items into make_syn.
			static QSharedPointer<AL_Interface::BehaviorClient> impl_make_syn(
				const QString& srvAddr,
				int srvPortNum,
				const VLNV& synVlnv,
				QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
				QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
				const QDateTime& dt,
				const QString& synthesisCommand);
		};
	}

	namespace IPXact
	{
		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			static QSharedPointer<AL_Interface::BehaviorIPXact_Connection> Connection();
			
			static QSharedPointer<AL_Interface::BehaviorIPXact_DesignComponentTemp1> DesignComponent();
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR> ProjectDesignDesignR(
							QSharedPointer<AL_IPXACTModels::Design const> ipxActDesign,
							QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
							QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler
						);

			static QSharedPointer<AL_Interface::BehaviorIPXact_VerilogGenerator> VerilogGenerator();
			static QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibrary> GlobalLibrary(QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler);
			/*!
			 * Create Behavior for copying Global Library VLNVs into Project Library.
			 * Added: 11.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibrary> ProjectLibraryCopy(
				QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler);
			/*!
			 * Create Behavior for copying Global Library VLNVs into Global Library.
			 * Added: 13.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibraryCopy> GlobalLibraryCopy(
				QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler);

			// ProjectDesign
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR> DesignR(
				QSharedPointer<AL_IPXACTModels::Design const> ipxActDesign,
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
			
			
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentPlatform> PlatformComponent(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentChip> ChipComponent(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentSystem> SystemComponent(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
			/*!
			 * Create Behavior for Project Design Component Excel export/import.
			 * Added: 14.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignExcel> ProjectDesignExcel(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);
			/*!
			 * Create Behavior for Copy to Design (Component + Design + DesignCfg).
			 * Added: 15.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignCopy> ProjectDesignCopy(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);
			/*!
			 * Create Behavior for Project Design New Design (Component + Design + DesignCfg).
			 * Added: 17.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignNew> ProjectDesignNew(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);
			/*!
			 * Create Behavior for Delete this Design (Component + Design + DesignCfg + folder).
			 * Added: 17.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDelete> ProjectDesignDelete(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

			

			// ProjectLibrary
			/*!
			 * Create Behavior for Project Library Component Excel export/import.
			 * Added: 22.10.2026
			 *
			 * Same Component sheets as G-Lib. Does not append Design/DesignCfg sheets.
			 */
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryExcel> ProjectLibraryExcel(
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryComponentR> ComponentR(
				QSharedPointer<AL_IPXACTModels::Component const> ipxActComponent,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
			static QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryBusR> BusR(
				QSharedPointer<AL_IPXACTModels::BusDefinition const> ipxActBusDefinition,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
		};
	}

	namespace TextParser
	{
		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			static QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTextCaseBuildLog> SimulationTestCaseBuildLog();
			static QSharedPointer<AL_Interface::BehaviorTextParser_SimulationMakeTestBenchLog> SimulationMakeTestBenchLog();
			static QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTestCaseRegressionLog> SimulationTestCaseRegressionLog();
		};
	}

	namespace Project
	{
		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			static QSharedPointer<AL_Interface::BehaviorProject> Create(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, EProjectVersionType eProjectVersionType, const QString& socName, const QString& parentDir = QString());
		};
	}

	namespace IPXActModels
	{
		class DesignBase;
		class Sdc;

		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			// Changed: 15.12.2026 — Renamed from Sdc; GCC rejects a static member with the same name as class Sdc.
			/*!
			 * Create the in-memory SDC port-map writer.
			 * Added: 10.12.2026
			 *
			 * The returned object does not write the design file.
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @return SDC behavior. The caller owns it.
			 */
			static QSharedPointer<Sdc> CreateSdc(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

			static QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> Design(
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_IPXACTModels::Design> design);
			static QSharedPointer<AL_Interface::BehaviorIPXactModels_Design> Design(
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				const VLNV& designVlnv);

			/*!
			 * Create a design behavior that is not tied to one hierarchy kind.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return DesignCommon as DesignBase. The caller owns it.
			 */
			static QSharedPointer<DesignBase> CreateDesignCommon(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			/*!
			 * Create a system design behavior.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return DesignSystem as DesignBase. The caller owns it.
			 */
			static QSharedPointer<DesignBase> CreateDesignSystem(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			/*!
			 * Create a chip design behavior.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return DesignChip as DesignBase. The caller owns it.
			 */
			static QSharedPointer<DesignBase> CreateDesignChip(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			/*!
			 * Create a platform design behavior.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return DesignPlatform as DesignBase. The caller owns it.
			 */
			static QSharedPointer<DesignBase> CreateDesignPlatform(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			/*!
			 * Create a subplat0 design behavior.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return DesignSubPlat0 as DesignBase. The caller owns it.
			 */
			static QSharedPointer<DesignBase> CreateDesignSubPlat0(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			/*!
			 * Create a subplat1 design behavior.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return DesignSubPlat1 as DesignBase. The caller owns it.
			 */
			static QSharedPointer<DesignBase> CreateDesignSubPlat1(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
		};
	}

	namespace CurDesign
	{
		class TopIO;

		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			/*!
			 * Create the boundary-bus query for the focused design.
			 * Added: 17.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 * @return TopIO behavior. The caller owns it.
			 */
			static QSharedPointer<TopIO> CreateTopIO(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
		};
	}

	namespace Archive
	{
		class AL_BEHAVIOR_EXPORT Factory
		{
		public:
			/*!
			 * Create Behavior for tar+JSON password ZIP pack/unpack.
			 * Added: 14.09.2026
			 */
			static QSharedPointer<AL_Interface::BehaviorArchive_TarZip> TarZip();
		};
	}


	class AL_BEHAVIOR_EXPORT MassMgr
	{
		friend Client::Factory;
		friend Project::Factory;

	public:
		static void CreateInst();
		static MassMgr* GetInst();

	private:
		QMutex _InternalSyncMutex;
		QMutex _CreateMassMutex;
		QList<QSharedPointer<AL_Interface::BehaviorMass>> _BehaviorMassList;
		
	private:
		QMutex* Mutex();
		void ClearFinishObject_QT6();
		void Add(QSharedPointer<AL_Interface::BehaviorMass> obj);
		bool IsEmpty();

	public:
		bool BreakAll();
	};


} // end of 'namespace AL_Behavior'