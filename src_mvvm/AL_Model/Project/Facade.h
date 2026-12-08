#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>

#include <functional>

#include <AL_Model/Project/Model/RemoteFileSync.h>
#include <AL_Model/Project/Model/Simulation/TestCaseList.h>
#include <AL_Model/Project/Model/Simulation/TestBench.h>

#include <AL_Model/Project/ModelSet.h>

#include <AL_Model/Project/Provider/Loader.h>
#include <AL_Model/Project/Provider/Design.h>
#include <AL_Model/Project/Provider/Library.h>

#include <AL_Model/Project/Provider/Simulation/TestCaseBuild.h>
#include <AL_Model/Project/Provider/Simulation/MakeTestBench.h>
#include <AL_Model/Project/Provider/Simulation/TestCaseRegression.h>
#include <AL_Model/Project/Provider/Simulation/FileSync.h>

#include <AL_Model/Project/Provider/Synthesis/Analyze.h>
#include <AL_Model/Project/Provider/Synthesis/Elaborate.h>
#include <AL_Model/Project/Provider/Synthesis/Compile.h>

#include <AL_Model/Project/Provider/Synthesis/make_syn.h>
#include <AL_Model/Project/Provider/Synthesis/generate_syn_list_f.h>
#include <AL_Model/Project/Provider/Synthesis/generate_sdc.h>
#include <AL_Model/Project/Provider/Synthesis/FileSync_syn.h>

namespace AL_Model
{
	namespace Project
	{
		class AL_MODEL_EXPORT Facade : public AL_Interface::ModelProject
		{
			Q_OBJECT

		private:
			QSharedPointer<ModelSet> _ModelSet;

			QScopedPointer<Provider::Loader> _ProviderLoader;
			QScopedPointer<Provider::Design> _ProviderDesign;
			QScopedPointer<Provider::Library> _ProviderLibrary;
			
			QScopedPointer<Provider::Simulation::TestCaseBuild> _ProviderSimulationTestCaseBuild;
			QScopedPointer<Provider::Simulation::MakeTestBench> _ProviderSimulationMakeTestBench;
			QScopedPointer<Provider::Simulation::TestCaseRegression> _ProviderSimulationTestCaseRegression;
			//! Manual Simulation file sync. Added: 20.11.2026
			QScopedPointer<Provider::Simulation::FileSync> _ProviderSimulationFileSync;

			//QScopedPointer<Provider::Synthesis::Analyze> _ProviderSynthesisAnalyze;
			//QScopedPointer<Provider::Synthesis::Elaborate> _ProviderSynthesisElaborate;
			//QScopedPointer<Provider::Synthesis::Compile> _ProviderSynthesisCompile;

			QScopedPointer<Provider::Synthesis::make_syn> _ProviderSynthesis_make_syn;
			QScopedPointer<Provider::Synthesis::generate_syn_list_f> _ProviderSynthesis_generate_syn_list_f;
			//! Stub for Synthesis → Generate SDC. Added: 13.09.2026
			QScopedPointer<Provider::Synthesis::generate_sdc> _ProviderSynthesis_generate_sdc;
			//! Manual Synthesis file sync. Added: 23.11.2026
			QScopedPointer<Provider::Synthesis::FileSync> _ProviderSynthesisFileSync;

		public:
			Facade(QSharedPointer<MessageMediator> mediator, QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalLibraryHandler);

		public:
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> GetProjectDesignHandler() override final;
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> GetProjectLibraryHandler() override final;
			QSharedPointer<QAbstractItemModel> GetSimulatonTestCaseModel() override final;

			/*!
			 * Testcase config item from the simulation testcase model.
			 * Added: 16.11.2026
			 *
			 * @return Shared item owned by TestCaseList.
			 */
			QSharedPointer<AL_Sim::Config::Item::TestCase> GetSimConfigTestCase() override final;

			/*!
			 * Testcase rows from the simulation testcase model.
			 * Added: 16.11.2026
			 *
			 * @return Shared item list owned by TestCaseList.
			 */
			QSharedPointer<AL_Sim::TestCase::ItemList> GetSimTestCaseItemList() override final;

			/*!
			 * Testbench config item from the simulation testbench model.
			 * Added: 16.11.2026
			 *
			 * @return Shared item owned by TestBench.
			 */
			QSharedPointer<AL_Sim::Config::Item::TestBench> GetSimConfigTestBench() override final;

			/*!
			 * Tool-server config item from the simulation tool-server model.
			 * Added: 23.11.2026
			 *
			 * @return Shared item owned by the simulation ToolServer model.
			 */
			QSharedPointer<AL_Sim::Config::Item::ToolServer> GetSimConfigToolServer() override final;
			QSharedPointer<QAbstractItemModel> GetPrjectListModel() override final;
			QSharedPointer<QAbstractItemModel> GetFileModel()  override final;
			void RegisterMainWindow(QMainWindow* FacadeWindow, AL_UI::DrawingBoard* designTab) override final;
			
		private slots:
				
		};
		
	} //end of 'namespace Project'
}//end of 'namespace AL_Model'
