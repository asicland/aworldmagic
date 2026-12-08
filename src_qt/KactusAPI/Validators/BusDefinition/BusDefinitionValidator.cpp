#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusDefinitionValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 17.11.2015
//
// Description:
// Validator for ipxact:BusDefinition.
//-----------------------------------------------------------------------------
#include "BusDefinitionValidator.h"


namespace AL_KactusAPI
{

    namespace Validator
    {

    //-----------------------------------------------------------------------------
    // Function: BusDefinitionValidator::BusDefinitionValidator()
    //-----------------------------------------------------------------------------
    BusDefinitionValidator::BusDefinitionValidator(AL_KactusAPI::LibraryInterface* library,
        QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser):
    library_(library),
    expressionParser_(expressionParser),
    parameterValidator_(new ParameterValidator(expressionParser, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > >()))
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusDefinitionValidator::~BusDefinitionValidator()
    //-----------------------------------------------------------------------------
    BusDefinitionValidator::~BusDefinitionValidator()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusDefinitionValidator::validate()
    //-----------------------------------------------------------------------------
    bool BusDefinitionValidator::validate(QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const
    {
        if (busDefinition->getVlnv().isValid() == false)
	    {
		    return false;
	    }

        if (!extendIsValid(busDefinition))
        {
            return false;
        }
    
        bool validMasters = false;
        expressionParser_->parseExpression(busDefinition->getMaxMasters(), &validMasters);
        if (validMasters == false)
	    {
		    return false;
	    }
    
        bool validSlaves = false;
        expressionParser_->parseExpression(busDefinition->getMaxSlaves(), &validSlaves);
        if (validSlaves == false)
	    {
		    return false;
	    }

 	    foreach (QSharedPointer<AL_IPXACTModels::Parameter> currentParameter, *busDefinition->getParameters())
	    {
            if (parameterValidator_->validate(currentParameter) == false)
		    {
			    return false;
		    }
	    }

	    return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusDefinitionValidator::extendIsValid()
    //-----------------------------------------------------------------------------
    bool BusDefinitionValidator::extendIsValid(QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const
    {
        VLNV extendVLNV = busDefinition->getExtends();
        return extendVLNV.isEmpty() ||
            (library_->getModelReadOnly(extendVLNV) && extendVLNV.getType() == VLNV::BUSDEFINITION);
    }

    //-----------------------------------------------------------------------------
    // Function: BusDefinitionValidator::findErrorsIn()
    //-----------------------------------------------------------------------------
    void BusDefinitionValidator::findErrorsIn(QVector<QString>& errors,
        QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const
    {
        QString context = QObject::tr("containing bus definition");
	    if (busDefinition->getVlnv().isValid(errors, context))
        {
            context = QObject::tr("bus definition %1").arg(busDefinition->getVlnv().toString());
        }

        if (!extendIsValid(busDefinition))
        {
            errors.append(QObject::tr("Extend VLNV '%1' is not valid within %2.").arg(
                busDefinition->getExtends().toString(), context));
        }

        bool mastersValid = false;
        expressionParser_->parseExpression(busDefinition->getMaxMasters(), &mastersValid);
	    if (mastersValid == false)
	    {
		    errors.append(QObject::tr("MaxMasters '%1' is not a valid expression within %2.").arg(
                busDefinition->getMaxMasters(), context));
	    }
    
        bool slavesValid = false;
	    expressionParser_->parseExpression(busDefinition->getMaxSlaves(), &slavesValid);
        if (slavesValid == false)
	    {
		    errors.append(QObject::tr("MaxSlaves '%1' is not a valid expression within %2.").arg(
                busDefinition->getMaxSlaves(), context));
	    }

        foreach (QSharedPointer<AL_IPXACTModels::Parameter> currentParameter, *busDefinition->getParameters())
        {
            parameterValidator_->findErrorsIn(errors, currentParameter, context);
        }
    }


    } // namespace Validator

} // namespace AL_KactusAPI
