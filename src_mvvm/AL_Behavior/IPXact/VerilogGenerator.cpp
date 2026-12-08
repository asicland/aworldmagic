#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/VerilogGenerator.h>
#include <AL_Behavior/Factory.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        VerilogGenerator::VerilogGenerator()
        {

        }

        bool VerilogGenerator::Generate(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> prjLibHdl,
            const VLNV& designCompVlnv,
            const QString& outputDirectory
        )
        {
            QSharedPointer<AL_IPXACTModels::Component> designComp;
            QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration;
            QSharedPointer<AL_IPXACTModels::Design> design;


            QSharedPointer<AL_Interface::BehaviorIPXact_DesignComponentTemp1> behaviorDesignComponent = AL_Behavior::IPXact::Factory::DesignComponent();
            behaviorDesignComponent->Get_Component_FirstDesignConfiguration_Design(prjDesignHdl, designCompVlnv,
                &designComp,
                &designConfiguration,
                &design
                );

            AL_KactusAPI::LibraryInterface* designInterface = prjDesignHdl.get();
            AL_KactusAPI::LibraryInterface* libraryInterface = prjLibHdl.get();
            MessageMediator* messageChannel = nullptr;
            QString versionString = "";

            QScopedPointer<AL_Plugins::VerilogGenerator> verilogGenerator(
                new AL_Plugins::VerilogGenerator(designInterface,
                    libraryInterface,
                    messageChannel,
                    versionString)
            );

            QString viewName = "";
            //QString outputDirectory = "c:\\work";

            verilogGenerator->runGenerator(designComp, 
                design,
                designConfiguration,
                viewName,
                outputDirectory
                );

            return true;
        }

        //-----
        // Function: VerilogGenerator::GenerateForView()
        // Date: 08.12.2026
        // Generate the design named by viewName into outputDirectory. The caller
        // passes the directory that contains the component XML.
        //-----
        bool VerilogGenerator::GenerateForView(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> prjDesignHdl,
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> prjLibHdl,
            const VLNV& designVlnv,
            const QString& viewName,
            const QString& outputDirectory
        )
        {
            if (!prjDesignHdl || !prjLibHdl || viewName.isEmpty() || outputDirectory.isEmpty())
            {
                return false;
            }

            QSharedPointer<AL_IPXACTModels::Component> designComp =
                prjDesignHdl->getModel(designVlnv).dynamicCast<AL_IPXACTModels::Component>();
            if (!designComp)
            {
                return false;
            }

            QSharedPointer<AL_IPXACTModels::View> view;
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::View>>> const views = designComp->getViews();
            if (views)
            {
                for (QSharedPointer<AL_IPXACTModels::View> const& candidate : *views)
                {
                    if (candidate && candidate->name() == viewName)
                    {
                        view = candidate;
                        break;
                    }
                }
            }
            if (!view || view->getDesignConfigurationInstantiationRef().isEmpty())
            {
                return false;
            }

            QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> instantiation;
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>> const instantiations =
                designComp->getDesignConfigurationInstantiations();
            if (instantiations)
            {
                for (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> const& candidate : *instantiations)
                {
                    if (candidate && candidate->name() == view->getDesignConfigurationInstantiationRef())
                    {
                        instantiation = candidate;
                        break;
                    }
                }
            }
            if (!instantiation || !instantiation->getDesignConfigurationReference())
            {
                return false;
            }

            VLNV configVlnv = *instantiation->getDesignConfigurationReference();
            configVlnv.setType(VLNV::DESIGNCONFIGURATION);
            QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration =
                prjDesignHdl->getModel(configVlnv).dynamicCast<AL_IPXACTModels::DesignConfiguration>();
            if (!designConfiguration)
            {
                return false;
            }

            VLNV designRef = designConfiguration->getDesignRef();
            if (!designRef.isValid())
            {
                return false;
            }
            designRef.setType(VLNV::DESIGN);
            QSharedPointer<AL_IPXACTModels::Design> design =
                prjDesignHdl->getModel(designRef).dynamicCast<AL_IPXACTModels::Design>();
            if (!design)
            {
                return false;
            }

            AL_KactusAPI::LibraryInterface* designInterface = prjDesignHdl.get();
            AL_KactusAPI::LibraryInterface* libraryInterface = prjLibHdl.get();
            MessageMediator* messageChannel = nullptr;
            QString versionString = "";

            QScopedPointer<AL_Plugins::VerilogGenerator> verilogGenerator(
                new AL_Plugins::VerilogGenerator(designInterface,
                    libraryInterface,
                    messageChannel,
                    versionString)
            );

            verilogGenerator->runGenerator(
                designComp,
                design,
                designConfiguration,
                viewName,
                outputDirectory);

            return true;
        }
        
    }
};

