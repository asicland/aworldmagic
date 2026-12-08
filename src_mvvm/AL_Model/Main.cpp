#include <AL_Model/BuildOptions.h>
#include <AL_Model/Project/Facade.h>
#include <AL_Model/Main.h>

#include <AL_Model/GraphicalMessageMediator.h>


 





#include <UI/Settings/SettingsUpdater.h>



#include <AL_Model/GlobalLibrary.h>
#include <AL_Model/Project/Facade.h>
#include <AL_Model/Fpga.h>
#include <AL_Model/Window.h>
#include <AL_Model/TextArea/Log.h>

namespace AL_Model
{
    Main::Main()
    {
        QSharedPointer<::MessageMediator> mediator(new AL_Model::GraphicalMessageMediator());

        QSettings settings;
        //    SettingsUpdater su;
        //    su.runUpgrade(settings, mediator.data());
        //AL_UI::SettingsUpdater::runUpgrade(settings, mediator.data());

        QStringList pluginsPath = settings.value(QStringLiteral("Platform/PluginsPath"),
            QStringList(QStringLiteral("Plugins"))).toStringList();
        AL_KactusAPI::PluginManager::getInstance().setPluginPaths(pluginsPath);

        //AL_KactusAPI::ProjectDesignHandler::initialize(mediator.data());
        //QSharedPointer<AL_KactusAPI::ProjectDesignHandler> project(AL_KactusAPI::ProjectDesignHandler::getInstance());

        //ProjectLibraryHandler::initialize(mediator.data());
        //QSharedPointer<ProjectLibraryHandler> projectLibrary(ProjectLibraryHandler::getInstance());

        //AL_AwmApi::FPGAHandler::initialize(mediator.data());
        //QSharedPointer<AL_AwmApi::FPGAHandler> fpga(AL_AwmApi::FPGAHandler::getInstance());

        AL_KactusAPI::GlobalLibraryHandler::initialize(mediator.data());
        QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalLibrary(AL_KactusAPI::GlobalLibraryHandler::getInstance());

        


        _MessageMediator = mediator;
        //_ProjectHandler = project;
        //_ProjectLibraryHandler = projectLibrary;
        //_FPGAHandler = fpga;
        //_GlobalLibraryHandler = library;
        

        _ModelGlobalLibrary = QSharedPointer<AL_Interface::ModelGlobalLibrary>(new AL_Model::GlobalLibrary(globalLibrary));
        _ModelProject = QSharedPointer<AL_Interface::ModelProject>(new AL_Model::Project::Facade(mediator, _ModelGlobalLibrary->GetGlobalLibraryHandler()));
        _ModelFpga = QSharedPointer<AL_Interface::ModelFpga>(new AL_Model::Fpga(mediator));

        QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesign = _ModelProject->GetProjectDesignHandler();
        QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibrary = _ModelProject->GetProjectLibraryHandler();
        
        QSharedPointer<AL_KactusAPI::KactusAPI> coreAPI(new AL_KactusAPI::KactusAPI(projectDesign.data(), projectLibrary.data(), globalLibrary.data(), mediator.data()));
        _KactusAPI = coreAPI;


        _ModelTextAreaLog = QSharedPointer<AL_Model::TextArea::Log>(new AL_Model::TextArea::Log());
    }
        
    QSharedPointer<::MessageMediator> Main::MessageMediator()
    {
        return _MessageMediator;
    }

    QSharedPointer<AL_Interface::ModelGlobalLibrary> Main::ModelGlobalLibrary()
    {
        return _ModelGlobalLibrary;
    }

    QSharedPointer<AL_Interface::ModelProject> Main::ModelProject()
    {
        return _ModelProject;
    }

    QSharedPointer<AL_Interface::ModelFpga> Main::ModelFpga()
    {
        return _ModelFpga;
    }

    QSharedPointer<AL_Interface::ModelWindow> Main::ModelWindow()
    {
        return _ModelWindow;
    }
    QSharedPointer<AL_Interface::ModelTextAreaLog>  Main::ModelTextAreaLog()
    {
        return _ModelTextAreaLog;
    }

    void Main::RegisterMainWindow(QMainWindow* pMainWindow, AL_UI::DrawingBoard* designTab)
    {
        this->ModelGlobalLibrary()->RegisterMainWindow(pMainWindow, designTab);
        this->ModelProject()->RegisterMainWindow(pMainWindow, designTab);
        // Changed: 14.09.2026 — Inject Project Library handler for vendor Copy to Project Library.
        static_cast<AL_Model::GlobalLibrary*>(_ModelGlobalLibrary.data())->SetProjectLibraryHandler(
            this->ModelProject()->GetProjectLibraryHandler());
        //ModelBase::RegisterMainWindow(mainWindow);
        _ModelWindow = QSharedPointer<AL_Interface::ModelWindow>(new AL_Model::Window(pMainWindow, designTab, _ModelGlobalLibrary, _ModelProject));
    }
        
} // end of 'namespace AL_Model'

