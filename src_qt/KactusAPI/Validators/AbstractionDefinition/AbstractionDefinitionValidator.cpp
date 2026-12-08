#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
//-----------------------------------------------------------------------------
// AbstractionDefinition: AbstractionDefinitionValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 04.12.2015
//
// Description:
// Validator for ipxact:AbstractionDefinition.
//-----------------------------------------------------------------------------

#include "AbstractionDefinitionValidator.h"
#include <IPXACTModels/generaldeclarations.h>

namespace AL_KactusAPI
{
namespace Validator
{

namespace
{

bool hasIncompatibleQualifierFlags(AL_IPXACTModels::Qualifier const& qualifier)
{
    bool const addressOrData = qualifier.isAddress() || qualifier.isData();
    bool const clockOrReset = qualifier.isClock() || qualifier.isReset();
    return addressOrData && clockOrReset;
}

} // namespace

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::AbstractionDefinitionValidator()
//-----------------------------------------------------------------------------
AbstractionDefinitionValidator::AbstractionDefinitionValidator(AL_KactusAPI::LibraryInterface* library,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser) : 
library_(library), 
    expressionParser_(expressionParser),
    parameterValidator_(expressionParser_, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Choice> > > ()),
    protocolValidator_()
{

}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::UpdateErrorLogContext()
// Date: 05.06.2026
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::UpdateErrorLogContext(
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    _CurrentAbsDefVlnv = abstraction->getVlnv().toString();
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition = getBusDefinition(abstraction);
    _BusDefVlnv = busDefinition
        ? busDefinition->getVlnv().toString()
        : abstraction->getBusType().toString();
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::LogAbstractionDefinitionError()
// Changed: 04.11.2026 — Project Design handler logs use Validator_AbstractionDefinition_ProjectDesign.
// Date: 05.06.2026
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::LogAbstractionDefinitionError(QString const& description,
    QString const& logicalPortName) const
{
    if (!library_)
    {
        return;
    }

    const QString portName = logicalPortName.isEmpty() ? _CurrentLogicalPortName : logicalPortName;

    const QString msg = QStringLiteral("%1  absDef=[%2,%3,%4]")
        .arg(description,
            _CurrentAbsDefVlnv,
            _BusDefVlnv,
            portName);

    // Changed: 04.11.2026 — Design_ProjectDesign is no longer tagged as Project Library.
    EWorkType workType;
    if (library_->AL_WorkType() == EWorkType::Design_GlobalLibaray)
    {
        workType = EWorkType::Validator_AbstractionDefinition_GlobalLibrary;
    }
    else if (library_->AL_WorkType() == EWorkType::Design_ProjectDesign)
    {
        workType = EWorkType::Validator_AbstractionDefinition_ProjectDesign;
    }
    else
    {
        workType = EWorkType::Validator_AbstractionDefinition_ProjectLibrary;
    }

    emit AwmSignal::GetInst()->signalLogWork(workType, ELogType::Error, msg);
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::validateInstantiation()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::validate(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstractionDefinition) const
{
#ifdef __AL_AWM_MODIFY__
    UpdateErrorLogContext(abstractionDefinition);
#endif

	// Must have a valid VLNV.
	if (!abstractionDefinition->getVlnv().isValid())
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The VLNV %1 is invalid.").arg(abstractionDefinition->getVlnv().toString()));
#endif
		return false;
	}

	// The defined bus must exist in the library as a component.
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition = getBusDefinition(abstractionDefinition);
    if (!busDefinition)
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The bus definition %1 referenced in %2 is not found in the library.")
                .arg(abstractionDefinition->getBusType().toString(), abstractionDefinition->getVlnv().toString()));
#endif
        return false;
    }

	// If this is an extension to another abstraction definition, it must exist.
    if (!hasValidExtend(abstractionDefinition))
	{
		return false;
	}

    if (!hasValidExtendPorts(abstractionDefinition))
	{
		return false;
	}

	// Any parameters must be valid.
	foreach (QSharedPointer<AL_IPXACTModels::Parameter> parameter, *abstractionDefinition->getParameters())
	{
		if (!parameterValidator_.hasValidValue(parameter))
		{
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("Invalid parameter value in abstraction definition %1.")
                    .arg(abstractionDefinition->getVlnv().toString()));
#endif
			return false;
		}
	}

