#include <AL_Behavior/BuildOptions.h>

#include <AL_Behavior/Factory.h>
#include <AL_Behavior/Client/SendCommand.h>
#include <AL_Behavior/Client/SyncProject.h>

#include <AL_Behavior/Client/FileDownload.h>
#include <AL_Behavior/Client/FileUpload.h>
#include <AL_Behavior/Client/FileUploadMulti.h>
#include <AL_Behavior/Client/KillAllChildProcess/WSL.h>
#include <AL_Behavior/Client/KillAllChildProcess/LocalWin.h>
#include <AL_Behavior/Client/KillAllChildProcess/LocalLinux.h>
#include <AL_Behavior/Client/KillAllChildProcess/RemoteLinuxServer.h>


#include <AL_Behavior/Client/Simulation/Cadence_irun/MakeTestBench.h>
#include <AL_Behavior/Client/Simulation/Cadence_irun/TestCaseBuild.h>
#include <AL_Behavior/Client/Simulation/Cadence_irun/TestCaseRegression.h>

#include <AL_Behavior/Client/Synthesis/Analyze.h>
#include <AL_Behavior/Client/Synthesis/Elaborate.h>
#include <AL_Behavior/Client/Synthesis/Compile.h>

#include <AL_Behavior/Client/Make/sim/make_tb.h>
#include <AL_Sim/Header.h>
#include <AL_Behavior/Client/Make/sim/make_run.h>
#include <AL_Behavior/Client/Make/sim/make_tc.h>
#include <AL_Behavior/Client/Make/impl/make_syn.h>


namespace AL_Behavior
{
	namespace Client
	{
		//-----
		// Function: Factory::SimulationSyncRemoteProject()
		// Changed: 30.11.2026 — Forward the loaded tool-server item to SyncProject.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SimulationSyncRemoteProject(const QString& srvAddr, int srvPortNum, const QString& prjPath, QSharedPointer<QAbstractItemModel> tcSourceModel, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();
			
