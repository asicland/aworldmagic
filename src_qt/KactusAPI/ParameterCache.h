//-----------------------------------------------------------------------------
// File: ParameterCache.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 06.09.2016
//
// Description:
// The cached implementation for finding parameters with the correct ID.
//-----------------------------------------------------------------------------

#pragma once



#include "ParameterFinder.h"
#include "ComponentParameterFinder.h"





namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    //! The cached implementation for finding parameters with the correct ID.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API ParameterCache : public QObject, public ComponentParameterFinder
    class AL_KactusAPI_EXPORT ParameterCache : public QObject, public ComponentParameterFinder
    {
        Q_OBJECT
    public:

    /*!
     *  Constructor.
     *
	 *    @param [in] component		The component which parameters are being searched for.
     */
    ParameterCache(QSharedPointer<const AL_IPXACTModels::Component> component);

    /*!
     *  Destructor.
     */
    ~ParameterCache() override = default;

    //! No copying
    ParameterCache(const ParameterCache& other) = delete;
    //! No assignment
    ParameterCache& operator=(const ParameterCache& other) = delete;
        // Changed: 02.11.2026 — Cache miss uses ComponentParameterFinder::getParameterWithID(),
        // which resolves a unique parameter name after the id search. Digit-leading tokens stay cached.
        /*!
         *  Get the parameter corresponding the id.
         *
         *  A cache miss uses the base lookup, so a unique parameter name matches when the token
         *  is not the parameterId. Tokens that start with a digit stay in the cache lookup.
         *
         *      @param [in] parameterId     The id of the parameter being searched for.
         *
         *      @return The cached parameter, the unique name match, or null.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> getParameterWithID(QStringView parameterId) const final;

        // Changed: 02.11.2026 — Cache miss uses ComponentParameterFinder::getParameterWithID(),
        // which resolves a unique parameter name after the id search. Digit-leading tokens stay cached.
        /*!
         *  Checks if a parameter with the given id exists.
         *
         *  A cache miss uses the base lookup, so a unique parameter name matches when the token
         *  is not the parameterId. Tokens that start with a digit stay in the cache lookup.
         *
         *      @param [in] id      The id to search for.
         *
         *      @return True, if the id is cached or the base lookup finds an id or a unique name.
         */
        bool hasId(QStringView id) const final;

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
         *  Set a new component for the parameter finder.
         *
         *      @param [in] component   The new component.
         */
        void setComponent(QSharedPointer<AL_IPXACTModels::Component const> component) final;
    
        /*!
         *  Registers a parameter model that can modify parameters for the finder.
         *
         *      @param [in] model   The model to register.
         */
        void registerParameterModel(QAbstractItemModel const* model) final;

    private slots:

        void resetCache(); 

    private:


        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Parameters available in the cache. Key is the parameterID.
	    QHash<QString, QSharedPointer<AL_IPXACTModels::Parameter> > availableParameters_;

    };

}; // end of 'namespace AL_KactusAPI'

