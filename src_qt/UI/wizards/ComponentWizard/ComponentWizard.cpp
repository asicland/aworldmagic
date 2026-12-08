#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentWizard.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 06.06.2013
//
// Description:
// Component wizard dialog.
//-----------------------------------------------------------------------------

#include "ComponentWizard.h"
#include "ComponentWizardPages.h"

#include "ComponentWizardIntroPage.h"
#include "ComponentWizardDependencyPage.h"
#include "ComponentWizardGeneralInfoPage.h"
#include "ComponentWizardImportPage.h"
#include "ComponentWizardViewsPage.h"
#include "ComponentWizardConclusionPage.h"


#include <UI/Editor/ComponentEditor/referenceCounter/ParameterReferenceCounter.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentWizard::ComponentWizard()
    //-----------------------------------------------------------------------------
    ComponentWizard::ComponentWizard(QSharedPointer<AL_IPXACTModels::Component> component,
                                     QString const& basePath,
                                     AL_KactusAPI::LibraryInterface* designInterface,
                                     AL_KactusAPI::LibraryInterface* libraryInterface,
                                     QWidget* parent):
    QWizard(parent),
    originalComponent_(component),
    workingComponent_(component),
    parameterFinder_(new AL_KactusAPI::ComponentParameterFinder(workingComponent_)),
    expressionFormatter_(new AL_KactusAPI::ExpressionFormatter(parameterFinder_)),
    referenceCounter_(new ParameterReferenceCounter(parameterFinder_))
    {
        setPixmap(QWizard::LogoPixmap, QPixmap(":resources/Res/hw-component.png"));
	    setWindowTitle(tr("Component Wizard for %1").arg(component->getVlnv().toString()));
        setWizardStyle(ModernStyle);
        resize(800, 1000);

        setOption(NoBackButtonOnStartPage, true);
        setOption(NoCancelButton, true);
        setOption(NoDefaultButton, true);
        setOption(HaveFinishButtonOnEarlyPages, true);

        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> parser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder_));

        AL_KactusAPI::BusInterfaceInterface* busInterface = AL_KactusAPI::BusInterfaceInterfaceFactory::createBusInterface(
            parameterFinder_, expressionFormatter_, parser, component, libraryInterface);

        ComponentWizardImportPage* importPage = new ComponentWizardImportPage(originalComponent_,
                                                                              designInterface,
                                                                              libraryInterface,
                                                                              parameterFinder_,
                                                                              expressionFormatter_,
                                                                              busInterface, this);

        ComponentWizardConclusionPage* conclusionPage = new ComponentWizardConclusionPage(originalComponent_, libraryInterface,
            expressionFormatter_, this);

        AL_KactusAPI::FileSetInterface* fileSetInterface = createFileSetInterface(parser);

        setPage(ComponentWizardPages::INTRO, new ComponentWizardIntroPage(originalComponent_, this));
        setPage(ComponentWizardPages::GENERAL, new ComponentWizardGeneralInfoPage(originalComponent_, this));
        setPage(ComponentWizardPages::FILE_DEPENDENCY, new ComponentWizardDependencyPage(
            originalComponent_, parameterFinder_, basePath, fileSetInterface, this));
        setPage(ComponentWizardPages::IMPORT, importPage);
        setPage(ComponentWizardPages::VIEWS, new ComponentWizardViewsPage(
            libraryInterface, parameterFinder_, expressionFormatter_, this));
        setPage(ComponentWizardPages::CONCLUSION, conclusionPage);

        connect(importPage, SIGNAL(componentChanged(QSharedPointer<AL_IPXACTModels::Component>)), 
            this, SLOT(onComponentChanged(QSharedPointer<AL_IPXACTModels::Component>)), Qt::UniqueConnection);

        connect(importPage, SIGNAL(componentChanged(QSharedPointer<AL_IPXACTModels::Component>)),
            conclusionPage, SLOT(onComponentChanged(QSharedPointer<AL_IPXACTModels::Component>)), Qt::UniqueConnection);

        connect(importPage, SIGNAL(increaseReferences(QString)),
            referenceCounter_.data(), SLOT(increaseReferenceCount(QString)), Qt::UniqueConnection);
        connect(importPage, SIGNAL(decreaseReferences(QString)),
            referenceCounter_.data(), SLOT(decreaseReferenceCount(QString)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizard::~ComponentWizard()
    //-----------------------------------------------------------------------------
    ComponentWizard::~ComponentWizard()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizard::getComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> ComponentWizard::getComponent()
    {
        return workingComponent_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizard::cleanupPage()
    //-----------------------------------------------------------------------------
    void ComponentWizard::cleanupPage(int id)
    {
        if (id == ComponentWizardPages::IMPORT)
        {
            workingComponent_ = originalComponent_;

            parameterFinder_->setComponent(workingComponent_);
        }

        QWizard::cleanupPage(id);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizard::onComponentChanged()
    //-----------------------------------------------------------------------------
    void ComponentWizard::onComponentChanged(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        workingComponent_ = component;

        parameterFinder_->setComponent(workingComponent_);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentWizard::createFileSetInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::FileSetInterface* ComponentWizard::createFileSetInterface(QSharedPointer<AL_KactusAPI::ExpressionParser> parser)
    {
        QSharedPointer<AL_KactusAPI::Validator::FileValidator> fileValidator(new AL_KactusAPI::Validator::FileValidator(parser));
        QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> fileSetValidator(new AL_KactusAPI::Validator::FileSetValidator(fileValidator, parser));

        AL_KactusAPI::FileInterface* newFileInterface = new AL_KactusAPI::FileInterface(fileValidator, parser, expressionFormatter_);
        AL_KactusAPI::FileBuilderInterface* newBuilderInterface = new AL_KactusAPI::FileBuilderInterface(parser, expressionFormatter_);

        AL_KactusAPI::FileSetInterface* newFileSetInterface = new AL_KactusAPI::FileSetInterface(
            fileSetValidator, parser, expressionFormatter_, newFileInterface, newBuilderInterface);

        return newFileSetInterface;
    }

}; // end of 'namespace AL_UI'