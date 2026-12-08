
//-----------------------------------------------------------------------------
// File: MetaInstance.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Janne Virtanen
// Date: 11.01.2017
//
// Description:
// An instance of a component instance within a hierarchy with its parameters and interfaces parsed.
//-----------------------------------------------------------------------------
#include <KactusAPI/BuildOptions.h>
#include <KactusAPI/MessageMediator.h>
#include "MetaInstance.h"

namespace
{

// Active, inactive, or an isPresent expression the parser could not reduce to 0 or 1.
// Added: 05.11.2026
enum class PortMapPresence
{
    Active,
    Inactive,
    Invalid
};

//-----
// Function: EvaluatePortMapPresence()
// Date: 05.11.2026
// Empty isPresent keeps the port map. A parsed 1 keeps it and a parsed 0 drops it.
// The parser valid flag is required so a failed expression is not treated as 0.
//-----
PortMapPresence EvaluatePortMapPresence(
    AL_KactusAPI::IPXactSystemVerilogParser const& parser,
    QString const& isPresent)
{
    if (isPresent.isEmpty())
    {
        return PortMapPresence::Active;
    }

    // Failed expressions stay invalid. MetaInstance::parseExpression() would turn "x" into "0".
    // Added: 05.11.2026
    bool expressionValid = false;
    const QString parsed = parser.parseExpression(isPresent, &expressionValid);
    if (!expressionValid)
    {
        return PortMapPresence::Invalid;
    }

    if (parsed == QStringLiteral("1"))
    {
        return PortMapPresence::Active;
    }

    if (parsed == QStringLiteral("0"))
    {
        return PortMapPresence::Inactive;
    }

    return PortMapPresence::Invalid;
}

//-----
// Function: WarnIfArrayElementAssigned()
// Date: 28.11.2026
// The same unpacked element written twice is left in the netlist and reported.
// A port map without an index is a whole-port assignment and is not checked here.
//-----
void WarnIfArrayElementAssigned(
    MessageMediator* messages,
    QString const& context,
    QString const& portName,
    QMultiMap<QString, QSharedPointer<AL_Plugins::MetaPortAssignment> > const& existing,
    QString const& arrayIndex)
{
    if (arrayIndex.isEmpty() || messages == nullptr)
    {
        return;
    }

    for (QSharedPointer<AL_Plugins::MetaPortAssignment> assignment : existing)
    {
        if (assignment && assignment->arrayIndex_ == arrayIndex)
        {
            messages->showError(QObject::tr("%1: Port %2 array element %3 is assigned more than once.")
                .arg(context, portName, arrayIndex));
            return;
        }
    }
}

}

namespace AL_Plugins
{

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::MetaInstance()
    //-----------------------------------------------------------------------------
    MetaInstance::MetaInstance(QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance,
                               AL_KactusAPI::LibraryInterface* designInterface,
                               AL_KactusAPI::LibraryInterface* libraryInterface,
                               MessageMediator* messages,
                               QSharedPointer<AL_IPXACTModels::Component> component,
                               QSharedPointer<AL_IPXACTModels::View> activeView) :
        MetaComponent(messages, component, activeView),
        componentInstance_(componentInstance),
        designInterface_(designInterface),
        libraryInterface_(libraryInterface),
        interfaces_(new QMap<QString,QSharedPointer<MetaInterface> >)
    {

    }

