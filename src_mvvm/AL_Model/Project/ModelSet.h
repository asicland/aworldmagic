#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>

#include <functional>

#include <AL_Model/Project/Model/RemoteFileSync.h>
#include <AL_Model/Project/Model/Simulation/TestCaseList.h>
#include <AL_Model/Project/Model/Simulation/TestBench.h>
#include <AL_Model/Project/Model/Simulation/Regression.h>
#include <AL_Model/Project/Model/Simulation/Synthesis.h>
#include <AL_Model/Project/Model/Simulation/ToolServer.h>
#include <AL_Model/Project/Model/ProjectList.h>
#include <AL_Model/Project/Model/FileFilter.h>

#include <AL_Model/Project/Model/ProjectV1/AwmFiles.h>
#include <AL_Model/Project/Model/ProjectV1/SimFiles.h>
#include <AL_Model/Project/Model/ProjectV1/ImplFiles.h>
#include <AL_Model/Project/Model/ProjectV1/ToolFiles.h>
#include <AL_Model/Project/Model/ProjectV1/DesignFiles.h>
#include <AL_Model/Project/Model/ProjectV1/FlowFiles.h>

namespace AL_Model
{
	namespace Project
	{
		class ModelSet 
		{
		private:
			QSharedPointer<Model::RemoteFileSync> _RemoteFileSyncModel;
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
			QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalLibraryHandler;
			AL_UI::DrawingBoard* _DesignTab = nullptr;
			//! Main window owner for Progress / modal dialogs. Added: 11.09.2026
			QMainWindow* _MainWindow = nullptr;
			std::function<QList<AL_UI::DrawingBoard*>()> _AllDesignTabsProvider;

			QSharedPointer<Model::Simulation::TestCaseList> _SimuationTestCaseModel;

			//! Empty testbench model. Row loading is later. Added: 16.11.2026
			QSharedPointer<Model::Simulation::TestBench> _SimulationTestBenchModel;

			//! Empty regression model. Row loading is later. Added: 18.11.2026
			QSharedPointer<Model::Simulation::Regression> _SimulationRegressionModel;

			//! Empty synthesis model. The only shared synthesis config item. Added: 24.11.2026
			QSharedPointer<Model::Simulation::Synthesis> _SimulationSynthesisModel;

			// Changed: 23.11.2026 — Renamed from _SimulationRemoteServerModel.
			//! Empty tool-server model. Row loading is later. Added: 23.11.2026
			QSharedPointer<Model::Simulation::ToolServer> _SimulationToolServerModel;
			//QSharedPointer<Model::Simulation::TestCaseFiles> _SimuationTestCaseFilesModel;
			//QSharedPointer<Model::Simulation::TestBenchFiles> _SimuationTestBenchFilesModel;

			QSharedPointer<Model::ProjectList> _ProjectListModel;
			QSharedPointer<Model::FileFilter> _FileFilter;

			QSharedPointer<Model::ProjectV1::AwmFiles> _AwmFiles;
			QSharedPointer<Model::ProjectV1::SimFiles> _SimFiles;
			QSharedPointer<Model::ProjectV1::ImplFiles> _ImplFiles;
			QSharedPointer<Model::ProjectV1::ToolFiles> _ToolFiles;
			QSharedPointer<Model::ProjectV1::DesignFiles> _DesignFiles;
			//! Flow directory inventory. Added: 14.12.2026
			QSharedPointer<Model::ProjectV1::FlowFiles> _FlowFiles;

		public:
			ModelSet(QSharedPointer<MessageMediator> mediator, 
				QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalLibraryHandler, 
				QObject* parent);

			void InitInstance(QMainWindow* mainWindow,
				AL_UI::DrawingBoard* designTab
			);

		public:
			QSharedPointer<Model::RemoteFileSync> RemoteFileSyncModel();
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> ProjectDesignHandler();
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> ProjectLibraryHandler();
			QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> GlobalLibraryHandler();
			AL_UI::DrawingBoard* DesignTab();
			/*!
			 * Main window registered via InitInstance (Progress dialog owner).
			 * Added: 11.09.2026
			 */
			QMainWindow* MainWindow() const;
			void SetAllDesignTabsProvider(std::function<QList<AL_UI::DrawingBoard*>()> provider);
			QList<AL_UI::DrawingBoard*> AllDesignTabs() const;
			
			QSharedPointer<Model::Simulation::TestCaseList> SimuationTestCaseModel();

			/*!
			 * Simulation testbench model created with this set.
			 * Added: 16.11.2026
			 *
			 * @return The model. Never null after construction.
			 */
			QSharedPointer<Model::Simulation::TestBench> SimulationTestBenchModel();

			/*!
			 * Simulation regression model created with this set.
			 * Added: 18.11.2026
			 *
			 * @return The model. Never null after construction.
			 */
			QSharedPointer<Model::Simulation::Regression> SimulationRegressionModel();

			/*!
			 * Simulation synthesis model created with this set.
			 * Added: 24.11.2026
			 *
			 * This model owns the only shared synthesis config item.
			 *
			 * @return The model. Never null after construction.
			 */
			QSharedPointer<Model::Simulation::Synthesis> SimulationSynthesisModel();

			/*!
			 * Simulation tool-server model created with this set.
			 * Added: 23.11.2026
			 * Changed: 23.11.2026 — Renamed from SimulationRemoteServerModel.
			 *
			 * @return The model. Never null after construction.
			 */
			QSharedPointer<Model::Simulation::ToolServer> SimulationToolServerModel();
			//QSharedPointer<Model::Simulation::TestCaseFiles> SimuationTestCaseFilesModel();
			//QSharedPointer<Model::Simulation::TestBenchFiles> SimuationTestBenchFilesModel();

			QSharedPointer<Model::ProjectList> ProjectListModel();
			QSharedPointer<Model::FileFilter> FileFilter();

			QSharedPointer<Model::ProjectV1::AwmFiles> AwmFilesModel();
			QSharedPointer<Model::ProjectV1::SimFiles> SimFilesModel();
			QSharedPointer<Model::ProjectV1::ImplFiles> ImplFilesModel();
			QSharedPointer<Model::ProjectV1::ToolFiles> ToolFilesModel();
			QSharedPointer<Model::ProjectV1::DesignFiles> DesignFilesModel();

			/*!
			 * Flow file inventory created with this set.
			 * Added: 14.12.2026
			 *
			 * @return The model. Never null after construction.
			 */
			QSharedPointer<Model::ProjectV1::FlowFiles> FlowFilesModel();

			VLNV GetSimulationDesignSystemVlnvFromSystemVlnv(const VLNV& systemVlnv);
		};

	} //end of 'namespace Project'
}//end of 'namespace AL_Model'
