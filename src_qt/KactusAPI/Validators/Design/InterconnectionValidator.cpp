#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: InterconnectionValidator.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 15.01.2016
//
// Description:
// Validator for the ipxact:interconnection and ipxact:monitorInterconnection.
//-----------------------------------------------------------------------------

#include "InterconnectionValidator.h"
















namespace AL_KactusAPI
{
namespace Validator
{

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::InterconnectionValidator()
//-----------------------------------------------------------------------------
InterconnectionValidator::InterconnectionValidator(QSharedPointer<AL_KactusAPI::ExpressionParser> parser,
    AL_KactusAPI::LibraryInterface* library):
parser_(parser),
libraryHandler_(library),
availableComponentInstances_(new QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > ())
{

}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::~InterconnectionValidator()
//-----------------------------------------------------------------------------
InterconnectionValidator::~InterconnectionValidator()
{

}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::setComponentInstances()
//-----------------------------------------------------------------------------
void InterconnectionValidator::changeComponentInstances(
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance> > > newInstances)
{
    availableComponentInstances_ = newInstances;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::validateInterconnection()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::validateInterconnection(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection) const
{
    return hasValidName(interconnection->name()) && hasValidIsPresent(interconnection->getIsPresent()) &&
        hasValidStartInterface(interconnection) && hasValidInterfaces(interconnection);
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::hasValidName()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::hasValidName(QString const& name) const
{
    QRegularExpression whiteSpaceExpression;
    whiteSpaceExpression.setPattern(QStringLiteral("^\\s*$"));
    QRegularExpressionMatch whiteSpaceMatch = whiteSpaceExpression.match(name);

    if (name.isEmpty() || whiteSpaceMatch.hasMatch())
    {
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::hasValidIsPresent()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::hasValidIsPresent(QString const& isPresent) const
{
    if (!isPresent.isEmpty())
    {
        QString solvedValue = parser_->parseExpression(isPresent);

        bool toIntOk = true;
        int intValue = solvedValue.toInt(&toIntOk);

        if (!toIntOk || intValue < 0 || intValue > 1)
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::hasValidStartInterface()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::hasValidStartInterface(QSharedPointer<AL_IPXACTModels::Interconnection> interconnection) const
{
    if (interconnection->getStartInterface())
    {
        return activeInterfaceIsValid(interconnection->getStartInterface());
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::activeInterfaceIsValid()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::activeInterfaceIsValid(QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInterface) const
{
    QSharedPointer<AL_IPXACTModels::ComponentInstance> referencedInstance =
        getReferencedComponentInstance(activeInterface->getComponentReference());

    if (referencedInstance)
    {
        QSharedPointer<const AL_IPXACTModels::Component> referencedComponent = getReferencedComponent(referencedInstance);

        if (referencedComponent)
        {
            return busReferenceIsValid(referencedComponent, activeInterface->getBusReference()) &&
                hasValidIsPresent(activeInterface->getIsPresent()) &&
                excludePortsAreValid(referencedComponent, activeInterface);
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::getReferencedComponentInstance()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::ComponentInstance> InterconnectionValidator::getReferencedComponentInstance(
    QString const& instanceReference) const
{
    if (!instanceReference.isEmpty() && !availableComponentInstances_->isEmpty())
    {
        foreach (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance, *availableComponentInstances_)
        {
            if (instance->getInstanceName() == instanceReference)
            {
                return instance;
            }
        }
    }

    return QSharedPointer<AL_IPXACTModels::ComponentInstance> ();
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::getReferencedComponent()
//-----------------------------------------------------------------------------
QSharedPointer<const AL_IPXACTModels::Component> InterconnectionValidator::getReferencedComponent(
    QSharedPointer<AL_IPXACTModels::ComponentInstance> referencingInstance) const
{
    if (referencingInstance && referencingInstance->getComponentRef())
    {
        QSharedPointer<const AL_IPXACTModels::Component> referencedComponent =
            libraryHandler_->getModelReadOnly(*referencingInstance->getComponentRef()).dynamicCast<AL_IPXACTModels::Component const>();

        return referencedComponent;
    }

    return QSharedPointer<const AL_IPXACTModels::Component> ();
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::busReferenecIsValid()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::busReferenceIsValid(QSharedPointer<const AL_IPXACTModels::Component> component,
    QString const& busReference) const
{
    if (!busReference.isEmpty() && component)
    {
        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> currentBus, *component->getBusInterfaces())
        {
            if (currentBus->name() == busReference)
            {
                return true;
            }
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::excludePortsAreValid()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::excludePortsAreValid(QSharedPointer<const AL_IPXACTModels::Component> component,
    QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInterface) const
{
    if (!activeInterface->getExcludePorts()->isEmpty())
    {
        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> currentBus, *component->getBusInterfaces())
        {
            if (currentBus->name() == activeInterface->getBusReference())
            {
                foreach (QString excludePort, *activeInterface->getExcludePorts())
                {
                    if (!singleExcludePortIsValid(excludePort, currentBus))
                    {
                        return false;
                    }
                }

                break;
            }
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::singleExcludePortIsValid()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::singleExcludePortIsValid(QString const& portReference,
    QSharedPointer<AL_IPXACTModels::BusInterface> currentBus) const
{
    if (!currentBus->getAbstractionTypes()->isEmpty())
    {
        foreach (QSharedPointer<AL_IPXACTModels::PortMap> portMap, *currentBus->getAllPortMaps())
        {
            if (portMap->getLogicalPort()->name_ == portReference)
            {
                return true;
            }
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::hasValidInterfaces()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::hasValidInterfaces(QSharedPointer<AL_IPXACTModels::Interconnection> interConnection) const
{
    if (!interConnection->getStartInterface() || (interConnection->getActiveInterfaces()->isEmpty() && 
        interConnection->getHierInterfaces()->isEmpty()))
    {
        return false;
    }
    else
    {
        QMap<QString, QString> interfaceReferences;

        if (interConnection->getStartInterface())
        {
            interfaceReferences.insert(interConnection->getStartInterface()->getComponentReference(),
                interConnection->getStartInterface()->getBusReference());
        }

        foreach (QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface, *interConnection->getActiveInterfaces())
        {
            if (!activeInterfaceIsValid(currentInterface) || !referenceCombinationIsUnique(interfaceReferences,
                currentInterface->getComponentReference(), currentInterface->getBusReference()))
            {
                return false;
            }
            else
            {
                interfaceReferences.insert(currentInterface->getComponentReference(),
                    currentInterface->getBusReference());
            }
        }

        QVector<QString> usedHierBusInterfaces;
        foreach (QSharedPointer<AL_IPXACTModels::HierInterface> currentInterface, *interConnection->getHierInterfaces())
        {
            if (usedHierBusInterfaces.contains(currentInterface->getBusReference()) ||
                !hasValidIsPresent(currentInterface->getIsPresent()))
            {
                return false;
            }
            else
            {
                usedHierBusInterfaces.append(currentInterface->getBusReference());
            }
        }

        return true;
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::referenceCombinationIsUnique()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::referenceCombinationIsUnique(QMap<QString, QString> referenceCombinations,
    QString const& componentReference, QString const& busReference) const
{
    QMapIterator<QString, QString> combinationIterator(referenceCombinations);
    while (combinationIterator.hasNext())
    {
        combinationIterator.next();

        if (combinationIterator.key() == componentReference && combinationIterator.value() == busReference)
        {
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::validateMonitorInterconnection()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::validateMonitorInterconnection(QSharedPointer<AL_IPXACTModels::MonitorInterconnection> connection)
    const
{
    return hasValidName(connection->name()) && hasValidIsPresent(connection->getIsPresent()) &&
        hasValidMonitoredActiveInterface(connection) && hasValidMonitorInterfaces(connection);
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::hasValidMonitoredActiveInterface()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::hasValidMonitoredActiveInterface(QSharedPointer<AL_IPXACTModels::MonitorInterconnection> connection)
    const
{
    if (connection->getMonitoredActiveInterface())
    {
        return monitorInterfaceIsValid(connection->getMonitoredActiveInterface());
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::monitorInterfaceIsValid()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::monitorInterfaceIsValid(QSharedPointer<AL_IPXACTModels::MonitorInterface> monitorInterface) const
{
    QSharedPointer<AL_IPXACTModels::ComponentInstance> referencedInstance =
        getReferencedComponentInstance(monitorInterface->getComponentReference());

    if (referencedInstance)
    {
        QSharedPointer<const AL_IPXACTModels::Component> referencedComponent = getReferencedComponent(referencedInstance);

        if (referencedComponent)
        {
            return busReferenceIsValid(referencedComponent, monitorInterface->getBusReference());
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::hasValidMonitorInterfaces()
//-----------------------------------------------------------------------------
bool InterconnectionValidator::hasValidMonitorInterfaces(QSharedPointer<AL_IPXACTModels::MonitorInterconnection> connection) const
{
    if (!connection->getMonitorInterfaces()->isEmpty())
    {
        QMap<QString, QString> interfaceReferences;
        if (connection->getMonitoredActiveInterface())
        {
            interfaceReferences.insert(connection->getMonitoredActiveInterface()->getComponentReference(),
                connection->getMonitoredActiveInterface()->getBusReference());
        }

        foreach (QSharedPointer<AL_IPXACTModels::MonitorInterface> monitorInterface, *connection->getMonitorInterfaces())
        {
            if (!monitorInterfaceIsValid(monitorInterface) ||
                !referenceCombinationIsUnique(interfaceReferences, monitorInterface->getComponentReference(),
                monitorInterface->getBusReference()))
            {
                return false;
            }
            else
            {
                interfaceReferences.insert(
                    monitorInterface->getComponentReference(), monitorInterface->getBusReference());
            }
        }

        return true;
    }

    return false;
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInInterconnection()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInInterconnection(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::Interconnection> interconnection, QString const& context) const
{
    QString interconnectionContext = QObject::tr("interconnection '%1'").arg(interconnection->name());

    findErrorsInName(errors, interconnection->name(), QLatin1String("interconnection"), context);
    findErrorsInIsPresent(errors, interconnection->getIsPresent(), interconnectionContext, context);
    findErrorsInStartInterface(errors, interconnection, interconnectionContext, context);
    findErrorsInInterfaces(errors, interconnection, interconnectionContext, context);
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInName()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInName(QVector<QString>& errors, QString const& name,
    QString const& element, QString const& context) const
{
    if (!hasValidName(name))
    {
        errors.append(QObject::tr("Invalid name '%1' set for %2 within %3").arg(name).arg(element).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInIsPresent()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInIsPresent(QVector<QString>& errors, QString const& isPresent,
    QString const& innerContext, QString const& context) const
{
    if (!hasValidIsPresent(isPresent))
    {
        errors.append(QObject::tr("Invalid isPresent set for %1 within %2")
            .arg(innerContext).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInStartInterface()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInStartInterface(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::Interconnection> interconnection, QString const& innerContext, QString const& context) const
{
    if (interconnection->getStartInterface() && 
        (!interconnection->getStartInterface()->getComponentReference().isEmpty() ||
        !interconnection->getStartInterface()->getBusReference().isEmpty()))
    {
        findErrorsInActiveInterface(errors, interconnection->getStartInterface(), innerContext, context);
    }
    else
    {
        errors.append(QObject::tr("No active interface set for %1 within %2").arg(innerContext).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInActiveInterface()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInActiveInterface(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInterface, QString const& innerContext, QString const& context) const
{
    QString elementName = QLatin1String("active interface");

    QSharedPointer<AL_IPXACTModels::ComponentInstance> referencedInstance =
        getReferencedComponentInstance(activeInterface->getComponentReference());

    findErrorsInComponentReference(errors, activeInterface->getComponentReference(), referencedInstance,
        elementName, innerContext, context);

    QSharedPointer<const AL_IPXACTModels::Component> referencedComponent = getReferencedComponent(referencedInstance);
    findErrorsInBusReference(errors, activeInterface->getBusReference(), referencedComponent, elementName,
        innerContext, context);

    QString interfaceContext = QObject::tr("active interface");

    findErrorsInIsPresent(errors, activeInterface->getIsPresent(), interfaceContext, innerContext);
    findErrorsInExcludePorts(errors, activeInterface, referencedComponent, innerContext);
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInComponentReference()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInComponentReference(QVector<QString>& errors,
    QString const& componentReference, QSharedPointer<AL_IPXACTModels::ComponentInstance> referencedInstance,
    QString const& elementName, QString const& innerContext, QString const& context) const
{
    if (componentReference.isEmpty())
    {
        errors.append(QObject::tr("No component reference set for %1 in %2 within %3")
            .arg(elementName).arg(innerContext).arg(context));
    }

    else if (!referencedInstance)
    {
        errors.append(QObject::tr("Component instance '%1' referenced by the %2 in %3 within %4 was "
            "not found")
            .arg(componentReference).arg(elementName).arg(innerContext).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInBusReference()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInBusReference(QVector<QString>& errors, QString const& busReference,
    QSharedPointer<const AL_IPXACTModels::Component> referencedComponent, QString const& elementName, QString const& innerContext,
    QString const& context) const
{
    if (referencedComponent)
    {
        if (busReference.isEmpty())
        {
            errors.append(QObject::tr("No bus reference set for %1 in %2 within %3")
                .arg(elementName).arg(innerContext).arg(context));
        }
        else
        {
            if (!busReferenceIsValid(referencedComponent, busReference))
            {
                errors.append(QObject::tr("Bus interface '%1' referenced by the %2 in %3 within %4 was not found")
                    .arg(busReference).arg(elementName).arg(innerContext).arg(context));
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInExcludePorts()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInExcludePorts(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::ActiveInterface> activeInterface, QSharedPointer<const AL_IPXACTModels::Component> referencedComponent,
    QString const& innerContext) const
{
    if (!activeInterface->getExcludePorts()->isEmpty())
    {
        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> currentBus, *referencedComponent->getBusInterfaces())
        {
            if (currentBus->name() == activeInterface->getBusReference())
            {
                foreach (QString excludePort, *activeInterface->getExcludePorts())
                {
                    if (!singleExcludePortIsValid(excludePort, currentBus))
                    {
                        errors.append(QObject::tr("Logical port referenced in active interface in %1 was not "
                            "found in the port maps of the referenced bus interface %2")
                            .arg(innerContext).arg(currentBus->name()));
                    }
                }

                return;
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInInterfaces()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInInterfaces(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::Interconnection> interConnection, QString const& innerContext, QString const& context) const
{
    if (!interConnection->getStartInterface() || (interConnection->getActiveInterfaces()->isEmpty() && 
        interConnection->getHierInterfaces()->isEmpty()))
    {
        errors.append(QObject::tr("No active interfaces or hierarchical interfaces set for %1 within %2")
            .arg(innerContext).arg(context));        
    }
    else
    {
        QMap<QString, QString> interfaceReferences;

        if (interConnection->getStartInterface())
        {
            interfaceReferences.insert(interConnection->getStartInterface()->getComponentReference(),
                interConnection->getStartInterface()->getBusReference());
        }

        foreach (QSharedPointer<AL_IPXACTModels::ActiveInterface> currentInterface, *interConnection->getActiveInterfaces())
        {
            if (!referenceCombinationIsUnique(interfaceReferences, currentInterface->getComponentReference(),
                currentInterface->getBusReference()))
            {
                errors.append(QObject::tr("Component reference '%1' and bus reference '%2' pair is not unique in "
                    "active interfaces of %3 within %4.")
                    .arg(currentInterface->getComponentReference()).arg(currentInterface->getBusReference())
                    .arg(innerContext).arg(context));
            }
            else
            {
                interfaceReferences.insert(currentInterface->getComponentReference(),
                    currentInterface->getBusReference());
            }

            findErrorsInActiveInterface(errors, currentInterface, innerContext, context);
        }

        QVector<QString> usedHierBusReferences;
        foreach (QSharedPointer<AL_IPXACTModels::HierInterface> hierarchicalInterface, *interConnection->getHierInterfaces())
        {
            if (usedHierBusReferences.contains(hierarchicalInterface->getBusReference()))
            {
                errors.append(QObject::tr("Bus reference '%1' is not unique in hierarchical interfaces of %2 "
                    "within %3.")
                    .arg(hierarchicalInterface->getBusReference()).arg(innerContext).arg(context));
            }
            else
            {
                usedHierBusReferences.append(hierarchicalInterface->getBusReference());
            }

            findErrorsInIsPresent(errors, hierarchicalInterface->getIsPresent(), innerContext, context);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInMonitorInterconnection()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInMonitorInterconnection(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MonitorInterconnection> connection, QString const& context) const
{
    QString monitorContext = QObject::tr("monitor interconnection '%1'").arg(connection->name());

    findErrorsInName(errors, connection->name(), QLatin1String("monitor interconnection"), context);
    findErrorsInIsPresent(errors, connection->getIsPresent(), monitorContext, context);
    findErrorsInMonitoredActiveInterface(errors, connection, monitorContext, context);
    findErrorsInMonitorInterfaces(errors, connection, monitorContext, context);
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInMonitoredActiveInterface()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInMonitoredActiveInterface(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MonitorInterconnection> connection, QString const& innerContext, QString const& context) const
{
    QString elementName = QLatin1String("monitored active interface");

    if (connection->getMonitoredActiveInterface() &&
        (!connection->getMonitoredActiveInterface()->getComponentReference().isEmpty() ||
        !connection->getMonitoredActiveInterface()->getBusReference().isEmpty()))
    {
        findErrorsInSingleMonitorInterface(errors, connection->getMonitoredActiveInterface(), elementName,
            innerContext, context);
    }
    else
    {
        errors.append(QObject::tr("No %1 set for %2 within %3").arg(elementName).arg(innerContext).arg(context));
    }
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInMonitorInterface()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInSingleMonitorInterface(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MonitorInterface> monitorInterface, QString const& elementName, QString const& innerContext,
    QString const& context) const
{
    QSharedPointer<AL_IPXACTModels::ComponentInstance> referencedInstance =
        getReferencedComponentInstance(monitorInterface->getComponentReference());

    findErrorsInComponentReference(errors, monitorInterface->getComponentReference(), referencedInstance,
        elementName, innerContext, context);

    QSharedPointer<const AL_IPXACTModels::Component> referencedComponent = getReferencedComponent(referencedInstance);
    findErrorsInBusReference(errors, monitorInterface->getBusReference(), referencedComponent, elementName,
        innerContext, context);
}

//-----------------------------------------------------------------------------
// Function: InterconnectionValidator::findErrorsInMonitorInterfaces()
//-----------------------------------------------------------------------------
void InterconnectionValidator::findErrorsInMonitorInterfaces(QVector<QString>& errors,
    QSharedPointer<AL_IPXACTModels::MonitorInterconnection> connection, QString const& innerContext, QString const& context) const
{
    if (!connection->getMonitorInterfaces()->isEmpty())
    {
        QMap<QString, QString> interfaceReferences;
        if (connection->getMonitoredActiveInterface())
        {
            interfaceReferences.insert(connection->getMonitoredActiveInterface()->getComponentReference(),
                connection->getMonitoredActiveInterface()->getBusReference());
        }

        QString elementName = QLatin1String("monitor interface");
        foreach (QSharedPointer<AL_IPXACTModels::MonitorInterface> monitorInterface, *connection->getMonitorInterfaces())
        {
            if (!referenceCombinationIsUnique(interfaceReferences, monitorInterface->getComponentReference(),
                monitorInterface->getBusReference()))
            {
                errors.append(QObject::tr("Component reference '%1' and bus reference '%2' pair is not unique in "
                    "monitor interfaces of %3 within %4.")
                    .arg(monitorInterface->getComponentReference()).arg(monitorInterface->getBusReference())
                    .arg(innerContext).arg(context));
            }
            else
            {
                interfaceReferences.insert(monitorInterface->getComponentReference(),
                    monitorInterface->getBusReference());
            }

            findErrorsInSingleMonitorInterface(errors, monitorInterface, elementName, innerContext, context);
        }
    }
    else
    {
        errors.append(QObject::tr("No monitor interfaces set for %1 within %2").arg(innerContext).arg(context));
    }
}


} // namespace Validator
} // namespace AL_KactusAPI
