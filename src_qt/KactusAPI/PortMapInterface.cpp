#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortMapInterface.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 22.10.2020
//
// Description:
// Interface for editing port maps.
//-----------------------------------------------------------------------------
#include "PortMapInterface.h"
#include "PortsInterface.h"
#include "PortAbstractionInterface.h"

namespace
{
    std::string const PORTMAP_TYPE = "portMap";

    QString const MULTIPLE_SELECTED = "[multiple]";
    QString const UNKNOWN_PORT = "Unknown";

    //-----
    // Function: CreateLogicalPortView()
    // Date: 29.10.2026
    // Builds an unsaved abstraction definition whose logical ports are absDef's own
    // ports plus extends ancestors. The first occurrence of a name is kept.
    // Port objects are shared; the library document list is not modified.
    //-----
    QSharedPointer<AL_IPXACTModels::AbstractionDefinition> CreateLogicalPortView(
        QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> absDef,
        AL_KactusAPI::LibraryInterface* library)
    {
        // Unsaved port list for the Port Maps logical-port UI. Added: 29.10.2026
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> logicalView(
            new AL_IPXACTModels::AbstractionDefinition());

        // Names already copied. The nearer definition stays. Added: 29.10.2026
        QSet<QString> seenNames;
        // Own ports, then ancestor ports. Added: 29.10.2026
        const QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>> extendedPorts =
            AL_KactusAPI::BusDefinitionUtils::getExtendedLogicalSignals(absDef, library);
        for (QSharedPointer<AL_IPXACTModels::PortAbstraction> const& port : extendedPorts)
        {
            if (!port)
            {
                continue;
            }

            // Logical name used to drop a farther duplicate. Added: 29.10.2026
            const QString portName = port->name();
            if (seenNames.contains(portName))
            {
                continue;
            }

            seenNames.insert(portName);
            logicalView->getLogicalPorts()->append(port);
        }

        return logicalView;
    }
};