    //-----------------------------------------------------------------------------
    // Function:  MetaInstance::parseInstance()
    //-----------------------------------------------------------------------------
    void MetaInstance::parseInstance()
    {
        // Initialize the parameter parsing: Find parameters from both the instance and the top component.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Parameter> > > ilist(getParameters());
        QSharedPointer<AL_KactusAPI::ListParameterFinder> instanceFinder(new AL_KactusAPI::ListParameterFinder);
        instanceFinder->setParameterList(ilist);

        // Create parser using the applicable finders.
        AL_KactusAPI::IPXactSystemVerilogParser instanceParser(instanceFinder);

        // Parse the interfaces and ports.
        parseInterfaces();
        parsePorts(instanceParser);
        parsePortAssignments(instanceParser);

        parseMetaParameters(); 
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::parseExpression()
    //-----------------------------------------------------------------------------
    QString MetaInstance::parseExpression(AL_KactusAPI::IPXactSystemVerilogParser const& parser,  QString const& expression)
    {
        QString value = parser.parseExpression(expression);

        if (value == QStringLiteral("x"))
        {
            return QStringLiteral("0");
        }

        return value;
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::parseInterfaces()
    //-----------------------------------------------------------------------------
    void MetaInstance::parseInterfaces()
    {
        foreach(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, *getComponent()->getBusInterfaces())
        {
            // Find the correct abstraction type.        
            QString viewName = QString();        
            if (getActiveView())
            {
                viewName = getActiveView()->name();
            }

            QSharedPointer<AL_IPXACTModels::AbstractionType> absType = busInterface->getAbstractionContainingView(viewName);
            if (!absType)
            {
                messages_->showError(
                    QObject::tr("Component %1: Bus interface %2 does not have an abstraction type.")
                    .arg(getComponent()->getVlnv().toString(), busInterface->name()));
                continue;
            }

            // An abstraction definition is needed. It comes through VLNV reference.
            QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> absRef = absType->getAbstractionRef();
            if (!absRef)
            {
                messages_->showError(
                    QObject::tr("Component %1: Abstraction type in bus interface %2 does not have abstraction reference.")
                    .arg(getComponent()->getVlnv().toString(), busInterface->name()));
                continue;
            }

            // Find the abstraction definition from the library.
    //        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = libraryInterface_->getModel<AbstractionDefinition>(*absRef);
            QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef;
            absDef = designInterface_->getModel<AL_IPXACTModels::AbstractionDefinition>(*absRef);

            if (!absDef)
            {
                absDef = libraryInterface_->getModel<AL_IPXACTModels::AbstractionDefinition>(*absRef);

                if (!absDef)
                {
                    messages_->showError(
                        QObject::tr("Component %1: Abstraction definition for bus interface %2 was not found: %3")
                        .arg(getComponent()->getVlnv().toString(), busInterface->name(), absRef->toString()));
                    continue;
                }
            }

            // Create "our" interface for each IP-XACT interface. Take the relevant values.
            QSharedPointer<MetaInterface> mInterface(new MetaInterface);
            mInterface->interface_ = busInterface;
            mInterface->absType_ = absType;
            mInterface->absDef_ = absDef;

            // Insert to the interface to the list.
            interfaces_->insert(busInterface->name(), mInterface);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::parsePorts()
    //-----------------------------------------------------------------------------
    void MetaInstance::parsePorts(AL_KactusAPI::IPXactSystemVerilogParser const& parser)
    {
        foreach (QSharedPointer<AL_IPXACTModels::Port> cport, *getComponent()->getPorts())
        {        
            QSharedPointer<MetaPort> mPort(new MetaPort);
            mPort->port_ = cport;
            mPort->arrayBounds_.first = "";
            mPort->arrayBounds_.second = "";
            mPort->width_ = "";
            mPort->vectorBounds_.first = parseExpression(parser, cport->getLeftBound());
            mPort->vectorBounds_.second = parseExpression(parser, cport->getRightBound());
            mPort->defaultValue_ = parseExpression(parser, cport->getDefaultValue());

            mPort->isWire_ = false;
            mPort->isTransactional_ = false;

            if (cport->getWire())
            {
                mPort->isWire_ = true;
                mPort->arrayBounds_.first = parseExpression(parser, cport->getArrayLeft());
                mPort->arrayBounds_.second = parseExpression(parser, cport->getArrayRight());
            }
            else if (cport->getTransactional())
            {
                mPort->isTransactional_ = true;
                mPort->width_ = parseExpression(parser, cport->getTransactional()->getBusWidth());
            }

            getPorts()->insert(cport->name(), mPort);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::parsePortAssignments()
    // Changed: 05.11.2026 — Skip port maps whose isPresent is not 1, and resolve
    // logical ports through abstraction extends so a hierarchical logical name
    // such as spi_dual0_sclk connects instead of taking the abstraction default.
    //-----------------------------------------------------------------------------
    void MetaInstance::parsePortAssignments(AL_KactusAPI::IPXactSystemVerilogParser const& parser)
    {
        for (QSharedPointer<MetaInterface> mInterface: *interfaces_)
        {
            // Own logical ports first, then ports inherited through extends.
            // designInterface_ is tried before libraryInterface_. Added: 05.11.2026
            const QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>> extendedPorts =
                AL_KactusAPI::BusDefinitionUtils::getExtendedLogicalSignals(
                    mInterface->absDef_, designInterface_, libraryInterface_);

            for (QSharedPointer<AL_IPXACTModels::PortMap> pMap: *mInterface->absType_->getPortMaps())
            {
                if (!pMap->getPhysicalPort() || !pMap->getLogicalPort() ||
                    !getPorts()->contains(pMap->getPhysicalPort()->name_))
                {
                    continue;
                }

                // Changed: 05.11.2026 — Honor port-map isPresent. Empty stays active.
                // 0 is inactive. Any other parsed value is reported and skipped.
                const PortMapPresence presence = EvaluatePortMapPresence(parser, pMap->getIsPresent());
                if (presence == PortMapPresence::Invalid)
                {
                    messages_->showError(QObject::tr("Component %1, Bus interface %2: Invalid isPresent"
                        " value in port map for logical port %3 (must be 0 or 1).")
                        .arg(getComponent()->getVlnv().toString(),
                        mInterface->interface_->name(),
                        pMap->getLogicalPort()->name_));
                    continue;
                }

                if (presence == PortMapPresence::Inactive)
                {
                    continue;
                }

                // The physical port must match an existing component port.
                QSharedPointer<MetaPort> mPort = getPorts()->value(pMap->getPhysicalPort()->name_);

                // Changed: 05.11.2026 — Search this abstraction and the extends chain.
                // A nearer declaration wins because own ports are listed first.
                QSharedPointer<AL_IPXACTModels::PortAbstraction> portAbstraction =
                    AL_IPXACTModels::Search::findByName(pMap->getLogicalPort()->name_, extendedPorts);

                if (!portAbstraction)
                {
                    messages_->showError(QObject::tr("Component %1, Bus interface %2: Port abstraction"
                        " was not found for logical port %3 at abstraction definition %4.")
                        .arg(getComponent()->getVlnv().toString(),
                        mInterface->interface_->name(),
                        pMap->getLogicalPort()->name_,
                        mInterface->absDef_->getVlnv().toString()));
                    continue;
                }

                // Parse the port map bounds.
                QPair<QString, QString> logicalBounds = logicalPortBoundsInMapping(parser, pMap);
                QPair<QString, QString> physicalBounds = physicalPortBoundsInMapping(parser, pMap);

                // If physical bounds do not exist, they are the same as the port bounds.
                if (physicalBounds.first.isEmpty() || physicalBounds.second.isEmpty())
                {
                    physicalBounds = mPort->vectorBounds_;
                }

                // If logical bounds do not exist, they are the same as the physical bounds.
                if (logicalBounds.first.isEmpty() || logicalBounds.second.isEmpty())
                {
                    // Pick the total width of the physical bounds.
                    int left = parseExpression(parser, physicalBounds.first).toInt();
                    int right = parseExpression(parser, physicalBounds.second).toInt();

                    // This is [abs(physical.left physical.right):0]
                    logicalBounds.first = QString::number(abs(left - right));
                    logicalBounds.second = QStringLiteral("0");
                }

                // Every mapping using the port creates a new assignment for the port.
                QSharedPointer<MetaPortAssignment> mUpPortAssignment(new MetaPortAssignment);
                mUpPortAssignment->mappedInterface_ = mInterface;
                mUpPortAssignment->logicalBounds_ = logicalBounds;
                mUpPortAssignment->physicalBounds_ = physicalBounds;
                mUpPortAssignment->invert_ = pMap->getInvert().toBool();
                // Changed: 28.11.2026 — Keep the physical array index, such as [0] for mst0.
                mUpPortAssignment->arrayIndex_ = arrayIndexInMapping(parser, pMap);

                // The default value comes from the port abstraction.
                mUpPortAssignment->defaultValue_ = portAbstraction->getDefaultValue();

                // Create a copy of the assignments.
                QSharedPointer<MetaPortAssignment> mDownPortAssignment(new MetaPortAssignment(*mUpPortAssignment));

                QString const portContext = getComponent()->getVlnv().toString();
                WarnIfArrayElementAssigned(messages_, portContext, mPort->port_->name(),
                    mPort->upAssignments_, mUpPortAssignment->arrayIndex_);
                WarnIfArrayElementAssigned(messages_, portContext, mPort->port_->name(),
                    mPort->downAssignments_, mDownPortAssignment->arrayIndex_);

                // There must be an assignment for both directions in hierarchy.
                mPort->upAssignments_.insert(pMap->getLogicalPort()->name_, mUpPortAssignment);
                mPort->downAssignments_.insert(pMap->getLogicalPort()->name_, mDownPortAssignment);

                // Associate the meta port with the interface.
                mInterface->ports_.insert(mPort->port_->name(), mPort);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::logicalPortBoundsInMapping()
    //-----------------------------------------------------------------------------
    QPair<QString, QString> MetaInstance::logicalPortBoundsInMapping(AL_KactusAPI::IPXactSystemVerilogParser const& parser,
        QSharedPointer<AL_IPXACTModels::PortMap> portMap) const
    {
        QPair<QString, QString> bounds;

        QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();

        if (logicalPort && logicalPort->range_)
        {
            // Pick the range expressions as the logical bounds.
            bounds.first = parseExpression(parser, logicalPort->range_->getLeft());
            bounds.second = parseExpression(parser, logicalPort->range_->getRight());
        }

        return bounds;
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::physicalPortBoundsInMapping()
    //-----------------------------------------------------------------------------
    QPair<QString, QString> MetaInstance::physicalPortBoundsInMapping(AL_KactusAPI::IPXactSystemVerilogParser const& parser,
        QSharedPointer<AL_IPXACTModels::PortMap> portMap) const
    {
        QPair<QString, QString> bounds;

        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physPort = portMap->getPhysicalPort();

        if (physPort && physPort->partSelect_)
        {
            // Pick the part select expressions as the total width of the physical bounds.
            bounds.first = parseExpression(parser, physPort->partSelect_->getLeftRange());
            bounds.second = parseExpression(parser, physPort->partSelect_->getRightRange());
        }

        return bounds;
    }

    //-----------------------------------------------------------------------------
    // Function: MetaInstance::arrayIndexInMapping()
    // Date: 28.11.2026
    // Each physical index becomes one Verilog bracket. An index-only partSelect
    // still selects the full vector; the brackets are stored separately.
    //-----------------------------------------------------------------------------
    QString MetaInstance::arrayIndexInMapping(AL_KactusAPI::IPXactSystemVerilogParser const& parser,
        QSharedPointer<AL_IPXACTModels::PortMap> portMap) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physPort = portMap->getPhysicalPort();
        if (!physPort || !physPort->partSelect_ || !physPort->partSelect_->getIndices())
        {
            return QString();
        }

        QString suffix;
        for (QString const& index : *physPort->partSelect_->getIndices())
        {
            QString const parsed = parseExpression(parser, index);
            if (!parsed.isEmpty())
            {
                suffix += QLatin1Char('[') + parsed + QLatin1Char(']');
            }
        }

        return suffix;
    }

    //-----
    // Function: MetaInstance::SetVerilogParameterValue()
    // Date: 23.10.2026
    // Stores the hierarchical Verilog expression printed for one instance parameter.
    // An empty parameter id is ignored so a missing value id cannot overwrite the map.
    //-----
    void MetaInstance::SetVerilogParameterValue(QString const& parameterId, QString const& verilogExpression)
    {
        if (parameterId.isEmpty())
        {
            return;
        }

        _VerilogParameterValues.insert(parameterId, verilogExpression);
    }

    //-----
    // Function: MetaInstance::VerilogParameterValue()
    // Date: 23.10.2026
    // Returns the stored Verilog expression, or an empty string when the id was not stored.
    //-----
    QString MetaInstance::VerilogParameterValue(QString const& parameterId) const
    {
        return _VerilogParameterValues.value(parameterId);
    }

} // namespace AL_Plugins
