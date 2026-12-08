#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceInterfaceFactory.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 24.03.2021
//
// Description:
// Constructs the bus interface interface.
//-----------------------------------------------------------------------------
#include "BusInterfaceInterfaceFactory.h"
#include "PortAbstractionInterface.h"
#include "BusInterfaceInterface.h"
#include "AbstractionTypeInterface.h"
#include "TransparentBridgeInterface.h"
#include "PortMapInterface.h"
#include "FileSetInterface.h"
#include "FileInterface.h"
#include "FileBuilderInterface.h"
#include "MemoryMapInterface.h"
#include "ParametersInterface.h"
#include "PortsInterface.h"

namespace AL_KactusAPI
{

    namespace BusInterfaceInterfaceFactory
    {
        //-----------------------------------------------------------------------------
        // Function: BusInterfaceInterfaceFactory::createBusInterface()
        //-----------------------------------------------------------------------------
        BusInterfaceInterface* createBusInterface(
            QSharedPointer<ParameterFinder> parameterFinder, 
            QSharedPointer<ExpressionFormatter> expressionFormatter,
            QSharedPointer<ExpressionParser> expressionParser, 
            QSharedPointer<AL_IPXACTModels::Component> component,
            LibraryInterface* library)
        {
            QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator(
                new AL_KactusAPI::Validator::PortMapValidator(expressionParser, component->getPorts(), library));

            AbstractionTypeInterface* abstractionInterface = Details::createAbstractionTypeInterface(
                parameterFinder, expressionFormatter, expressionParser, portMapValidator, component, library);

            return Details::createCommonBusInterfaceItems(parameterFinder, expressionFormatter, expressionParser,
                component, library, portMapValidator, abstractionInterface);
        }

