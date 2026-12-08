#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceWizard.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 25.11.2013
//
// Description:
// Wizard for generating bus interface from a set of ports.
//-----------------------------------------------------------------------------

#include "BusInterfaceWizard.h"




#include "BusInterfaceWizardIntroPage.h"
#include "BusInterfaceWizardGeneralOptionsPage.h"
#include "BusInterfaceWizardBusDefinitionPage.h"
#include "BusInterfaceWizardAbsDefinitionPage.h"
#include "BusInterfaceWizardPortMapPage.h"
#include "BusInterfaceWizardConclusionPage.h"












namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceWizard::BusInterfaceWizard()
    //-----------------------------------------------------------------------------
    BusInterfaceWizard::BusInterfaceWizard(QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<AL_IPXACTModels::BusInterface> busIf,
        AL_KactusAPI::LibraryInterface* handler, QStringList portNames, QWidget* parent, VLNV absDefVLNV,
        bool descriptionAsLogicalName) :
    QWizard(parent)
    {
        setWindowTitle(tr("Bus Interface Wizard"));
        setWizardStyle(ModernStyle);
        setOption(NoCancelButton, true);
        setOption(NoDefaultButton, true);
        setOption(HaveFinishButtonOnEarlyPages, false);
        resize(800, 800);

        QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));
        QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter(new AL_KactusAPI::ExpressionFormatter(parameterFinder));
        QSharedPointer<AL_KactusAPI::IPXactSystemVerilogParser> expressionParser(new AL_KactusAPI::IPXactSystemVerilogParser(parameterFinder));

        QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator(new AL_KactusAPI::Validator::ParameterValidator(
            expressionParser, component->getChoices()));

        BusInterfaceWizardAbsDefinitionPage::SignalNamingPolicy namingPolicy =
            BusInterfaceWizardAbsDefinitionPage::NAME;

        if (descriptionAsLogicalName)
        {
            namingPolicy = BusInterfaceWizardAbsDefinitionPage::DESCRIPTION;
        }

        AL_KactusAPI::BusInterfaceInterface* busInterface = AL_KactusAPI::BusInterfaceInterfaceFactory::createBusInterface(
            parameterFinder, expressionFormatter, expressionParser, component, handler);

        AL_KactusAPI::AbstractionTypeInterface* absTypeInterface = busInterface->getAbstractionTypeInterface();
        if (absTypeInterface)
        {
            AL_KactusAPI::PortMapInterface* portMapInterface = absTypeInterface->getPortMapInterface();
            if (portMapInterface)
            {
                BusInterfaceWizardGeneralOptionsPage* optionsPage = new BusInterfaceWizardGeneralOptionsPage(
                    component, busIf, handler, !absDefVLNV.isValid(), parameterFinder, expressionFormatter,
                    expressionParser, busInterface, this);

                connect(optionsPage, SIGNAL(increaseReferences(QString)),
                    this, SIGNAL(increaseReferences(QString)), Qt::UniqueConnection);
                connect(optionsPage, SIGNAL(decreaseReferences(QString)),
                    this, SIGNAL(decreaseReferences(QString)), Qt::UniqueConnection);

                setPage(PAGE_INTRO, new BusInterfaceWizardIntroPage(this));
                setPage(PAGE_GENERALOPTIONS, optionsPage);
                setPage(PAGE_BUSDEFINITION, new BusInterfaceWizardBusDefinitionEditorPage(
                    component, busIf, handler, absDefVLNV.isValid(), this));
                setPage(PAGE_ABSDEFINITION, new BusInterfaceWizardAbsDefinitionPage(
                    component, busIf, handler, portNames, this, absDefVLNV, expressionParser, namingPolicy));
                setPage(PAGE_PORTMAPS, new BusInterfaceWizardPortMapPage(component, busIf, handler, portNames,
                    expressionParser, parameterFinder, busInterface, portMapInterface, this));
                setPage(PAGE_SUMMARY, new BusInterfaceWizardConclusionPage(busIf, portNames, this));
            }
        }
    }

}; // end of 'namespace AL_UI'