	// Must have at least one logical port.
	if (abstractionDefinition->getLogicalPorts()->isEmpty())
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Abstraction definition must define at least one port."));
#endif
		return false;
	}

	// Collection of names of logical ports.
	QVector<QString> logicalNames;

	// Validate each logical port.
	foreach (QSharedPointer<AL_IPXACTModels::PortAbstraction> portAbstraction, *abstractionDefinition->getLogicalPorts())
	{
        // Logical name must unique within the abstraction definition.
        if (logicalNames.contains(portAbstraction->getLogicalName()))
        {
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("Port name %1 is not unique within abstraction definition %2.")
                    .arg(portAbstraction->getLogicalName(), abstractionDefinition->getVlnv().toString()),
                portAbstraction->getLogicalName());
#endif
            return false;
        }

		if (!isValidPortAbstraction(portAbstraction, abstractionDefinition->getLogicalPorts(), busDefinition))
		{
			return false;
		}

        // Logical name is valid: Mark it as used one!
        logicalNames.append(portAbstraction->getLogicalName());
	}

	return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsIn()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsIn(QVector<QString>& errors,
	QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstractionDefinition) const
{
	// Must have a valid VLNV.
	if (!abstractionDefinition->getVlnv().isValid())
	{
		errors.append(QObject::tr("The VLNV %1 is invalid.").arg(abstractionDefinition->getVlnv().toString()));
	}

	// The defined bus must exist in the library as a component.
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition = getBusDefinition(abstractionDefinition);
    if (!busDefinition)
    {
        errors.append(QObject::tr("The bus definition %1 referenced in %2 is not found in the library.")
            .arg(abstractionDefinition->getBusType().toString(), abstractionDefinition->getVlnv().toString()));
    }

    QString context = QObject::tr("abstraction definition %1").arg(abstractionDefinition->getVlnv().toString());

    // If this is an extension to another abstraction definition, it must exist.
    findErrorsInExtend(errors, context, abstractionDefinition);
    
    // Any parameters must be valid.
	foreach (QSharedPointer<AL_IPXACTModels::Parameter> currentPara, *abstractionDefinition->getParameters())
	{
		parameterValidator_.findErrorsIn(errors, currentPara, context);
	}

	// Must have at least one logical port.
	if (abstractionDefinition->getLogicalPorts()->isEmpty())
	{
		errors.append(QObject::tr("Abstraction definition must define at least one port."));
	}

	// Collection of names of logical ports.
	QVector<QString> logicalNames;

	// Validate each logical port.
	foreach (QSharedPointer<AL_IPXACTModels::PortAbstraction> port, *abstractionDefinition->getLogicalPorts())
    {	
        // Logical name must unique within the abstraction definition.
        if (logicalNames.contains(port->getLogicalName()))
        {
            errors.append(QObject::tr("Port name %1 is not unique within %2.").arg(port->getLogicalName(),
               context));
        }

		findErrorsInPortAbstraction(errors, port, abstractionDefinition->getLogicalPorts(), busDefinition);

        logicalNames.append(port->getLogicalName());
	}
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::isValidPortAbstraction()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::isValidPortAbstraction(QSharedPointer<AL_IPXACTModels::PortAbstraction> port,
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>>> ports,
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const
{
#ifdef __AL_AWM_MODIFY__
    _CurrentLogicalPortName = port->getLogicalName();
#endif

	// The name must be non-empty.
	if (!hasValidName(port->getLogicalName()))
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Port name %1 is invalid.").arg(port->getLogicalName()),
            port->getLogicalName());
#endif
		return false;
	}

	// Presence must be valid expression if defined.
    bool isValidPresence = false;
    expressionParser_->parseExpression(port->isPresent(), &isValidPresence);
	if (isValidPresence == false)
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The presence '%1' of port %2 is invalid.")
                .arg(port->isPresent(), port->getLogicalName()),
            port->getLogicalName());
#endif
		return false;
	}

	QSharedPointer<AL_IPXACTModels::WireAbstraction> wire = port->getWire();
	QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> transactional = port->getTransactional();

	// Must be wire XOR trans.
	if ((!wire && !transactional) || (wire && transactional))
	{
#ifdef __AL_AWM_MODIFY__
        if (!wire && !transactional)
        {
            LogAbstractionDefinitionError(
                QObject::tr("Port %1 has neither wire nor transactional defined.").arg(port->getLogicalName()),
                port->getLogicalName());
        }
        else
        {
            LogAbstractionDefinitionError(
                QObject::tr("Port %1 has both wire and transactional.").arg(port->getLogicalName()),
                port->getLogicalName());
        }
#endif
		return false;
	}

    QStringList systemGroups = AL_KactusAPI::BusDefinitionUtils::getSystemGroups(busDefinition, library_);
    QString const busDefinitionIdentifier = busDefinition ? busDefinition->getVlnv().toString() : QStringLiteral(":::");

	if (wire)
	{
		if (hasIncompatibleQualifierFlags(wire->getQualifier()))
		{
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("Port %1 has incompatible qualifier (address/data cannot combine with clock/reset).")
                    .arg(port->getLogicalName()),
                port->getLogicalName());
#endif
			return false;
		}

		// Default value must be valid expression if defined.
        bool isValidDefaultValue = false;
        expressionParser_->parseExpression(wire->getDefaultValue(), &isValidDefaultValue);
		if (isValidDefaultValue == false)
		{
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("Default value '%1' for port %2 is invalid.")
                    .arg(wire->getDefaultValue(), port->getLogicalName()),
                port->getLogicalName());