        namespace Details
        {

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createCommonBusInterfaceItems()
            //-----------------------------------------------------------------------------
            BusInterfaceInterface* createCommonBusInterfaceItems(
                QSharedPointer<ParameterFinder> parameterFinder, QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<AL_IPXACTModels::Component> component,
                LibraryInterface* library, QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                AbstractionTypeInterface* abstractionInterface)
            {
                FileSetInterface* fileSetInterface =
                    Details::createFileSetInterface(parameterFinder, expressionFormatter, expressionParser, component);
                fileSetInterface->setFileSets(component->getFileSets());

                QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator(new AL_KactusAPI::Validator::ParameterValidator(expressionParser,
                    component->getChoices()));

                ParametersInterface* parameterInterface =
                    Details::createParameterInterface(parameterValidator, expressionParser, expressionFormatter);

                MemoryMapInterface* mapInterface =
                    Details::createMapInterface(parameterFinder, expressionFormatter, expressionParser, parameterValidator, component);

                TransparentBridgeInterface* bridgeInterface =
                    Details::createBridgeInterface(expressionFormatter, expressionParser);

                QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator> busValidator(new AL_KactusAPI::Validator::BusInterfaceValidator(expressionParser,
                    component->getChoices(), component->getViews(), component->getPorts(), component->getAddressSpaces(),
                    component->getMemoryMaps(), component->getBusInterfaces(), component->getFileSets(),
                    component->getRemapStates(), portMapValidator, parameterValidator, library));

                BusInterfaceInterface* busInterface(new BusInterfaceInterface(busValidator, expressionParser,
                    expressionFormatter));

                busInterface->setFileSetInterface(fileSetInterface);
                busInterface->setMemoryMapInterface(mapInterface);
                busInterface->setAbstractionTypeInterface(abstractionInterface);
                busInterface->setTransparentBridgeInterface(bridgeInterface);
                busInterface->setParameterInterface(parameterInterface);

                busInterface->setBusInterfaces(component);
                return busInterface;
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createFileSetInterface()
            //-----------------------------------------------------------------------------
            FileSetInterface* createFileSetInterface(
                QSharedPointer<ParameterFinder> parameterFinder, QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<AL_IPXACTModels::Component> component)
            {
                QSharedPointer<AL_KactusAPI::Validator::FileValidator> fileValidator(new AL_KactusAPI::Validator::FileValidator(expressionParser));
                QSharedPointer<AL_KactusAPI::Validator::FileSetValidator> fileSetValidator(new AL_KactusAPI::Validator::FileSetValidator(fileValidator, expressionParser));

                FileInterface* fileInterface(new FileInterface(fileValidator, expressionParser, expressionFormatter));
                FileBuilderInterface* fileBuilderInterface(new FileBuilderInterface(expressionParser, expressionFormatter));

                FileSetInterface* fileSetInterface(new FileSetInterface(
                    fileSetValidator, expressionParser, expressionFormatter, fileInterface, fileBuilderInterface));

                fileSetInterface->setFileSets(component->getFileSets());

                return fileSetInterface;
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createMapInterface()
            //-----------------------------------------------------------------------------
            MemoryMapInterface* createMapInterface(
                QSharedPointer<ParameterFinder> parameterFinder, QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator,
                QSharedPointer<AL_IPXACTModels::Component> component)
            {
                QSharedPointer<AL_KactusAPI::Validator::EnumeratedValueValidator> enumValidator(new AL_KactusAPI::Validator::EnumeratedValueValidator(expressionParser));
                QSharedPointer<AL_KactusAPI::Validator::FieldValidator> fieldValidator(
                    new AL_KactusAPI::Validator::FieldValidator(expressionParser, enumValidator, parameterValidator));
                QSharedPointer<AL_KactusAPI::Validator::RegisterValidator> registerValidator(
                    new AL_KactusAPI::Validator::RegisterValidator(expressionParser, fieldValidator, parameterValidator));
                QSharedPointer<AL_KactusAPI::Validator::RegisterFileValidator> registerFileValidator(
                    new AL_KactusAPI::Validator::RegisterFileValidator(expressionParser, registerValidator, parameterValidator));

                QSharedPointer<AL_KactusAPI::Validator::AddressBlockValidator> blockValidator(
                    new AL_KactusAPI::Validator::AddressBlockValidator(expressionParser, registerValidator, registerFileValidator, parameterValidator));

                QSharedPointer<AL_KactusAPI::Validator::SubspaceMapValidator> subspaceValidator(
                    new AL_KactusAPI::Validator::SubspaceMapValidator(expressionParser, parameterValidator));

                QSharedPointer<AL_KactusAPI::Validator::MemoryMapValidator> memoryMapValidator(
                    new AL_KactusAPI::Validator::MemoryMapValidator(expressionParser, blockValidator, subspaceValidator, component));

                memoryMapValidator->componentChange(component);

                MemoryMapInterface* mapInterface =
                    new MemoryMapInterface(memoryMapValidator, expressionParser, expressionFormatter);

                mapInterface->setMemoryMaps(component);

                return mapInterface;
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createAbstractionTypeInterface()
            //-----------------------------------------------------------------------------
            AbstractionTypeInterface* createAbstractionTypeInterface(
                QSharedPointer<ParameterFinder> parameterFinder, QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                QSharedPointer<AL_IPXACTModels::Component> component, LibraryInterface* library)
            {
                PortMapInterface* portMapInterface = createPortMapInterface(parameterFinder, expressionFormatter,
                    expressionParser, portMapValidator, component);

                return createCommonAbstractionTypeInterface(
                    expressionParser, component, portMapValidator, library, portMapInterface);
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createCommonAbstractionTypeInterface()
            //-----------------------------------------------------------------------------
            AbstractionTypeInterface* createCommonAbstractionTypeInterface(
                QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<AL_IPXACTModels::Component> component,
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator, LibraryInterface* library,
                PortMapInterface* portMapInterface)
            {
                QSharedPointer<AL_KactusAPI::Validator::AbstractionTypeValidator> validator(
                    new AL_KactusAPI::Validator::AbstractionTypeValidator(expressionParser, component->getViews(), portMapValidator, library));
                // Changed: 10.09.2026 — Seed component context so LogAbstractionTypeError has real VLNV.
                validator->changeComponent(component, component->getViews(), component->getPorts());

                AbstractionTypeInterface* abstractionInterface(
                    new AbstractionTypeInterface(portMapInterface, validator, library));
                return abstractionInterface;
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createPortMapInterface()
            //-----------------------------------------------------------------------------
            PortMapInterface* createPortMapInterface(
                QSharedPointer<ParameterFinder> parameterFinder, QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                QSharedPointer<AL_IPXACTModels::Component> component)
            {
                QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator(new AL_KactusAPI::Validator::PortValidator(expressionParser, component->getViews()));

                PortsInterface* physicalPortInterface(new PortsInterface(portValidator, expressionParser, expressionFormatter));
                physicalPortInterface->setPorts(component);

                PortAbstractionInterface* logicalPortInterface(new PortAbstractionInterface());
                PortMapInterface* portMapInterface(new PortMapInterface(
                    portMapValidator, expressionParser, expressionFormatter, physicalPortInterface, logicalPortInterface));

                return portMapInterface;
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createBridgeInterface()
            //-----------------------------------------------------------------------------
            TransparentBridgeInterface* createBridgeInterface(
                QSharedPointer<ExpressionFormatter> expressionFormatter, QSharedPointer<ExpressionParser> expressionParser)
            {
                TransparentBridgeInterface* bridgeInterface(
                    new TransparentBridgeInterface(expressionParser, expressionFormatter));
                return bridgeInterface;
            }

            //-----------------------------------------------------------------------------
            // Function: BusInterfaceInterfaceFactory::createParameterInterface()
            //-----------------------------------------------------------------------------
            ParametersInterface* createParameterInterface(
                QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator, QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<ExpressionFormatter> expressionFormatter)
            {
                ParametersInterface* parameterInterface =
                    new ParametersInterface(validator, expressionParser, expressionFormatter);

                return parameterInterface;
            }

        }// end of 'namespace Details'

    } // end of 'namespace BusInterfaceInterfaceFactory'

} // end of 'namespace AL_KactusAPI'
