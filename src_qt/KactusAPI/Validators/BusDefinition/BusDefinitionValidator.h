//-----------------------------------------------------------------------------
// File: BusDefinitionValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 17.11.2015
//
// Description:
// Validator for ipxact:BusDefinition.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>






namespace AL_KactusAPI
{
namespace Validator
{

    //-----------------------------------------------------------------------------
    //! Validator for ipxact:BusDefinition.
    //-----------------------------------------------------------------------------
    //class IPXACTMODELS_EXPORT BusDefinitionValidator
    class AL_KactusAPI_EXPORT BusDefinitionValidator
    {
    public:

	    /*!
	     *  The constructor.
	     *
         *      @param [in] library             The library interface.
         *      @param [in] expressionParser    The expression parser to use.
	     */
        BusDefinitionValidator(AL_KactusAPI::LibraryInterface* library, QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser);

	    //! The destructor.
	    virtual ~BusDefinitionValidator();
    
        /*!
         *  Validates the given BusDefinition.
         *
         *      @param [in] BusDefinition           The BusDefinition to validate.
         *
         *      @return True, if the BusDefinition is valid IP-XACT, otherwise false.
         */
        virtual bool validate(QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const;

        /*!
         *  Finds possible errors in a BusDefinition and creates a list of them.
         *
         *      @param [out] errors         List of found errors.
         *      @param [in] BusDefinition   The BusDefinition whose errors to find.
         */
        virtual void findErrorsIn(QVector<QString>& errors, QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const;

    private:

	    // Disable copying.
	    BusDefinitionValidator(BusDefinitionValidator const& rhs);
	    BusDefinitionValidator& operator=(BusDefinitionValidator const& rhs);

        /*!
         *  Check if the extend value of the selected bus definition is valid.
         *
         *      @param [in] busDefinition   The selected bus definition.
         *
         *      @return True, if the extend value is valid, false otherwise.
         */
        bool extendIsValid(QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The library interface.
        AL_KactusAPI::LibraryInterface* library_;

        //! The expression parser to use.
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser_;

        //! The validator for parameters.
        QSharedPointer<ParameterValidator> parameterValidator_;
    };


} // namespace Validator
} // namespace AL_KactusAPI