#endif
			return false;
		}

		// Master and slave ports must be valid if exist.
		if (wire->getMasterPort() && !isValidWirePort(wire->getMasterPort(), ports))
		{
			return false;
		}

        if (wire->getSlavePort() && !isValidWirePort(wire->getSlavePort(), ports))
        {
            return false;
        }

		// System ports must be valid if exist.
        if (wire->getSystemPorts())
        {
            foreach(QSharedPointer<AL_IPXACTModels::WirePort> systemWirePort, *wire->getSystemPorts())
            {
                if (!isValidWirePort(systemWirePort, ports))
                {
                    return false;
                }

                if (!systemGroups.contains(systemWirePort->getSystemGroup()))
                {
#ifdef __AL_AWM_MODIFY__
                    LogAbstractionDefinitionError(
                        QObject::tr("The system group %1 in port %2 is not defined in system groups of bus definition %3.")
                            .arg(systemWirePort->getSystemGroup(), port->getLogicalName(), busDefinitionIdentifier),
                        port->getLogicalName());
#endif
                    return false;
                }
            }
        }
	}

	if (transactional)
	{
		if (hasIncompatibleQualifierFlags(transactional->getQualifier()))
		{
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("Port %1 has incompatible qualifier (address/data cannot combine with clock/reset).")
                    .arg(port->getLogicalName()),
                port->getLogicalName());
#endif
			return false;
		}

		// Master and slave ports must be valid if exist.
        if (transactional->getMasterPort() && !isValidTransactionalPort(transactional->getMasterPort()))
        {
            return false;
        }

		if (transactional->getSlavePort() && !isValidTransactionalPort(transactional->getSlavePort()))
		{
			return false;
		}

		// System ports must be valid if exist.
        if (transactional->getSystemPorts())
        {
            foreach(QSharedPointer<AL_IPXACTModels::TransactionalPort> transPort, *transactional->getSystemPorts())
            {
                if (!isValidTransactionalPort(transPort))
                {
                    return false;
                }

                if (!systemGroups.contains(transPort->getSystemGroup()))
                {
#ifdef __AL_AWM_MODIFY__
                    LogAbstractionDefinitionError(
                        QObject::tr("The system group %1 in port %2 is not defined in system groups of bus definition %3.")
                            .arg(transPort->getSystemGroup(), port->getLogicalName(), busDefinitionIdentifier),
                        port->getLogicalName());
#endif
                    return false;
                }
            }
        }
	}

    return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInPortAbstraction()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInPortAbstraction(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::PortAbstraction> port, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports,
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition) const
{
	// The name must be non-empty.
	if (!hasValidName(port->getLogicalName()))
	{
		errors.append(QObject::tr("Port name %1 is invalid.").arg(port->getLogicalName()));
	}

	// Presence must be valid expression if defined.
    bool isValidPresence = false;
    expressionParser_->parseExpression(port->isPresent(), &isValidPresence);	
	if (isValidPresence == false)
	{
		errors.append(QObject::tr("The presence '%1' of port %2 is invalid.")
			.arg(port->isPresent(), port->getLogicalName()));
	}

	QSharedPointer<AL_IPXACTModels::WireAbstraction> wire = port->getWire();
	QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> transactional = port->getTransactional();

	// Must be wire XOR trans.
	if (!wire && !transactional)
	{
		errors.append(QObject::tr("Port %1 has neither wire nor transactional defined.").arg(
            port->getLogicalName()));
	}

	if (wire && transactional)
	{
		errors.append(QObject::tr("Port %1 has both wire and transactional.").arg(port->getLogicalName()));
	}

    QString context = QObject::tr("port %1").arg(port->getLogicalName());

    QStringList systemGroupNames;
    QString busDefinitionIdentifier = QStringLiteral(":::");
    if (busDefinition)
    {
        systemGroupNames = BusDefinitionUtils::getSystemGroups(busDefinition, library_);
        busDefinitionIdentifier = busDefinition->getVlnv().toString();
    }

	if (wire)
	{
		if (hasIncompatibleQualifierFlags(wire->getQualifier()))
		{
			errors.append(QObject::tr("Port %1 has incompatible qualifier (address/data cannot combine with clock/reset).")
				.arg(port->getLogicalName()));
		}

		// Default value must be valid expression if defined.
        bool isValidDefaultValue = false;
        expressionParser_->parseExpression(wire->getDefaultValue(), &isValidDefaultValue);
		if (isValidDefaultValue == false)
		{
			errors.append(QObject::tr("Default value '%1' for port %2 is invalid.").arg(wire->getDefaultValue(),
                port->getLogicalName()));
		}

		// Master and slave ports must be valid if exist.
        if (wire->getMasterPort())
        {
            findErrorsInWirePort(errors, wire->getMasterPort(), context, ports);
        }
		
        if (wire->getSlavePort())
        {
            findErrorsInWirePort(errors, wire->getSlavePort(), context, ports);
        }
		
		// System ports must be valid if exist.
        if (wire->getSystemPorts())
        {
            foreach(QSharedPointer<AL_IPXACTModels::WirePort> wirePort, *wire->getSystemPorts())
            {
                findErrorsInWirePort(errors, wirePort, context, ports);
                findErrorsInSystemGroup(
                    errors, wirePort->getSystemGroup(), context, systemGroupNames, busDefinitionIdentifier);
            }
        }
	}

	if (transactional)
	{
		if (hasIncompatibleQualifierFlags(transactional->getQualifier()))
		{
			errors.append(QObject::tr("Port %1 has incompatible qualifier (address/data cannot combine with clock/reset).")
				.arg(port->getLogicalName()));
		}

		// Master and slave ports must be valid if exist.
        if (transactional->getMasterPort())
        {
            findErrorsInTransactionalPort(errors, context, transactional->getMasterPort());
        }
		
        if (transactional->getSlavePort())
        {
            findErrorsInTransactionalPort(errors, context, transactional->getSlavePort());
        }

        if (transactional->getSystemPorts())
        {
            // System ports must be valid if exist.
            foreach(QSharedPointer<AL_IPXACTModels::TransactionalPort> transPort, *transactional->getSystemPorts())
            {
                findErrorsInTransactionalPort(errors, context, transPort);
                findErrorsInSystemGroup(
                    errors, transPort->getSystemGroup(), context, systemGroupNames, busDefinitionIdentifier);
            }
        }
	}
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::isValidTransactionalPort()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::isValidTransactionalPort(QSharedPointer<AL_IPXACTModels::TransactionalPort> transPort) const
{
	// Initiative must be an existing one.
	if (!transPort->getInitiative().isEmpty() && 
        !AL_IPXACTModels::TransactionalTypes::isIpXactInitiativeType(transPort->getInitiative()))
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The transactional port initiative %1 is invalid in port %2.")
                .arg(transPort->getInitiative(), _CurrentLogicalPortName));
#endif
		return false;
	}

	// Kind must be an existing one.
	if (!transPort->getKind().isEmpty() && !AL_IPXACTModels::TransactionalTypes::isIpXactKindType(transPort->getKind()))
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The transactional port kind %1 is invalid in port %2.")
                .arg(transPort->getKind(), _CurrentLogicalPortName));
