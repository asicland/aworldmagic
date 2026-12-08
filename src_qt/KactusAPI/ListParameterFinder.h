//-----------------------------------------------------------------------------
// File: ListParameterFinder.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 24.03.2015
//
// Description:
// The implementation for finding parameters from a list with the correct ID.
//-----------------------------------------------------------------------------

#pragma once

#include "ParameterFinder.h"








namespace AL_KactusAPI
{


    //-----------------------------------------------------------------------------
    //! The implementation for finding parameters from a list with the correct ID.
    //-----------------------------------------------------------------------------
    //class KACTUS2_API ListParameterFinder : public ParameterFinder
    class AL_KactusAPI_EXPORT ListParameterFinder : public ParameterFinder
    {

    public:

        /*!
         *  The constructor.
         */
        ListParameterFinder();

        /*!
         *  The Destructor.
         */
    ~ListParameterFinder() override = default;

    //! No copying
    ListParameterFinder(const ListParameterFinder& other) = delete;
    //! No assignment
    ListParameterFinder& operator=(const ListParameterFinder& other) = delete;
        // Changed: 06.11.2026 — After an id miss, resolve a unique parameter name.
        /*!
         *  Get the parameter with the given id.
         *
         *  A token that is not an id still matches when exactly one parameter in the list
         *  has that name. Digit-leading tokens are not names.
         *
         *      @param [in] parameterId     Id, or a unique parameter name, to search for.
         *
         *      @return The matching parameter, or null when nothing matches.
         */
         QSharedPointer<AL_IPXACTModels::Parameter> getParameterWithID(QStringView parameterId) const override;

        // Changed: 06.11.2026 — A unique parameter name counts as found.
        /*!
         *  Checks if a parameter with the given id exists.
         *
         *      @param [in] id      Id, or a unique parameter name, to search for.
         *
         *      @return True, if the parameter with the given id or unique name exists, otherwise false.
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
         *  Gets all of the ids of parameters in the list.
         *
         *      @return A list containing all of the ids.
         */
        QStringList getAllParameterIds() const override;

        /*!
         *  Gets the number of parameters in the list.
         *
         *      @return The number of parameters in the list.
         */
        int getNumberOfParameters() const noexcept override;

        /*!
         *  Set the parameter list.
         *
         *      @param [in] parameterList   [Description].
         */
        void setParameterList(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameterList) noexcept;
    
        /*!
         *  Registers a parameter model that can modify parameters for the finder.
         *
         *      @param [in] model   The model to register.
         */
        void registerParameterModel(QAbstractItemModel const* model) final;

    private:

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

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The parameters are searched from this list.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > parameterList_ =
 		       QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > >(new QList<QSharedPointer<AL_IPXACTModels::Parameter> >());
    };

}; // end of 'namespace AL_KactusAPI'

