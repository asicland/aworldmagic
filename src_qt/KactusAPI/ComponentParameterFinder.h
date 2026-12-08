//-----------------------------------------------------------------------------
// File: ComponentParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 15.01.2015
//
// Description:
// The implementation for finding parameters with the correct ID.
//-----------------------------------------------------------------------------

#pragma once

#include <KactusAPI/BuildOptionsH.h>


#include "ParameterFinder.h"



class AbstractParameterModel;

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! The implementation for finding parameters with the correct ID.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API ComponentParameterFinder : public ParameterFinder
    class AL_KactusAPI_EXPORT ComponentParameterFinder : public ParameterFinder
    {

    public:

        /*!
         *  Constructor.
         *
	     *      @param [in] component		The component which parameters are being searched for.
         */
        explicit ComponentParameterFinder(QSharedPointer<AL_IPXACTModels::Component const> component) noexcept;

        //! No copying
        ComponentParameterFinder(const ComponentParameterFinder& other) = delete;

        //! No assignment
        ComponentParameterFinder& operator=(const ComponentParameterFinder& other) = delete;

        /*!
         *  Destructor.
         */
    ~ComponentParameterFinder() override = default;

        // Changed: 02.11.2026 — After the id search misses, return the parameter whose name
        // uniquely equals parameterId. Tokens that start with a digit are not matched by name.
        /*!
         *  Get the parameter with the given id.
         *
         *  When no id matches and parameterId does not start with a digit, a parameter whose
         *  name equals parameterId is returned only if that name is unique. The id search stays
         *  in searchParameter() so a subclass can include its own ids before this name fallback.
         *
         *      @param [in] parameterId     The id of the parameter being searched for.
         *
         *      @return The parameter, or null when neither the id nor a unique name matches.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> getParameterWithID(QStringView parameterId) const override;

        // Changed: 02.11.2026 — True when getParameterWithID() finds an id or a unique parameter name.
        /*!
         *  Checks if a parameter with the given id exists.
         *
         *  Also true when id is not found and exactly one parameter name equals id.
         *  Tokens that start with a digit are matched by id only.
         *
         *      @param [in] id      The id to search for.
         *
         *      @return True, if the parameter with the given id or a unique matching name exists.
         */
        bool hasId(QStringView id) const override;

        /*!
         *  Finds the name of the parameter with the given id.
         *
         *      @param [in] id      The id to search for.
         *
         *      @return The name of the parameter.
         */
         QString nameForId(QStringView id) const override;

        /*!
         *  Finds the value of the parameter with the given id.
         *
         *      @param [in] id      The id of the parameter to search for.
         *
         *      @return The value of the parameter.
         */
        QString valueForId(QStringView id) const override;

        /*!
         *  Gets all of the ids of components parameters.
         *
         *      @return A list containing all of the ids.
         */
        virtual QStringList getAllParameterIds() const override;

        /*!
         *  Gets the number of parameters in the component.
         *
         *      @return The number of parameters in the component.
         */
        virtual int getNumberOfParameters() const override;

        /*!
        *  Registers a parameter model that can modify parameters for the finder.
        *
        *      @param [in] model   The model to register.
        */
        virtual void registerParameterModel(QAbstractItemModel const* model) override;

        /*!
         *  Set a new component for the parameter finder.
         *
         *      @param [in] component   The new component.
         */
        virtual void setComponent(QSharedPointer<AL_IPXACTModels::Component const> component);

        /*!
         *  Returns all the parameters in component address spaces.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allAddressSpaceParameters() const;

        /*!
         *  Finds all the parameters in component bus interfaces.
         *
         *      @return The parameters in all bus interfaces.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allBusInterfaceParameters() const;
    
        /*!
         *  Returns all the parameters in component cpus.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allCpuParameters() const;
    
        /*!
         *  Returns all the parameters in component generators.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allGeneratorParameters() const;

        /*!
         *  Finds all the parameters in component registers.
         *
         *      @return The parameters in all registers.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allRegisterParameters() const;

        /*!
         *  Get all the parameters in indirect interfaces.
         *
         *      @return The parameters in indirect interfaces.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allIndirectInterfacesParameters() const;

    protected:

        /*!
         *  Returns a parameter corresponding given id, if any exists.
         */
        virtual QSharedPointer<AL_IPXACTModels::Parameter> searchParameter(QStringView parameterId) const;

        /*!
         *  Get the component.
         *
         *      @return The contained component.
         */
        QSharedPointer<const AL_IPXACTModels::Component> getComponent() const noexcept;

    private:
    
        /*!
         *  Returns the parameter whose name equals parameterName when exactly one parameter has that name.
         *
         *  Digit-leading tokens are not names. Added: 02.11.2026
         *
         *      @param [in] parameterName   Expression token to compare with parameter names.
         *
         *      @return The unique named parameter, or null when the name is missing or duplicated.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> findUniqueParameterByName(QStringView parameterName) const;

        /*!
         *  Returns number of parameters in bus interfaces.
         */
        int busInterfaceParameterCount() const;
    
        /*!
         *  Returns number of parameters in registers.
         */
        int registerParameterCount() const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The parameters are searched from this component.
        QSharedPointer<AL_IPXACTModels::Component const> component_;
    };

} // end of 'namespace AL_KactusAPI'

