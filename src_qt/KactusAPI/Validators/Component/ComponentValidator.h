//-----------------------------------------------------------------------------
// File: ComponentValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 14.12.2015
//
// Description:
// Validator for the ipxact:component.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>


namespace AL_KactusAPI
{
    class LibraryInterface;
}

namespace AL_KactusAPI
{
    namespace Validator
    {
        class AssertionValidator;
        class BusInterfaceValidator;
        class IndirectInterfaceValidator;
        class ChannelValidator;
        class RemapStateValidator;
        class AddressSpaceValidator;
        class MemoryMapValidator;
        class ViewValidator;
        class InstantiationsValidator;
        class PortValidator;
        class ComponentGeneratorValidator;
        class ChoiceValidator;
        class FileSetValidator;
        class CPUValidator;
        class OtherClockDriverValidator;
        class PortMapValidator;

        //-----------------------------------------------------------------------------
        //! Validator for the ipxact:component.
        //-----------------------------------------------------------------------------
        //class IPXACTMODELS_EXPORT ComponentValidator
        class AL_KactusAPI_EXPORT ComponentValidator
        {
        public:

            /*!
                *  The constructor.
                *
                *      @param [in] parser      The used expression parser.
                *      @param [in] library     The used library interface.
                */
            ComponentValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> parser, AL_KactusAPI::LibraryInterface* library);

	        //! The destructor.
	        ~ComponentValidator() = default;
    
