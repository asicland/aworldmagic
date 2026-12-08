//-----------------------------------------------------------------------------
// File: AL_IPXACTModels::DesignConfigurationInstantiationParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 05.05.2017
//
// Description:
// For finding parameters with the correct ID.
//-----------------------------------------------------------------------------

#pragma once

//#include "AL_KactusAPI::ParameterFinder.h"


class AbstractParameterModel;
class AL_IPXACTModels::DesignConfigurationInstantiation;

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! The implementation for finding parameters with the correct ID.
    //-----------------------------------------------------------------------------
    class DesignConfigurationInstantiationParameterFinder : public AL_KactusAPI::ParameterFinder
    {

    public:

        /*!
         *  Constructor.
         *
	     *      @param [in] designConfigurationInstantiation		The element which parameters are being searched for.
         */
        DesignConfigurationInstantiationParameterFinder
            (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation const> designConfigurationInstantiation);

        /*!
         *  Destructor.
         */
        ~DesignConfigurationInstantiationParameterFinder();

        // Changed: 07.10.2026 — Match ParameterFinder::getParameterWithID(QStringView).
        /*!
         *  Get the parameter with the given id.
         *
         *      @param [in] parameterId     The id of the parameter being searched for.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> getParameterWithID(QStringView parameterId) const final;

        // Changed: 07.10.2026 — Match ParameterFinder::hasId(QStringView).
        /*!
         *  Checks if a parameter with the given id exists.
         *
         *      @param [in] id      The id to search for.
         *
         *      @return True, if the parameter with the given id exists, otherwise false.
         */
        bool hasId(QStringView id) const final;

        // Changed: 07.10.2026 — Match ParameterFinder::nameForId(QStringView).
        /*!
         *  Finds the name of the parameter with the given id.
         *
         *      @param [in] id      The id to search for.
         *
         *      @return The name of the parameter.
         */
        QString nameForId(QStringView id) const final;

        // Changed: 07.10.2026 — Match ParameterFinder::valueForId(QStringView).
        /*!
         *  Finds the value of the parameter with the given id.
         *
         *      @param [in] id      The id of the parameter to search for.
         *
         *      @return The value of the parameter.
         */
        QString valueForId(QStringView id) const final;

        /*!
         *  Gets all of the ids of design configuration instantiation parameters.
         *
         *      @return A list containing all of the ids.
         */
        virtual QStringList getAllParameterIds() const;

        /*!
         *  Gets the number of design configuration instantiation in the component.
         *
         *      @return The number of design configuration instantiation in the component.
         */
        virtual int getNumberOfParameters() const;

        /*!
         *  Sets a new component for the parameter finder.
         */
        virtual void setDesignConfigurationInstantiation
            (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation const> DesignConfigurationInstantiation);
    
        /*!
         *  Registers a parameter model that can modify parameters for the finder.
         *
         *      @param [in] model   The model to register.
         */
        virtual void registerParameterModel(QAbstractItemModel const* model);

    private:

	    //! No copying
        DesignConfigurationInstantiationParameterFinder(const DesignConfigurationInstantiationParameterFinder& other);
	    //! No assignment
        DesignConfigurationInstantiationParameterFinder& operator=(const DesignConfigurationInstantiationParameterFinder& other);

        // Changed: 07.10.2026 — Search key is QStringView, same as the public finder overrides.
	    /*!
	     *  Returns a parameter corresponding given id, if any exists.
	    */
	    QSharedPointer<AL_IPXACTModels::Parameter> searchParameter(QStringView parameterId) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The parameters are searched from this component instantiation.
        QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation const> designConfigurationInstantiation_;
    };

}; // end of 'namespace AL_UI'

