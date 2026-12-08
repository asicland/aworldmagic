//-----------------------------------------------------------------------------
// File: ComponentAndInstantiationsParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 02.04.2020
//
// Description:
// The implementation for finding parameters from the full component with the correct ID.
//-----------------------------------------------------------------------------

#pragma once



#include "ComponentParameterFinder.h"



namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! The implementation for finding parameters from the full component with the correct ID.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API ComponentAndInstantiationsParameterFinder : public ComponentParameterFinder
    class AL_KactusAPI_EXPORT ComponentAndInstantiationsParameterFinder : public ComponentParameterFinder
    {

    public:

        /*!
         *  Constructor.
         *
	     *      @param [in] component		The component which parameters are being searched for.
         */
        explicit ComponentAndInstantiationsParameterFinder(QSharedPointer<AL_IPXACTModels::Component const> component) noexcept;

        //! No copying. No assignment.
        ComponentAndInstantiationsParameterFinder(const ComponentAndInstantiationsParameterFinder& other) = delete;
        ComponentAndInstantiationsParameterFinder& operator=(const ComponentAndInstantiationsParameterFinder& other)
            = delete;

        /*!
         *  Destructor.
         */
         ~ComponentAndInstantiationsParameterFinder() final = default;

        /*!
         *  Gets all of the ids of components parameters.
         *
         *      @return A list containing all of the ids.
         */
         QStringList getAllParameterIds() const final;

        /*!
         *  Gets the number of parameters in the component.
         *
         *      @return The number of parameters in the component.
         */
         int getNumberOfParameters() const final;

        /*!
         *  Get all the instantiation parameters.
         *
         *      @return The instantiation parameters.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > allInstantiationsParameters() const;

    private:

	    /*!
	     *  Get the selected parameter.
         *
         *      @param [in] parameterId     ID of the selected parameter.
         *
         *      @return The selected parameter.
         */
	     QSharedPointer<AL_IPXACTModels::Parameter> searchParameter(QStringView parameterId) const final;
    };

}; // end of 'namespace AL_KactusAPI'

