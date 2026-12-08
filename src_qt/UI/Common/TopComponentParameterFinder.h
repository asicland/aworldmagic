//-----------------------------------------------------------------------------
// File: TopComponentParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 18.03.2015
//
// Description:
// Parameter finder for design top component.
//-----------------------------------------------------------------------------

#pragma once






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Parameter finder for design top component.
    //-----------------------------------------------------------------------------
    class TopComponentParameterFinder : public AL_KactusAPI::ParameterFinder
    {
    public:

        /*!
         *  Constructor.
         *
         *      @param [in] component   The component which parameters are being searched for.
         */
        explicit TopComponentParameterFinder(QSharedPointer<AL_IPXACTModels::Component> component);

    /*!
     *  Destructor.
     */
    ~TopComponentParameterFinder() final = default;

    //! No copying
    TopComponentParameterFinder(const TopComponentParameterFinder& other) = delete;

    //! No assignment
    TopComponentParameterFinder& operator=(const TopComponentParameterFinder& other) = delete;
        // Changed: 06.11.2026 — After an id miss, resolve a unique parameter name.
        /*!
         *  Get the parameter with the given id.
         *
         *  A token that is not an id still matches when exactly one searched parameter
         *  has that name. Digit-leading tokens are not names.
         *
         *      @param [in] parameterId     Id, or a unique parameter name, to search for.
         *
         *      @return The matching parameter, or an empty parameter when nothing matches.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> getParameterWithID(QStringView parameterId) const final;

        // Changed: 06.11.2026 — A unique parameter name counts as found.
        /*!
         *  Checks if a parameter with the given id exists.
         *
         *      @param [in] id      Id, or a unique parameter name, to search for.
         *
         *      @return True, if the parameter with the given id or unique name exists, otherwise false.
         */
        bool hasId(QStringView id) const final;

        /*!
         *  Finds the name of the parameter with the given id.
         *
         *      @param [in] id      The id to search for.
         *
         *      @return The name of the parameter.
         */
        QString nameForId(QStringView id) const final;

        /*!
         *  Finds the value of the parameter with the given id.
         *
         *      @param [in] id      The id of the parameter to search for.
         *
         *      @return The value of the parameter.
         */
        QString valueForId(QStringView id) const final;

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
        void setComponent(QSharedPointer<AL_IPXACTModels::Component> component);

        /*!
         *  Sets the active view to use for the component.
         *
         *      @param [in] view   The name of the active view.
         */
        void setActiveView(QSharedPointer<AL_IPXACTModels::View> view);
    
        /*!
         *  Registers a parameter model that can modify parameters for the finder.
         *
         *      @param [in] model   The model to register.
         */
        void registerParameterModel(QAbstractItemModel const* model) final;

    private:


        /*!
         *  Returns the parameter with the given id from the component and the active view.
         *  Added: 06.11.2026
         *
         *      @param [in] parameterId     The id to search for.
         *
         *      @return The parameter, or null when the id is missing.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> FindParameterById(QStringView parameterId) const;

        /*!
         *  Returns the parameter whose name equals parameterName when exactly one parameter has that name.
         *  Added: 06.11.2026
         *
         *  Digit-leading tokens are not names. A duplicated name is left unresolved so the caller
         *  does not bind an expression token to the wrong parameter.
         *
         *      @param [in] parameterName   Expression token to compare with parameter names.
         *
         *      @return The unique named parameter, or null when the name is missing or duplicated.
         */
        QSharedPointer<AL_IPXACTModels::Parameter> FindUniqueParameterByName(QStringView parameterName) const;

        /*!
         *  Finds all the parameters in the active view.
         *
         *      @return The parameters in active view.
         */
        QList<QSharedPointer<AL_IPXACTModels::Parameter> > activeViewParameters() const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The parameters are searched from this component.
        QSharedPointer<AL_IPXACTModels::Component> component_;

        //! The active view of the component.
        QSharedPointer<AL_IPXACTModels::View> activeView_;
    };

}; // end of 'namespace AL_UI'