			if (!MassMgr::GetInst()->IsEmpty()) {
				return nullptr;
			}

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::SyncProject(srvAddr, srvPortNum, prjPath, tcSourceModel, toolServer));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}
				
		//-----
		// Function: Factory::FileDownload()
		// Changed: 30.11.2026 — Forward the loaded tool-server item to FileDownload.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::FileDownload(const QString& srvAddr, int srvPortNum, EWorkType eWorkType, const QString& remotePathFileName, const QString& localPathFileName, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();
			
			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::FileDownload(eWorkType, srvAddr, srvPortNum, remotePathFileName, localPathFileName, toolServer));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}

		//-----
		// Function: Factory::FileUpload()
		// Changed: 30.11.2026 — Forward the loaded tool-server item to FileUpload.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::FileUpload(const QString& srvAddr, int srvPortNum, EWorkType eWorkType, const QString& localPathFileName, const QString& remotePathFileName, bool isPrintLog, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();
			
			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::FileUpload(eWorkType, srvAddr, srvPortNum, localPathFileName, remotePathFileName, isPrintLog, toolServer));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}

		//-----
		// Function: Factory::FileUpload(const QString&, int, const QList<QSharedPointer<AL_Sim::FileSync::Item>>&)
		// Changed: 30.11.2026 — Forward the loaded tool-server item to FileUploadMulti.
		//-----
		//-----
		// Function: Factory::FileUpload(const QString&, int, const QList<QSharedPointer<AL_Sim::FileSync::Item>>&)
		// Changed: 20.11.2026 — Pass the sync-item list into FileUploadMulti. An empty list
		// returns a null client and does not build path lists here.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::FileUpload(const QString& srvAddr, int srvPortNum, const QList<QSharedPointer<AL_Sim::FileSync::Item>>& fileSyncItemList, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			if (fileSyncItemList.isEmpty())
			{
				return QSharedPointer<AL_Interface::BehaviorClient>();
			}

			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::FileUploadMulti(srvAddr, srvPortNum, fileSyncItemList, toolServer));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}

		static QMutex _SimpleCommandClientListMutex;
		static QList<QSharedPointer<AL_Interface::BehaviorClient>> _SimpleCommandClientList;
		static void SimpleCommandClientList_ClearFinishObject_QT6()
		{
			auto& list = _SimpleCommandClientList;
			list.erase(std::remove_if(list.begin(), list.end(),
				[](const QSharedPointer<AL_Interface::BehaviorClient>& b) {
					return b->IsFinish();
				}), list.end());
		}

		//-----
		// Function: Factory::KillAllChildProcess()
		// Changed: 09.12.2026 — Construct RemoteLinuxServer instead of Remote. A null item still selects it.
		// Changed: 09.12.2026 — Construct Base::WSL, LocalWin, LocalLinux, or Remote
		// from tool_server.type. A null item stays Remote.
		// Changed: 30.11.2026 — Forward the loaded tool-server item.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::KillAllChildProcess(const QString& srvAddr, int srvPortNum, EWorkType eWorkType, qint32 parentPID, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(&_SimpleCommandClientListMutex);
			SimpleCommandClientList_ClearFinishObject_QT6();

			using ToolServerType = AL_Sim::Config::Item::ToolServer::EType;
			ToolServerType toolType = ToolServerType::Remote;
			if (!toolServer.isNull())
			{
				toolType = toolServer->GetType();
			}

			QSharedPointer<AL_Interface::BehaviorClient> obj;
			if (toolType == ToolServerType::WSL)
			{
				obj.reset(new AL_Behavior::Client::KillAllChildProcess::Base::WSL(srvAddr, srvPortNum, eWorkType, parentPID, toolServer));
			}
			else if (toolType == ToolServerType::Local_Win)
			{
				obj.reset(new AL_Behavior::Client::KillAllChildProcess::Base::LocalWin(srvAddr, srvPortNum, eWorkType, parentPID, toolServer));
			}
			else if (toolType == ToolServerType::Local_Linux)
			{
				obj.reset(new AL_Behavior::Client::KillAllChildProcess::Base::LocalLinux(srvAddr, srvPortNum, eWorkType, parentPID, toolServer));
			}
			else
			{
				obj.reset(new AL_Behavior::Client::KillAllChildProcess::Base::RemoteLinuxServer(srvAddr, srvPortNum, eWorkType, parentPID, toolServer));
			}

			_SimpleCommandClientList.append(obj);

			return obj;
		}

		//-----
		// Function: Factory::SendCommand()
		// Changed: 30.11.2026 — Forward the loaded tool-server item.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SendCommand(const QString& srvAddr, int srvPortNum, EWorkType workType, const QString& cmd, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(&_SimpleCommandClientListMutex);
			SimpleCommandClientList_ClearFinishObject_QT6();

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::SendCommand(srvAddr, srvPortNum, workType, cmd, toolServer));

			_SimpleCommandClientList.append(obj);

			return obj;
		}

		//-----
		// Function: Factory::SimulationTestCaseBuild()
		// Changed: 23.11.2026 — Forward the loaded tool-server item to make_tc.
		// Changed: 18.11.2026 — Pass one QDateTime::currentDateTime() into make_tc.
		// Changed: 17.11.2026 — Forward the shared test_case item to make_tc.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SimulationTestCaseBuild(const QString& srvAddr, int srvPortNum, const VLNV& simulVlnv, const QStringList& tcNameList, QSharedPointer<AL_Sim::Config::Item::TestCase> testCase, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();

			if (!MassMgr::GetInst()->IsEmpty()) {
				return nullptr;
			}

			//QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Simulation::Cadence_irun::TestCaseBuild(srvAddr, srvPortNum, tcNameList));
			// Changed: 18.11.2026 — One clock for every test_case path in this build.
			// Changed: 17.11.2026 — make_tc reads the shell and log paths from the shared item.
			// Clock shared by every test_case path in this build. Added: 18.11.2026
			const QDateTime now = QDateTime::currentDateTime();
			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Make::sim::make_tc(srvAddr, srvPortNum, simulVlnv, tcNameList, testCase, toolServer, now));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}

		//-----
		// Function: Factory::SimulationTestCaseRegression()
		// Changed: 23.11.2026 — Forward the loaded tool-server item to make_run.
		// Changed: 19.11.2026 — Forward the selected test-bench name to make_run.
		// Changed: 18.11.2026 — Forward the shared regression item to make_run.
		// Changed: 18.11.2026 — Pass one QDateTime::currentDateTime() into make_run.
		// Changed: 17.11.2026 — Forward the shared test_case item to make_run.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SimulationTestCaseRegression(const QString& srvAddr, int srvPortNum, const QStringList& tcNameList, const QString& testBenchName, const VLNV& designVlnv, QSharedPointer<AL_Sim::Config::Item::TestCase> testCase, QSharedPointer<AL_Sim::Config::Item::Regression> regression, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();

			if (!MassMgr::GetInst()->IsEmpty()) {
				return nullptr;
			}

			//QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Simulation::Cadence_irun::TestCaseRegression(srvAddr, srvPortNum, tcNameList, designVlnv));
			// Changed: 18.11.2026 — One clock for every test_case path in this regression.
			// Changed: 17.11.2026 — make_run reads the shell and log paths from the shared item.
			// Clock shared by every test_case path in this regression. Added: 18.11.2026
			const QDateTime now = QDateTime::currentDateTime();
			// Changed: 19.11.2026 — Forward the selected test-bench name to make_run.
			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Make::sim::make_run(srvAddr, srvPortNum, designVlnv, tcNameList, testBenchName, testCase, regression, toolServer, now));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}
				
		//-----
		// Function: Factory::SimulationMakeTestBench()
		// Changed: 30.11.2026 — Forward the loaded tool-server item to the Cadence client.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SimulationMakeTestBench(const QString& srvAddr, int srvPortNum, const QString& tbName, bool covEnable, const VLNV& designVlnv, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();

			if (!MassMgr::GetInst()->IsEmpty()) {
				return nullptr;
			}

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Simulation::Cadence_irun::MakeTestBench(srvAddr, srvPortNum, tbName, covEnable, designVlnv, toolServer));
			MassMgr::GetInst()->Add(obj);
			return obj;
		}

		//-----
		// Function: Factory::SimulationMakeTestBench()
		// Changed: 23.11.2026 — Forward the loaded tool-server item to make_tb.
		// Changed: 19.11.2026 — Forward the caller's dt into make_tb. Do not sample currentDateTime().
		// Changed: 18.11.2026 — Pass one QDateTime::currentDateTime() into make_tb.
		// Changed: 17.11.2026 — Forward the shared test_bench item to make_tb.
		// Changed: 16.11.2026 — Forward the remote test_bench.sh_file path to make_tb.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SimulationMakeTestBench(const QString& srvAddr, int srvPortNum, const VLNV& designVlnv, QSharedPointer<AL_Sim::Config::Item::TestBench> testBench, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer, const QDateTime& dt)
		{
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
			MassMgr::GetInst()->ClearFinishObject_QT6();

			if (!MassMgr::GetInst()->IsEmpty()) {
				return nullptr;
			}

			//QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Simulation::Cadence_irun::MakeTestBench(srvAddr, srvPortNum, designVlnv));
			// Changed: 19.11.2026 — dt is the clock the app already chose for this Make TestBench.
			// Changed: 18.11.2026 — One clock for every test_bench path in this command.
			// Changed: 17.11.2026 — make_tb reads the shell and log paths from the shared item.
			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Make::sim::make_tb(srvAddr, srvPortNum, designVlnv, testBench, toolServer, dt));
			MassMgr::GetInst()->Add(obj);
			
			return obj;
		}


		//-----
		// Function: Factory::SynthesisAnalyze()
		// Changed: 30.11.2026 — Forward the loaded tool-server item.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SynthesisAnalyze(const QString& srvAddr, int srvPortNum, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(&_SimpleCommandClientListMutex);
			SimpleCommandClientList_ClearFinishObject_QT6();

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Synthesis::Analyze(srvAddr, srvPortNum, toolServer));

			MassMgr::GetInst()->Add(obj);

			return obj;
		}

		//-----
		// Function: Factory::SynthesisElaborate()
		// Changed: 30.11.2026 — Forward the loaded tool-server item.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SynthesisElaborate(const QString& srvAddr, int srvPortNum, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(&_SimpleCommandClientListMutex);
			SimpleCommandClientList_ClearFinishObject_QT6();

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Synthesis::Elaborate(srvAddr, srvPortNum, toolServer));

			MassMgr::GetInst()->Add(obj);

			return obj;
		}

		//-----
		// Function: Factory::SynthesisCompile()
		// Changed: 30.11.2026 — Forward the loaded tool-server item.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::SynthesisCompile(const QString& srvAddr, int srvPortNum, QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
		{
			QMutexLocker locker(&_SimpleCommandClientListMutex);
			SimpleCommandClientList_ClearFinishObject_QT6();

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Synthesis::Compile(srvAddr, srvPortNum, toolServer));

			MassMgr::GetInst()->Add(obj);

			return obj;
		}

		//-----
		// Function: Factory::impl_make_syn()
		// Changed: 15.12.2026 — Forward synthesisCommand for AWM_SYNTHESIS_COMMAND export.
		// Changed: 24.11.2026 — Forward the caller's dt into make_syn. Do not sample currentDateTime().
		// Changed: 24.11.2026 — Forward the loaded synthesis and tool-server items.
		//-----
		QSharedPointer<AL_Interface::BehaviorClient> Factory::impl_make_syn(
			const QString& srvAddr,
			int srvPortNum,
			const VLNV& synVlnv,
			QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
			QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
			const QDateTime& dt,
			const QString& synthesisCommand)
		{
			QMutexLocker locker(&_SimpleCommandClientListMutex);
			SimpleCommandClientList_ClearFinishObject_QT6();

			QSharedPointer<AL_Interface::BehaviorClient> obj(new AL_Behavior::Client::Make::impl::make_syn(
				srvAddr, srvPortNum, synVlnv, synthesis, toolServer, dt, synthesisCommand));

			MassMgr::GetInst()->Add(obj);

			return obj;
		}

	} // end of 'namespace Python'

} // end of 'namespace AL_Behavior'
 


