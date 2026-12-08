//-----------------------------------------------------------------------------
// File: BusInterfaceInterfaceFactory.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 24.03.2021
//
// Description:
// Constructs the bus interface interface.
//-----------------------------------------------------------------------------

#pragma once

#include <KactusAPI/BuildOptionsH.h>
#include <KactusAPI/Validators/ValidateAliases.h>




namespace AL_KactusAPI
{
    class ExpressionParser;
    class ExpressionFormatter;
    class ParameterFinder;
    class LibraryInterface;
    class BusInterfaceInterface;
    class AbstractionTypeInterface;
    class ParametersInterface;
    class PortMapInterface;
    class TransparentBridgeInterface;
    class MemoryMapInterface;
    class FileSetInterface;

    namespace Validator
    {
        class PortMapValidator;
        class ParameterValidator;
    };

    //-----------------------------------------------------------------------------
    //! Constructs the bus interface interface.
    //-----------------------------------------------------------------------------
    namespace BusInterfaceInterfaceFactory
    {
        /*!
         *  Create the interface for accessing bus interfaces.
         *
         *      @param [in] parameterFinder         The parameter finder.
         *      @param [in] expressionFormatter     Formatter for expressions.
         *      @param [in] expressionParser        Parser for expressions.
         *      @param [in] component               The containing component.
         *      @param [in] library                 Interface for accessing the library.
         *
         *      @return Interface for accessing bus interfaces.
         */
    //    KACTUS2_API BusInterfaceInterface* createBusInterface(
        AL_KactusAPI_EXPORT BusInterfaceInterface* createBusInterface(
            QSharedPointer<ParameterFinder> parameterFinder,
            QSharedPointer<ExpressionFormatter> expressionFormatter,
            QSharedPointer<ExpressionParser> expressionParser,
            QSharedPointer<AL_IPXACTModels::Component> component,
            LibraryInterface* library);

        namespace Details
        {
            /*!
             *  Create the common items in an interface for accessing bus interfaces.
             *
             *      @param [in] parameterFinder         The parameter finder.
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *      @param [in] component               The containing component.
             *      @param [in] library                 Interface for accessing the library.
             *      @param [in] portMapValidator        Validator for port maps.
             *      @param [in] abstractionInterface    Interface for accessing abstraction types.
             *
             *      @return Interface for accessing bus interfaces.
             */
            BusInterfaceInterface* createCommonBusInterfaceItems(
                QSharedPointer<ParameterFinder> parameterFinder,
                QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<AL_IPXACTModels::Component> component,
                LibraryInterface* library,
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                AbstractionTypeInterface* abstractionInterface);

            /*!
             *  Create the interface for accessing file sets.
             *
             *      @param [in] parameterFinder         The parameter finder.
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *      @param [in] component               The containing component.
             *
             *      @return Interface for accessing file sets.
             */
            FileSetInterface* createFileSetInterface(QSharedPointer<ParameterFinder> parameterFinder,
                QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
             *  Create the interface for accessing memory maps.
             *
             *      @param [in] parameterFinder         The parameter finder.
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *      @param [in] parameterValidator      Validator for parameters.
             *      @param [in] component               The containing component.
             *
             *      @return Interface for accessing memory maps.
             */
            MemoryMapInterface* createMapInterface(QSharedPointer<ParameterFinder> parameterFinder,
                QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> parameterValidator,
                QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
             *  Create the interface for accessing abstraction types.
             *
             *      @param [in] parameterFinder         The parameter finder.
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *      @param [in] portMapValidator        The VLNV library.
             *      @param [in] component               The containing component.
             *      @param [in] library                 Interface for accessing the library.
             *
             *      @return Interface for accessing abstraction types.
             */
            AbstractionTypeInterface* createAbstractionTypeInterface(
                QSharedPointer<ParameterFinder> parameterFinder,
                QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                QSharedPointer<AL_IPXACTModels::Component> component,
                LibraryInterface* library);

            /*!
             *  Create the common properties of an abstraction type interface.
             *
             *      @param [in] expressionParser    Parser for expressions.
             *      @param [in] component           The containing component.
             *      @param [in] portMapValidator    Validator for port maps.
             *      @param [in] library             The VLNV library.
             *      @param [in] portMapInterface    Interface for accessing the port maps.
             *
             *      @return Interface for accessing the abstraction types.
             */
            AbstractionTypeInterface* createCommonAbstractionTypeInterface(
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<AL_IPXACTModels::Component> component,
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                LibraryInterface* library,
                PortMapInterface* portMapInterface);

            /*!
             *  Create the interface for accessing port maps.
             *
             *      @param [in] parameterFinder         The parameter finder.
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *      @param [in] portMapValidator        Validator for port maps.
             *      @param [in] component               The containing component.
             *
             *      @return Interface for accessing port maps.
             */
            PortMapInterface* createPortMapInterface(
                QSharedPointer<ParameterFinder> parameterFinder,
                QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> portMapValidator,
                QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
             *  Create the interface for accessing transparent bridges.
             *
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *
             *      @return Interface for accessing transparent bridges.
             */
            TransparentBridgeInterface* createBridgeInterface(QSharedPointer<ExpressionFormatter> expressionFormatter,
                QSharedPointer<ExpressionParser> expressionParser);

            /*!
             *  Create the interface for accessing parameters.
             *
             *      @param [in] validator               Validator for parameters.
             *      @param [in] expressionFormatter     Formatter for expressions.
             *      @param [in] expressionParser        Parser for expressions.
             *
             *      @return The interface for accessing parameters.
             */
            ParametersInterface* createParameterInterface(QSharedPointer<AL_KactusAPI::Validator::ParameterValidator> validator,
                QSharedPointer<ExpressionParser> expressionParser,
                QSharedPointer<ExpressionFormatter> expressionFormatter);
        };
    }

} // end of 'namespace AL_KactusAPI'


