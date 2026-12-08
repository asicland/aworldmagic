#include <AL_Model/BuildOptions.h>

#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_Comm/Behavior/Base.hpp>
#include <AL_Behavior/Factory.h>

#include <AL_Model/Project/Facade.h>

namespace AL_Model
{
    namespace Project
    {
        Facade::Facade(QSharedPointer<MessageMediator> mediator, QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalLibraryHandler)
            : _ModelSet(new ModelSet(mediator, globalLibraryHandler, this))
            
            , _ProviderLoader(new Provider::Loader(_ModelSet, this))
            , _ProviderDesign(new Provider::Design(_ModelSet, this))
            , _ProviderLibrary(new Provider::Library(_ModelSet, this))
            
            , _ProviderSimulationTestCaseBuild(new Provider::Simulation::TestCaseBuild(_ModelSet, this))
            , _ProviderSimulationMakeTestBench(new Provider::Simulation::MakeTestBench(_ModelSet, this))
            , _ProviderSimulationTestCaseRegression(new Provider::Simulation::TestCaseRegression(_ModelSet, this))
            // Added: 20.11.2026 — Manual Simulation Sync Files and Force Sync Files.
            , _ProviderSimulationFileSync(new Provider::Simulation::FileSync(_ModelSet, this))

            //, _ProviderSynthesisAnalyze(new Provider::Synthesis::Analyze(_ModelSet, this))
            //, _ProviderSynthesisElaborate(new Provider::Synthesis::Elaborate(_ModelSet, this))
            //, _ProviderSynthesisCompile(new Provider::Synthesis::Compile(_ModelSet, this))
        
        
            , _ProviderSynthesis_make_syn(new Provider::Synthesis::make_syn(_ModelSet, this))
            , _ProviderSynthesis_generate_syn_list_f(new Provider::Synthesis::generate_syn_list_f(_ModelSet, this))
            // Added: 13.09.2026 — Generate SDC menu stub Provider.
            , _ProviderSynthesis_generate_sdc(new Provider::Synthesis::generate_sdc(_ModelSet, this))
            // Added: 23.11.2026 — Manual Synthesis Sync Files and Force Sync Files.
            , _ProviderSynthesisFileSync(new Provider::Synthesis::FileSync(_ModelSet, this))
        {
            
                
        }

        void Facade::RegisterMainWindow(QMainWindow* mainWindow, AL_UI::DrawingBoard* designTab)
        {
            _ModelSet->InitInstance(mainWindow, designTab);
        }
                
        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> Facade::GetProjectDesignHandler()
        {
            return _ModelSet->ProjectDesignHandler();
        }

        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> Facade::GetProjectLibraryHandler()
        {
            return _ModelSet->ProjectLibraryHandler();
        }
                        
        QSharedPointer<QAbstractItemModel> Facade::GetPrjectListModel()
        {
            return _ModelSet->ProjectListModel();
        }

        QSharedPointer<QAbstractItemModel> Facade::GetFileModel()
        {
            return _ModelSet->FileFilter();
        }

        QSharedPointer<QAbstractItemModel> Facade::GetSimulatonTestCaseModel()
        {
            return _ModelSet->SimuationTestCaseModel();
        }

        //-----
        // Function: Facade::GetSimConfigTestCase()
        // Date: 16.11.2026
        // Returns the config item owned by the testcase list model.
        //-----
        QSharedPointer<AL_Sim::Config::Item::TestCase> Facade::GetSimConfigTestCase()
        {
            return _ModelSet->SimuationTestCaseModel()->GetSimConfigTestCase();
        }

        //-----
        // Function: Facade::GetSimTestCaseItemList()
        // Date: 16.11.2026
        // Returns the testcase rows owned by the testcase list model.
        //-----
        QSharedPointer<AL_Sim::TestCase::ItemList> Facade::GetSimTestCaseItemList()
        {
            return _ModelSet->SimuationTestCaseModel()->GetSimTestCaseItemList();
        }

        //-----
        // Function: Facade::GetSimConfigTestBench()
        // Date: 16.11.2026
        // Returns the config item owned by the testbench model.
        //-----
        QSharedPointer<AL_Sim::Config::Item::TestBench> Facade::GetSimConfigTestBench()
        {
            return _ModelSet->SimulationTestBenchModel()->GetSimConfigTestBench();
        }

        //-----
        // Function: Facade::GetSimConfigToolServer()
        // Date: 23.11.2026
        // Returns the config item owned by the simulation tool-server model.
        //-----
        QSharedPointer<AL_Sim::Config::Item::ToolServer> Facade::GetSimConfigToolServer()
        {
            return _ModelSet->SimulationToolServerModel()->GetSimConfigToolServer();
        }
           
            
        
    } //end of 'namespace Project'
}//end of 'namespace AL_Model'

