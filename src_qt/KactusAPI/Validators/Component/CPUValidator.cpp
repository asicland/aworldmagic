#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: CPUValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 18.11.2015
//
// Description:
// Validator for ipxact:CPU.
//-----------------------------------------------------------------------------

#include "CPUValidator.h"









namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: CPUValidator::CPUValidator()
//-----------------------------------------------------------------------------
CPUValidator::CPUValidator(QSharedPointer<ParameterValidator> parameterValidator,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser,
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > addressSpaces):
parameterValidator_(parameterValidator),
    expressionParser_(expressionParser),
    addressSpaces_(addressSpaces)
{

}

//-----------------------------------------------------------------------------
// Function: CPUValidator::componentChange()
//-----------------------------------------------------------------------------
void CPUValidator::componentChange(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AddressSpace> > > newAddressSpaces)
{
    addressSpaces_ = newAddressSpaces;
}

//-----------------------------------------------------------------------------
// Function: CPUValidator::validate()
//-----------------------------------------------------------------------------
bool CPUValidator::validate(QSharedPointer<AL_IPXACTModels::Cpu> cpu) const
{
	if (!hasValidName( cpu->name()))
	{
		return false;
	}

	bool isValidPresence = false;
    expressionParser_->parseExpression(cpu->getIsPresent(), &isValidPresence);
    if (isValidPresence == false)
	{
		return false;
	}

    if (!hasValidAddressSpaceReferences(cpu))
    {
        return false;
    }


	for (QSharedPointer<AL_IPXACTModels::Parameter> const& currentPara : *cpu->getParameters())
	{
		if (!parameterValidator_->hasValidValue(currentPara))
		{
			return false;
		}
	}

	return true;
}

//-----------------------------------------------------------------------------
// Function: CPUValidator::hasValidAddressSpaceReferences()
//-----------------------------------------------------------------------------
bool CPUValidator::hasValidAddressSpaceReferences(QSharedPointer<AL_IPXACTModels::Cpu> cpu) const
{
    if (cpu->getAddressSpaceReferences()->count() < 1)
    {
        return false;
    }

    for (QSharedPointer<AL_IPXACTModels::Cpu::AddressSpaceRef> currentRef : *cpu->getAddressSpaceReferences())
    {
        if (!isValidAddressSpaceReference(currentRef->getAddressSpaceRef()))
        {
            return false;
        }
        
	    bool isValidPresence = false;
        expressionParser_->parseExpression(currentRef->getIsPresent(), &isValidPresence);
        if (isValidPresence == false)
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: CPUValidator::findErrorsIn()
//-----------------------------------------------------------------------------
void CPUValidator::findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::Cpu> cpu,
    QString const& context) const
{
	if (!hasValidName(cpu->name()))
	{
        errors.append(QObject::tr("Invalid name '%1' set for CPU within %2.").arg(cpu->name()).arg(context));
	}

	bool isValidPresence = false;
    expressionParser_->parseExpression(cpu->getIsPresent(), &isValidPresence);
	if (isValidPresence == false)
	{
		errors.append(QObject::tr("Is present expression '%1' in cpu %2 is invalid.").arg(
            cpu->getIsPresent(), cpu->name()));
	}
	
	if (cpu->getAddressSpaceReferences()->count() < 1)
	{
		errors.append(QObject::tr("No address space reference set for CPU %1 within %2.")
            .arg(cpu->name()).arg(context));
	}

	for (QSharedPointer<AL_IPXACTModels::Cpu::AddressSpaceRef> const& currentRef : *cpu->getAddressSpaceReferences())
	{
        if (!isValidAddressSpaceReference(currentRef->getAddressSpaceRef()))
        {
            errors.append(QObject::tr("Address space '%1' referenced within cpu %2 not found.").arg(
                currentRef->getAddressSpaceRef(), cpu->name()));
        }
		
        
	    bool isValidPresence = false;
        expressionParser_->parseExpression(currentRef->getIsPresent(), &isValidPresence);
		if (isValidPresence == false)
		{
			errors.append(QObject::tr(
                "Is present expression '%1' for address space reference %2 in cpu %3 is invalid."
				).arg(currentRef->getIsPresent(), currentRef->getAddressSpaceRef(), cpu->name()));
		}
	}

    QString cpuContext = QObject::tr("cpu %1").arg(cpu->name());
	for (QSharedPointer<AL_IPXACTModels::Parameter> const& currentPara : *cpu->getParameters())
	{
		parameterValidator_->findErrorsIn(errors, currentPara, cpuContext);
	}
}

//-----------------------------------------------------------------------------
// Function: EnumeratedValueValidator::hasValidName()
//-----------------------------------------------------------------------------
bool CPUValidator::hasValidName(QString const& name) const
{
	QRegularExpression whiteSpaceExpression(QStringLiteral("^\\s*$"));

	if (name.isEmpty() || whiteSpaceExpression.match(name).hasMatch())
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------
// Function: CPUValidator::isValidAddressSpaceReference()
//-----------------------------------------------------------------------------
bool CPUValidator::isValidAddressSpaceReference(QString const& reference) const
{
    if (!reference.isEmpty() && addressSpaces_)
    {
        for (QSharedPointer<AL_IPXACTModels::AddressSpace> const& addressSpace : *addressSpaces_)
        {
            if (addressSpace->name() == reference)
            {
                return true;
            }
        }
    }

    return false;
}


} // namespace Validator
} // namespace AL_KactusAPI
