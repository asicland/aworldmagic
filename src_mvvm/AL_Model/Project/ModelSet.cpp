#include <AL_Model/BuildOptions.h>
#include <AL_Model/Project/ModelSet.h>
#include <AL_Behavior/Factory.h>

namespace AL_Model
{
	namespace Project
	{
		ModelSet::ModelSet(QSharedPointer<MessageMediator> mediator, 
			QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalLibraryHandler,
			QObject* parent)
			: _RemoteFileSyncModel(new Model::RemoteFileSync(parent))
			, _GlobalLibraryHandler(globalLibraryHandler)
			
			, _SimuationTestCaseModel(new Model::Simulation::TestCaseList(parent))
			, _SimulationTestBenchModel(new Model::Simulation::TestBench(parent))
			, _SimulationRegressionModel(new Model::Simulation::Regression(parent))
			, _SimulationSynthesisModel(new Model::Simulation::Synthesis(parent))
			, _SimulationToolServerModel(new Model::Simulation::ToolServer(parent))
			//, _SimuationTestCaseFilesModel(new Model::Simulation::TestCaseFiles(_RemoteFileSyncModel, parent))
			//, _SimuationTestBenchFilesModel(new Model::Simulation::TestBenchFiles(_RemoteFileSyncModel, parent))

			, _FileFilter(new Model::FileFilter(parent))
			, _ProjectListModel(new Model::ProjectList(parent))

			, _AwmFiles(new Model::ProjectV1::AwmFiles(_RemoteFileSyncModel, parent))
			, _SimFiles(new Model::ProjectV1::SimFiles(_RemoteFileSyncModel, parent))
			, _ImplFiles(new Model::ProjectV1::ImplFiles(_RemoteFileSyncModel, parent))
			, _ToolFiles(new Model::ProjectV1::ToolFiles(_RemoteFileSyncModel, parent))
			, _DesignFiles(new Model::ProjectV1::DesignFiles(_RemoteFileSyncModel, parent))
			// Added: 14.12.2026 — Inventory of files under the project flow directory.
			, _FlowFiles(new Model::ProjectV1::FlowFiles(_RemoteFileSyncModel, parent))
		{
			// Changed: 27.11.2026 — File upload reads the tool-server address after both models exist.
			_RemoteFileSyncModel->SetToolServerModel(_SimulationToolServerModel);

			AL_AwmApi::ProjectLibraryHandler::initialize(mediator.data());
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibrary(AL_AwmApi::ProjectLibraryHandler::getInstance());

			// Changed: 12.10.2026 — Use the ProjectDesignHandler singleton again so
			// getInstance() is the same object that holds the open project's documents.
			AL_KactusAPI::ProjectDesignHandler::initialize(mediator.data());
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> project(AL_KactusAPI::ProjectDesignHandler::getInstance());

			// Changed: 18.10.2026 — Design-cache misses resolve library/ through the
			// Project Library singleton. The getter is not a stored LibraryInterface.
			AL_KactusAPI::ProjectDesignHandler::SetProjectLibraryGetter(
				[]() -> AL_KactusAPI::LibraryInterface*
				{
					return AL_AwmApi::ProjectLibraryHandler::getInstance();
				});

			_ProjectDesignHandler = project;
			_ProjectLibraryHandler = projectLibrary;
		}

		void ModelSet::InitInstance(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab)
		{
			// Changed: 11.09.2026 — Keep MainWindow for MetroProgressDialog owner.
			_MainWindow = mainWindow;
			_DesignTab = designTab;
		}

		VLNV ModelSet::GetSimulationDesignSystemVlnvFromSystemVlnv(const VLNV& systemVlnv)
		{
			VLNV simulVlnv;

			if (systemVlnv.isValid()) {
				Q_ASSERT(systemVlnv.IsLibrary_system_component());
				simulVlnv = systemVlnv;
			}
			else {
				QSharedPointer<AL_Interface::BehaviorIPXact_DesignComponentTemp1> behaviorDesignComponent = AL_Behavior::IPXact::Factory::DesignComponent();
				auto vlnvList = behaviorDesignComponent->GetDesingSystemComponentVlnvList(_ProjectDesignHandler);
				Q_ASSERT(vlnvList.count() > 0);
				simulVlnv = vlnvList[0];
			}

			Q_ASSERT(_ProjectDesignHandler->contains(simulVlnv));

			return simulVlnv;
		}

		QSharedPointer<Model::RemoteFileSync> ModelSet::RemoteFileSyncModel()
		{
			Q_ASSERT(_RemoteFileSyncModel);
			return _RemoteFileSyncModel;
		}

		QSharedPointer<AL_KactusAPI::ProjectDesignHandler> ModelSet::ProjectDesignHandler()
		{
			Q_ASSERT(_ProjectDesignHandler);
			return _ProjectDesignHandler;
		}

		QSharedPointer<AL_AwmApi::ProjectLibraryHandler> ModelSet::ProjectLibraryHandler()
		{
			Q_ASSERT(_ProjectLibraryHandler);
			return _ProjectLibraryHandler;
		}

		QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> ModelSet::GlobalLibraryHandler()
		{
			Q_ASSERT(_GlobalLibraryHandler);
			return _GlobalLibraryHandler;
		}

		AL_UI::DrawingBoard* ModelSet::DesignTab()
		{
			Q_ASSERT(_DesignTab);
			return _DesignTab;
		}

		//-----
		// Function: ModelSet::MainWindow()
		// Date: 11.09.2026
		// Owner widget for Progress dialogs during library copy.
		//-----
		QMainWindow* ModelSet::MainWindow() const
		{
			return _MainWindow;
		}

		void ModelSet::SetAllDesignTabsProvider(std::function<QList<AL_UI::DrawingBoard*>()> provider)
		{
			_AllDesignTabsProvider = std::move(provider);
		}

		QList<AL_UI::DrawingBoard*> ModelSet::AllDesignTabs() const
		{
			if (_AllDesignTabsProvider) {
				return _AllDesignTabsProvider();
			}

			QList<AL_UI::DrawingBoard*> boards;
			if (_DesignTab != nullptr) {
				boards.append(_DesignTab);
			}
			return boards;
		}

		QSharedPointer<Model::Simulation::TestCaseList> ModelSet::SimuationTestCaseModel()
		{
			Q_ASSERT(_SimuationTestCaseModel);
			return _SimuationTestCaseModel;
		}

		//-----
		// Function: ModelSet::SimulationTestBenchModel()
		// Date: 16.11.2026
		// Returns the testbench model created in the constructor.
		//-----
		QSharedPointer<Model::Simulation::TestBench> ModelSet::SimulationTestBenchModel()
		{
			Q_ASSERT(_SimulationTestBenchModel);
			return _SimulationTestBenchModel;
		}

		//-----
		// Function: ModelSet::SimulationRegressionModel()
		// Date: 18.11.2026
		// Returns the regression model created in the constructor.
		//-----
		QSharedPointer<Model::Simulation::Regression> ModelSet::SimulationRegressionModel()
		{
			Q_ASSERT(_SimulationRegressionModel);
			return _SimulationRegressionModel;
		}

		//-----
		// Function: ModelSet::SimulationSynthesisModel()
		// Date: 24.11.2026
		// Returns the synthesis model created in the constructor.
		//-----
		QSharedPointer<Model::Simulation::Synthesis> ModelSet::SimulationSynthesisModel()
		{
			Q_ASSERT(_SimulationSynthesisModel);
			return _SimulationSynthesisModel;
		}

		//-----
		// Function: ModelSet::SimulationToolServerModel()
		// Changed: 23.11.2026 — Renamed from SimulationRemoteServerModel.
		// Date: 23.11.2026
		// Returns the remote-server model created in the constructor.
		//-----
		QSharedPointer<Model::Simulation::ToolServer> ModelSet::SimulationToolServerModel()
		{
			Q_ASSERT(_SimulationToolServerModel);
			return _SimulationToolServerModel;
		}
				
		//QSharedPointer<Model::Simulation::TestCaseFiles> ModelSet::SimuationTestCaseFilesModel()
		//{
	//		Q_ASSERT(_SimuationTestCaseFilesModel);
	//		return _SimuationTestCaseFilesModel;
	//	}

		//QSharedPointer<Model::Simulation::TestBenchFiles> ModelSet::SimuationTestBenchFilesModel()
		//{
		//	Q_ASSERT(_SimuationTestBenchFilesModel);
		//	return _SimuationTestBenchFilesModel;
		//}

		QSharedPointer<Model::ProjectList> ModelSet::ProjectListModel()
		{
			Q_ASSERT(_ProjectListModel);
			return _ProjectListModel;
		}

		QSharedPointer<Model::FileFilter> ModelSet::FileFilter()
		{
			Q_ASSERT(_FileFilter);
			return _FileFilter;
		}

		QSharedPointer<Model::ProjectV1::AwmFiles> ModelSet::AwmFilesModel()
		{
			Q_ASSERT(_AwmFiles);
			return _AwmFiles;
		}

		QSharedPointer<Model::ProjectV1::SimFiles> ModelSet::SimFilesModel()
		{
			Q_ASSERT(_SimFiles);
			return _SimFiles;
		}

		QSharedPointer<Model::ProjectV1::ImplFiles> ModelSet::ImplFilesModel()
		{
			Q_ASSERT(_ImplFiles);
			return _ImplFiles;
		}

		QSharedPointer<Model::ProjectV1::ToolFiles> ModelSet::ToolFilesModel()
		{
			Q_ASSERT(_ToolFiles);
			return _ToolFiles;
		}

		QSharedPointer<Model::ProjectV1::DesignFiles> ModelSet::DesignFilesModel()
		{
			Q_ASSERT(_DesignFiles);
			return _DesignFiles;
		}

		//-----
		// Function: ModelSet::FlowFilesModel()
		// Date: 14.12.2026
		// Returns the flow file inventory created in the constructor.
		//-----
		QSharedPointer<Model::ProjectV1::FlowFiles> ModelSet::FlowFilesModel()
		{
			Q_ASSERT(_FlowFiles);
			return _FlowFiles;
		}

	} //end of 'namespace Project'
}//end of 'namespace AL_Model'
