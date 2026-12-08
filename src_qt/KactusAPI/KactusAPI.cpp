#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
//-----------------------------------------------------------------------------
// File: KactusAPI.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 25.02.2021
//
// Description:
// Defines the operations available for accessing Kactus2 core.
//-----------------------------------------------------------------------------

#include "KactusAPI.h"













//#include <IPlugin.h>
//#include <IGeneratorPlugin.h>
//#include <PluginUtilityAdapter.h>
//#include <CLIGenerator.h>

#include "IPlugin.h"
#include "IGeneratorPlugin.h"
#include "PluginUtilityAdapter.h"
#include "CLIGenerator.h"





namespace AL_KactusAPI
{

    LibraryInterface* KactusAPI::proejct_ = nullptr;
    LibraryInterface* KactusAPI::proejctLibrary_ = nullptr;
    LibraryInterface* KactusAPI::library_ = nullptr;
    MessageMediator* KactusAPI::messageChannel_ = new ConsoleMediator();

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::KactusAPI()
    //-----------------------------------------------------------------------------
    KactusAPI::KactusAPI(LibraryInterface* project,
                         LibraryInterface* proejctLibrary,
                         LibraryInterface* library,
                         MessageMediator* messageChannel)
    {
        if (proejct_ == nullptr)
        {
            proejct_ = project;
        }

        if (proejctLibrary_ == nullptr)
        {
            proejctLibrary_ = proejctLibrary;
        }

        if (library_ == nullptr)
        {
            library_ = library;
        }

        if (messageChannel != nullptr)
        {
            delete messageChannel_;
            messageChannel_ = messageChannel;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getLibrary()
    //-----------------------------------------------------------------------------
    /*LibraryInterface* KactusAPI::getProject()
    {
        if (proejct_ == nullptr)
        {
            proejct_ = ProjectHandler::getInstance();
        }

        Q_ASSERT(proejct_ != nullptr);
        return proejct_;
    }*/

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getProjectLibrary()
    //-----------------------------------------------------------------------------
    /*LibraryInterface* KactusAPI::getProjectLibrary()
    {
        if (proejctLibrary_ == nullptr)
        {
            proejctLibrary_ = ProjectHandler::getInstance();
        }

        Q_ASSERT(proejctLibrary_ != nullptr);
        return proejctLibrary_;
    }*/

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getLibrary()
    //-----------------------------------------------------------------------------
    /*LibraryInterface* KactusAPI::getLibrary()
    {
        if (library_ == nullptr)
        {
            library_ = LibraryHandler::getInstance();
        }

        Q_ASSERT(library_ != nullptr);
        return library_;
    }*/

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getMessageChannel()
    //-----------------------------------------------------------------------------
    /*MessageMediator* KactusAPI::getMessageChannel()
    {
        return messageChannel_;
    }*/

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getVersion()
    //-----------------------------------------------------------------------------
    QString KactusAPI::getVersion()
    {
        return QStringLiteral("Kactus2 ") + VersionHelper::versionFull();
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getVersionFileString()
    //-----------------------------------------------------------------------------
    QString KactusAPI::getVersionFileString()
    {
        return VersionHelper::versionFileStr();
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getProjectPaths()
    //-----------------------------------------------------------------------------
    QStringList KactusAPI::getProjectPaths()
    {
        return AwmProperties::Inst()->getDir_Project_ActivationList();
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::setProjectPaths()
    //-----------------------------------------------------------------------------
    void KactusAPI::setProjectPaths(QStringList const& activeLocations, QStringList const& allLocations)
    {
        QSettings settings;

        QStringList oldLocations = AwmProperties::Inst()->getDir_Project_LocationList();
        QStringList newLocations = allLocations;

        if (allLocations.empty())
        {
            newLocations = oldLocations;
        }

        QStringList oldActives = AwmProperties::Inst()->getDir_Project_ActivationList();
        QStringList newActives = activeLocations;

        for (auto location : newActives)
        {
            if (newLocations.contains(location) == false)
            {
                newLocations.append(location);
            }
        }

        if (newLocations != oldLocations || newActives != oldActives)
        {
            AwmProperties::Inst()->setDir_Project_LocationList(newLocations); 
            AwmProperties::Inst()->setDir_Project_ActivationList(newActives);
            library_->SearchForIPXactFiles();
        }
    }
            
    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getLibraryPaths()
    //-----------------------------------------------------------------------------
    QStringList KactusAPI::getLibraryPaths()
    {
        return AwmProperties::Inst()->getDir_GlobalLibrary_ActivationList();
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::setLibraryPaths()
    //-----------------------------------------------------------------------------
    void KactusAPI::setLibraryPaths(QStringList const& activeLocations, QStringList const& allLocations)
    {
        QSettings settings;

        QStringList oldLocations = AwmProperties::Inst()->getDir_GlobalLibrary_LocationList();
        QStringList newLocations = allLocations;

        if (allLocations.empty())
        {
            newLocations = oldLocations;
        }

        QStringList oldActives = AwmProperties::Inst()->getDir_GlobalLibrary_ActivationList();
        QStringList newActives = activeLocations;

        for (auto location : newActives)
        {
            if (newLocations.contains(location) == false)
            {
                newLocations.append(location);
            }
        }

        if (newLocations != oldLocations || newActives != oldActives)
        {
            AwmProperties::Inst()->setDir_GlobalLibrary_LocationList(newLocations); 
            AwmProperties::Inst()->setDir_GlobalLibrary_ActivationList(newActives); 
            library_->SearchForIPXactFiles();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::setLibraryPaths()
    //-----------------------------------------------------------------------------
    QString KactusAPI::getDefaultLibraryPath()
    {
        return AwmProperties::Inst()->getDir_GlobalLibrary_Default();
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::setLibraryPaths()
    //-----------------------------------------------------------------------------
    void KactusAPI::setDefaultLibraryPath(QString const& path)
    {
        QSettings settings;

        QStringList locations = AwmProperties::Inst()->getDir_GlobalLibrary_LocationList();
        if (locations.contains(path))
        {
            AwmProperties::Inst()->setDir_GlobalLibrary_Default(path);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::importFile()
    //-----------------------------------------------------------------------------
    int KactusAPI::importFile(LibraryInterface* designInterface,
                              LibraryInterface* libraryInterface,
                              QString const& filePath,
                              VLNV const& targetVLNV,
                              bool overwrite)
    {
        bool existing = libraryInterface->contains(targetVLNV);

        if (existing && overwrite == false)
        {
            return 0;
        }

        QSharedPointer<AL_IPXACTModels::Component const> existingComponent(nullptr);
        QString xmlPath = getDefaultLibraryPath() + QStringLiteral("/") + targetVLNV.toString(QStringLiteral("/")) +
            QStringLiteral("/") + targetVLNV.getName() + QStringLiteral(".xml");

        if (existing)
        {
            existingComponent = libraryInterface->getModel<AL_IPXACTModels::Component>(targetVLNV);
            xmlPath = libraryInterface->getPath(targetVLNV);
        }
        else
        {
            existingComponent = QSharedPointer<AL_IPXACTModels::Component const>(new AL_IPXACTModels::Component(targetVLNV));
        }

        QSharedPointer<ComponentParameterFinder> parameterFinder(new ComponentParameterFinder(existingComponent));
        QSharedPointer<ExpressionParser> expressionParser(new IPXactSystemVerilogParser(parameterFinder));

        ImportRunner runner(designInterface, libraryInterface, parameterFinder, nullptr, nullptr);
        runner.setExpressionParser(expressionParser);
        runner.loadPlugins(PluginManager::getInstance());

        QStringList names = runner.constructComponentDataFromFile(filePath, xmlPath, existingComponent);

        if (names.isEmpty() == false)
        {
            QSharedPointer<AL_IPXACTModels::Component> importedComponent = 
                runner.run(names.first(), filePath, xmlPath, existingComponent);
  
            if (existing)
            {
                libraryInterface->writeModelToFile(importedComponent);
            }
            else
            {
                libraryInterface->writeModelToFile(xmlPath, importedComponent);
            }

            return 1;
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::runGenerator()
    //-----------------------------------------------------------------------------
    void KactusAPI::runGenerator(IGeneratorPlugin* plugin, VLNV const& componentVLNV, QString const& viewName,
        QString const& outputDirectory, QWidget* parentWidget)
    {    
        QSharedPointer<AL_IPXACTModels::Component> component = proejct_->getModel<AL_IPXACTModels::Component>(componentVLNV);
        if (component == nullptr)
        {
            return;
        }

        VLNV designVLNV; 
        QSharedPointer<AL_IPXACTModels::Design> design;
    
        VLNV configVLNV = component->getHierRef(viewName);
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration;    

        if (configVLNV.getType() == VLNV::DESIGNCONFIGURATION)
        {        
            designConfiguration = proejct_->getModel<AL_IPXACTModels::DesignConfiguration>(configVLNV);
            designVLNV = designConfiguration->getDesignRef();
        }
        else if (configVLNV.getType() == VLNV::DESIGN)
        {
            designVLNV = configVLNV;
            configVLNV.clear();
        }

        if (designVLNV.isEmpty() == false)
        {
            design = proejct_->getModel<AL_IPXACTModels::Design>(designVLNV);
        }

        PluginUtilityAdapter adapter(proejct_, messageChannel_, VersionHelper::createVersionString(), parentWidget);

        CLIGenerator* cliRunnable = dynamic_cast<CLIGenerator*>(plugin);
        if (parentWidget == nullptr && cliRunnable)
        {
            cliRunnable->runGenerator(&adapter, component, design, designConfiguration, viewName, outputDirectory);
        }
        else if (plugin != nullptr)
        {
            plugin->runGenerator(&adapter, component, design, designConfiguration);
        }    
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getPlugins()
    //-----------------------------------------------------------------------------
    QList<IPlugin*> KactusAPI::getPlugins()
    {    
        return PluginManager::getInstance().getAllPlugins();
    }

    //-----------------------------------------------------------------------------
    // Function: KactusAPI::getDocumentFilePath()
    //-----------------------------------------------------------------------------
    QString KactusAPI::getDocumentFilePath(VLNV const& vlnv)
    {
        return QFileInfo(library_->getPath(vlnv)).absolutePath();
    }

}; // end of 'namespace AL_KactusAPI'