            /*!
                *  Validates the given component.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the component is valid IP-XACT, otherwise false.
                */
            bool validate(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the component vlnv is valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the vlnv is valid, otherwise false.
                */
            bool hasValidVLNV(QSharedPointer<AL_IPXACTModels::Component> component) const;

            /*!
                *  Check if the contained bus interfaces are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the bus interfaces are valid, otherwise false.
                */
            bool hasValidBusInterfaces(QSharedPointer<AL_IPXACTModels::Component> component);
   
            /*!
                *  Check if the contained indirect interfaces are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the indirect interfaces are valid, otherwise false.
                */     
            bool hasValidIndirectInterfaces(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained channels are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the channels are valid, otherwise false.
                */
            bool hasValidChannels(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained remap states are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the remap states are valid, otherwise false.
                */
            bool hasValidRemapStates(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained address spaces are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the address spaces are valid, otherwise false.
                */
            bool hasValidAddressSpaces(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained memory maps are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the memory maps are valid, otherwise false.
                */
            bool hasValidMemoryMaps(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained views are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the views are valid, otherwise false.
                */
            bool hasValidViews(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained component instantiations are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the component instantiations are valid, otherwise false.
                */
            bool hasValidComponentInstantiations(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained design instantiations are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the design instantiations are valid, otherwise false.
                */
            bool hasValidDesignInstantiations(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained design configuration instantiations are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the design configuration instantiations are valid, otherwise false.
                */
            bool hasValidDesignConfigurationInstantiations(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained ports are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the ports are valid, otherwise false.
                */
            bool hasValidPorts(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained component generators are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the component generators are valid, otherwise false.
                */
            bool hasValidComponentGenerators(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained choices are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the choices are valid, otherwise false.
                */
            bool hasValidChoices(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained file sets are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the file sets are valid, otherwise false.
                */
            bool hasValidFileSets(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained CPUs are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the CPUs are valid, otherwise false.
                */
            bool hasValidCPUs(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained other clock drivers are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the other clock drivers are valid, otherwise false.
                */
            bool hasValidOtherClockDrivers(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the reset types of the selected component are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the reset types are valid, otherwise false.
                */
            bool hasValidResetTypes(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if a single reset type is valid.
                *
                *      @param [in] resetType   The selected reset type.
                *      @param [in] resetTypes  The reset types of the containing component.
                *
                *      @return True, if the reset type is valid, otherwise false.
                */
            bool singleResetTypeIsValid(QSharedPointer<AL_IPXACTModels::ResetType> resetType,
                QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ResetType> > > resetTypes) const;

            /*!
                *  Check if the contained parameters are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the parameters are valid, otherwise false.
                */
            bool hasValidParameters(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Check if the contained assertions are valid.
                *
                *      @param [in] component   The selected component.
                *
                *      @return True, if the assertions are valid, otherwise false.
                */
            bool hasValidAssertions(QSharedPointer<AL_IPXACTModels::Component> component);

            /*!
                *  Locate errors within a component.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                */
            void findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component);

        private:

	        // Disable copying.
	        ComponentValidator(ComponentValidator const& rhs);
	        ComponentValidator& operator=(ComponentValidator const& rhs);

            /*!
                *  Find errors in component VLNV.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                */
            void findErrorsInVLNV(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component) const;

            /*!
                *  Find errors in bus interfaces.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInBusInterface(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in indirect interfaces.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInIndirectInterfaces(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component, QString const& context);

            /*!
                *  Find errors in channels.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInChannels(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in remap states.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInRemapStates(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in address spaces.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInAddressSpaces(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in memory maps.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInMemoryMaps(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in views.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInViews(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component, QString const& context)
                const;

            /*!
                *  Find errors in component instantiations.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInComponentInstantiations(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in design instantiations.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInDesignInstantiations(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in design configuration instantiations.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInDesignConfigurationInstantiations(QVector<QString>& errors,
                QSharedPointer<AL_IPXACTModels::Component> component, QString const& context) const;

            /*!
                *  Find errors in ports.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInPorts(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component, QString const& context)
                const;

            /*!
                *  Find errors in component generators.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInComponentGenerators(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in choices.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInChoices(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component, QString const& context)
                const;

            /*!
                *  Find errors in file sets.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInFileSets(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in CPUs.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInCPUs(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component, QString const& context)
                const;

            /*!
                *  Find errors in other clock drivers.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInOtherClockDrivers(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in reset types.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInResetTypes(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in parameters.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInParameters(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Find errors in assertions.
                *
                *      @param [in] errors      List of found errors.
                *      @param [in] component   The selected component.
                *      @param [in] context     Context to help locate the error.
                */
            void findErrorsInAssertions(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& context) const;

            /*!
                *  Change the used component.
                *
                *      @param [in] newComponent    The new component.
                */
            void changeComponent(QSharedPointer<AL_IPXACTModels::Component> newComponent);
    
            //-----------------------------------------------------------------------------
            // Data.
            //-----------------------------------------------------------------------------

            //! The last validated component.
            QSharedPointer<AL_IPXACTModels::Component> component_;

            //! The used bus interface validator.
            QSharedPointer<BusInterfaceValidator> busInterfaceValidator_;

            //! The used indirect interface validator.
            QSharedPointer<IndirectInterfaceValidator> indirectInterfaceValidator_;

            //! The used channel validator.
            QSharedPointer<ChannelValidator> channelValidator_;

            //! The used remap state validator.
            QSharedPointer<RemapStateValidator> remapStateValidator_;

            //! The used address space validator.
            QSharedPointer<AddressSpaceValidator> addressSpaceValidator_;
    
            //! The used memory map validator.
            QSharedPointer<MemoryMapValidator> memoryMapValidator_;

            //! The used view validator.
            QSharedPointer<ViewValidator> viewValidator_;

            //! The used instantiations validator.
            QSharedPointer<InstantiationsValidator> instantiationsValidator_;

            //! The used port validator.
            QSharedPointer<PortValidator> portValidator_;

            //! The used component generator validator.
            QSharedPointer<ComponentGeneratorValidator> generatorValidator_;

            //! The used choice validator.
            QSharedPointer<ChoiceValidator> choiceValidator_;

            //! The used file set validator.
            QSharedPointer<FileSetValidator> fileSetValidator_;

            //! The used CPU validator.
            QSharedPointer<CPUValidator> cpuValidator_;

            //! The used other clock driver validator.
            QSharedPointer<OtherClockDriverValidator> otherClockDriverValidator_;

            //! The used parameter validator.
            QSharedPointer<ParameterValidator> parameterValidator_;

            //! The used assertion validator.
            QSharedPointer<AssertionValidator> assertionValidator_;

            QSharedPointer<PortMapValidator> _PortMapvalidator;
        };


        } // namespace Validator
} // namespace AL_KactusAPI