#endif
		return false;
	}

	// Bus width must be valid expression if defined.
    bool isValidBusWidth = false;
    expressionParser_->parseExpression(transPort->getBusWidth(), &isValidBusWidth);		
	if (isValidBusWidth == false)
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The transactional port bus width '%1' is invalid in port %2.")
                .arg(transPort->getBusWidth(), _CurrentLogicalPortName));
#endif
		return false;
	}

	QSharedPointer<AL_IPXACTModels::Protocol> protocol = transPort->getProtocol();

	// Protocol must be valid if it exists.
	if (protocol && !protocolValidator_.validate(protocol))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid protocol in transactional port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

	return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInTransactionalPort()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInTransactionalPort(QVector<QString>& errors,
	QString const& context, QSharedPointer<AL_IPXACTModels::TransactionalPort> transPort) const
{
	// Initiative must be an existing one.
	if (!transPort->getInitiative().isEmpty() && 
        !AL_IPXACTModels::TransactionalTypes::isIpXactInitiativeType(transPort->getInitiative()))
	{
		errors.append(QObject::tr("The transactional port initiative %1 is invalid in %2.")
			.arg(transPort->getInitiative(), context));
	}

	// Kind must be an existing one.
	if (!transPort->getKind().isEmpty() && !AL_IPXACTModels::TransactionalTypes::isIpXactKindType(transPort->getKind()))
	{
		errors.append(QObject::tr("The transactional port kind %1 is invalid in %2.")
			.arg(transPort->getInitiative(), context));
	}

	// Bus width must be valid expression if defined.
    bool isValidBusWidth = false;
    expressionParser_->parseExpression(transPort->getBusWidth(), &isValidBusWidth);
	if (isValidBusWidth == false)
	{
		errors.append(QObject::tr("The transactional port bus width '%1' is invalid in %2.").arg(
            transPort->getBusWidth(), context));
	}

	QSharedPointer<AL_IPXACTModels::Protocol> protocol = transPort->getProtocol();
	// Protocol must be valid if it exists.
	if (protocol)
	{
		protocolValidator_.findErrorsIn(errors, protocol, context);
	}
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::isValidWirePort()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::isValidWirePort(QSharedPointer<AL_IPXACTModels::WirePort> wirePort, 
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports) const
{
	// Width must be valid expression if defined.
    bool isValidWidth = false;
    expressionParser_->parseExpression(wirePort->getWidth(), &isValidWidth);
	if (isValidWidth == false)
	{
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Wire port width '%1' is invalid in port %2.")
                .arg(wirePort->getWidth(), _CurrentLogicalPortName));
#endif
		return false;
	}

	// Any existing constraints must be valid.
	if (!validateConstraints(wirePort, ports))
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInWirePort()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInWirePort(QVector<QString>& errors,
	QSharedPointer<AL_IPXACTModels::WirePort> wirePort, QString const& context,
	QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports) const
{

	// Width must be valid expression if defined.
    bool isValidWidth = false;
    expressionParser_->parseExpression(wirePort->getWidth(), &isValidWidth);
	if (isValidWidth == false)
	{
		errors.append(QObject::tr("Wire port width '%1' is invalid in %2.").arg(wirePort->getWidth(), context));
	}

	// Any existing constraints must be valid.
	findErrorsInConstraints(errors, wirePort, context, ports);
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::validateConstraints()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::validateConstraints(QSharedPointer<AL_IPXACTModels::WirePort> wirePort,
	QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports) const
{
	// Validate timing constraints.
	TimingConstraintValidator timeConstraintValidator;

	QSharedPointer<AL_IPXACTModels::TimingConstraint> timing = wirePort->getTimingConstraint();

	if (timing && !timeConstraintValidator.validate(timing, ports))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid timing constraint in wire port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

	QSharedPointer<AL_IPXACTModels::TimingConstraint> timingMirrored = wirePort->getMirroredTimingConstraint();

    if (timingMirrored && !timeConstraintValidator.validate(timingMirrored, ports))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid mirrored timing constraint in wire port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

	// Validate driver constraints.
	CellSpecificationValidator cellConstraintValidator;

	QSharedPointer<AL_IPXACTModels::CellSpecification> drive = wirePort->getDriveConstraint();

    if (drive && !cellConstraintValidator.validate(drive))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid drive constraint in wire port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

	QSharedPointer<AL_IPXACTModels::CellSpecification> driveMirrored = wirePort->getMirroredDriveConstraint();

	if (driveMirrored && !cellConstraintValidator.validate(driveMirrored))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid mirrored drive constraint in wire port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

	// Validate load constraints.
	QSharedPointer<AL_IPXACTModels::CellSpecification> load = wirePort->getLoadConstraint();

	if (load && !cellConstraintValidator.validate(load))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid load constraint in wire port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

	QSharedPointer<AL_IPXACTModels::CellSpecification> loadMirrored = wirePort->getMirroredLoadConstraint();

    if (loadMirrored && !cellConstraintValidator.validate(loadMirrored))
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("Invalid mirrored load constraint in wire port within logical port %1.")
                .arg(_CurrentLogicalPortName));
#endif
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInConstraints()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInConstraints(QVector<QString>& errors,
	QSharedPointer<AL_IPXACTModels::WirePort> wirePort, QString const& context,
	QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > > ports) const
{    
	// Validate timing constraints.
	TimingConstraintValidator timeConstraintValidator;

	QSharedPointer<AL_IPXACTModels::TimingConstraint> timing = wirePort->getTimingConstraint();

	if (timing)
	{
		timeConstraintValidator.findErrorsIn(errors, timing, context, ports);
	}

	QSharedPointer<AL_IPXACTModels::TimingConstraint> timingMirrored = wirePort->getMirroredTimingConstraint();

	if (timingMirrored)
	{
		timeConstraintValidator.findErrorsIn(errors, timingMirrored, context, ports);
	}

	// Validate driver constraints.
	CellSpecificationValidator cellConstVal;

	QSharedPointer<AL_IPXACTModels::CellSpecification> drive = wirePort->getDriveConstraint();

	if (drive)
	{
		cellConstVal.findErrorsIn(errors, drive, context);
	}

	QSharedPointer<AL_IPXACTModels::CellSpecification> driveMirrored = wirePort->getMirroredDriveConstraint();

	if (driveMirrored)
	{
		cellConstVal.findErrorsIn(errors, driveMirrored, context);
	}

	// Validate load constraints.
	QSharedPointer<AL_IPXACTModels::CellSpecification> load = wirePort->getLoadConstraint();

	if (load)
	{
		cellConstVal.findErrorsIn(errors, load, context);
	}

	QSharedPointer<AL_IPXACTModels::CellSpecification> loadMirrored = wirePort->getMirroredLoadConstraint();

	if (loadMirrored)
	{
		cellConstVal.findErrorsIn(errors, loadMirrored, context);
	}
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::hasValidName()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::hasValidName(QString const& name) const
{
	QRegularExpression whiteSpaceExpression(QStringLiteral("^\\s*$"));

	if (name.isEmpty() || whiteSpaceExpression.match(name).hasMatch())
	{
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::getBusDefinition()
//-----------------------------------------------------------------------------
QSharedPointer<const AL_IPXACTModels::BusDefinition> AbstractionDefinitionValidator::getBusDefinition(
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    QSharedPointer<const AL_IPXACTModels::Document> busDefinitionDocument = library_->getModelReadOnly(abstraction->getBusType());
    if (busDefinitionDocument)
    {
        QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition =
            busDefinitionDocument.dynamicCast<const AL_IPXACTModels::BusDefinition>();

        return busDefinition;
    }

    return QSharedPointer<const AL_IPXACTModels::BusDefinition>();
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInSystemGroup()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInSystemGroup(QVector<QString>& errors, QString const& systemGroup,
    QString const& context, QStringList const& availableSystemNames, QString const& busDefinitionIdentifier) const
{
    if (systemGroup.isEmpty())
    {
        errors.append(QObject::tr("System group must be assigned for %1.").arg(context));
    }
    else if (!availableSystemNames.contains(systemGroup))
    {
        errors.append(QObject::tr(
            "The system group %1 in %2 is not defined in system groups of bus definition %3.")
            .arg(systemGroup, context, busDefinitionIdentifier));
    }
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::hasValidExtendPorts()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::hasValidExtendPorts(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> extendAbstraction = getExtendedAbstractionDefinition(abstraction);
    if (extendAbstraction)
    {
        QString const context = QObject::tr("abstraction definition %1").arg(abstraction->getVlnv().toString());

        for (auto portAbstraction : *abstraction->getLogicalPorts())
        {
            QSharedPointer<AL_IPXACTModels::PortAbstraction> extendPort = getMatchingExtendPort(portAbstraction, extendAbstraction);
            if (!extendPort)
            {
                continue;
            }

            if (portAbstraction->getQualifier() != extendPort->getQualifier())
            {
                QString const childQualifier = General::QualifierToDisplayString(portAbstraction->getQualifier());
                QString const parentQualifier = General::QualifierToDisplayString(extendPort->getQualifier());
                LogAbstractionDefinitionError(
                    QObject::tr("The qualifier of extended port %1 in %2 cannot be edited "
                                "(child qualifier: %3, parent qualifier: %4).")
                        .arg(extendPort->name(), context, childQualifier, parentQualifier),
                    portAbstraction->getLogicalName());
                return false;
            }

            if (portAbstraction->hasWire() && !extendWirePortIsValid(portAbstraction, extendPort))
            {
                return false;
            }

            if (portAbstraction->hasTransactional() &&
                !extendTransactionalPortAbstractionIsValid(portAbstraction, extendPort))
            {
#ifdef __AL_AWM_MODIFY__
                LogAbstractionDefinitionError(
                    QObject::tr("Extended transactional port %1 in %2 is invalid.")
                        .arg(extendPort->name(), context),
                    portAbstraction->getLogicalName());
#endif
                return false;
            }
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::extendWirePortIsValid()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::extendWirePortIsValid(QSharedPointer<AL_IPXACTModels::PortAbstraction> abstractionPort,
    QSharedPointer<AL_IPXACTModels::PortAbstraction> extendPort) const
{
    QString const context = QObject::tr("abstraction definition %1").arg(_CurrentAbsDefVlnv);
    QString const portName = extendPort->name();
    QString const logicalPortName = abstractionPort->getLogicalName();

    if (!extendPort->hasWire())
    {
#ifdef __AL_AWM_MODIFY__
        LogAbstractionDefinitionError(
            QObject::tr("The extended port %1 in %2 is not wire").arg(portName, context),
            logicalPortName);
#endif
        return false;
    }

    QSharedPointer<AL_IPXACTModels::WireAbstraction> portWire = abstractionPort->getWire();
    QSharedPointer<AL_IPXACTModels::WireAbstraction> extendWire = extendPort->getWire();

    if (extendWire->getMasterPort() && portWire->getMasterPort())
    {
        if (portWire->getMasterPort()->getDirection() != extendWire->getMasterPort()->getDirection())
        {
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("The direction of extended %1 port %2 in %3 cannot be edited")
                    .arg(General::interfaceMode2Str(General::MASTER), portName, context),
                logicalPortName);
#endif
            return false;
        }
    }

    if (extendWire->getSlavePort() && portWire->getSlavePort())
    {
        if (portWire->getSlavePort()->getDirection() != extendWire->getSlavePort()->getDirection())
        {
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("The direction of extended %1 port %2 in %3 cannot be edited")
                    .arg(General::interfaceMode2Str(General::SLAVE), portName, context),
                logicalPortName);
#endif
            return false;
        }
    }

    for (auto extendSystem : *extendWire->getSystemPorts())
    {
        QSharedPointer<AL_IPXACTModels::WirePort> matchingSystem;
        for (auto portSystem : *portWire->getSystemPorts())
        {
            if (portSystem->getSystemGroup() == extendSystem->getSystemGroup())
            {
                matchingSystem = portSystem;
                break;
            }
        }

        if (!matchingSystem)
        {
            continue;
        }
        if (extendSystem->getDirection() != matchingSystem->getDirection())
        {
            LogAbstractionDefinitionError(
                QObject::tr("The direction of extended system %1 port %2 in %3 cannot be edited")
                    .arg(extendSystem->getSystemGroup(), portName, context),
                logicalPortName);
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::extendTransactionalPortAbstractionIsValid()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::extendTransactionalPortAbstractionIsValid(
    QSharedPointer<AL_IPXACTModels::PortAbstraction> abstractionPort, QSharedPointer<AL_IPXACTModels::PortAbstraction> extendPort) const
{
    if (!extendPort->hasTransactional())
    {
        return false;
    }

    QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> portTransactional = abstractionPort->getTransactional();
    QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> extendTransactional = extendPort->getTransactional();

    if (extendTransactional->getMasterPort() && portTransactional->getMasterPort() &&
        !extendTransactionalPortIsValid(portTransactional->getMasterPort(), extendTransactional->getMasterPort()))
    {
        return false;
    }

    if (extendTransactional->getSlavePort() && portTransactional->getSlavePort() &&
        !extendTransactionalPortIsValid(portTransactional->getSlavePort(), extendTransactional->getSlavePort()))
    {
        return false;
    }

    for (auto extendSystem : *extendTransactional->getSystemPorts())
    {
        QSharedPointer<AL_IPXACTModels::TransactionalPort> portSystem;
        for (auto transactionalSystemPort : *portTransactional->getSystemPorts())
        {
            if (transactionalSystemPort->getSystemGroup() == extendSystem->getSystemGroup())
            {
                portSystem = transactionalSystemPort;
                break;
            }
        }

        if (!portSystem)
        {
            continue;
        }

        if (!extendTransactionalPortIsValid(portSystem, extendSystem))
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::extendTransactionalPortIsValid()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::extendTransactionalPortIsValid(QSharedPointer<AL_IPXACTModels::TransactionalPort> port,
    QSharedPointer<AL_IPXACTModels::TransactionalPort> extendPort) const
{
    if (!port)
    {
        return false;
    }

    QSharedPointer<AL_IPXACTModels::Protocol> portProtocol = port->getProtocol();
    QSharedPointer<AL_IPXACTModels::Protocol> extendPortProtocol = extendPort->getProtocol();

    return port->getInitiative() == extendPort->getInitiative() &&
        port->getKind() == extendPort->getKind() && port->getBusWidth() == extendPort->getBusWidth() &&
        ((!portProtocol && !extendPortProtocol) || (portProtocol && extendPortProtocol &&
        portProtocol->getProtocolType() == extendPortProtocol->getProtocolType() &&
            portProtocol->getPayloadName() == extendPortProtocol->getPayloadName() &&
            portProtocol->getPayloadType() == extendPortProtocol->getPayloadType() &&
            portProtocol->getPayloadExtension() == extendPortProtocol->getPayloadExtension()));
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::getMatchingExtendPort()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::PortAbstraction> AbstractionDefinitionValidator::getMatchingExtendPort(
    QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort, QSharedPointer<AL_IPXACTModels::AbstractionDefinition> extendAbstraction) const
{
    for (auto extendPort : *extendAbstraction->getLogicalPorts())
    {
        if (extendPort->name() == logicalPort->name())
        {
            return extendPort;
        }
    }

    return QSharedPointer<AL_IPXACTModels::PortAbstraction>();
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::hasValidExtend()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::hasValidExtend(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    if (!abstraction->getExtends().isEmpty())
    {
        QString const context = QObject::tr("abstraction definition %1").arg(abstraction->getVlnv().toString());

        if (!library_->contains(abstraction->getExtends()))
        {
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("The abstraction definition %1 extended in %2 is not found in the library")
                    .arg(abstraction->getExtends().toString(), context));
#endif
            return false;
        }

        if (!busTypeDefinesExtendedAbstractionBusType(abstraction))
        {
#ifdef __AL_AWM_MODIFY__
            LogAbstractionDefinitionError(
                QObject::tr("The bus definition %1 extended in %2 does not define extended abstraction definition bus type")
                    .arg(abstraction->getBusType().toString(), context));
#endif
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::busTypeDefinesExtendedAbstractionBusType()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::busTypeDefinesExtendedAbstractionBusType(
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> extendAbstraction = getExtendedAbstractionDefinition(abstraction);
    if (!extendAbstraction)
    {
        return false;
    }

    return busTypeIsExtendedFromExtendBusType(getBusDefinition(abstraction), getBusDefinition(extendAbstraction));
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::getExtendedAbstractionDefinition()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::AbstractionDefinition> AbstractionDefinitionValidator::getExtendedAbstractionDefinition(
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    if (abstraction->getExtends().isValid())
    {
        QSharedPointer<AL_IPXACTModels::Document> extendDocument = library_->getModel(abstraction->getExtends());
        if (extendDocument)
        {
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition> extendAbstraction =
                extendDocument.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
            if (extendAbstraction)
            {
                return extendAbstraction;
            }
        }
    }

    return QSharedPointer<AL_IPXACTModels::AbstractionDefinition>();
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::busTypeIsExtendedFrom()
//-----------------------------------------------------------------------------
bool AbstractionDefinitionValidator::busTypeIsExtendedFromExtendBusType(
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busType, QSharedPointer<const AL_IPXACTModels::BusDefinition> extendBustype) const
{
    if (busType == extendBustype)
    {
        return true;
    }

    QSharedPointer<const AL_IPXACTModels::BusDefinition> busTypeExtend = getBusTypeExtend(busType);
    if (busTypeExtend && busTypeIsExtendedFromExtendBusType(busTypeExtend, extendBustype))
    {
        return true;
    }

    return false;
}


//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::getBusTypeExtend()
//-----------------------------------------------------------------------------
QSharedPointer<const AL_IPXACTModels::BusDefinition> AbstractionDefinitionValidator::getBusTypeExtend(
    QSharedPointer<const AL_IPXACTModels::BusDefinition> busType) const
{
    if (!busType->getExtends().isEmpty() && busType->getExtends().isValid() &&
        busType->getExtends().getType() == VLNV::BUSDEFINITION)
    {
        QSharedPointer<const AL_IPXACTModels::Document> extendDocument = library_->getModelReadOnly(busType->getExtends());
        if (extendDocument)
        {
            QSharedPointer<const AL_IPXACTModels::BusDefinition> extendBusType = extendDocument.dynamicCast<const AL_IPXACTModels::BusDefinition>();
            if (extendBusType)
            {
                return extendBusType;
            }
        }
    }

    return QSharedPointer<const AL_IPXACTModels::BusDefinition>();
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInExtend()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInExtend(QVector<QString>& errors, QString const& context,
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    VLNV extendVLNV = abstraction->getExtends();
    if (!extendVLNV.isEmpty())
    {
        if (!library_->contains(extendVLNV))
        {
            errors.append(QObject::tr("The bus definition %1 extended in %2 is not found in the library")
                .arg(extendVLNV.toString(), context));
        }
        else
        {
            if (!busTypeDefinesExtendedAbstractionBusType(abstraction))
            {
                errors.append(
                    QObject::tr("The bus definition %1 extended in %2 does not define extended abstraction definition"
                        " bus type").arg(abstraction->getBusType().toString(), context));
            }

            findErrorsInExtendPorts(errors, context, abstraction);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInExtendPorts()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInExtendPorts(QVector<QString>& errors, QString const& context,
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction) const
{
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> extendAbstraction = getExtendedAbstractionDefinition(abstraction);
    if (extendAbstraction)
    {
        for (auto portAbstraction : *abstraction->getLogicalPorts())
        {
            QSharedPointer<AL_IPXACTModels::PortAbstraction> extendPort = getMatchingExtendPort(portAbstraction, extendAbstraction);
            if (extendPort)
            {
                if (portAbstraction->getQualifier() != extendPort->getQualifier())
                {
                    QString const childQualifier = General::QualifierToDisplayString(portAbstraction->getQualifier());
                    QString const parentQualifier = General::QualifierToDisplayString(extendPort->getQualifier());
                    errors.append(QObject::tr("The qualifier of extended port %1 in %2 cannot be edited "
                                            "(child qualifier: %3, parent qualifier: %4).")
                        .arg(extendPort->name(), context, childQualifier, parentQualifier));
                }

                if (portAbstraction->hasWire())
                {
                    findErrorsInExtendWireAbstraction(errors, context, portAbstraction, extendPort);
                }
                if (portAbstraction->hasTransactional())
                {
                    findErrorsInExtendTransactionalAbstraction(errors, context, portAbstraction, extendPort);
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInExtendWirePort()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInExtendWireAbstraction(QVector<QString>& errors, QString const& context,
    QSharedPointer<AL_IPXACTModels::PortAbstraction> port, QSharedPointer<AL_IPXACTModels::PortAbstraction> extendPort) const
{
    if (!extendPort->hasWire())
    {
        errors.append(QObject::tr("The extended port %1 in %2 is not wire").arg(extendPort->name(), context));
        return;
    }

    QSharedPointer<AL_IPXACTModels::WireAbstraction> portWire = port->getWire();
    QSharedPointer<AL_IPXACTModels::WireAbstraction> extendWire = extendPort->getWire();

    findErrorsInExtendWirePort(errors, context, portWire->getMasterPort(), extendWire->getMasterPort(),
        extendPort->name(), General::interfaceMode2Str(General::MASTER));
    findErrorsInExtendWirePort(errors, context, portWire->getSlavePort(), extendWire->getSlavePort(),
        extendPort->name(), General::interfaceMode2Str(General::SLAVE));

    for (auto extendSystem : *extendWire->getSystemPorts())
    {
        QSharedPointer<AL_IPXACTModels::WirePort> matchingSystem;
        for (auto portSystem : *portWire->getSystemPorts())
        {
            if (portSystem->getSystemGroup() == extendSystem->getSystemGroup())
            {
                matchingSystem = portSystem;
                break;
            }
        }

        if (!matchingSystem)
        {
            continue;
        }
        else if (matchingSystem->getDirection() != extendSystem->getDirection())
        {
            errors.append(QObject::tr("The direction of extended system %1 port %2 in %3 cannot be edited")
                .arg(extendSystem->getSystemGroup(), extendPort->name(), context));
        }
    }
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInExtendWirePort()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInExtendWirePort(QVector<QString>& errors, QString const& context,
    QSharedPointer<AL_IPXACTModels::WirePort> port, QSharedPointer<AL_IPXACTModels::WirePort> extendPort, QString const& portName,
    QString const& modeName) const
{
    if (extendPort && port)
    {
        if (port->getDirection() != extendPort->getDirection())
        {
            errors.append(QObject::tr("The direction of extended %1 port %2 in %3 cannot be edited")
                .arg(modeName, portName, context));
        }
    }
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInExtendTransactionalPort()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInExtendTransactionalAbstraction(QVector<QString>& errors,
    QString const& context, QSharedPointer<AL_IPXACTModels::PortAbstraction> port, QSharedPointer<AL_IPXACTModels::PortAbstraction> extendPort) const
{
    if (!extendPort->hasTransactional())
    {
        errors.append(QObject::tr("The extended port %1 in %2 is not transactional")
            .arg(extendPort->name(), context));
        return;
    }

    QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> portTransactional = port->getTransactional();
    QSharedPointer<AL_IPXACTModels::TransactionalAbstraction> extendTransactional = extendPort->getTransactional();

    QString masterContext = QObject::tr("extended %1 port %2 in %3")
        .arg(General::interfaceMode2Str(General::MASTER), port->name(), context);
    QString slaveContext = QObject::tr("extended %1 port %2 in %3")
        .arg(General::interfaceMode2Str(General::SLAVE), port->name(), context);

    if (extendTransactional->getMasterPort() && portTransactional->getMasterPort())
    {
        findErrorsInExtendTransactionalPort(errors, masterContext, portTransactional->getMasterPort(),
            extendTransactional->getMasterPort());
    }

    if (extendTransactional->getSlavePort() && portTransactional->getSlavePort())
    {
        findErrorsInExtendTransactionalPort(errors, slaveContext, portTransactional->getSlavePort(),
            extendTransactional->getSlavePort());
    }

    for (auto extendSystem : *extendTransactional->getSystemPorts())
    {
        QSharedPointer<AL_IPXACTModels::TransactionalPort> portSystem;
        for (auto transactionalSystemPort : *portTransactional->getSystemPorts())
        {
            if (transactionalSystemPort->getSystemGroup() == extendSystem->getSystemGroup())
            {
                portSystem = transactionalSystemPort;
                break;
            }
        }

        if (!portSystem)
        {
            continue;
        }

        QString systemContext = QObject::tr("extended %1 %2 port %3 in %4").arg(
            General::interfaceMode2Str(General::SYSTEM), portSystem->getSystemGroup(), port->name(), context);
        findErrorsInExtendTransactionalPort(errors, systemContext, portSystem, extendSystem);
    }
}

//-----------------------------------------------------------------------------
// Function: AbstractionDefinitionValidator::findErrorsInExtendTransactionalPort()
//-----------------------------------------------------------------------------
void AbstractionDefinitionValidator::findErrorsInExtendTransactionalPort(QVector<QString>& errors,
    QString const& context, QSharedPointer<AL_IPXACTModels::TransactionalPort> port, QSharedPointer<AL_IPXACTModels::TransactionalPort> extendPort)
    const
{
    if (!extendPort)
    {
        return;
    }

    if (!port)
    {
        return;
    }

    if (port->getInitiative() != extendPort->getInitiative())
    {
        errors.append(QObject::tr("The initiative of %1 cannot be edited").arg(context));
    }
    if (port->getKind() != extendPort->getKind())
    {
        errors.append(QObject::tr("The kind of %1 cannot be edited").arg(context));
    }
    if (port->getBusWidth() != extendPort->getBusWidth())
    {
        errors.append(QObject::tr("The bus width of %1 cannot be edited").arg(context));
    }

    QSharedPointer<AL_IPXACTModels::Protocol> portProtocol = port->getProtocol();
    QSharedPointer<AL_IPXACTModels::Protocol> extendPortProtocol = extendPort->getProtocol();

    if ((portProtocol && !extendPortProtocol) || (!portProtocol && extendPortProtocol))
    {
        errors.append(QObject::tr("The %1 does not contain protocol data").arg(context));
    }
    else if (portProtocol && extendPortProtocol)
    {
        if (portProtocol->getProtocolType() != extendPortProtocol->getProtocolType() ||
            portProtocol->getProtocolType() == QLatin1String("custom") &&
            extendPortProtocol->getProtocolType() == QLatin1String("custom") &&
            portProtocol->getCustomProtocolType() != extendPortProtocol->getCustomProtocolType())
        {
            errors.append(QObject::tr("The protocol type of %1 cannot be edited").arg(context));
        }
        if (portProtocol->getPayloadName() != extendPortProtocol->getPayloadName())
        {
            errors.append(QObject::tr("The payload name of %1 cannot be edited").arg(context));
        }
        if (portProtocol->getPayloadType() != extendPortProtocol->getPayloadType())
        {
            errors.append(QObject::tr("The payload type of %1 cannot be edited").arg(context));
        }
        if (portProtocol->getPayloadExtension() != extendPortProtocol->getPayloadExtension())
        {
            errors.append(QObject::tr("The payload extension of %1 cannot be edited").arg(context));
        }
    }
}


} // namespace Validator
} // namespace AL_KactusAPI