namespace AL_KactusAPI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentInstantiationInterface::ComponentInstantiationInterface()
    //-----------------------------------------------------------------------------
    PortMapInterface::PortMapInterface(
        QSharedPointer<AL_KactusAPI::Validator::PortMapValidator> validator,
        QSharedPointer<ExpressionParser> expressionParser, QSharedPointer<ExpressionFormatter> expressionFormatter,
        PortsInterface* physicalPortInterface, PortAbstractionInterface* logicalPortInterface):
    ParameterizableInterface(expressionParser, expressionFormatter),
    CommonInterface(),
    portMaps_(),
    validator_(validator),
    abstractionDef_(),
    interfaceMode_(),
    systemGroup_(""),
    logicalPortInterface_(logicalPortInterface),
    physicalPortInterface_(physicalPortInterface)
    {

    }
    
    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setupLogicalPorts()
    // Changed: 29.10.2026 — The logical-port UI reads an unsaved view that includes
    // extends ancestors. abstractionDef_ and the validator keep the original
    // document so error logs still show its VLNV.
    //-----------------------------------------------------------------------------
    void PortMapInterface::setupAbstractionDefinition(
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> absDef,
        AL_KactusAPI::LibraryInterface* library)
    {
        abstractionDef_ = absDef;

        if (!absDef || !library)
        {
            logicalPortInterface_->setAbsDef(absDef);
        }
        else
        {
            logicalPortInterface_->setAbsDef(CreateLogicalPortView(absDef, library));
        }

        validator_->abstractionDefinitionChanged(absDef, interfaceMode_);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setupPhysicalPorts()
    //-----------------------------------------------------------------------------
    void PortMapInterface::setupPhysicalPorts(QSharedPointer<AL_IPXACTModels::Component> component)
    {
        physicalPortInterface_->setPorts(component);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setupPortMaps()
    //-----------------------------------------------------------------------------
    void PortMapInterface::setupPortMaps(QSharedPointer<AL_IPXACTModels::AbstractionType> abstractionType)
    {
        portMaps_ = abstractionType->getPortMaps();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setupBusMode()
    //-----------------------------------------------------------------------------
    void PortMapInterface::setupBusMode(General::InterfaceMode busMode)
    {
        interfaceMode_ = busMode;

        if (abstractionDef_)
        {
            validator_->abstractionDefinitionChanged(abstractionDef_, interfaceMode_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setupSystemGroup()
    //-----------------------------------------------------------------------------
    void PortMapInterface::setupSystemGroup(QString const& systemGroup)
    {
        systemGroup_ = systemGroup.toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getIndexedItemName()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getIndexedItemName(int const& itemIndex) const
    {
        return getLogicalPortName(itemIndex);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::itemCount()
    //-----------------------------------------------------------------------------
    int PortMapInterface::itemCount() const
    {
        int mapCount = 0;
        if (portMaps_)
        {
            mapCount = portMaps_->size();
        }

        return mapCount;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getItemNames()
    //-----------------------------------------------------------------------------
    std::vector<std::string> PortMapInterface::getItemNames() const
    {
        std::vector<std::string> names;

        for (int i = 0; i < itemCount(); ++i)
        {
            std::string currentPortName = getLogicalPortName(i);
            if (std::find(names.cbegin(), names.cend(), currentPortName) == names.cend())
            {
                names.push_back(currentPortName);
            }
        }

        return names;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalPortName()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalPortName(int const& portMapIndex) const
    {
        std::string logicalPortName("");

        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map && map->getLogicalPort())
        {
            logicalPortName = map->getLogicalPort()->name_.toStdString();
        }

        return logicalPortName;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setLogicalPort()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setLogicalPort(int const& portMapIndex, std::string const& newName)
    {
        std::string busModeString(General::interfaceMode2Str(interfaceMode_).toStdString());

        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map && logicalPortInterface_->portHasMode(newName, busModeString, systemGroup_))
        {
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = map->getLogicalPort();
            if (!logicalPort && !newName.empty())
            {
                logicalPort = QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort>(new AL_IPXACTModels::PortMap::LogicalPort());
                map->setLogicalPort(logicalPort);
            }

            logicalPort->name_ = QString::fromStdString(newName);

            if (newName.empty())
            {
                removeEmptyLogicalPort(map);
            }

            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::removeEmptyLogicalPort()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::removeEmptyLogicalPort(QSharedPointer<AL_IPXACTModels::PortMap> editedPortMap)
    {
        QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> mappedLogical = editedPortMap->getLogicalPort();
        if (mappedLogical->name_.isEmpty() && !mappedLogical->range_)
        {
            editedPortMap->setLogicalPort(QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort>());
            return true;
        }
        else
        {
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::hasPhysicalPort()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::hasPhysicalPort(int const& portMapIndex) const
    {
        return portMapIndex >= 0 && portMapIndex < itemCount() && portMaps_->at(portMapIndex)->getPhysicalPort();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalPortName()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalPortName(int const& portMapIndex) const
    {
        std::string physicalName("");

        QSharedPointer<AL_IPXACTModels::PortMap> portMap = getPortMap(portMapIndex);
        if (portMap)
        {
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = portMap->getPhysicalPort();
            if (physicalPort)
            {
                physicalName = physicalPort->name_.toStdString();
            }
        }

        return physicalName;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setPhysicalPort()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setPhysicalPort(int const& portMapIndex, std::string const& newPhysicalName)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> editedPortMap = getPortMap(portMapIndex);
        if (!editedPortMap)
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = editedPortMap->getPhysicalPort();
        if (!physicalPort)
        {
            physicalPort = QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort>(
                new AL_IPXACTModels::PortMap::PhysicalPort(QString::fromStdString(newPhysicalName)));

            editedPortMap->setPhysicalPort(physicalPort);
        }
        else
        {
            physicalPort->name_ = QString::fromStdString(newPhysicalName);
        }

        if (newPhysicalName.empty())
        {
            removeEmptyPhysicalPort(editedPortMap);
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::removeEmptyPhysicalPort()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::removeEmptyPhysicalPort(QSharedPointer<AL_IPXACTModels::PortMap> editedPortMap)
    {
        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = editedPortMap->getPhysicalPort();
        if (physicalPort)
        {
            if (removeEmptyPhysicalPartSelect(physicalPort) && physicalPort->name_.isEmpty())
            {
                editedPortMap->getPhysicalPort().clear();
                editedPortMap->setPhysicalPort(QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort>());
            }
            else
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::removeEmptyPhysicalPartSelect()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::removeEmptyPhysicalPartSelect(QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort)
    {
        if (physicalPort->partSelect_)
        {
            QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = physicalPort->partSelect_;
            if (physicalPart->getIndices()->isEmpty() &&
                physicalPart->getLeftRange().isEmpty() && physicalPart->getRightRange().isEmpty())
            {
                physicalPort->partSelect_.clear();
                physicalPort->partSelect_ = QSharedPointer<AL_IPXACTModels::PartSelect>();
            }
            else
            {
                return false;
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalPresence()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalPresence(int const& portMapIndex)
    {
        std::string logicalPortName = getLogicalPortName(portMapIndex);
        return getLogicalPresenceWithLogicalPort(logicalPortName);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalPresenceWithLogicalPort()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalPresenceWithLogicalPort(std::string const& logicalName)
    {
        std::string busMode = General::interfaceMode2Str(interfaceMode_).toStdString();

        AL_IPXACTModels::PresenceTypes::Presence requirement =
            logicalPortInterface_->getPresence(logicalName, busMode, systemGroup_);
        if (requirement == AL_IPXACTModels::PresenceTypes::UNKNOWN)
        {
            requirement = AL_IPXACTModels::PresenceTypes::OPTIONAL;
        }

        return AL_IPXACTModels::PresenceTypes::presence2Str(requirement).toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getInvertString()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getInvertString(int const& portMapIndex) const
    {
        AL_IPXACTModels::BooleanValue invertValue;
        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map)
        {
            invertValue = map->getInvert();
        }

        return invertValue.toString().toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getInvertValue()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::BooleanValue PortMapInterface::getInvertValue(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map)
        {
            return map->getInvert();
        }

        return AL_IPXACTModels::BooleanValue();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getInvertBool()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::getInvertBool(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map)
        {
            return map->getInvert().toBool();
        }
    
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setInvertValue()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setInvertValue(int const& portMapIndex, bool newInvertValue) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (!map)
        {
            return false;
        }

        map->setInvert(newInvertValue);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getIsInformativeString()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getIsInformativeString(int const& portMapIndex) const
    {
        AL_IPXACTModels::BooleanValue isInfo;
        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map)
        {
            isInfo = map->getIsInformative();
        }

        return isInfo.toString().toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getIsInformativeValue()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::getIsInformativeValue(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map)
        {
            return map->getIsInformative().toBool();
        }
    
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setIsInformativeValue()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setIsInformativeValue(int const& portMapIndex, bool newIsInformativeValue) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> editedPortMap = getPortMap(portMapIndex);
        if (!editedPortMap)
        {
            return false;
        }

        editedPortMap->setIsInformative(newIsInformativeValue);
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalTieOffValue()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalTieOffValue(int const& portMapIndex, int const& baseNumber) const
    {
        QString logicalTieOff("");
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap)
        {
            logicalTieOff = selectedPortMap->getLogicalTieOff();
        }

        return parseExpressionToBaseNumber(logicalTieOff, baseNumber).toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalTieOffFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalTieOffFormattedExpression(int const& portMapIndex) const
    {
        QString logicalTieOff("");
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap)
        {
            logicalTieOff = selectedPortMap->getLogicalTieOff();
        }

        return formattedValueFor(logicalTieOff).toStdString();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalTieOffExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalTieOffExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap)
        {
            return selectedPortMap->getLogicalTieOff().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setLogicalTieOff()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setLogicalTieOff(int const& portMapIndex, std::string const& newTieOff)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> portMap = getPortMap(portMapIndex);
        if (!portMap)
        {
            return false;
        }

        portMap->setLogicalTieOff(QString::fromStdString(newTieOff));
        return true;
    }

    //-----
    // Function: PortMapInterface::getIsPresentValue()
    // Date: 02.11.2026
    // Returns the calculated port map isPresent (empty stays empty).
    //-----
    std::string PortMapInterface::getIsPresentValue(int const& portMapIndex, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (!selectedPortMap)
        {
            return std::string("");
        }

        return parseExpressionToBaseNumber(selectedPortMap->getIsPresent(), baseNumber).toStdString();
    }

    //-----
    // Function: PortMapInterface::getIsPresentFormattedExpression()
    // Date: 02.11.2026
    // Returns the formatted port map isPresent expression for the table display.
    //-----
    std::string PortMapInterface::getIsPresentFormattedExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (!selectedPortMap)
        {
            return std::string("");
        }

        return formattedValueFor(selectedPortMap->getIsPresent()).toStdString();
    }

    //-----
    // Function: PortMapInterface::getIsPresentExpression()
    // Date: 02.11.2026
    // Returns the raw port map isPresent expression for editing.
    //-----
    std::string PortMapInterface::getIsPresentExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (!selectedPortMap)
        {
            return std::string("");
        }

        return selectedPortMap->getIsPresent().toStdString();
    }

    //-----
    // Function: PortMapInterface::setIsPresent()
    // Date: 02.11.2026
    // Stores the port map ipxact:isPresent expression.
    //-----
    bool PortMapInterface::setIsPresent(int const& portMapIndex, std::string const& newIsPresent)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> portMap = getPortMap(portMapIndex);
        if (!portMap)
        {
            return false;
        }

        portMap->setIsPresent(QString::fromStdString(newIsPresent));
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalLeftBoundValue()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalLeftBoundValue(int const& portMapIndex, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getLogicalPort() && selectedPortMap->getLogicalPort()->range_)
        {
            return parseExpressionToBaseNumber(selectedPortMap->getLogicalPort()->range_->getLeft(), baseNumber).
                toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalLeftBoundFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalLeftBoundFormattedExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getLogicalPort() && selectedPortMap->getLogicalPort()->range_)
        {
            return formattedValueFor(selectedPortMap->getLogicalPort()->range_->getLeft()).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalLeftBoundExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalLeftBoundExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getLogicalPort() && selectedPortMap->getLogicalPort()->range_)
        {
            return selectedPortMap->getLogicalPort()->range_->getLeft().toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setLogicalLeftBound()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setLogicalLeftBound(int const& portMapIndex, std::string const& newLogicalLeft)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (!selectedPortMap || !selectedPortMap->getLogicalPort())
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = selectedPortMap->getLogicalPort();
        if (!logicalPort->range_ && !newLogicalLeft.empty())
        {
            QSharedPointer<AL_IPXACTModels::Range> newRange(new AL_IPXACTModels::Range(QString::fromStdString(newLogicalLeft), ""));
            logicalPort->range_ = newRange;
        }
        else if (logicalPort->range_)
        {
            logicalPort->range_->setLeft(QString::fromStdString(newLogicalLeft));
        }

        if (newLogicalLeft.empty())
        {
            if (removeEmptyRange(logicalPort))
            {
                removeEmptyLogicalPort(selectedPortMap);
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::removeEmptyRange()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::removeEmptyRange(QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> editedPortLogical)
    {
        if (editedPortLogical->range_ && editedPortLogical->range_->getLeft().isEmpty() &&
            editedPortLogical->range_->getRight().isEmpty())
        {
            editedPortLogical->range_.clear();
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalRightBoundValue()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalRightBoundValue(int const& portMapIndex, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getLogicalPort() && selectedPortMap->getLogicalPort()->range_)
        {
            return parseExpressionToBaseNumber(
                selectedPortMap->getLogicalPort()->range_->getRight(), baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalRightBoundFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalRightBoundFormattedExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getLogicalPort() && selectedPortMap->getLogicalPort()->range_)
        {
            QString logicalRightBound(selectedPortMap->getLogicalPort()->range_->getRight());
            return formattedValueFor(logicalRightBound).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalRightBoundExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalRightBoundExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getLogicalPort() && selectedPortMap->getLogicalPort()->range_)
        {
            QString logicalRightBound(selectedPortMap->getLogicalPort()->range_->getRight());
            return logicalRightBound.toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setLogicalRightBound()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setLogicalRightBound(int const& portMapIndex, std::string const& newLogicalRight)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (!selectedPortMap || !selectedPortMap->getLogicalPort())
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = selectedPortMap->getLogicalPort();
        if (!logicalPort->range_ && !newLogicalRight.empty())
        {
            QSharedPointer<AL_IPXACTModels::Range> newRange(new AL_IPXACTModels::Range("", QString::fromStdString(newLogicalRight)));
            logicalPort->range_ = newRange;
        }
        else if (logicalPort->range_)
        {
            logicalPort->range_->setRight(QString::fromStdString(newLogicalRight));
        }

        if (newLogicalRight.empty())
        {
            if (removeEmptyRange(logicalPort))
            {
                removeEmptyLogicalPort(selectedPortMap);
            }
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalLeftBoundValue()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalLeftBoundValue(int const& portMapIndex, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getPhysicalPort() && selectedPortMap->getPhysicalPort()->partSelect_)
        {
            QString physicalLeftBound(selectedPortMap->getPhysicalPort()->partSelect_->getLeftRange());
            return parseExpressionToBaseNumber(physicalLeftBound, baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalLeftBoundFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalLeftBoundFormattedExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getPhysicalPort() && selectedPortMap->getPhysicalPort()->partSelect_)
        {
            QString physicalLeftBound(selectedPortMap->getPhysicalPort()->partSelect_->getLeftRange());
            return formattedValueFor(physicalLeftBound).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalLefttBoundExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalLeftBoundExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getPhysicalPort() && selectedPortMap->getPhysicalPort()->partSelect_)
        {
            QString physicalLeftBound(selectedPortMap->getPhysicalPort()->partSelect_->getLeftRange());
            return physicalLeftBound.toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setPhysicalLeftBound()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setPhysicalLeftBound(int const& portMapIndex, std::string const& newPhysicalLeft)
    {
        QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = getPhysicalPartSelect(portMapIndex);
        if (physicalPart)
        {
            physicalPart->setLeftRange(QString::fromStdString(newPhysicalLeft));
        }

        if (newPhysicalLeft.empty())
        {
            removeEmptyPhysicalPort(getPortMap(portMapIndex));
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalPartSelect()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PartSelect> PortMapInterface::getPhysicalPartSelect(int const& portMapIndex)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> portMap = getPortMap(portMapIndex);
        if (!portMap)
        {
            return QSharedPointer<AL_IPXACTModels::PartSelect>();
        }

        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = portMap->getPhysicalPort();
        if (!physicalPort)
        {
            physicalPort = QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort>(new AL_IPXACTModels::PortMap::PhysicalPort());
            portMap->setPhysicalPort(physicalPort);
        }

        if (!physicalPort->partSelect_)
        {
            QSharedPointer<AL_IPXACTModels::PartSelect> newPartSelect(new AL_IPXACTModels::PartSelect());
            physicalPort->partSelect_ = newPartSelect;
        }

        return physicalPort->partSelect_;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalRightBoundValue()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalRightBoundValue(int const& portMapIndex, int const& baseNumber) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getPhysicalPort() && selectedPortMap->getPhysicalPort()->partSelect_)
        {
            QString physicalRightBound(selectedPortMap->getPhysicalPort()->partSelect_->getRightRange());
            return parseExpressionToBaseNumber(physicalRightBound, baseNumber).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalRightBoundFormattedExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalRightBoundFormattedExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getPhysicalPort() && selectedPortMap->getPhysicalPort()->partSelect_)
        {
            QString physicalRightBound(selectedPortMap->getPhysicalPort()->partSelect_->getRightRange());
            return formattedValueFor(physicalRightBound).toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalRightBoundExpression()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalRightBoundExpression(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> selectedPortMap = getPortMap(portMapIndex);
        if (selectedPortMap && selectedPortMap->getPhysicalPort() && selectedPortMap->getPhysicalPort()->partSelect_)
        {
            QString physicalRightBound(selectedPortMap->getPhysicalPort()->partSelect_->getRightRange());
            return physicalRightBound.toStdString();
        }

        return std::string("");
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::setPhysicalRightBound()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::setPhysicalRightBound(int const& portMapIndex, std::string const& newPhysicalRight)
    {
        QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = getPhysicalPartSelect(portMapIndex);
        if (physicalPart)
        {
            physicalPart->setRightRange(QString::fromStdString(newPhysicalRight));
        }

        if (newPhysicalRight.empty())
        {
            removeEmptyPhysicalPort(getPortMap(portMapIndex));
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalPortIconPath()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getLogicalPortIconPath(int const& portMapIndex) const
    {
        std::string mappingPath(":resources/Res/cross.png");
        std::string busMode(General::interfaceMode2Str(interfaceMode_).toStdString());

        QSharedPointer<AL_IPXACTModels::PortMap> map = getPortMap(portMapIndex);
        if (map)
        {
            std::string logicalPortName(getLogicalPortName(portMapIndex));
            if (logicalPortInterface_->portHasMode(logicalPortName, busMode, systemGroup_))
            {
                mappingPath = logicalPortInterface_->getIconPathForSignal(logicalPortName, busMode, systemGroup_);
            }
        }

        return mappingPath;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalPortIconPath()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getPhysicalPortIconPath(int const& portMapIndex) const
    {
        std::string iconPath("");

        QSharedPointer<AL_IPXACTModels::PortMap> portMap = getPortMap(portMapIndex);
        if (portMap && portMap->getPhysicalPort())
        {
            std::string portName(getPhysicalPortName(portMapIndex));
            iconPath = physicalPortInterface_->getIconPathForPort(portName);
        }

        return iconPath;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::logicalPortExists()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::logicalPortExists(int const& portMapIndex) const
    {
        std::string interfaceMode = General::interfaceMode2Str(interfaceMode_).toStdString();
        std::string logicalPortName = getLogicalPortName(portMapIndex);
        return logicalPortInterface_->portHasMode(logicalPortName, interfaceMode, systemGroup_);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getAllReferencesToIdInItem()
    //-----------------------------------------------------------------------------
    int PortMapInterface::getAllReferencesToIdInItem(const std::string& itemName, std::string const&  valueID) const
    {
        int totalReferencesToParameter = 0;

        QList<QSharedPointer<AL_IPXACTModels::PortMap> > logicalMaps;
        for (int i = 0; i < itemCount(); ++i)
        {
            if (getLogicalPortName(i) == itemName)
            {
                logicalMaps.append(portMaps_->at(i));
            }
        }

        for (auto portMap : logicalMaps)
        {
            QString idString(QString::fromStdString(valueID));

            int referencesInLogicalPort = 0;
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();
            if (logicalPort && logicalPort->range_)
            {
                referencesInLogicalPort += logicalPort->range_->getLeft().count(idString);
                referencesInLogicalPort += logicalPort->range_->getRight().count(idString);
            }

            int referencesInPhysicalPort = 0;
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = portMap->getPhysicalPort();
            if (physicalPort && physicalPort->partSelect_)
            {
                QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = physicalPort->partSelect_;

                referencesInPhysicalPort += physicalPart->getLeftRange().count(idString);
                referencesInPhysicalPort += physicalPart->getRightRange().count(idString);

                if (physicalPart->getIndices())
                {
                    for (auto index : *physicalPart->getIndices())
                    {
                        referencesInPhysicalPort += index.count(idString);
                    }
                }
            }

            int referencesInTieOff = portMap->getLogicalTieOff().count(idString);

            // Changed: 02.11.2026 — Count parameter ids inside port map isPresent as well as tie-off.
            int referencesInIsPresent = portMap->getIsPresent().count(idString);

            totalReferencesToParameter = referencesInLogicalPort + referencesInPhysicalPort + referencesInTieOff
                + referencesInIsPresent;
        }

        return totalReferencesToParameter;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getExpressionsInSelectedPortMap()
    //-----------------------------------------------------------------------------
    std::vector<std::string> PortMapInterface::getExpressionsInSelectedPortMap(int const& portMapIndex) const
    {
        std::vector<std::string> expressionList;

        QSharedPointer<AL_IPXACTModels::PortMap> portMap = getPortMap(portMapIndex);
        if (portMap)
        {
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();
            if (logicalPort && logicalPort->range_)
            {
                expressionList.push_back(logicalPort->range_->getLeft().toStdString());
                expressionList.push_back(logicalPort->range_->getRight().toStdString());
            }

            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = portMap->getPhysicalPort();
            if (physicalPort && physicalPort->partSelect_)
            {
                QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = physicalPort->partSelect_;

                expressionList.push_back(physicalPart->getLeftRange().toStdString());
                expressionList.push_back(physicalPart->getRightRange().toStdString());

                if (physicalPart->getIndices())
                {
                    for (auto index : *physicalPart->getIndices())
                    {
                        expressionList.push_back(index.toStdString());
                    }
                }
            }

            // Changed: 02.11.2026 — Include port map isPresent so parameter references stay in sync.
            expressionList.push_back(portMap->getIsPresent().toStdString());
            expressionList.push_back(portMap->getLogicalTieOff().toStdString());
        }

        return expressionList;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::validateItems()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::validateItems() const
    {
    #if TO_DO_ERROR_20240104 == 0
        return std::all_of(portMaps_->cbegin(), portMaps_->cend(),
            [this](auto const& portMap) { return validator_->validate(portMap); });

        return std::all_of(portMaps_->cbegin(), portMaps_->cend(),
            [this](const& portMap) { return validator_->validate(portMap); });     //. declared

        return true;
    #else
        return true;     //. error
    #endif


    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::logicalPortIsValid()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::logicalPortIsValid(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            return validator_->hasValidLogicalPort(validatedPortMap->getLogicalPort());
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::physicalPortIsValid()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::physicalPortIsValid(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            QString logicalPortName;
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = validatedPortMap->getLogicalPort();
            if (logicalPort && !logicalPort->name_.isEmpty())
            {
                logicalPortName = logicalPort->name_;
            }

            // 05.06.2026: hasValidPhysicalPort reads bus/abstraction context from PortMapValidator state.
            return validator_->hasValidPhysicalPort(
                validatedPortMap->getPhysicalPort(),
                logicalPortName);
        }

        return false;
    }
        
    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::physicalPortIsValid()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::physicalMappingIsValid(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            return validator_->hasValidPhysicalMapping(validatedPortMap);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::connectedPortsHaveValidPortTypes()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::connectedPortsHaveValidPortTypes(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            std::string physicalPortName(getPhysicalPortName(portMapIndex));
            std::string logicalPortName(getLogicalPortName(portMapIndex));

            QSharedPointer<AL_IPXACTModels::Port> physicalPortPointer = physicalPortInterface_->getPort(physicalPortName);
            QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPortPointer = logicalPortInterface_->getPort(logicalPortName);

            return validator_->connectedPortsHaveValidPortTypes(logicalPortPointer, physicalPortPointer);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::connectedPortsHaveValidDirections()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::connectedPortsHaveValidDirections(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            std::string physicalPortName(getPhysicalPortName(portMapIndex));
            std::string logicalPortName(getLogicalPortName(portMapIndex));

            QSharedPointer<AL_IPXACTModels::Port> physicalPortPointer = physicalPortInterface_->getPort(physicalPortName);
            QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPortPointer = logicalPortInterface_->getPort(logicalPortName);

            return validator_->connectedPortsHaveValidDirections(logicalPortPointer, physicalPortPointer);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::connectedPortsHaveValidInitiatives()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::connectedPortsHaveValidInitiatives(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            std::string physicalPortName(getPhysicalPortName(portMapIndex));
            std::string logicalPortName(getLogicalPortName(portMapIndex));

            QSharedPointer<AL_IPXACTModels::Port> physicalPortPointer = physicalPortInterface_->getPort(physicalPortName);
            QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPortPointer = logicalPortInterface_->getPort(logicalPortName);

            return validator_->connectedPortsHaveValidInitiatives(logicalPortPointer, physicalPortPointer);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::connectedPortsHaveSameRange()
    // Changed: 22.12.2026 — Pass the mapped ports so omitted ranges use the
    // abstraction width and the component port bounds.
    //-----------------------------------------------------------------------------
    bool PortMapInterface::connectedPortsHaveSameRange(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            return validator_->connectedPortsHaveSameRange(
                validatedPortMap->getLogicalPort(), validatedPortMap->getPhysicalPort());
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::tieOffIsValid()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::tieOffIsValid(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap)
        {
            QString logicalPortName;
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = validatedPortMap->getLogicalPort();
            if (logicalPort && !logicalPort->name_.isEmpty())
            {
                logicalPortName = logicalPort->name_;
            }

            // Changed: 05.06.2026 — Pass hasPhysicalPortConnected derived from port map physical port.
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = validatedPortMap->getPhysicalPort();
            bool const hasPhysicalPortConnected =
                !physicalPort.isNull() && !physicalPort->name_.isEmpty();

            return validator_->hasValidTieOff(
                validatedPortMap->getLogicalTieOff(), logicalPortName, hasPhysicalPortConnected);
        }

        return false;
    }

    //-----
    // Function: PortMapInterface::isPresentIsValid()
    // Date: 02.11.2026
    // Empty isPresent is valid. A set expression must parse to 0 or 1.
    //-----
    bool PortMapInterface::isPresentIsValid(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (!validatedPortMap)
        {
            return false;
        }

        return validator_->hasValidIsPresent(validatedPortMap);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::logicalPortHasValidRange()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::logicalPortHasValidRange(int const& portMapIndex) const
    {
        QSharedPointer<AL_IPXACTModels::PortMap> validatedPortMap = getPortMap(portMapIndex);
        if (validatedPortMap && validatedPortMap->getLogicalPort())
        {
            std::string logicalPortName(getLogicalPortName(portMapIndex));

            QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPortPointer = logicalPortInterface_->getPort(logicalPortName);
            validator_->logicalPortHasValidRange(validatedPortMap->getLogicalPort()->range_, logicalPortPointer);
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getComponentInstantiation()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PortMap> PortMapInterface::getPortMap(int const& portMapIndex) const
    {
        if (portMaps_ && portMapIndex >= 0 && portMapIndex < portMaps_->size())
        {
            return portMaps_->at(portMapIndex);
        }

        return QSharedPointer<AL_IPXACTModels::PortMap>();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::mapPorts()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::connectPorts(std::string const& logicalPortName, std::string const& physicalPortName)
    {
        std::string interfaceMode(General::interfaceMode2Str(interfaceMode_).toStdString());
        std::string systemGroup(systemGroup_);

        if (logicalPortName.empty() || physicalPortName.empty() ||
            !logicalPortInterface_->portHasMode(logicalPortName, interfaceMode, systemGroup) ||
            !physicalPortInterface_->portExists(physicalPortName))
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::PortMap> newPortMap = getUnconnectedPortMap(logicalPortName);
        if (!newPortMap)
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> newMappedPhysical(
            new AL_IPXACTModels::PortMap::PhysicalPort(QString::fromStdString(physicalPortName)));
    
        QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> newMappedLogical = newPortMap->getLogicalPort();

        QString logicalWireWidth(QString::fromStdString(
            logicalPortInterface_->getWidth(logicalPortName, interfaceMode, systemGroup)));
        if (!logicalWireWidth.isEmpty())
        {
            qint64 logicalSize = parseExpressionToDecimal(logicalWireWidth).toInt();
            qint64 logicalLeft = logicalSize - 1;
            qint64 logicalRight = 0;

            qint64 physicalLeft = 0;
            std::string leftValue(physicalPortInterface_->getLeftBoundValue(physicalPortName));
            if (!leftValue.empty())
            {
                physicalLeft = std::stoll(leftValue);
            }

            qint64 physicalRight = 0;
            std::string rightValue(physicalPortInterface_->getRightBoundValue(physicalPortName));
            if (!rightValue.empty())
            {
                physicalRight = std::stoi(rightValue);
            }

            qint64 physicalSize = abs(physicalLeft - physicalRight) + 1;
        
            if (logicalSize != physicalSize)
            {
                if (physicalSize < logicalSize)
                {
                    logicalLeft = logicalRight + physicalSize - 1;
                }
                else
                {
                    if (physicalLeft < physicalRight)
                    {
                        physicalRight = physicalLeft + logicalSize - 1;
                    }
                    else
                    {
                        physicalLeft = physicalRight + logicalSize - 1;
                    }
                }
            }
        
            newMappedLogical->range_ = QSharedPointer<AL_IPXACTModels::Range>(
                new AL_IPXACTModels::Range(QString::number(logicalLeft), QString::number(logicalRight)));
        
            newMappedPhysical->partSelect_ = QSharedPointer<AL_IPXACTModels::PartSelect>(
                new AL_IPXACTModels::PartSelect(QString::number(physicalLeft), QString::number(physicalRight)));
        }
    
        newPortMap->setPhysicalPort(newMappedPhysical);

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getUnconnectedPortMap()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PortMap> PortMapInterface::getUnconnectedPortMap(std::string const& logicalPortName) const
    {
        for (int i = 0; i < itemCount(); ++i)
        {
            if (getLogicalPortName(i) == logicalPortName && getPhysicalPortName(i).empty() &&
                getLogicalTieOffValue(i).empty())
            {
                return getPortMap(i);
            }
        }

        return QSharedPointer<AL_IPXACTModels::PortMap>();
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::addPortMap()
    //-----------------------------------------------------------------------------
    void PortMapInterface::addPortMap(int const& row)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> newPortMap(new AL_IPXACTModels::PortMap());
        portMaps_->insert(row, newPortMap);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::removePortMap()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::removePortMap(int const& portMapIndex)
    {
        QSharedPointer<AL_IPXACTModels::PortMap> removedPortMap = getPortMap(portMapIndex);
        if (removedPortMap)
        {
            portMaps_->removeAll(removedPortMap);
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::removeAllPortMapsFromLogicalPort()
    //-----------------------------------------------------------------------------
    std::vector<std::string> PortMapInterface::removeAllPortMapsFromLogicalPort(std::string const& logicalPortName)
    {
        std::vector<std::string> removedPhysicals;
        for (int i = itemCount() - 1; i >= 0; --i)
        {
            if (logicalPortName == getLogicalPortName(i))
            {
                std::string connectedPhysical(getPhysicalPortName(i));
                if (std::find(removedPhysicals.cbegin(), removedPhysicals.cend(), connectedPhysical) == removedPhysicals.cend())
                {
                    removedPhysicals.push_back(connectedPhysical);
                }

                removePortMap(i);
            }
        }

        return removedPhysicals;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPortMapPointer()
    //-----------------------------------------------------------------------------
    AL_IPXACTModels::PortMap* PortMapInterface::getPortMapPointer(int const& portMapIndex) const
    {
        AL_IPXACTModels::PortMap* portMapPointer = nullptr;
        if (portMapIndex >= 0 && portMapIndex < itemCount())
        {
            portMapPointer = portMaps_->at(portMapIndex).data();
        }

        return portMapPointer;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getPhysicalPortInterface()
    //-----------------------------------------------------------------------------
    PortsInterface* PortMapInterface::getPhysicalPortInterface() const
    {
        return physicalPortInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getLogicalPortInterface()
    //-----------------------------------------------------------------------------
    PortAbstractionInterface* PortMapInterface::getLogicalPortInterface() const
    {
        return logicalPortInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::createRequiredSignals()
    //-----------------------------------------------------------------------------
    void PortMapInterface::createRequiredSignals()
    {
        createPortMapsWithPresence(AL_IPXACTModels::PresenceTypes::REQUIRED);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::createOptionalSignals()
    //-----------------------------------------------------------------------------
    void PortMapInterface::createOptionalSignals()
    {
        createPortMapsWithPresence(AL_IPXACTModels::PresenceTypes::OPTIONAL);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::createAllSignals()
    //-----------------------------------------------------------------------------
    void PortMapInterface::createAllSignals()
    {
        createPortMapsWithPresence(AL_IPXACTModels::PresenceTypes::ALL);
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::createPortMapsWithPresence()
    //-----------------------------------------------------------------------------
    void PortMapInterface::createPortMapsWithPresence(AL_IPXACTModels::PresenceTypes::Presence presence)
    {
        std::string busMode = General::interfaceMode2Str(interfaceMode_).toStdString();
    
        std::vector<std::string> logicalSignals;

        for (auto signalName : logicalPortInterface_->getItemNamesWithModeAndGroup(busMode, systemGroup_))
        {
            bool notFound = std::find(logicalSignals.cbegin(), logicalSignals.cend(), signalName) == logicalSignals.cend();
            bool protMapDoesNotExist = !portMapExistsForLogicalSignal(signalName);
            AL_IPXACTModels::PresenceTypes::Presence portPresence = logicalPortInterface_->getPresence(signalName, busMode, systemGroup_);

            if (std::find(logicalSignals.cbegin(), logicalSignals.cend(), signalName) == logicalSignals.cend() &&
                !portMapExistsForLogicalSignal(signalName) &&
                    (presence == AL_IPXACTModels::PresenceTypes::ALL ||
                    presence == logicalPortInterface_->getPresence(signalName, busMode, systemGroup_)))
            {
                logicalSignals.push_back(signalName);
            }
        }

        int newPortMapIndex = itemCount();
        for (auto signalName : logicalSignals)
        {
            addPortMap(newPortMapIndex);
            setLogicalPort(newPortMapIndex, signalName);

            newPortMapIndex++;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::portMapExistsForLogicalSignal()
    //-----------------------------------------------------------------------------
    bool PortMapInterface::portMapExistsForLogicalSignal(std::string const& signalName) const
    {
        for (int i = 0; i < itemCount(); ++i)
        {
            if (getLogicalPortName(i) == signalName)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getInterfaceMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode PortMapInterface::getInterfaceMode() const
    {
        return interfaceMode_;
    }

    //-----------------------------------------------------------------------------
    // Function: PortMapInterface::getSystemGroup()
    //-----------------------------------------------------------------------------
    std::string PortMapInterface::getSystemGroup() const
    {
        return systemGroup_;
    }

} // end of 'namespace AL_KactusAPI'