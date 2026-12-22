#include <KactusAPI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AwmQT/BuildOptions_Enum.h>

//-----------------------------------------------------------------------------
// File: PortMapValidator.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 04.12.2015
//
// Description:
// Validator for the ipxact:portMap.
//-----------------------------------------------------------------------------
#include "PortMapValidator.h"

namespace AL_KactusAPI
{
    namespace Validator
    {

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::PortMapValidator()
        //-----------------------------------------------------------------------------
        PortMapValidator::PortMapValidator(
            QSharedPointer<AL_KactusAPI::ExpressionParser> parser,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > ports, AL_KactusAPI::LibraryInterface* libraryHandler) :
        expressionParser_(parser),
        availablePorts_(ports),
        abstractionDefinition_(),
        interfaceMode_(General::INTERFACE_MODE_COUNT),
        systemGroup_(),
        libraryHandler_(libraryHandler),
        _ContainingBusName()
        {
            Q_ASSERT(libraryHandler != nullptr);
        }

        PortMapValidator::~PortMapValidator()
        {
            _CurrentComponent = nullptr;
            expressionParser_ = nullptr;
            availablePorts_ = nullptr;
            abstractionDefinition_ = nullptr;
            libraryHandler_ = nullptr;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::busInterfaceChanged()
        //-----------------------------------------------------------------------------
        void PortMapValidator::busInterfaceChanged(QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> newAbstractionReference,
            General::InterfaceMode newInterfaceMode, QString const& newSystemGroup)
        {
            if (newAbstractionReference)
            {
                abstractionDefinition_ = libraryHandler_->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(*newAbstractionReference);
            }
            else
            {
                abstractionDefinition_.clear();
            }

            interfaceMode_ = newInterfaceMode;
            systemGroup_ = newSystemGroup;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::busInterfaceChanged()
        //-----------------------------------------------------------------------------
        void PortMapValidator::abstractionDefinitionChanged(QSharedPointer<AL_IPXACTModels::AbstractionDefinition const> newDefinition,
            General::InterfaceMode newInterfaceMode)
        {
            if (newDefinition)
            {
                abstractionDefinition_ = newDefinition;
            }

            interfaceMode_ = newInterfaceMode;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::componentChanged()
        //-----------------------------------------------------------------------------
        void PortMapValidator::componentChanged(QSharedPointer<AL_IPXACTModels::Component> newComponent, QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Port> > > newPorts)
        {
            availablePorts_ = newPorts;
            _CurrentComponent = newComponent;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::ContainingBusNameChanged()
        // Date: 05.06.2026
        //-----------------------------------------------------------------------------
        void PortMapValidator::ContainingBusNameChanged(QString const& containingBusName)
        {
            _ContainingBusName = containingBusName;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::Get_ContainingBusName()
        // Date: 05.06.2026
        //-----------------------------------------------------------------------------
        QString PortMapValidator::Get_ContainingBusName() const
        {
            return _ContainingBusName;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::getAbsBusVlnv()
        // Date: 05.06.2026
        //-----------------------------------------------------------------------------
        VLNV PortMapValidator::getAbsBusVlnv() const
        {
            if (abstractionDefinition_)
            {
                return abstractionDefinition_->getVlnv();
            }

            return VLNV();
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::LogPortMapError()
        // Changed: 04.11.2026 — Project Design handler logs use Validator_PortMap_ProjectDesign.
        // Date: 05.06.2026
        //-----------------------------------------------------------------------------
        void PortMapValidator::LogPortMapError(QString const& description, QString const& logicalPortName) const
        {
            if (!libraryHandler_)
            {
                return;
            }

            const QString compVlnv = _CurrentComponent
                ? _CurrentComponent->getVlnv().toString()
                : QStringLiteral("unknown");

            const QString msg = QStringLiteral("%1  comp=[%2] busIF=[%3,%4,%5]")
                .arg(description, 
                    compVlnv, 
                    _ContainingBusName, 
                    getAbsBusVlnv().toString(), 
                    logicalPortName);

            // Changed: 04.11.2026 — Design_ProjectDesign is no longer tagged as Project Library.
            EWorkType workType;
            if (libraryHandler_->AL_WorkType() == EWorkType::Design_GlobalLibaray)
            {
                workType = EWorkType::Validator_PortMap_GlobalLibrary;
            }
            else if (libraryHandler_->AL_WorkType() == EWorkType::Design_ProjectDesign)
            {
                workType = EWorkType::Validator_PortMap_ProjectDesign;
            }
            else
            {
                workType = EWorkType::Validator_PortMap_ProjectLibrary;
            }

            emit AwmSignal::GetInst()->signalLogWork(workType, ELogType::Error, msg);
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::validate()
        // Changed: 05.06.2026 — Drop containingBusName/absBusVlnv parameters; read from
        //   _ContainingBusName and getAbsBusVlnv() for error log context.
        // Changed: 05.06.2026 — Call hasValidTieOff before physical/tie-off branch; pass
        //   hasPhysicalPortConnected so tie-off-only maps no longer emit spurious physical errors.
        //-----------------------------------------------------------------------------
        bool PortMapValidator::validate(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap) const
        {
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical = portMap->getLogicalPort();
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical = portMap->getPhysicalPort();
    
            if (hasValidLogicalPort(logical) && hasValidPhysicalMapping(portMap) &&
                hasValidIsPresent(portMap))
            {
                const QString logicalPortName =
                    logical && !logical->name_.isEmpty() ? logical->name_ : QString();

                const bool hasPhysicalPortConnected =
                    !physical.isNull() && !physical->name_.isEmpty();

                if (!hasValidTieOff(portMap->getLogicalTieOff(), logicalPortName, hasPhysicalPortConnected))
                {
                    return false;
                }

                if (hasPhysicalPortConnected)
                {
                    if (!hasValidPhysicalPort(physical, logicalPortName))
                    {
                        return false;
                    }

                    QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = findLogicalPort(logical->name_);
                    QSharedPointer<AL_IPXACTModels::Port> physicalPort = findPhysicalPort(physical->name_);

                    // Changed: 22.12.2026 — Size check uses resolved bounds, including
                    // the default logical span when the port map omits a range.
                    return connectedPortsHaveValidPortTypes(logicalPort, physicalPort) &&
                        connectedPortsHaveValidDirections(logicalPort, physicalPort) &&
                        connectedPortsHaveValidInitiatives(logicalPort, physicalPort) &&
                        logicalPortHasValidRange(logical->range_, logicalPort) &&
                        physicalPortHasValidPartSelect(physical->partSelect_, physicalPort) &&
                        connectedPortsHaveSameRange(logical, physical);
                }

                return true;
            }
        
            return false;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::hasValidIsPresent()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::hasValidIsPresent(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap) const
        {
            if (!portMap->getIsPresent().isEmpty())
            {
                bool isPresentOk = true;
                quint64 isPresetValue = 0;
                std::tie(isPresentOk, isPresetValue) = checkAndParseExpression(portMap->getIsPresent());

                if (!isPresentOk || isPresetValue < 0 || isPresetValue > 1)
                {
                    LogPortMapError(QObject::tr("Invalid isPresent value in port map (must be 0 or 1)."));
                    return false;
                }
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::hasValidLogicalPort()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::hasValidLogicalPort(QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical) const
        {
            if (logical.isNull())
            {
                LogPortMapError(QObject::tr("Port map has no logical port."));
                return false;
            }

            QSharedPointer<AL_IPXACTModels::PortAbstraction> referencedPort = findLogicalPort(logical->name_);
            if (referencedPort.isNull() || logical->name_.isEmpty())
            {
                LogPortMapError(
                    QObject::tr("Logical port is empty or not found in abstraction."),
                    logical->name_);
                return false;
            }

            if (!logicalPortHasValidRange(logical->range_, referencedPort))
            {
                LogPortMapError(
                    QObject::tr("Logical port has invalid range."),
                    logical->name_);
                return false;
            }
            return true;
        }


        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::logicalPortHasValidRange()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::logicalPortHasValidRange(QSharedPointer<AL_IPXACTModels::Range> const & logicalRange,
            QSharedPointer<AL_IPXACTModels::PortAbstraction> const & referencedPort) const
        {
            if (logicalRange && (!logicalRange->getLeft().isEmpty() || !logicalRange->getRight().isEmpty()))
            {
                if (!bothRangeValuesExist(logicalRange->getLeft(), logicalRange->getRight()))
                {
                    LogPortMapError(
                        QObject::tr("Logical port range has missing left or right value."),
                        referencedPort->name());
                    return false;
                }

                bool leftToIntOk = true;
                qint64 leftValue = 0;
                std::tie(leftToIntOk, leftValue) = checkAndParseExpression(logicalRange->getLeft());
                if (!leftToIntOk)
                {
                    LogPortMapError(
                        QObject::tr("Logical port range left value is not a valid expression."),
                        referencedPort->name());
                    return false;
                }

                bool rightToIntOk = true;
                qint64 rightValue = 0;
                std::tie(rightToIntOk, rightValue) = checkAndParseExpression(logicalRange->getRight());
                if (!rightToIntOk)
                {
                    LogPortMapError(
                        QObject::tr("Logical port range right value is not a valid expression."),
                        referencedPort->name());
                    return false;
                }

                if (!rangeIsWithinWidth(leftValue, rightValue, getLogicalPortWidth(referencedPort)))
                {
                    LogPortMapError(
                        QObject::tr("Logical port range is outside port width."),
                        referencedPort->name());
                    return false;
                }
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::bothRangeValuesExist()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::bothRangeValuesExist(QString const& leftRange, QString const& rightRange) const
        {
            if ((leftRange.isEmpty() && !rightRange.isEmpty()) || (!leftRange.isEmpty() && rightRange.isEmpty()))
            {
                return false;
            }
            else
            {
                return true;
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::getLogicalPortWidth()
        // Changed: 22.12.2026 — Parse the width expression. An empty width is one bit.
        //-----------------------------------------------------------------------------
        quint64 PortMapValidator::getLogicalPortWidth(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort) const
        {
            QString widthText;
            if (logicalPort->hasWire())
            {
                widthText = logicalPort->getWire()->getWidth(interfaceMode_, systemGroup_);
            }
            else if (logicalPort->hasTransactional())
            {
                widthText = logicalPort->getTransactional()->getWidth(interfaceMode_, systemGroup_);
            }

            if (widthText.isEmpty())
            {
                return 1;
            }

            bool widthValid = false;
            quint64 widthValue = 0;
            std::tie(widthValid, widthValue) = checkAndParseExpression(widthText);
            if (!widthValid)
            {
                return 0;
            }

            return widthValue;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::rangeIsWithinWidth()
        // Changed: 22.12.2026 — A width of 0 means the width expression did not parse.
        //-----------------------------------------------------------------------------
        bool PortMapValidator::rangeIsWithinWidth(quint64 const& rangeLeft, quint64 const& rangeRight,
            quint64 const& width) const
        {
            if (width == 0)
            {
                return false;
            }

            if (rangeLeft < 0 || rangeRight < 0 || rangeLeft > width - 1 || rangeRight > width - 1)
            {
                return false;
            }
            else
            {
                return true;
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::hasValidPhysicalMapping()
        // Changed: 05.06.2026 — Merged overloads; use _ContainingBusName and getAbsBusVlnv().
        //-----------------------------------------------------------------------------
        bool PortMapValidator::hasValidPhysicalMapping(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap) const
        {
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physical = portMap->getPhysicalPort();
            QString const& tieOff = portMap->getLogicalTieOff();

            if (!physical.isNull() == !tieOff.isEmpty())
            {
                QString logicalPortName;
                QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logical = portMap->getLogicalPort();
                if (logical && !logical->name_.isEmpty())
                {
                    logicalPortName = logical->name_;
                }

                LogPortMapError(
                    QStringLiteral("PortMap must have either a physical port or a tie-off value."),
                    logicalPortName);

                return false;
            }
            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::hasValidPhysicalPort()
        // Changed: 05.06.2026 — Use stored _ContainingBusName and getAbsBusVlnv() for error logs.
        //-----------------------------------------------------------------------------
        bool PortMapValidator::hasValidPhysicalPort(
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical,
            QString const& logicalPortName) const
        {
            if (physical.isNull())
            {
                LogPortMapError(
                    QStringLiteral("Port map has no physical port."),
                    logicalPortName);

                return false;
            }

            QSharedPointer<AL_IPXACTModels::Port> portReference = findPhysicalPort(physical->name_);
            if (portReference.isNull())
            {
                LogPortMapError(
                    QObject::tr("Physical port '%1' not found in component.").arg(physical->name_),
                    logicalPortName);
                return false;
            }

            if (!physicalPortHasValidPartSelect(physical->partSelect_, portReference))
            {
                LogPortMapError(
                    QObject::tr("Physical port '%1' has invalid part select.").arg(physical->name_),
                    logicalPortName);
                return false;
            }
            return true;
        }
               
        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::isValidVerilogSizedHexTieOff()
        // Date: 05.06.2026
        //-----------------------------------------------------------------------------
        bool PortMapValidator::isValidVerilogSizedHexTieOff(QString const& tieOff) const
        {
            if (tieOff.isEmpty())
            {
                return false;
            }

            int apostropheIndex = tieOff.indexOf(QLatin1Char('\''));
            if (apostropheIndex <= 0)
            {
                return false;
            }

            for (int i = 0; i < apostropheIndex; ++i)
            {
                if (!tieOff.at(i).isDigit())
                {
                    return false;
                }
            }

            if (apostropheIndex + 2 > tieOff.size())
            {
                return false;
            }

            QChar const base = tieOff.at(apostropheIndex + 1);
            if (base != QLatin1Char('h') && base != QLatin1Char('H'))
            {
                return false;
            }

            if (apostropheIndex + 2 >= tieOff.size())
            {
                return false;
            }

            for (int i = apostropheIndex + 2; i < tieOff.size(); ++i)
            {
                QChar const c = tieOff.at(i);
                if (c.isDigit())
                {
                    continue;
                }

                if ((c >= QLatin1Char('a') && c <= QLatin1Char('f')) ||
                    (c >= QLatin1Char('A') && c <= QLatin1Char('F')))
                {
                    continue;
                }

                if (c == QLatin1Char('_') || c == QLatin1Char('x') || c == QLatin1Char('X') ||
                    c == QLatin1Char('z') || c == QLatin1Char('Z') || c == QLatin1Char('?'))
                {
                    continue;
                }

                return false;
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::hasValidTieOff()
        // Changed: 05.06.2026 — Use stored _ContainingBusName and getAbsBusVlnv() for error logs.
        // Changed: 05.06.2026 — Add hasPhysicalPortConnected; enforce empty tie-off when physical
        //   is mapped and Verilog sized hex literal when only tie-off is used.
        //-----------------------------------------------------------------------------
        bool PortMapValidator::hasValidTieOff(
            QString const& tieOff,
            QString const& logicalPortName,
            bool hasPhysicalPortConnected) const
        {
            if (hasPhysicalPortConnected)
            {
                if (!tieOff.isEmpty())
                {
                    LogPortMapError(
                        QStringLiteral("Tie-off value must be cleared when a physical port is mapped."),
                        logicalPortName);
                    return false;
                }

                return true;
            }

            if (tieOff.isEmpty())
            {
                LogPortMapError(
                    QStringLiteral("Tie-off value is empty."),
                    logicalPortName);
                return false;
            }

            if (!isValidVerilogSizedHexTieOff(tieOff))
            {
                LogPortMapError(
                    QStringLiteral("Tie-off value must be a Verilog sized hex literal (e.g. 32'h1, 16'h10)."),
                    logicalPortName);
                return false;
            }

            bool changeOk = true;
            quint64 tieOffValue = 0;

            std::tie(changeOk, tieOffValue) = checkAndParseExpression(tieOff);
            if (!changeOk)
            {
                LogPortMapError(
                    QObject::tr("Tie-off value '%1' is not a valid expression.").arg(tieOff),
                    logicalPortName);
            }
            return changeOk;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::connectedPortsHaveValidPortTypes()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::connectedPortsHaveValidPortTypes(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort,
            QSharedPointer<AL_IPXACTModels::Port> const& physicalPort) const
        {
            bool valid = (logicalPort->getWire() && physicalPort->getWire()) ||
                (logicalPort->getTransactional() && physicalPort->getTransactional());
            if (!valid)
            {
                LogPortMapError(
                    QObject::tr("Connected ports have incompatible types (wire vs transactional)."),
                    logicalPort->name());
            }
            return valid;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::connectedPortsHaveValidDirections()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::connectedPortsHaveValidDirections(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort,
            QSharedPointer<AL_IPXACTModels::Port> const& physicalPort) const
        {
            if (logicalPort->getWire() && physicalPort->getWire())
            {
                if (physicalPort->getWire()->getAllLogicalDirectionsAllowed())
                {
                    return true;
                }
        
                AL_IPXACTModels::DirectionTypes::Direction logicalDirection =
                    logicalPort->getWire()->getDirection(interfaceMode_, systemGroup_);
                AL_IPXACTModels::DirectionTypes::Direction physicalDirection = physicalPort->getWire()->getDirection();

                if ((logicalDirection == AL_IPXACTModels::DirectionTypes::IN && physicalDirection == AL_IPXACTModels::DirectionTypes::OUT) ||
                    (logicalDirection == AL_IPXACTModels::DirectionTypes::OUT && physicalDirection == AL_IPXACTModels::DirectionTypes::IN) ||
                    (logicalDirection == AL_IPXACTModels::DirectionTypes::INOUT &&
                    (physicalDirection == AL_IPXACTModels::DirectionTypes::IN || physicalDirection == AL_IPXACTModels::DirectionTypes::OUT)))
                {
                    LogPortMapError(
                        QObject::tr("Invalid connection made between logical port '%1' with direction '%2' and "
                            "physical port '%3' with direction '%4'.")
                            .arg(logicalPort->name())
                            .arg(logicalDirection)
                            .arg(physicalPort->name())
                            .arg(physicalDirection),
                        logicalPort->name());
                    return false;
                }
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::connectedPortsHaveValidInitiatives()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::connectedPortsHaveValidInitiatives(QSharedPointer<AL_IPXACTModels::PortAbstraction> const& logicalPort,
            QSharedPointer<AL_IPXACTModels::Port> const& physicalPort) const
        {
            if (logicalPort->getTransactional() && physicalPort->getTransactional())
            {
                if (physicalPort->getTransactional()->getAllLogicalInitiativesAllowed())
                {
                    return true;
                }

                AL_IPXACTModels::TransactionalTypes::Initiative logicalInitiative = AL_IPXACTModels::TransactionalTypes::strToInitiative(
                    logicalPort->getTransactional()->getInitiative(interfaceMode_, systemGroup_));
                AL_IPXACTModels::TransactionalTypes::Initiative physicalInitiative =
                    AL_IPXACTModels::TransactionalTypes::strToInitiative(physicalPort->getTransactional()->getInitiative());

                if (physicalInitiative == AL_IPXACTModels::TransactionalTypes::INITIATIVE_INVALID ||
                    ((logicalInitiative == AL_IPXACTModels::TransactionalTypes::REQUIRES &&
                        physicalInitiative == AL_IPXACTModels::TransactionalTypes::PROVIDES) ||
                        (logicalInitiative == AL_IPXACTModels::TransactionalTypes::PROVIDES &&
                            physicalInitiative == AL_IPXACTModels::TransactionalTypes::REQUIRES) ||
                        (logicalInitiative == AL_IPXACTModels::TransactionalTypes::BOTH &&
                            (physicalInitiative == AL_IPXACTModels::TransactionalTypes::REQUIRES ||
                            physicalInitiative == AL_IPXACTModels::TransactionalTypes::PROVIDES))))
                {
                    LogPortMapError(
                        QObject::tr("Connected ports have incompatible initiatives."),
                        logicalPort->name());

                    return false;
                }
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::physicalPortHasValidPartSelect()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::physicalPortHasValidPartSelect(QSharedPointer<AL_IPXACTModels::PartSelect> const& physicalPart,
            QSharedPointer<AL_IPXACTModels::Port> const& referencedPort) const
        {
            if (physicalPart)
            {
                if (physicalPart->getLeftRange().isEmpty() && physicalPart->getRightRange().isEmpty())
                {
                    return true;
                }

                if (!bothRangeValuesExist(physicalPart->getLeftRange(), physicalPart->getRightRange()))
                {
                    LogPortMapError(
                        QObject::tr("Physical part select has missing left or right range."));

                    return false;
                }

                bool leftOK = true;
                qint64 leftValue = 0;
                std::tie(leftOK, leftValue) = checkAndParseExpression(physicalPart->getLeftRange());
                if (!leftOK)
                {
                    LogPortMapError(
                        QObject::tr("Physical part select left range is not a valid expression."));

                    return false;
                }

                bool rightOK = true;
                qint64 rightValue = 0;
                std::tie(rightOK, rightValue) = checkAndParseExpression(physicalPart->getRightRange());
                if (!rightOK)
                {
                    LogPortMapError(
                        QObject::tr("Physical part select right range is not a valid expression."));

                    return false;
                }

                if (referencedPort->getWire())
                {
                    bool ok = rangeIsValidInWire(leftValue, rightValue,
                        expressionParser_->parseExpression(referencedPort->getLeftBound()).toULongLong(),
                        expressionParser_->parseExpression(referencedPort->getRightBound()).toULongLong());
                    if (!ok)
                    {
                        LogPortMapError(
                            QObject::tr("Physical part select range is outside wire port bounds."));
                    }
                    return ok;
                }
                else if (referencedPort->getTransactional())
                {
                    bool ok = rangeIsWithinWidth(leftValue, rightValue, expressionParser_->parseExpression(
                        referencedPort->getTransactional()->getBusWidth()).toULongLong());
                    if (!ok)
                    {
                        LogPortMapError(
                            QObject::tr("Physical part select range is outside transactional port bus width."));
                    }
                    return ok;
                }
                else
                {
                    LogPortMapError(
                        QObject::tr("Physical port has no wire or transactional type."));

                    return false;
                }
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::rangeIsValidInWire()
        //-----------------------------------------------------------------------------
        bool PortMapValidator::rangeIsValidInWire(quint64 const& rangeLeft, quint64 const& rangeRight,
            quint64 const& wireLeft, quint64 const& wireRight) const
        {
            if (wireLeft > wireRight)
            {
                return rangeLeft >= wireRight && rangeLeft <= wireLeft &&
                    rangeRight >= wireRight && rangeRight <= wireLeft;
            }
            else
            {
                return rangeLeft >= wireLeft && rangeLeft <= wireRight &&
                    rangeRight >= wireLeft && rangeRight <= wireRight;
            }
        }

        //-----
        // Function: PortMapValidator::ResolveMappedLogicalBounds()
        // Date: 22.12.2026
        // Resolves the mapped logical span. An omitted range uses the abstraction
        // width for the current mode, with left = width-1 and right = 0.
        //-----
        bool PortMapValidator::ResolveMappedLogicalBounds(
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical,
            quint64& left,
            quint64& right) const
        {
            left = 0;
            right = 0;

            if (logical.isNull() || logical->name_.isEmpty())
            {
                return false;
            }

            QSharedPointer<AL_IPXACTModels::PortAbstraction> referencedPort = findLogicalPort(logical->name_);
            if (referencedPort.isNull() || !referencedPort->hasMode(interfaceMode_, systemGroup_))
            {
                return false;
            }

            if (logical->range_ &&
                (!logical->range_->getLeft().isEmpty() || !logical->range_->getRight().isEmpty()))
            {
                if (!bothRangeValuesExist(logical->range_->getLeft(), logical->range_->getRight()))
                {
                    return false;
                }

                bool leftValid = false;
                std::tie(leftValid, left) = checkAndParseExpression(logical->range_->getLeft());
                if (!leftValid)
                {
                    return false;
                }

                bool rightValid = false;
                std::tie(rightValid, right) = checkAndParseExpression(logical->range_->getRight());
                if (!rightValid)
                {
                    return false;
                }

                return true;
            }

            quint64 const width = getLogicalPortWidth(referencedPort);
            if (width == 0)
            {
                return false;
            }

            left = width - 1;
            right = 0;
            return true;
        }

        //-----
        // Function: PortMapValidator::ResolveMappedPhysicalBounds()
        // Date: 22.12.2026
        // Resolves the mapped physical span. An omitted part select uses the
        // component port left and right bounds.
        //-----
        bool PortMapValidator::ResolveMappedPhysicalBounds(
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical,
            quint64& left,
            quint64& right) const
        {
            left = 0;
            right = 0;

            if (physical.isNull() || physical->name_.isEmpty())
            {
                return false;
            }

            QSharedPointer<AL_IPXACTModels::Port> referencedPort = findPhysicalPort(physical->name_);
            if (referencedPort.isNull())
            {
                return false;
            }

            if (physical->partSelect_ &&
                (!physical->partSelect_->getLeftRange().isEmpty() ||
                    !physical->partSelect_->getRightRange().isEmpty()))
            {
                if (!bothRangeValuesExist(
                    physical->partSelect_->getLeftRange(), physical->partSelect_->getRightRange()))
                {
                    return false;
                }

                bool leftValid = false;
                std::tie(leftValid, left) = checkAndParseExpression(physical->partSelect_->getLeftRange());
                if (!leftValid)
                {
                    return false;
                }

                bool rightValid = false;
                std::tie(rightValid, right) = checkAndParseExpression(physical->partSelect_->getRightRange());
                if (!rightValid)
                {
                    return false;
                }

                return true;
            }

            QString const leftBound = referencedPort->getLeftBound();
            if (!leftBound.isEmpty())
            {
                bool leftValid = false;
                std::tie(leftValid, left) = checkAndParseExpression(leftBound);
                if (!leftValid)
                {
                    return false;
                }
            }

            QString const rightBound = referencedPort->getRightBound();
            if (!rightBound.isEmpty())
            {
                bool rightValid = false;
                std::tie(rightValid, right) = checkAndParseExpression(rightBound);
                if (!rightValid)
                {
                    return false;
                }
            }

            return true;
        }

        //-----
        // Function: PortMapValidator::MappedBoundsHaveSameSize()
        // Date: 22.12.2026
        // Compares the bit counts of two resolved bounds.
        //-----
        bool PortMapValidator::MappedBoundsHaveSameSize(
            quint64 logicalLeft,
            quint64 logicalRight,
            quint64 physicalLeft,
            quint64 physicalRight) const
        {
            quint64 const logicalMax = qMax(logicalLeft, logicalRight);
            quint64 const logicalMin = qMin(logicalLeft, logicalRight);
            quint64 const physicalMax = qMax(physicalLeft, physicalRight);
            quint64 const physicalMin = qMin(physicalLeft, physicalRight);
            quint64 const logicalSize = logicalMax - logicalMin + 1;
            quint64 const physicalSize = physicalMax - physicalMin + 1;
            return logicalSize == physicalSize;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::connectedPortsHaveSameRange()
        // Changed: 22.12.2026 — Resolve omitted logical range and physical part select
        // before comparing bit counts.
        //-----------------------------------------------------------------------------
        bool PortMapValidator::connectedPortsHaveSameRange(
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const& logical,
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const& physical) const
        {
            quint64 logicalLeft = 0;
            quint64 logicalRight = 0;
            if (!ResolveMappedLogicalBounds(logical, logicalLeft, logicalRight))
            {
                QString const logicalPortName =
                    logical && !logical->name_.isEmpty() ? logical->name_ : QString();
                LogPortMapError(
                    QObject::tr("Logical range could not be resolved in connectedPortsHaveSameRange."),
                    logicalPortName);
                return false;
            }

            quint64 physicalLeft = 0;
            quint64 physicalRight = 0;
            if (!ResolveMappedPhysicalBounds(physical, physicalLeft, physicalRight))
            {
                QString const logicalPortName =
                    logical && !logical->name_.isEmpty() ? logical->name_ : QString();
                LogPortMapError(
                    QObject::tr("Physical range could not be resolved in connectedPortsHaveSameRange."),
                    logicalPortName);
                return false;
            }

            if (!MappedBoundsHaveSameSize(logicalLeft, logicalRight, physicalLeft, physicalRight))
            {
                QString const logicalPortName =
                    logical && !logical->name_.isEmpty() ? logical->name_ : QString();
                LogPortMapError(
                    QObject::tr("Logical and physical port ranges have different sizes."),
                    logicalPortName);
                return false;
            }

            return true;
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findErrorsIn()
        // Changed: 05.06.2026 — Drop containingBusName/absBusVlnv parameters; read from session context.
        //-----------------------------------------------------------------------------
        void PortMapValidator::findErrorsIn(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap> portMap,
            QString const& context) const
        {
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort = portMap->getLogicalPort();
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort = portMap->getPhysicalPort();

            QSharedPointer<AL_IPXACTModels::PortAbstraction> referencedLogicalPort;
            if (logicalPort)
            {
                referencedLogicalPort = findLogicalPort(logicalPort->name_);
            }
            QSharedPointer<AL_IPXACTModels::Port> referencedPhysicalPort;
            if (physicalPort)
            {
                referencedPhysicalPort = findPhysicalPort(physicalPort->name_);
            }

            findErrorsInIsPresent(errors, portMap, context);
            findErrorsInLogicalPort(errors, logicalPort, referencedLogicalPort, context);

            if (physicalPort && !portMap->getLogicalTieOff().isEmpty())
            {
                errors.append(QObject::tr("Invalid port map: contains both a physical port and a tie off value within %1")
                    .arg(context));
            }
            else if (!portMap->getLogicalTieOff().isEmpty())
            {
                const QString logicalPortName =
                    logicalPort && !logicalPort->name_.isEmpty() ? logicalPort->name_ : QString();

                findErrorsInTieOff(
                    errors, portMap->getLogicalTieOff(), context, logicalPortName, false);
            }
            else if (physicalPort.isNull() == false && !physicalPort->name_.isEmpty())
            {
                const QString logicalPortName =
                    logicalPort && !logicalPort->name_.isEmpty() ? logicalPort->name_ : QString();

                if (!hasValidTieOff(portMap->getLogicalTieOff(), logicalPortName, true))
                {
                    errors.append(QObject::tr("Invalid port map logical tie off set within %1").arg(context));
                }

                findErrorsInPhysicalPort(errors, physicalPort, referencedPhysicalPort, context);

                if (hasValidLogicalPort(logicalPort) && hasValidPhysicalPort(physicalPort, logicalPortName))
                {
                    findErrorsInPortConnection(
                        errors, logicalPort, physicalPort, referencedLogicalPort, referencedPhysicalPort, context);
                }
            }
            else
            {
                errors.append(QObject::tr("Port map does not contain a physical port or a logical tie off within %1")
                    .arg(context));
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findErrorsInIsPresent()
        //-----------------------------------------------------------------------------
        void PortMapValidator::findErrorsInIsPresent(QVector<QString>& errors, QSharedPointer<AL_IPXACTModels::PortMap> portMap,
            QString const& context) const
        {
            if (!hasValidIsPresent(portMap))
            {
                errors.append(QObject::tr("Invalid isPresent set for port map within %1").arg(context));
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findErrorsInLogicalPort()
        //-----------------------------------------------------------------------------
        void PortMapValidator::findErrorsInLogicalPort(QVector<QString>& errors,
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort, QSharedPointer<AL_IPXACTModels::PortAbstraction> referencedPort,
            QString const& context) const
        {
            if (logicalPort && !logicalPort->name_.isEmpty())
            {
                if (!referencedPort)
                {
                    errors.append(QObject::tr("Could not locate logical port %1 mapped within %2")
                        .arg(logicalPort->name_).arg(context));
                }
                else if (logicalPort->range_)
                {
                    QSharedPointer<AL_IPXACTModels::Range> logicalRange = logicalPort->range_;
                    if (!bothRangeValuesExist(logicalRange->getLeft(), logicalRange->getRight()))
                    {
                        if (logicalRange->getLeft().isEmpty())
                        {
                            errors.append(QObject::tr("Empty left value in logical port %1 mapped within %2")
                                .arg(logicalPort->name_).arg(context));
                        }
                        if (logicalRange->getRight().isEmpty())
                        {
                            errors.append(QObject::tr("Empty right value in logical port %1 mapped within %2")
                                .arg(logicalPort->name_).arg(context));
                        }
                    }
                    else
                    {
                        bool leftValid = false;
                        bool rightValid = false;
                        quint64 rangeLeft = 0;
                        quint64 rangeRight = 0;

                        std::tie(leftValid, rangeLeft) = checkAndParseExpression(logicalRange->getLeft());
                        std::tie(rightValid, rangeRight) = checkAndParseExpression(logicalRange->getRight());

                        if (!logicalRange->getLeft().isEmpty() && !leftValid)
                        {
                            errors.append(QObject::tr(
                                "Invalid value given for logical left in logical port %1 mapped within %2")
                                .arg(logicalPort->name_).arg(context));
                        }
                        if (!logicalRange->getRight().isEmpty() && !rightValid)
                        {
                            errors.append(QObject::tr(
                                "Invalid value given for logical right in logical port %1 mapped within %2")
                                .arg(logicalPort->name_).arg(context));
                        }

                        if (leftValid && rightValid &&
                            !rangeIsWithinWidth(rangeLeft, rangeRight, getLogicalPortWidth(referencedPort)))
                        {
                            errors.append(QObject::tr(
                                "Range is not within the referenced port width in mapped logical port %1 in %2")
                                .arg(logicalPort->name_).arg(context));
                        }
                    }
                }
            }
            else
            {
                errors.append(QObject::tr("Port map does not contain a logical port within %1").arg(context));
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findErrorsInTieOff()
        // Changed: 05.06.2026 — Use stored validator session context via hasValidTieOff().
        // Changed: 05.06.2026 — Pass hasPhysicalPortConnected to hasValidTieOff().
        //-----------------------------------------------------------------------------
        void PortMapValidator::findErrorsInTieOff(QVector<QString>& errors, QString const& tieOff, QString const& context,
            QString const& logicalPortName, bool hasPhysicalPortConnected) const
        {
            if (!hasValidTieOff(tieOff, logicalPortName, hasPhysicalPortConnected))
            {
                errors.append(QObject::tr("Invalid port map logical tie off set within %1").arg(context));
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findErrorsInPhysicalPort()
        //-----------------------------------------------------------------------------
        void PortMapValidator::findErrorsInPhysicalPort(QVector<QString>& errors,
            QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort, QSharedPointer<AL_IPXACTModels::Port> referencedPort,
            QString const& context) const
        {
            if (physicalPort)
            {
                if (physicalPort->name_.isEmpty())
                {
                    errors.append(QObject::tr("Port map does not contain a physical port within %1").arg(context));
                }
                else if (!referencedPort)
                {
                    errors.append(QObject::tr("Could not locate physical port %1 mapped within %2")
                        .arg(physicalPort->name_).arg(context));
                }
                else
                {
                    QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = physicalPort->partSelect_;
                    if (!physicalPart.isNull())
                    {
                        if (!bothRangeValuesExist(physicalPart->getLeftRange(), physicalPart->getRightRange()))
                        {
                            if (physicalPart->getLeftRange().isEmpty())
                            {
                                errors.append(QObject::tr("Empty left value in physical port %1 mapped within %2")
                                    .arg(physicalPort->name_).arg(context));
                            }
                            if (physicalPart->getRightRange().isEmpty())
                            {
                                errors.append(QObject::tr("Empty right value in physical port %1 mapped within %2")
                                    .arg(physicalPort->name_).arg(context));
                            }
                        }
                        else
                        {
                            bool leftValid = false;
                            bool rightValid = false;
                            quint64 rangeLeft = 0;
                            quint64 rangeRight = 0;

                            std::tie(leftValid, rangeLeft) = checkAndParseExpression(physicalPart->getLeftRange());
                            std::tie(rightValid, rangeRight) = checkAndParseExpression(physicalPart->getRightRange());

                            if (!leftValid)
                            {
                                errors.append(QObject::tr(
                                    "Invalid value given for physical left in physical port %1 mapped within %2")
                                    .arg(physicalPort->name_).arg(context));
                            }
                            if (!rightValid)
                            {
                                errors.append(QObject::tr(
                                    "Invalid value given for physical right in physical port %1 mapped within %2")
                                    .arg(physicalPort->name_).arg(context));
                            }
                            if (leftValid && rightValid)
                            {
                                if ((referencedPort->getWire() && !rangeIsValidInWire(rangeLeft, rangeRight,
                                    expressionParser_->parseExpression(referencedPort->getLeftBound()).toULongLong(),
                                    expressionParser_->parseExpression(referencedPort->getRightBound()).toULongLong())) ||
                                    ((referencedPort->getTransactional() && !rangeIsWithinWidth(rangeLeft, rangeRight,
                                        expressionParser_->parseExpression(
                                            referencedPort->getTransactional()->getBusWidth()).toULongLong()))))
                                {
                                    errors.append(QObject::tr(
                                        "Range is not within the referenced port width in mapped physical port %1 in %2")
                                        .arg(physicalPort->name_).arg(context));
                                }
                            }
                        }
                    }
                }
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findErrorsInPortConnection()
        //-----------------------------------------------------------------------------
        void PortMapValidator::findErrorsInPortConnection(QVector<QString>& errors,
            QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logical, QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physical,
            QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort, QSharedPointer<AL_IPXACTModels::Port> physicalPort, QString const& context) const
        {
            if (!connectedPortsHaveValidPortTypes(logicalPort, physicalPort))
            {
                errors.append(QObject::tr("Connected logical port %1 and physical port %3 do not have the same port "
                    "type within %5").arg(logicalPort->name(), physicalPort->name(), context));
            }
            else
            {
                if (!connectedPortsHaveValidDirections(logicalPort, physicalPort))
                {
                    QString logicalDirection =
                        AL_IPXACTModels::DirectionTypes::direction2Str(logicalPort->getWire()->getDirection(interfaceMode_, systemGroup_));
                    QString physicalDirection = AL_IPXACTModels::DirectionTypes::direction2Str(physicalPort->getWire()->getDirection());

                    errors.append(QObject::tr("Invalid connection made between logical port '%1' with direction '%2' and "
                        "physical port '%3' with direction '%4' within %5")
                        .arg(logicalPort->name()).arg(logicalDirection).arg(physicalPort->name()).arg(physicalDirection)
                        .arg(context));
                }

                if (!connectedPortsHaveValidInitiatives(logicalPort, physicalPort))
                {
                    QString logicalInitiative =
                        logicalPort->getTransactional()->getInitiative(interfaceMode_, systemGroup_);
                    QString physicalInitiative = physicalPort->getTransactional()->getInitiative();

                    errors.append(QObject::tr("Invalid connection made between logical port '%1' with initiative '%2' and "
                        "physical port '%3' with initiative '%4' within %5")
                        .arg(logicalPort->name()).arg(logicalInitiative).arg(physicalPort->name()).arg(physicalInitiative)
                        .arg(context));
                }

                // Changed: 22.12.2026 — Size check uses resolved mapped bounds.
                if (!connectedPortsHaveSameRange(logical, physical))
                {
                    errors.append(QObject::tr("Connected logical port %1 and physical port %2 do not have the same range "
                        "size within %3").arg(logicalPort->name(), physicalPort->name(), context));
                }
            }
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::checkAndParseExpression()
        //-----------------------------------------------------------------------------
        std::pair<bool, quint64> PortMapValidator::checkAndParseExpression(QString const& expression) const
        {
            bool expressionValid = false;
            bool conversionValid = false;
            quint64 value = expressionParser_->parseExpression(expression, &expressionValid).toULongLong(&conversionValid);

            return std::make_pair(expressionValid && conversionValid, value);
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findLogicalPort()
        // Changed: 29.10.2026 — Search this abstraction's logical ports and the ports
        // inherited through extends. abstractionDefinition_ stays the library document
        // so error logs keep that document's VLNV.
        //-----------------------------------------------------------------------------
        QSharedPointer<AL_IPXACTModels::PortAbstraction> PortMapValidator::findLogicalPort(QString const& portName) const
        {
            if (!abstractionDefinition_)
            {
                return QSharedPointer<AL_IPXACTModels::PortAbstraction>();
            }

            // Own ports are listed before ancestor ports, so the nearer name wins. Added: 29.10.2026
            const QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>> extendedPorts =
                AL_KactusAPI::BusDefinitionUtils::getExtendedLogicalSignals(abstractionDefinition_, libraryHandler_);
            return AL_IPXACTModels::Search::findByName(portName, extendedPorts);
        }

        //-----------------------------------------------------------------------------
        // Function: PortMapValidator::findPhysicalPort()
        //-----------------------------------------------------------------------------
        QSharedPointer<AL_IPXACTModels::Port> PortMapValidator::findPhysicalPort(QString const& portName) const
        {
            return AL_IPXACTModels::Search::findByName(portName, *availablePorts_);
        }


    } // namespace Validator
} // namespace AL_KactusAPI
