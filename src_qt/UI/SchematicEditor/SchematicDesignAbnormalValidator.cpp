#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicDesignAbnormalValidator.h>

#include <AWorldMagicAPI/ProjectLibraryDependencyCompletenessEvaluator.h>
#include <AWorldMagicAPI/ProjectLibraryHandler.h>

#include <KactusAPI/ComponentParameterFinder.h>
#include <KactusAPI/IPXactSystemVerilogParser.h>
#include <KactusAPI/LibraryInterface.h>

#include <UI/SchematicEditor/AWMKactusComponentResolverBridge.h>
#include <UI/SchematicEditor/SchematicDesignIsPresentEvaluator.h>
#include <UI/SchematicEditor/SchematicIpxactReloadInput.h>
#include <UI/SchematicEditor/SchematicIpxactXmlReloadParser.h>



namespace AL_UI
{
    namespace
    {
        bool reloadComponentIsDrawableCandidate(const SchematicIpxactReloadInput& reloadInput, const QString& componentInstanceId);

        struct EndpointOccurrence
        {
            QString componentRef;
            QString busRef;
            QString connectionId;
            bool graphicsTargetResolvable = false;
        };

        struct HierEndpointOccurrence
        {
            QString busRef;
            QString connectionId;
            bool graphicsTargetResolvable = false;
        };

        struct ResolvedComponentContext
        {
            QSharedPointer<const AL_IPXACTModels::Component> component;
            AL_KactusAPI::LibraryInterface* authorityLibrary = nullptr;
            VLNV resolvedVLNV;
            QString resolvedPath;

            bool resolved() const
            {
                return !component.isNull();
            }
        };

        struct ParsedUnsignedExpression
        {
            bool valid = false;
            quint64 value = 0;
        };


        void appendIssue(SchematicDesignAbnormalValidationResult* result,
            const QString& errorCode,
            const QString& severity,
            const QString& targetKind,
            const QString& targetId,
            const QString& message,
            const QString& suggestedAction = QString(),
            const VLNV& relatedComponentVLNV = VLNV(),
            const QString& relatedBusInterfaceName = QString(),
            const QString& relatedConnectionId = QString(),
            bool navigationAvailable = false,
            const QString& targetCertainty = QString(),
            const QString& markingRole = QString(),
            bool exactFault = true)
        {
            if (result == nullptr)
            {
                return;
            }

            SchematicDesignAbnormalIssue issue;
            issue.errorCode = errorCode;
            issue.severity = severity;
            issue.targetKind = targetKind;
            issue.targetId = targetId;
            issue.targetDisplayName = targetId;
            issue.message = message;
            issue.suggestedAction = suggestedAction;
            issue.relatedComponentVLNV = relatedComponentVLNV;
            issue.relatedBusInterfaceName = relatedBusInterfaceName;
            issue.relatedConnectionId = relatedConnectionId;

            if (!targetCertainty.trimmed().isEmpty())
            {
                issue.targetCertainty = targetCertainty.trimmed();
            }

            if (!markingRole.trimmed().isEmpty())
            {
                issue.markingRole = markingRole.trimmed();
            }

            if (targetCertainty.trimmed().isEmpty() &&
                markingRole.trimmed().isEmpty() &&
                (targetKind == QStringLiteral("Design") || targetKind == QStringLiteral("Connection")))
            {
                issue.targetCertainty = QStringLiteral("Diagnostic");
                issue.markingRole = QStringLiteral("GlobalDiagnostic");
                issue.exactFault = false;
            }
            else
            {
                issue.exactFault = exactFault;
            }

            issue.navigationAvailable = navigationAvailable;

            result->issues.append(issue);

            ++result->issueCount;

            if (severity == QStringLiteral("Blocking"))
            {
                ++result->blockingIssueCount;
            }
            else if (severity == QStringLiteral("Error"))
            {
                ++result->errorIssueCount;
            }
            else
            {
                ++result->warningIssueCount;
            }
        }

        ParsedUnsignedExpression parsePortMapUnsignedExpression(
            const AL_KactusAPI::IPXactSystemVerilogParser& parser,
            const QString& expression)
        {
            bool expressionValid = false;
            bool conversionValid = false;

            const quint64 value = parser.parseExpression(expression, &expressionValid).toULongLong(&conversionValid);

            ParsedUnsignedExpression parsed;
            parsed.valid = expressionValid && conversionValid;
            parsed.value = value;

            return parsed;
        }

        bool bothRangeValuesExist(const QString& leftRange, const QString& rightRange)
        {
            return !((leftRange.isEmpty() && !rightRange.isEmpty()) || (!leftRange.isEmpty() && rightRange.isEmpty()));
        }

        bool connectedPortMapSelectedWidthsAreCompatibleCanonical(
            const QSharedPointer<AL_IPXACTModels::Range>& logicalRange,
            const QSharedPointer<AL_IPXACTModels::PartSelect>& physicalPart,
            const AL_KactusAPI::IPXactSystemVerilogParser& parser)
        {
            quint64 logicalLeft = 0;
            quint64 logicalRight = 0;

            if (!logicalRange.isNull() && (!logicalRange->getLeft().isEmpty() || !logicalRange->getRight().isEmpty()))
            {
                const ParsedUnsignedExpression leftValue = parsePortMapUnsignedExpression(parser, logicalRange->getLeft());
                
                if (!leftValue.valid)
                {
                    return false;
                }

                const ParsedUnsignedExpression rightValue = parsePortMapUnsignedExpression(parser, logicalRange->getRight());

                if (!rightValue.valid)
                {
                    return false;
                }

                logicalLeft = leftValue.value;
                logicalRight = rightValue.value;
            }

            quint64 physicalLeft = 0;
            quint64 physicalRight = 0;

            if (!physicalPart.isNull() && (!physicalPart->getLeftRange().isEmpty() || !physicalPart->getRightRange().isEmpty()))
            {
                const ParsedUnsignedExpression leftValue = parsePortMapUnsignedExpression(parser, physicalPart->getLeftRange());

                if (!leftValue.valid)
                {
                    return false;
                }

                const ParsedUnsignedExpression rightValue = parsePortMapUnsignedExpression(parser, physicalPart->getRightRange());

                if (!rightValue.valid)
                {
                    return false;
                }

                physicalLeft = leftValue.value;
                physicalRight = rightValue.value;
            }

            const quint64 logicalMax = qMax(logicalLeft, logicalRight);
            const quint64 logicalMin = qMin(logicalLeft, logicalRight);
            const quint64 physicalMax = qMax(physicalLeft, physicalRight);
            const quint64 physicalMin = qMin(physicalLeft, physicalRight);

            return logicalMax - logicalMin + 1 == physicalMax - physicalMin + 1;
        }

        bool rangeIsWithinWidthCanonical(quint64 rangeLeft, quint64 rangeRight, quint64 width)
        {
            return !(rangeLeft > width - 1 || rangeRight > width - 1);
        }

        bool rangeIsValidInWireCanonical(quint64 rangeLeft, quint64 rangeRight, quint64 wireLeft, quint64 wireRight)
        {
            if (wireLeft > wireRight)
            {
                return rangeLeft >= wireRight && rangeLeft <= wireLeft &&
                    rangeRight >= wireRight && rangeRight <= wireLeft;
            }

            return rangeLeft >= wireLeft && rangeLeft <= wireRight &&
                rangeRight >= wireLeft && rangeRight <= wireRight;
        }

        bool physicalPortHasValidPartSelectCanonical(
            const QSharedPointer<AL_IPXACTModels::PartSelect>& physicalPart,
            const QSharedPointer<AL_IPXACTModels::Port>& referencedPort,
            const AL_KactusAPI::IPXactSystemVerilogParser& parser)
        {
            if (physicalPart.isNull())
            {
                return true;
            }

            const QString leftRange = physicalPart->getLeftRange();
            const QString rightRange = physicalPart->getRightRange();

            if (leftRange.isEmpty() && rightRange.isEmpty())
            {
                return true;
            }

            if (!bothRangeValuesExist(leftRange, rightRange))
            {
                return false;
            }

            const ParsedUnsignedExpression leftValue = parsePortMapUnsignedExpression(parser, leftRange);
            
            if (!leftValue.valid)
            {
                return false;
            }

            const ParsedUnsignedExpression rightValue = parsePortMapUnsignedExpression(parser, rightRange);

            if (!rightValue.valid)
            {
                return false;
            }

            if (referencedPort.isNull())
            {
                return false;
            }

            if (!referencedPort->getWire().isNull())
            {
                return rangeIsValidInWireCanonical(
                    leftValue.value,
                    rightValue.value,
                    parser.parseExpression(referencedPort->getLeftBound()).toULongLong(),
                    parser.parseExpression(referencedPort->getRightBound()).toULongLong());
            }

            if (!referencedPort->getTransactional().isNull())
            {
                return rangeIsWithinWidthCanonical(
                    leftValue.value,
                    rightValue.value,
                    parser.parseExpression(referencedPort->getTransactional()->getBusWidth()).toULongLong());
            }

            return false;
        }

        quint64 getLogicalPortWidthCanonical(
            const QSharedPointer<AL_IPXACTModels::PortAbstraction>& logicalPort,
            General::InterfaceMode interfaceMode,
            const QString& systemGroup)
        {
            if (logicalPort.isNull())
            {
                return 0;
            }

            if (logicalPort->hasWire())
            {
                return logicalPort->getWire()->getWidth(interfaceMode, systemGroup).toULongLong();
            }

            if (logicalPort->hasTransactional())
            {
                return logicalPort->getTransactional()->getWidth(interfaceMode, systemGroup).toULongLong();
            }

            return 0;
        }

        bool logicalPortHasValidRangeCanonical(
            const QSharedPointer<AL_IPXACTModels::Range>& logicalRange,
            const QSharedPointer<AL_IPXACTModels::PortAbstraction>& referencedPort,
            General::InterfaceMode interfaceMode,
            const QString& systemGroup,
            const AL_KactusAPI::IPXactSystemVerilogParser& parser)
        {
            if (logicalRange.isNull() ||
                (logicalRange->getLeft().isEmpty() && logicalRange->getRight().isEmpty()))
            {
                return true;
            }

            if (!bothRangeValuesExist(logicalRange->getLeft(), logicalRange->getRight()))
            {
                return false;
            }

            const ParsedUnsignedExpression leftValue = parsePortMapUnsignedExpression(parser, logicalRange->getLeft());

            if (!leftValue.valid)
            {
                return false;
            }

            const ParsedUnsignedExpression rightValue = parsePortMapUnsignedExpression(parser, logicalRange->getRight());

            if (!rightValue.valid)
            {
                return false;
            }

            return rangeIsWithinWidthCanonical(
                leftValue.value,
                rightValue.value,
                getLogicalPortWidthCanonical(referencedPort, interfaceMode, systemGroup));
        }

        bool connectedPortMapTypesAreCompatibleCanonical(
            const QSharedPointer<AL_IPXACTModels::PortAbstraction>& logicalPort,
            const QSharedPointer<AL_IPXACTModels::Port>& physicalPort)
        {
            return (logicalPort->getWire() && physicalPort->getWire()) ||
                (logicalPort->getTransactional() && physicalPort->getTransactional());
        }

        bool connectedTransactionalPortMapInitiativesAreCompatibleCanonical(
            const QSharedPointer<AL_IPXACTModels::PortAbstraction>& logicalPort,
            const QSharedPointer<AL_IPXACTModels::Port>& physicalPort,
            General::InterfaceMode interfaceMode,
            const QString& systemGroup)
        {
            if (logicalPort.isNull() || physicalPort.isNull() ||
                logicalPort->getTransactional().isNull() ||
                physicalPort->getTransactional().isNull())
            {
                return true;
            }

            if (physicalPort->getTransactional()->getAllLogicalInitiativesAllowed())
            {
                return true;
            }

            const AL_IPXACTModels::TransactionalTypes::Initiative logicalInitiative =
                AL_IPXACTModels::TransactionalTypes::strToInitiative(logicalPort->getTransactional()->getInitiative(interfaceMode, systemGroup));
            
            const AL_IPXACTModels::TransactionalTypes::Initiative physicalInitiative =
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
                return false;
            }

            return true;
        }

        QString logicalPortTypeName(const QSharedPointer<AL_IPXACTModels::PortAbstraction>& logicalPort)
        {
            if (!logicalPort.isNull() && !logicalPort->getWire().isNull())
            {
                return QStringLiteral("Wire");
            }

            if (!logicalPort.isNull() && !logicalPort->getTransactional().isNull())
            {
                return QStringLiteral("Transactional");
            }

            return QStringLiteral("Unknown");
        }

        QString physicalPortTypeName(const QSharedPointer<AL_IPXACTModels::Port>& physicalPort)
        {
            if (!physicalPort.isNull() && !physicalPort->getWire().isNull())
            {
                return QStringLiteral("Wire");
            }

            if (!physicalPort.isNull() && !physicalPort->getTransactional().isNull())
            {
                return QStringLiteral("Transactional");
            }

            return QStringLiteral("Unknown");
        }


        void appendRelatedParserFailureIssues(
            SchematicDesignAbnormalValidationResult* result,
            const SchematicIpxactReloadInput& reloadInput,
            const QString& errorCode,
            const QString& failureReason)
        {
            if (result == nullptr || failureReason != QStringLiteral("interconnection_missing_active_interface_pair"))
            {
                return;
            }

            QSet<QString> relatedTargets;

            int relatedIssueCount = 0;

            for (const SchematicIpxactReloadInterconnection& interconnection : reloadInput.interconnections)
            {
                if (interconnection.failureReason != failureReason)
                {
                    continue;
                }

                const QString connectionId = interconnection.connectionId.trimmed();

                for (const SchematicIpxactReloadActiveInterface& activeInterface : interconnection.activeInterfaces)
                {
                    const QString componentRef = activeInterface.componentRef.trimmed();
                    const QString busRef = activeInterface.busRef.trimmed();

                    if (componentRef.isEmpty() || !reloadComponentIsDrawableCandidate(reloadInput, componentRef))
                    {
                        //qInfo("AWM006_RELATED_TARGET_SKIPPED "
                        //    "targetKind=ComponentBlock "
                        //    "targetId=%s "
                        //    "targetCertainty=Related "
                        //    "markingRole=RelatedEndpoint "
                        //    "exactFault=false "
                        //    "relatedConnectionId=%s "
                        //    "relatedBusInterfaceName=%s "
                        //    "reason=%s",
                        //    qPrintable(componentRef.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : componentRef),
                        //    qPrintable(connectionId.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : connectionId),
                        //    qPrintable(busRef.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : busRef),
                        //    componentRef.isEmpty()
                        //    ? "component_ref_missing"
                        //    : "component_not_drawable");

                        continue;
                    }

                    const QString componentTargetKey = QStringLiteral("ComponentBlock::") + componentRef + QStringLiteral("::") + connectionId;
                    
                    if (!relatedTargets.contains(componentTargetKey))
                    {
                        relatedTargets.insert(componentTargetKey);

                        appendIssue(result,
                            errorCode,
                            QStringLiteral("Warning"),
                            QStringLiteral("ComponentBlock"),
                            componentRef,
                            QStringLiteral("Related endpoint component for an incomplete interconnection."),
                            QStringLiteral("Review the related endpoint and missing peer endpoint."),
                            VLNV(),
                            busRef,
                            connectionId,
                            false,
                            QStringLiteral("Related"),
                            QStringLiteral("RelatedEndpoint"),
                            false);

                        ++relatedIssueCount;

                        //qInfo("AWM006_RELATED_TARGET_IDENTIFIED "
                        //    "targetKind=ComponentBlock "
                        //    "targetId=%s "
                        //    "targetCertainty=Related "
                        //    "markingRole=RelatedEndpoint "
                        //    "exactFault=false "
                        //    "relatedConnectionId=%s "
                        //    "relatedBusInterfaceName=%s "
                        //    "reason=surviving_active_interface_component_ref",
                        //    qPrintable(componentRef),
                        //    qPrintable(connectionId.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : connectionId),
                        //    qPrintable(busRef.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : busRef));
                    }

                    if (!busRef.isEmpty())
                    {
                        const QString busTargetId = componentRef + QStringLiteral("::") + busRef;
                        const QString busTargetKey = QStringLiteral("BusInterface::") + busTargetId + QStringLiteral("::") + connectionId;

                        if (!relatedTargets.contains(busTargetKey))
                        {
                            relatedTargets.insert(busTargetKey);

                            appendIssue(result,
                                errorCode,
                                QStringLiteral("Warning"),
                                QStringLiteral("BusInterface"),
                                busTargetId,
                                QStringLiteral("Related endpoint bus interface for an incomplete interconnection."),
                                QStringLiteral("Review the related bus interface and missing peer endpoint."),
                                VLNV(),
                                busRef,
                                connectionId,
                                false,
                                QStringLiteral("Related"),
                                QStringLiteral("RelatedEndpoint"),
                                false);

                            ++relatedIssueCount;

                            //qInfo("AWM006_RELATED_TARGET_IDENTIFIED "
                            //    "targetKind=BusInterface "
                            //    "targetId=%s "
                            //    "targetCertainty=Related "
                            //    "markingRole=RelatedEndpoint "
                            //    "exactFault=false "
                            //    "relatedConnectionId=%s "
                            //    "relatedBusInterfaceName=%s "
                            //    "reason=surviving_active_interface_bus_ref",
                            //    qPrintable(busTargetId),
                            //    qPrintable(connectionId.isEmpty()
                            //        ? QStringLiteral("NONE")
                            //        : connectionId),
                            //    qPrintable(busRef));
                        }
                    }
                }
            }

            //qInfo("AWM006_RELATED_MARKING_SUMMARY "
            //    "relatedIssueCount=%d "
            //    "failureReason=%s "
            //    "exactFault=false "
            //    "reason=parser_surviving_active_interface_scan",
            //    relatedIssueCount,
            //    qPrintable(failureReason));
        }

        QString parserErrorCode(const QString& failureReason)
        {
            if (failureReason == QStringLiteral("invalid_component_layout_coordinate") ||
                failureReason == QStringLiteral("component_layout_missing_for_instance"))
            {
                return QStringLiteral("AWM006_INVALID_COMPONENT_LAYOUT");
            }

            if (failureReason == QStringLiteral("invalid_top_io_layout_coordinate"))
            {
                return QStringLiteral("AWM006_INVALID_TOP_IO_LAYOUT");
            }

            if (failureReason == QStringLiteral("active_interface_missing_bus_ref"))
            {
                return QStringLiteral("AWM006_MISSING_BUS_INTERFACE");
            }

            if (failureReason == QStringLiteral("active_interface_missing_component_ref") ||
                failureReason == QStringLiteral("active_interface_component_ref_not_found") ||
                failureReason == QStringLiteral("interconnection_missing_active_interface_pair"))
            {
                return QStringLiteral("AWM006_MISSING_INTERCONNECTION_ENDPOINT");
            }

            if (failureReason == QStringLiteral("component_instance_missing_component_ref"))
            {
                return QStringLiteral("AWM006_MISSING_COMPONENT_REF");
            }

            if (failureReason == QStringLiteral("component_ref_vlnv_incomplete"))
            {
                return QStringLiteral("AWM006_MISSING_COMPONENT_VLNV");
            }

            return QStringLiteral("AWM006_PARSER_WARNING");
        }

        bool parserFailureBlocksOpen(const QString& failureReason)
        {
            return failureReason == QStringLiteral("xml_preview_missing") ||
                failureReason == QStringLiteral("xml_parse_failure") ||
                failureReason == QStringLiteral("design_root_missing") ||
                failureReason == QStringLiteral("component_instances_missing");
        }

        bool parserFailureIsRecoverableLayoutWarning(const QString& failureReason)
        {
            return failureReason == QStringLiteral("invalid_component_layout_coordinate") ||
                failureReason == QStringLiteral("invalid_top_io_layout_coordinate") ||
                failureReason == QStringLiteral("component_layout_missing_for_instance");
        }

        bool parserFailureDeferredToModelSpecificValidation(const QString& failureReason)
        {
            return failureReason == QStringLiteral("active_interface_missing_component_ref") ||
                failureReason == QStringLiteral("active_interface_component_ref_not_found") ||
                failureReason == QStringLiteral("active_interface_missing_bus_ref");
        }

        struct ParserFailureIssueTarget
        {
            QString targetKind = QStringLiteral("Design");
            QString targetId;
            QString relatedBusInterfaceName;
            QString relatedConnectionId;
            QString refinementReason = QStringLiteral("parser_failure_context_unavailable");
            bool refinementApplied = false;
            bool unsafeGuessBlocked = false;
        };

        bool reloadComponentIsDrawableCandidate(const SchematicIpxactReloadInput& reloadInput, const QString& componentInstanceId)
        {
            const QString normalizedId = componentInstanceId.trimmed();

            if (normalizedId.isEmpty())
            {
                return false;
            }

            for (const SchematicIpxactReloadComponentInstance& component : reloadInput.componentInstances)
            {
                if (component.instanceName.trimmed() == normalizedId && component.reloadable)
                {
                    return true;
                }
            }

            return false;
        }

        ParserFailureIssueTarget refinedParserFailureTarget(
            const SchematicIpxactReloadInput& reloadInput,
            const QString& failureReason,
            const QString& designId)
        {
            ParserFailureIssueTarget target;
            target.targetId = designId;

            for (const SchematicIpxactReloadComponentInstance& component : reloadInput.componentInstances)
            {
                if (component.failureReason != failureReason || component.instanceName.trimmed().isEmpty())
                {
                    continue;
                }

                target.targetKind = QStringLiteral("ComponentBlock");
                target.targetId = component.instanceName.trimmed();
                target.refinementReason = QStringLiteral("component_instance_identity_exact");
                target.refinementApplied = true;

                return target;
            }

            for (const SchematicIpxactReloadInterconnection& interconnection : reloadInput.interconnections)
            {
                const QString connectionId = interconnection.connectionId.trimmed();
                const bool interconnectionFailure = interconnection.failureReason == failureReason;

                const SchematicIpxactReloadActiveInterface* failingInterface = nullptr;
                
                for (const SchematicIpxactReloadActiveInterface& activeInterface : interconnection.activeInterfaces)
                {
                    if (activeInterface.failureReason == failureReason)
                    {
                        failingInterface = &activeInterface;

                        break;
                    }
                }

                if (!interconnectionFailure && failingInterface == nullptr)
                {
                    continue;
                }

                target.relatedConnectionId = connectionId;
                
                if (failureReason == QStringLiteral("active_interface_missing_bus_ref") &&
                    failingInterface != nullptr &&
                    reloadComponentIsDrawableCandidate(reloadInput, failingInterface->componentRef))
                {
                    target.targetKind = QStringLiteral("ComponentBlock");
                    target.targetId = failingInterface->componentRef.trimmed();
                    target.refinementReason = QStringLiteral("known_component_with_missing_bus_ref");
                    target.refinementApplied = true;

                    return target;
                }

                if (!connectionId.isEmpty())
                {
                    target.targetKind = QStringLiteral("Connection");
                    target.targetId = connectionId;
                    target.refinementReason = QStringLiteral("connection_identity_exact_target_not_drawable");
                    target.refinementApplied = true;
                }
                else
                {
                    target.refinementReason = QStringLiteral("connection_identity_missing_design_fallback");
                }

                if (failureReason == QStringLiteral("interconnection_missing_active_interface_pair") ||
                    failureReason == QStringLiteral("active_interface_missing_component_ref") ||
                    failureReason == QStringLiteral("active_interface_component_ref_not_found") ||
                    failureReason == QStringLiteral("active_interface_missing_bus_ref"))
                {
                    target.unsafeGuessBlocked = true;
                }

                return target;
            }

            return target;
        }

        //void logE5RefinementApplied(const QString& errorCode, const QString& failureReason, const ParserFailureIssueTarget& target)
        //{
        //    qInfo("AWM006_E5_TARGET_REFINEMENT_APPLIED "
        //        "errorCode=%s "
        //        "failureReason=%s "
        //        "targetKind=%s "
        //        "targetId=%s "
        //        "relatedConnectionId=%s "
        //        "relatedBusInterfaceName=%s "
        //        "reason=%s",
        //        qPrintable(errorCode),
        //        qPrintable(failureReason),
        //        qPrintable(target.targetKind),
        //        qPrintable(target.targetId.trimmed().isEmpty()
        //            ? QStringLiteral("NONE")
        //            : target.targetId),
        //        qPrintable(target.relatedConnectionId.trimmed().isEmpty()
        //            ? QStringLiteral("NONE")
        //            : target.relatedConnectionId),
        //        qPrintable(target.relatedBusInterfaceName.trimmed().isEmpty()
        //            ? QStringLiteral("NONE")
        //            : target.relatedBusInterfaceName),
        //        qPrintable(target.refinementReason));
        //}

        //void logE5RefinementSkipped(const QString& errorCode, const QString& failureReason, const ParserFailureIssueTarget& target)
        //{
        //    qInfo("AWM006_E5_TARGET_REFINEMENT_SKIPPED "
        //        "errorCode=%s "
        //        "failureReason=%s "
        //        "originalTargetKind=Design "
        //        "recommendedTargetKind=%s "
        //        "reason=%s",
        //        qPrintable(errorCode),
        //        qPrintable(failureReason),
        //        qPrintable(target.targetKind),
        //        qPrintable(target.unsafeGuessBlocked
        //            ? QStringLiteral("unsafe_component_businterface_guess_blocked")
        //            : target.refinementReason));
        //}

        QSet<QString> busInterfaceNames(const QSharedPointer<const AL_IPXACTModels::Component>& component)
        {
            QSet<QString> names;

            if (component.isNull() || component->getBusInterfaces().isNull())
            {
                return names;
            }

            for (const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface : *component->getBusInterfaces())
            {
                if (!busInterface.isNull() && !busInterface->name().trimmed().isEmpty())
                {
                    names.insert(busInterface->name().trimmed());
                }
            }

            return names;
        }

        QSharedPointer<AL_IPXACTModels::BusInterface> busInterfaceByName(
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QString& busInterfaceName)
        {
            if (component.isNull() || component->getBusInterfaces().isNull())
            {
                return QSharedPointer<AL_IPXACTModels::BusInterface>();
            }

            const QString targetName = busInterfaceName.trimmed();
            for (const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface : *component->getBusInterfaces())
            {
                if (!busInterface.isNull() && busInterface->name().trimmed() == targetName)
                {
                    return busInterface;
                }
            }
            return QSharedPointer<AL_IPXACTModels::BusInterface>();
        }

        QString activeEndpointKey(const QString& componentRef, const QString& busRef)
        {
            return componentRef.trimmed() + QStringLiteral("::") + busRef.trimmed();
        }

        QString endpointIssueKey(const QString& errorCode, const QString& targetId, const QString& connectionId)
        {
            return errorCode.trimmed() + QStringLiteral("|BusInterface|") + targetId.trimmed() + QStringLiteral("|") + connectionId.trimmed();
        }

        void appendDependencyIssueForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            const AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator::Issue& issue,
            const QString& errorCode,
            const QString& connectionId,
            const QString& targetId,
            const QString& message)
        {
            if (result == nullptr || emittedIssueKeys == nullptr)
            {
                return;
            }

            const QString key = endpointIssueKey(errorCode, targetId, connectionId);

            if (emittedIssueKeys->contains(key))
            {
                return;
            }

            emittedIssueKeys->insert(key);

            appendIssue(
                result,
                errorCode,
                QStringLiteral("Blocking"),
                QStringLiteral("BusInterface"),
                targetId,
                message,
                QStringLiteral("Restore the referenced project library dependency before opening the Design Diagram."),
                issue.sourceComponentVLNV,
                issue.sourceBusInterfaceName,
                connectionId,
                false,
                QStringLiteral("Exact"),
                QStringLiteral("FaultTarget"),
                true);

            result->openAllowed = false;
        }

        bool appendPreOpenDependencyIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const VLNV& componentVLNV,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const QString& connectionId,
            const QString& targetId)
        {
            AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator evaluator;

            const AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator::Result dependencyResult =
                evaluator.evaluateBusInterfaceModel(dependencyAuthority, componentVLNV, busInterface);

            const bool dependencyComplete = dependencyResult.complete;

            for (const AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator::Issue& issue : dependencyResult.missingBusDefinitions)
            {
                appendDependencyIssueForEndpoint(
                    result,
                    emittedIssueKeys,
                    issue,
                    QStringLiteral("AWM_DESIGN_BUS_DEFINITION_UNRESOLVED"),
                    connectionId,
                    targetId,
                    QStringLiteral("The endpoint BusInterface references a BusDefinition that is not present in the active project library."));
            }

            for (const AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator::Issue& issue : dependencyResult.missingAbstractionDefinitions)
            {
                appendDependencyIssueForEndpoint(
                    result,
                    emittedIssueKeys,
                    issue,
                    QStringLiteral("AWM_DESIGN_ABSTRACTION_DEFINITION_UNRESOLVED"),
                    connectionId,
                    targetId,
                    QStringLiteral("The endpoint BusInterface references an AbstractionDefinition that is not present in the active project library."));
            }

            for (const AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator::Issue& issue : dependencyResult.wrongDocumentTypes)
            {
                const QString errorCode =
                    issue.expectedDocumentType == VLNV::BUSDEFINITION
                    ? QStringLiteral("AWM_DESIGN_BUS_DEFINITION_UNRESOLVED")
                    : QStringLiteral("AWM_DESIGN_ABSTRACTION_DEFINITION_UNRESOLVED");

                appendDependencyIssueForEndpoint(
                    result,
                    emittedIssueKeys,
                    issue,
                    errorCode,
                    connectionId,
                    targetId,
                    QStringLiteral("The endpoint BusInterface dependency resolves to a document with the wrong IP-XACT type."));
            }

            for (const AL_AwmApi::ProjectLibraryDependencyCompletenessEvaluator::Issue& issue : dependencyResult.unreadableDocuments)
            {
                const QString errorCode =
                    issue.expectedDocumentType == VLNV::BUSDEFINITION
                    ? QStringLiteral("AWM_DESIGN_BUS_DEFINITION_UNRESOLVED")
                    : QStringLiteral("AWM_DESIGN_ABSTRACTION_DEFINITION_UNRESOLVED");

                appendDependencyIssueForEndpoint(
                    result,
                    emittedIssueKeys,
                    issue,
                    errorCode,
                    connectionId,
                    targetId,
                    QStringLiteral("The endpoint BusInterface dependency exists but could not be read."));
            }

            return dependencyComplete;
        }

        void appendEmptyPortMapIssueForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr)
            {
                return;
            }

            const QString errorCode = QStringLiteral("AWM_DESIGN_BUS_INTERFACE_PORTMAP_EMPTY");
            const QString key = endpointIssueKey(errorCode, targetId, connectionId);

            if (emittedIssueKeys->contains(key))
            {
                return;
            }

            emittedIssueKeys->insert(key);

            appendIssue(
                result,
                errorCode,
                QStringLiteral("Error"),
                QStringLiteral("BusInterface"),
                targetId,
                QStringLiteral("The active interconnection endpoint BusInterface has no PortMaps."),
                QStringLiteral("Restore the BusInterface PortMaps or correct the endpoint mapping."),
                componentVLNV,
                busInterfaceName,
                connectionId,
                false,
                QStringLiteral("Exact"),
                QStringLiteral("FaultTarget"),
                true);
        }

        void appendMissingPhysicalPortIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = busInterface->getAllPortMaps();
            
            if (portMaps.isNull() || portMaps->isEmpty())
            {
                return;
            }

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_PHYSICAL_PORT_MISSING");

            for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
            {
                if (portMap.isNull() || portMap->getPhysicalPort().isNull())
                {
                    continue;
                }

                const QString physicalPortName = portMap->getPhysicalPort()->name_.trimmed();

                if (physicalPortName.isEmpty() || !component->getPort(physicalPortName).isNull())
                {
                    continue;
                }

                const QString key = endpointIssueKey(errorCode, targetId, connectionId) + QStringLiteral("|") + physicalPortName;

                if (emittedIssueKeys->contains(key))
                {
                    continue;
                }

                emittedIssueKeys->insert(key);

                appendIssue(
                    result,
                    errorCode,
                    QStringLiteral("Error"),
                    QStringLiteral("BusInterface"),
                    targetId,
                    QStringLiteral("The BusInterface PortMap references a physical Port that does not exist on the owning component."),
                    QStringLiteral("Restore the physical Port or correct the BusInterface PortMap."),
                    componentVLNV,
                    busInterfaceName,
                    connectionId,
                    false,
                    QStringLiteral("Exact"),
                    QStringLiteral("FaultTarget"),
                    true);
            }
        }

        void appendMissingLogicalPortIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_LOGICAL_PORT_MISSING");

            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition =
                    dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);

                if (abstractionDefinition.isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();

                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() || portMap->getLogicalPort().isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = portMap->getLogicalPort()->name_;

                    if (logicalPortName.isEmpty() || !abstractionDefinition->getPort(logicalPortName).isNull())
                    {
                        continue;
                    }

                    const QString key = endpointIssueKey(errorCode, targetId, connectionId) + QStringLiteral("|") + abstractionVLNV.toString() + QStringLiteral("|") + logicalPortName;
                    
                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }

                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap references a logical Port that does not exist in the referenced AbstractionDefinition."),
                        QStringLiteral("Restore the logical Port or correct the BusInterface PortMap."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        void appendPhysicalPartSelectInvalidIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));

            const AL_KactusAPI::IPXactSystemVerilogParser parser(parameterFinder);

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_PHYSICAL_PART_SELECT_INVALID");

            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();

                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() || portMap->getPhysicalPort().isNull())
                    {
                        continue;
                    }

                    const QString physicalPortName = portMap->getPhysicalPort()->name_.trimmed();

                    if (physicalPortName.isEmpty())
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::Port> physicalPort = component->getPort(physicalPortName);

                    if (physicalPort.isNull() || physicalPortHasValidPartSelectCanonical(portMap->getPhysicalPort()->partSelect_, physicalPort, parser))
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = portMap->getPhysicalPort()->partSelect_;

                    const QString partSelectLeft = physicalPart.isNull() ? QString() : physicalPart->getLeftRange();
                    const QString partSelectRight = physicalPart.isNull() ? QString() : physicalPart->getRightRange();

                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + physicalPortName +
                        QStringLiteral("|") + partSelectLeft +
                        QStringLiteral("|") + partSelectRight;

                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }

                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap selects an invalid physical Port part-select range."),
                        QStringLiteral("Correct the physical PortMap part-select range or remove the part-select."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        void appendLogicalRangeInvalidIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));
            const AL_KactusAPI::IPXactSystemVerilogParser parser(parameterFinder);

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_LOGICAL_RANGE_INVALID");

            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition =
                    dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);

                if (abstractionDefinition.isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();

                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() || portMap->getLogicalPort().isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = portMap->getLogicalPort()->name_;

                    if (logicalPortName.isEmpty())
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = abstractionDefinition->getPort(logicalPortName);

                    if (logicalPort.isNull() ||
                        logicalPortHasValidRangeCanonical(
                            portMap->getLogicalPort()->range_,
                            logicalPort,
                            busInterface->getInterfaceMode(),
                            busInterface->getSystem(),
                            parser))
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::Range> logicalRange = portMap->getLogicalPort()->range_;
                    
                    const QString rangeLeft = logicalRange.isNull() ? QString() : logicalRange->getLeft();
                    const QString rangeRight = logicalRange.isNull() ? QString() : logicalRange->getRight();
                    
                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + logicalPortName +
                        QStringLiteral("|") + rangeLeft +
                        QStringLiteral("|") + rangeRight;
                    
                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }
                    
                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap selects an invalid logical Port range."),
                        QStringLiteral("Correct the logical PortMap range or remove the range."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        bool logicalPortHasExactReferencingPortMap( const QString& logicalPortName, const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>>& portMaps)
        {
            if (portMaps.isNull())
            {
                return false;
            }

            for (const QSharedPointer<AL_IPXACTModels::PortMap>& currentMap : *portMaps)
            {
                if (!currentMap.isNull() && !currentMap->getLogicalPort().isNull() && currentMap->getLogicalPort()->name_ == logicalPortName)
                {
                    return true;
                }
            }

            return false;
        }

        void appendRequiredLogicalPortUnmappedIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType> > > abstractionTypes = busInterface->getAbstractionTypes();
            
            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            const QString errorCode = QStringLiteral("AWM_DESIGN_REQUIRED_LOGICAL_PORT_UNMAPPED");
            
            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition = dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);
                
                if (abstractionDefinition.isNull() || abstractionDefinition->getLogicalPorts().isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();
                
                for (const QSharedPointer<AL_IPXACTModels::PortAbstraction>& logicalPort : *abstractionDefinition->getLogicalPorts())
                {
                    if (logicalPort.isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = logicalPort->name();

                    if (!logicalPort->hasMode(busInterface->getInterfaceMode(), busInterface->getSystem()) ||
                        logicalPort->getPresence(busInterface->getInterfaceMode(), busInterface->getSystem()) != AL_IPXACTModels::PresenceTypes::REQUIRED ||
                        logicalPortHasExactReferencingPortMap(logicalPortName, portMaps))
                    {
                        continue;
                    }

                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + logicalPortName;
                    
                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }
                    
                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The REQUIRED logical Port '%1' is not mapped by this BusInterface AbstractionType.").arg(logicalPortName),
                        QStringLiteral("Add an exact logical PortMap reference for the REQUIRED logical Port or correct the AbstractionDefinition mapping."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        bool connectedWirePortMapDirectionsAreCompatible(
            const QSharedPointer<AL_IPXACTModels::PortAbstraction>& logicalPort,
            const QSharedPointer<AL_IPXACTModels::Port>& physicalPort,
            General::InterfaceMode interfaceMode,
            const QString& systemGroup)
        {
            if (logicalPort.isNull() || physicalPort.isNull() || logicalPort->getWire().isNull() || physicalPort->getWire().isNull())
            {
                return true;
            }

            if (physicalPort->getWire()->getAllLogicalDirectionsAllowed())
            {
                return true;
            }

            const AL_IPXACTModels::DirectionTypes::Direction logicalDirection = logicalPort->getWire()->getDirection(interfaceMode, systemGroup);
            const AL_IPXACTModels::DirectionTypes::Direction physicalDirection = physicalPort->getWire()->getDirection();

            if ((logicalDirection == AL_IPXACTModels::DirectionTypes::IN &&
                physicalDirection == AL_IPXACTModels::DirectionTypes::OUT) ||
                (logicalDirection == AL_IPXACTModels::DirectionTypes::OUT &&
                    physicalDirection == AL_IPXACTModels::DirectionTypes::IN) ||
                (logicalDirection == AL_IPXACTModels::DirectionTypes::INOUT &&
                    (physicalDirection == AL_IPXACTModels::DirectionTypes::IN ||
                        physicalDirection == AL_IPXACTModels::DirectionTypes::OUT)))
            {
                return false;
            }

            return true;
        }

        void appendPortTypeIncompatibilityIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));
            
            const AL_KactusAPI::IPXactSystemVerilogParser parser(parameterFinder);

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_PORT_TYPE_INCOMPATIBLE");

            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition =
                    dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);

                if (abstractionDefinition.isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();

                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() || !portMap->getLogicalTieOff().isEmpty() || portMap->getLogicalPort().isNull() || portMap->getPhysicalPort().isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = portMap->getLogicalPort()->name_;
                    const QString physicalPortName = portMap->getPhysicalPort()->name_;

                    if (logicalPortName.isEmpty() || physicalPortName.isEmpty())
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = abstractionDefinition->getPort(logicalPortName);
                    const QSharedPointer<AL_IPXACTModels::Port> physicalPort = component->getPort(physicalPortName);

                    if (logicalPort.isNull() || physicalPort.isNull() ||
                        !logicalPortHasValidRangeCanonical(
                            portMap->getLogicalPort()->range_,
                            logicalPort,
                            busInterface->getInterfaceMode(),
                            busInterface->getSystem(),
                            parser) ||
                        !physicalPortHasValidPartSelectCanonical(
                            portMap->getPhysicalPort()->partSelect_,
                            physicalPort,
                            parser) ||
                        connectedPortMapTypesAreCompatibleCanonical(logicalPort, physicalPort))
                    {
                        continue;
                    }

                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + logicalPortName +
                        QStringLiteral("|") + physicalPortName;

                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }

                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap connects incompatible logical and physical Port types: logical Port '%1' is %2, physical Port '%3' is %4.")
                        .arg(logicalPortName)
                        .arg(logicalPortTypeName(logicalPort))
                        .arg(physicalPortName)
                        .arg(physicalPortTypeName(physicalPort)),
                        QStringLiteral("Correct the PortMap logical or physical Port type mapping."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        void appendWireDirectionIncompatibilityIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_WIRE_DIRECTION_INCOMPATIBLE");

            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition =
                    dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);

                if (abstractionDefinition.isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();

                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() || portMap->getLogicalPort().isNull() || portMap->getPhysicalPort().isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = portMap->getLogicalPort()->name_;
                    const QString physicalPortName = portMap->getPhysicalPort()->name_.trimmed();
                    
                    if (logicalPortName.isEmpty() || physicalPortName.isEmpty())
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = abstractionDefinition->getPort(logicalPortName);
                    const QSharedPointer<AL_IPXACTModels::Port> physicalPort = component->getPort(physicalPortName);

                    if (logicalPort.isNull() ||
                        physicalPort.isNull() ||
                        logicalPort->getWire().isNull() ||
                        physicalPort->getWire().isNull() ||
                        physicalPort->getWire()->getAllLogicalDirectionsAllowed() ||
                        connectedWirePortMapDirectionsAreCompatible(
                            logicalPort,
                            physicalPort,
                            busInterface->getInterfaceMode(),
                            busInterface->getSystem()))
                    {
                        continue;
                    }

                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + logicalPortName +
                        QStringLiteral("|") + physicalPortName;

                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }

                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap connects wire Ports with incompatible logical and physical directions."),
                        QStringLiteral("Correct the PortMap logical or physical wire direction mapping."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        void appendTransactionalInitiativeIncompatibilityIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));
            
            const AL_KactusAPI::IPXactSystemVerilogParser parser(parameterFinder);

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_TRANSACTIONAL_INITIATIVE_INCOMPATIBLE");

            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();

                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition =
                    dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);

                if (abstractionDefinition.isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();
                
                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() ||
                        !portMap->getLogicalTieOff().isEmpty() ||
                        portMap->getLogicalPort().isNull() ||
                        portMap->getPhysicalPort().isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = portMap->getLogicalPort()->name_;
                    const QString physicalPortName = portMap->getPhysicalPort()->name_;

                    if (logicalPortName.isEmpty() || physicalPortName.isEmpty())
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = abstractionDefinition->getPort(logicalPortName);
                    const QSharedPointer<AL_IPXACTModels::Port> physicalPort = component->getPort(physicalPortName);

                    if (logicalPort.isNull() ||
                        physicalPort.isNull() ||
                        !logicalPortHasValidRangeCanonical(
                            portMap->getLogicalPort()->range_,
                            logicalPort,
                            busInterface->getInterfaceMode(),
                            busInterface->getSystem(),
                            parser) ||
                        !physicalPortHasValidPartSelectCanonical(
                            portMap->getPhysicalPort()->partSelect_,
                            physicalPort,
                            parser) ||
                        !connectedPortMapTypesAreCompatibleCanonical(logicalPort, physicalPort) ||
                        logicalPort->getTransactional().isNull() ||
                        physicalPort->getTransactional().isNull() ||
                        connectedTransactionalPortMapInitiativesAreCompatibleCanonical(
                            logicalPort,
                            physicalPort,
                            busInterface->getInterfaceMode(),
                            busInterface->getSystem()))
                    {
                        continue;
                    }

                    const QString logicalInitiative = logicalPort->getTransactional()->getInitiative(busInterface->getInterfaceMode(), busInterface->getSystem());
                    const QString physicalInitiative = physicalPort->getTransactional()->getInitiative();

                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + logicalPortName +
                        QStringLiteral("|") + physicalPortName +
                        QStringLiteral("|") + logicalInitiative +
                        QStringLiteral("|") + physicalInitiative;

                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }

                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap connects transactional Ports with incompatible logical and physical initiatives: logical Port '%1' is '%2', physical Port '%3' is '%4'.")
                        .arg(logicalPortName)
                        .arg(logicalInitiative)
                        .arg(physicalPortName)
                        .arg(physicalInitiative),
                        QStringLiteral("Correct the PortMap logical or physical transactional initiative mapping."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        void appendMappedWidthIncompatibilityIssuesForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            AL_KactusAPI::LibraryInterface* dependencyAuthority,
            const QSharedPointer<const AL_IPXACTModels::Component>& component,
            const QSharedPointer<AL_IPXACTModels::BusInterface>& busInterface,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr || dependencyAuthority == nullptr || component.isNull() || busInterface.isNull())
            {
                return;
            }

            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> abstractionTypes = busInterface->getAbstractionTypes();

            if (abstractionTypes.isNull() || abstractionTypes->isEmpty())
            {
                return;
            }

            QSharedPointer<AL_KactusAPI::ComponentParameterFinder> parameterFinder(new AL_KactusAPI::ComponentParameterFinder(component));
            
            const AL_KactusAPI::IPXactSystemVerilogParser parser(parameterFinder);

            const QString errorCode = QStringLiteral("AWM_DESIGN_PORTMAP_MAPPED_WIDTH_INCOMPATIBLE");
            
            for (const QSharedPointer<AL_IPXACTModels::AbstractionType>& abstractionType : *abstractionTypes)
            {
                if (abstractionType.isNull() || abstractionType->getAbstractionRef().isNull() || !abstractionType->getAbstractionRef()->isValid())
                {
                    continue;
                }

                const VLNV abstractionVLNV = *abstractionType->getAbstractionRef().data();
                
                if (!dependencyAuthority->contains(abstractionVLNV) || dependencyAuthority->getDocumentType(abstractionVLNV) != VLNV::ABSTRACTIONDEFINITION)
                {
                    continue;
                }

                const QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstractionDefinition =
                    dependencyAuthority->getModelReadOnly<AL_IPXACTModels::AbstractionDefinition>(abstractionVLNV);
                
                if (abstractionDefinition.isNull())
                {
                    continue;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps = abstractionType->getPortMaps();
                
                if (portMaps.isNull() || portMaps->isEmpty())
                {
                    continue;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps)
                {
                    if (portMap.isNull() ||
                        !portMap->getLogicalTieOff().isEmpty() ||
                        portMap->getLogicalPort().isNull() ||
                        portMap->getPhysicalPort().isNull())
                    {
                        continue;
                    }

                    const QString logicalPortName = portMap->getLogicalPort()->name_;
                    const QString physicalPortName = portMap->getPhysicalPort()->name_;
                    
                    if (logicalPortName.isEmpty() || physicalPortName.isEmpty())
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PortAbstraction> logicalPort = abstractionDefinition->getPort(logicalPortName);
                    const QSharedPointer<AL_IPXACTModels::Port> physicalPort = component->getPort(physicalPortName);
                    
                    if (logicalPort.isNull() ||
                        physicalPort.isNull() ||
                        !logicalPortHasValidRangeCanonical(
                            portMap->getLogicalPort()->range_,
                            logicalPort,
                            busInterface->getInterfaceMode(),
                            busInterface->getSystem(),
                            parser) ||
                        !physicalPortHasValidPartSelectCanonical(
                            portMap->getPhysicalPort()->partSelect_,
                            physicalPort,
                            parser) ||
                        !connectedPortMapTypesAreCompatibleCanonical(logicalPort, physicalPort) ||
                        connectedPortMapSelectedWidthsAreCompatibleCanonical(
                            portMap->getLogicalPort()->range_,
                            portMap->getPhysicalPort()->partSelect_,
                            parser))
                    {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::Range> logicalRange = portMap->getLogicalPort()->range_;
                    const QSharedPointer<AL_IPXACTModels::PartSelect> physicalPart = portMap->getPhysicalPort()->partSelect_;
                    
                    const QString key =
                        endpointIssueKey(errorCode, targetId, connectionId) +
                        QStringLiteral("|") + abstractionVLNV.toString() +
                        QStringLiteral("|") + logicalPortName +
                        QStringLiteral("|") + physicalPortName +
                        QStringLiteral("|") +
                        (logicalRange.isNull() ? QString() : logicalRange->getLeft()) +
                        QStringLiteral("|") +
                        (logicalRange.isNull() ? QString() : logicalRange->getRight()) +
                        QStringLiteral("|") +
                        (physicalPart.isNull() ? QString() : physicalPart->getLeftRange()) +
                        QStringLiteral("|") +
                        (physicalPart.isNull() ? QString() : physicalPart->getRightRange());
                    
                    if (emittedIssueKeys->contains(key))
                    {
                        continue;
                    }
                    
                    emittedIssueKeys->insert(key);

                    appendIssue(
                        result,
                        errorCode,
                        QStringLiteral("Error"),
                        QStringLiteral("BusInterface"),
                        targetId,
                        QStringLiteral("The BusInterface PortMap connects logical Port '%1' and physical Port '%2' with incompatible selected widths.")
                        .arg(logicalPortName)
                        .arg(physicalPortName),
                        QStringLiteral("Correct the PortMap logical Range or physical PartSelect so the selected widths match."),
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        false,
                        QStringLiteral("Exact"),
                        QStringLiteral("FaultTarget"),
                        true);
                }
            }
        }

        void appendDependencyAuthorityUnresolvedIssueForEndpoint(
            SchematicDesignAbnormalValidationResult* result,
            QSet<QString>* emittedIssueKeys,
            const VLNV& componentVLNV,
            const QString& busInterfaceName,
            const QString& connectionId,
            const QString& targetId)
        {
            if (result == nullptr || emittedIssueKeys == nullptr)
            {
                return;
            }

            const QString errorCode = QStringLiteral("AWM_DESIGN_COMPONENT_DEPENDENCY_AUTHORITY_UNRESOLVED");
            const QString key = endpointIssueKey(errorCode, targetId, connectionId);
            
            if (emittedIssueKeys->contains(key))
            {
                return;
            }
            
            emittedIssueKeys->insert(key);

            appendIssue(
                result,
                errorCode,
                QStringLiteral("Blocking"),
                QStringLiteral("BusInterface"),
                targetId,
                QStringLiteral("The Component model was resolved, but no project-library authority is available to resolve its BusDefinition and AbstractionDefinition dependencies."),
                QStringLiteral("Restore or activate the project-library source that owns the Component and its referenced BusDefinition and AbstractionDefinition documents."),
                componentVLNV,
                busInterfaceName,
                connectionId,
                false,
                QStringLiteral("Exact"),
                QStringLiteral("FaultTarget"),
                true);

            result->openAllowed = false;
        }

        void appendConnectionDiagnosticIssue(SchematicDesignAbnormalValidationResult* result,
            const QString& errorCode,
            const QString& targetId,
            const QString& message,
            const QString& suggestedAction,
            const QString& relatedBusInterfaceName = QString())
        {
            appendIssue(result,
                errorCode,
                QStringLiteral("Error"),
                QStringLiteral("Connection"),
                targetId,
                message,
                suggestedAction,
                VLNV(),
                relatedBusInterfaceName,
                targetId,
                false,
                QStringLiteral("Diagnostic"),
                QStringLiteral("GlobalDiagnostic"),
                false);
        }

        void appendConnectionOrDesignDiagnosticIssue(SchematicDesignAbnormalValidationResult* result,
            const QString& errorCode,
            const QString& connectionId,
            const QString& designId,
            const QString& message,
            const QString& suggestedAction,
            const QString& relatedBusInterfaceName = QString())
        {
            if (connectionId.trimmed().isEmpty())
            {
                appendIssue(result,
                    errorCode,
                    QStringLiteral("Error"),
                    QStringLiteral("Design"),
                    designId,
                    message,
                    suggestedAction,
                    VLNV(),
                    relatedBusInterfaceName,
                    QString(),
                    false,
                    QStringLiteral("Diagnostic"),
                    QStringLiteral("GlobalDiagnostic"),
                    false);
                return;
            }

            appendConnectionDiagnosticIssue(result,
                errorCode,
                connectionId,
                message,
                suggestedAction,
                relatedBusInterfaceName);
        }

        void appendComponentIsPresentInvalidIssue(
            SchematicDesignAbnormalValidationResult* result,
            const QString& instanceId,
            int instanceNameCount,
            const QString& designId)
        {
            const bool targetComponent = !instanceId.isEmpty() && instanceNameCount == 1;
            
            appendIssue(
                result,
                QStringLiteral("AWM_DESIGN_COMPONENT_INSTANCE_IS_PRESENT_INVALID"),
                QStringLiteral("Blocking"),
                targetComponent ? QStringLiteral("ComponentBlock") : QStringLiteral("Design"),
                targetComponent ? instanceId : designId,
                QStringLiteral("The Component Instance isPresent expression is invalid or does not evaluate to 0 or 1."),
                QStringLiteral("Correct the Component Instance isPresent expression."));
            
            if (result != nullptr)
            {
                result->openAllowed = false;
            }
        }

        void appendInterconnectionIsPresentInvalidIssue(
            SchematicDesignAbnormalValidationResult* result,
            const QString& connectionId,
            int connectionNameCount,
            const QString& designId)
        {
            const bool targetConnection = !connectionId.isEmpty() && connectionNameCount == 1;

            appendIssue(
                result,
                QStringLiteral("AWM_DESIGN_INTERCONNECTION_IS_PRESENT_INVALID"),
                QStringLiteral("Blocking"),
                targetConnection ? QStringLiteral("Connection") : QStringLiteral("Design"),
                targetConnection ? connectionId : designId,
                QStringLiteral("The Interconnection isPresent expression is invalid or does not evaluate to 0 or 1."),
                QStringLiteral("Correct the Interconnection isPresent expression."));
            
            if (result != nullptr)
            {
                result->openAllowed = false;
            }
        }

        void appendComponentDuplicateIssues(
            SchematicDesignAbnormalValidationResult* result,
            const QMap<QString, int>& componentNameCounts,
            const QList<QString>& componentSourceOrder)
        {
            for (const QString& instanceId : componentSourceOrder)
            {
                if (instanceId.isEmpty() || componentNameCounts.value(instanceId, 0) < 2)
                {
                    continue;
                }

                appendIssue(
                    result,
                    QStringLiteral("AWM_DESIGN_COMPONENT_INSTANCE_NAME_DUPLICATE"),
                    QStringLiteral("Error"),
                    QStringLiteral("ComponentBlock"),
                    instanceId,
                    QStringLiteral("The component instance name is duplicated in the Design."),
                    QStringLiteral("Rename duplicate component instances so each instance name is unique."));
            }
        }

        void appendInterconnectionDuplicateIssues(SchematicDesignAbnormalValidationResult* result,
            const QMap<QString, int>& connectionNameCounts,
            const QList<QString>& connectionSourceOrder)
        {
            for (const QString& connectionId : connectionSourceOrder)
            {
                if (connectionId.isEmpty() || connectionNameCounts.value(connectionId, 0) < 2)
                {
                    continue;
                }

                appendConnectionDiagnosticIssue(
                    result,
                    QStringLiteral("AWM_DESIGN_INTERCONNECTION_NAME_DUPLICATE"),
                    connectionId,
                    QStringLiteral("The interconnection name is duplicated in the Design."),
                    QStringLiteral("Rename duplicate interconnections so each interconnection name is unique."));
            }
        }

        void appendActiveEndpointDuplicateIssues(SchematicDesignAbnormalValidationResult* result,
            const QMap<QString, int>& endpointCounts,
            const QList<EndpointOccurrence>& endpointSourceOrder,
            const QString& designId)
        {
            for (const EndpointOccurrence& occurrence : endpointSourceOrder)
            {
                const QString endpointKey = activeEndpointKey(occurrence.componentRef,
                    occurrence.busRef);
                if (endpointCounts.value(endpointKey, 0) < 2)
                {
                    continue;
                }

                bool duplicateGroupResolvable = true;
                for (const EndpointOccurrence& groupOccurrence : endpointSourceOrder)
                {
                    if (activeEndpointKey(groupOccurrence.componentRef, groupOccurrence.busRef) == endpointKey &&
                        !groupOccurrence.graphicsTargetResolvable)
                    {
                        duplicateGroupResolvable = false;
                        break;
                    }
                }

                if (!duplicateGroupResolvable)
                {
                    appendConnectionOrDesignDiagnosticIssue(
                        result,
                        QStringLiteral("AWM_DESIGN_ACTIVE_ENDPOINT_DUPLICATE"),
                        occurrence.connectionId,
                        designId,
                        QStringLiteral("The active endpoint appears more than once in the same interconnection."),
                        QStringLiteral("Remove or correct duplicate active endpoint references."),
                        occurrence.busRef);
                    continue;
                }

                appendIssue(result,
                    QStringLiteral("AWM_DESIGN_ACTIVE_ENDPOINT_DUPLICATE"),
                    QStringLiteral("Error"),
                    QStringLiteral("BusInterface"),
                    endpointKey,
                    QStringLiteral("The active endpoint appears more than once in the same interconnection."),
                    QStringLiteral("Remove or correct duplicate active endpoint references."),
                    VLNV(),
                    occurrence.busRef,
                    occurrence.connectionId,
                    false);
            }
        }

        void appendHierEndpointDuplicateIssues(SchematicDesignAbnormalValidationResult* result,
            const QMap<QString, int>& hierEndpointCounts,
            const QList<HierEndpointOccurrence>& hierEndpointSourceOrder,
            const QString& designId)
        {
            for (const HierEndpointOccurrence& occurrence : hierEndpointSourceOrder)
            {
                if (occurrence.busRef.isEmpty() ||
                    hierEndpointCounts.value(occurrence.busRef, 0) < 2)
                {
                    continue;
                }

                bool duplicateGroupResolvable = true;

                for (const HierEndpointOccurrence& groupOccurrence : hierEndpointSourceOrder)
                {
                    if (groupOccurrence.busRef == occurrence.busRef &&
                        !groupOccurrence.graphicsTargetResolvable)
                    {
                        duplicateGroupResolvable = false;
                        break;
                    }
                }

                if (!duplicateGroupResolvable)
                {
                    appendConnectionOrDesignDiagnosticIssue(
                        result,
                        QStringLiteral("AWM_DESIGN_HIERARCHICAL_ENDPOINT_DUPLICATE"),
                        occurrence.connectionId,
                        designId,
                        QStringLiteral("The hierarchical endpoint appears more than once in the same interconnection."),
                        QStringLiteral("Remove or correct duplicate hierarchical endpoint references."),
                        occurrence.busRef);

                    continue;
                }

                appendIssue(result,
                    QStringLiteral("AWM_DESIGN_HIERARCHICAL_ENDPOINT_DUPLICATE"),
                    QStringLiteral("Error"),
                    QStringLiteral("TopIoBlock"),
                    occurrence.busRef,
                    QStringLiteral("The hierarchical endpoint appears more than once in the same interconnection."),
                    QStringLiteral("Remove or correct duplicate hierarchical endpoint references."),
                    VLNV(),
                    occurrence.busRef,
                    occurrence.connectionId,
                    false);
            }
        }

        ResolvedComponentContext resolveComponentReadOnly(
            AL_KactusAPI::LibraryInterface* library,
            const VLNV& originalReference,
            const VLNV& componentReference)
        {
            ResolvedComponentContext resolved;

            AL_AwmApi::ProjectLibraryHandler* projectLibrary = AL_AwmApi::ProjectLibraryHandler::getInstance();

            const QList<AL_KactusAPI::LibraryInterface*> libraries = { library, projectLibrary };
            const QList<VLNV> references = { originalReference, componentReference };

            for (AL_KactusAPI::LibraryInterface* candidateLibrary : libraries)
            {
                if (candidateLibrary == nullptr)
                {
                    continue;
                }

                for (const VLNV& reference : references)
                {
                    if (!reference.isValid() || !candidateLibrary->contains(reference) || candidateLibrary->getDocumentType(reference) != VLNV::COMPONENT)
                    {
                        continue;
                    }

                    const QSharedPointer<const AL_IPXACTModels::Component> component =
                        candidateLibrary->getModelReadOnly(reference).dynamicCast<const AL_IPXACTModels::Component>();
                    
                    if (!component.isNull())
                    {
                        resolved.component = component;
                        resolved.authorityLibrary = candidateLibrary;
                        resolved.resolvedVLNV = reference;
                        resolved.resolvedPath = candidateLibrary->getPath(reference);

                        return resolved;
                    }
                }
            }

            for (const VLNV& reference : references)
            {
                const QSharedPointer<const AL_IPXACTModels::Component> component = AWMKactusComponentResolverBridge::resolveReadOnlyComponentDefinition(reference);
                
                if (!component.isNull())
                {
                    resolved.component = component;
                    resolved.resolvedVLNV = reference;

                    return resolved;
                }
            }

            return resolved;
        }
    }

    SchematicDesignAbnormalValidationResult SchematicDesignAbnormalValidator::validatePreOpen(const SchematicDl1OpenContext& context) const
    {
        SchematicDesignAbnormalValidationResult result;
        result.validatorRan = true;
        result.openAllowed = true;
        result.source = QStringLiteral("pre_open");

        int e5RefinedCount = 0;
        int e5UnsafeGuessBlockedCount = 0;

        AL_KactusAPI::LibraryInterface* library = context.projectLibrary;

        if (!context.isValid() || library == nullptr)
        {
            result.failureReason = QStringLiteral("invalid_open_context");

            appendIssue(
                &result,
                QStringLiteral("AWM006_INVALID_OPEN_CONTEXT"),
                QStringLiteral("Blocking"),
                QStringLiteral("Design"),
                QString(),
                QStringLiteral("The Schematic Editor open context is incomplete."),
                QStringLiteral("Verify the component VLNV, view name, and project library."));

            result.openAllowed = false;

            return result;
        }

        const QSharedPointer<const AL_IPXACTModels::Component> topComponent = library->getModelReadOnly<AL_IPXACTModels::Component>(context.componentVlnv);
        
        if (topComponent.isNull())
        {
            result.failureReason = QStringLiteral("top_component_model_missing");

            appendIssue(
                &result,
                QStringLiteral("AWM006_MISSING_COMPONENT_REF"),
                QStringLiteral("Blocking"),
                QStringLiteral("Design"),
                context.componentVlnv.toString(),
                QStringLiteral("The top-level component model could not be resolved."),
                QStringLiteral("Restore or correct the component reference."),
                context.componentVlnv,
                QString(),
                QString(),
                true);

            result.openAllowed = false;

            return result;
        }

        const VLNV hierarchyReference = topComponent->getHierRef(context.viewName);
        const VLNV designVLNV = library->getDesignVLNV(hierarchyReference);

        if (!designVLNV.isValid())
        {
            result.failureReason = QStringLiteral("design_reference_unresolved");

            appendIssue(
                &result,
                QStringLiteral("AWM006_RECONSTRUCTION_FAILURE"),
                QStringLiteral("Blocking"),
                QStringLiteral("Design"),
                context.viewName,
                QStringLiteral("The selected view does not resolve to a valid Design VLNV."),
                QStringLiteral("Correct the hierarchical view reference."),
                context.componentVlnv,
                QString(),
                QString(),
                true);

            result.openAllowed = false;

            return result;
        }

        result.designPath = library->getPath(designVLNV).trimmed();

        const QSharedPointer<const AL_IPXACTModels::Design> design = library->getModelReadOnly<AL_IPXACTModels::Design>(designVLNV);

        if (design.isNull())
        {
            result.failureReason = QStringLiteral("design_model_missing");

            appendIssue(
                &result,
                QStringLiteral("AWM006_RECONSTRUCTION_FAILURE"),
                QStringLiteral("Blocking"),
                QStringLiteral("Design"),
                designVLNV.toString(),
                QStringLiteral("The Design model could not be loaded read-only."),
                QStringLiteral("Restore or correct the Design document."),
                context.componentVlnv,
                QString(),
                QString(),
                true);

            result.openAllowed = false;

            return result;
        }

        SchematicIpxactReloadInput reloadInput;

        if (result.designPath.isEmpty())
        {
            result.failureReason = QStringLiteral("design_path_unavailable");

            appendIssue(
                &result,
                QStringLiteral("AWM006_PARSER_WARNING"),
                QStringLiteral("Blocking"),
                QStringLiteral("Design"),
                designVLNV.toString(),
                QStringLiteral("The Design XML path is unavailable for pre-open parsing."),
                QStringLiteral("Verify the project library path."));

            result.openAllowed = false;
        }
        else
        {
            QFile designFile(result.designPath);

            if (!designFile.open(QIODevice::ReadOnly | QIODevice::Text))
            {
                result.failureReason = QStringLiteral("design_xml_open_failure");

                appendIssue(
                    &result,
                    QStringLiteral("AWM006_PARSER_WARNING"),
                    QStringLiteral("Blocking"),
                    QStringLiteral("Design"),
                    designVLNV.toString(),
                    QStringLiteral("The Design XML file could not be opened read-only."),
                    QStringLiteral("Verify that the Design XML file exists and is readable."));

                result.openAllowed = false;
            }
            else
            {
                SchematicIpxactXmlReloadParser parser;

                reloadInput = parser.parsePreviewXml(QString::fromUtf8(designFile.readAll()));

                if (!reloadInput.failureReason.trimmed().isEmpty())
                {
                    const QString failureReason = reloadInput.failureReason.trimmed();
                    const QString errorCode = parserErrorCode(failureReason);
                    const ParserFailureIssueTarget target = refinedParserFailureTarget(reloadInput, failureReason, designVLNV.toString());

                    if (parserFailureBlocksOpen(failureReason))
                    {
                        appendIssue(
                            &result,
                            errorCode,
                            QStringLiteral("Blocking"),
                            target.targetKind,
                            target.targetId,
                            failureReason,
                            QStringLiteral("Review the Design XML and referenced objects."),
                            VLNV(),
                            target.relatedBusInterfaceName,
                            target.relatedConnectionId);

                        result.openAllowed = false;

                        if (target.refinementApplied)
                        {
                            ++e5RefinedCount;

                            //logE5RefinementApplied(errorCode, failureReason, target);
                        }
                        //else
                        //{
                        //    logE5RefinementSkipped(errorCode, failureReason, target);
                        //}
                    }
                    else if (!parserFailureDeferredToModelSpecificValidation(failureReason) && !parserFailureIsRecoverableLayoutWarning(failureReason))
                    {
                        appendIssue(&result,
                            errorCode,
                            QStringLiteral("Error"),
                            target.targetKind,
                            target.targetId,
                            failureReason,
                            QStringLiteral("Review the Design XML and referenced objects."),
                            VLNV(),
                            target.relatedBusInterfaceName,
                            target.relatedConnectionId);

                        appendRelatedParserFailureIssues(&result,
                            reloadInput,
                            errorCode,
                            failureReason);

                        if (target.refinementApplied)
                        {
                            ++e5RefinedCount;

                            //logE5RefinementApplied(errorCode, failureReason, target);
                        }
                        //else
                        //{
                        //    logE5RefinementSkipped(errorCode, failureReason, target);
                        //}
                    }
                    else if (failureReason == QStringLiteral("component_layout_missing_for_instance"))
                    {
                        appendIssue(
                            &result,
                            errorCode,
                            QStringLiteral("Warning"),
                            target.targetKind,
                            target.targetId,
                            failureReason,
                            QStringLiteral("Correct the component layout coordinates."),
                            VLNV(),
                            target.relatedBusInterfaceName,
                            target.relatedConnectionId);
                    }

                    if (target.unsafeGuessBlocked &&
                        !parserFailureDeferredToModelSpecificValidation(failureReason) &&
                        !parserFailureIsRecoverableLayoutWarning(failureReason))
                    {
                        ++e5UnsafeGuessBlockedCount;

                        //logE5RefinementSkipped(errorCode, failureReason, target);
                    }
                }

                for (const QString& warning : reloadInput.parseWarnings)
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM006_PARSER_WARNING"),
                        QStringLiteral("Warning"),
                        QStringLiteral("Design"),
                        designVLNV.toString(),
                        warning,
                        QStringLiteral("Review the Design XML parser warning."));
                }

                for (const SchematicIpxactReloadComponentLayout& layout : reloadInput.awmSchematic.componentLayouts)
                {
                    if (!layout.valid)
                    {
                        appendIssue(
                            &result,
                            QStringLiteral("AWM006_INVALID_COMPONENT_LAYOUT"),
                            QStringLiteral("Warning"),
                            QStringLiteral("ComponentBlock"),
                            layout.componentInstanceId,
                            layout.failureReason,
                            QStringLiteral("Correct the component layout coordinates."));
                    }
                }

                for (const SchematicIpxactReloadTopIoLayout& layout : reloadInput.awmSchematic.topIoLayouts)
                {
                    if (!layout.valid)
                    {
                        appendIssue(
                            &result,
                            QStringLiteral("AWM006_INVALID_TOP_IO_LAYOUT"),
                            QStringLiteral("Warning"),
                            QStringLiteral("TopIoBlock"),
                            layout.busInterfaceName,
                            layout.failureReason,
                            QStringLiteral("Correct the Top I/O layout coordinates."),
                            VLNV(),
                            layout.busInterfaceName);
                    }
                }
            }
        }

        QHash<QString, QSharedPointer<const AL_IPXACTModels::Component> > componentModelCandidates;
        QHash<QString, QSharedPointer<const AL_IPXACTModels::Component> > componentModels;

        QHash<QString, ResolvedComponentContext> componentContexts;
        QHash<QString, VLNV> componentVlnvs;
        QSet<QString> ambiguousComponentInstanceIds;
        QSet<QString> componentInstanceIds;
        QSet<QString> intentionallyAbsentComponentInstanceIds;
        QSet<QString> invalidIsPresentComponentInstanceIds;
        QMap<QString, int> componentNameCounts;
        QList<QString> componentSourceOrder;

        if (!design->getComponentInstances().isNull())
        {
            for (const QSharedPointer<AL_IPXACTModels::ComponentInstance>& instance : *design->getComponentInstances())
            {
                if (instance.isNull())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM006_COMPONENT_RECONSTRUCTION_FAILURE"),
                        QStringLiteral("Error"),
                        QStringLiteral("ComponentBlock"),
                        QString(),
                        QStringLiteral("A null component instance was found in the Design."));

                    continue;
                }

                const QString instanceId = instance->getInstanceName().trimmed();

                if (instanceId.isEmpty())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM_DESIGN_COMPONENT_INSTANCE_NAME_MISSING"),
                        QStringLiteral("Error"),
                        QStringLiteral("Design"),
                        designVLNV.toString(),
                        QStringLiteral("A component instance has no instance name."),
                        QStringLiteral("Assign a unique component instance name."));

                    continue;
                }

                componentInstanceIds.insert(instanceId);

                componentSourceOrder.append(instanceId);

                componentNameCounts[instanceId] = componentNameCounts.value(instanceId, 0) + 1;

                const QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef = instance->getComponentRef();

                if (componentRef.isNull() || componentRef->isEmpty())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM006_MISSING_COMPONENT_REF"),
                        QStringLiteral("Error"),
                        QStringLiteral("ComponentBlock"),
                        instanceId,
                        QStringLiteral("The component instance has no component reference."),
                        QStringLiteral("Assign a valid component reference."));

                    continue;
                }

                const VLNV originalComponentVLNV = *componentRef.data();

                VLNV componentVLNV = originalComponentVLNV;
                componentVLNV.setType(VLNV::COMPONENT);

                if (!componentVLNV.isValid())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM006_MISSING_COMPONENT_VLNV"),
                        QStringLiteral("Error"),
                        QStringLiteral("ComponentBlock"),
                        instanceId,
                        QStringLiteral("The component reference VLNV is incomplete or invalid."),
                        QStringLiteral("Correct the component VLNV."),
                        componentVLNV);

                    continue;
                }

                const ResolvedComponentContext componentContext = resolveComponentReadOnly(library, originalComponentVLNV, componentVLNV);

                if (!componentContext.resolved())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM006_MISSING_COMPONENT_REF"),
                        QStringLiteral("Error"),
                        QStringLiteral("ComponentBlock"),
                        instanceId,
                        QStringLiteral("The referenced component could not be resolved read-only."),
                        QStringLiteral("Restore the component or correct the reference."),
                        componentVLNV,
                        QString(),
                        QString(),
                        true);

                    continue;
                }

                componentModelCandidates.insert(instanceId, componentContext.component);

                componentContexts.insert(instanceId, componentContext);

                componentVlnvs.insert(instanceId,
                    componentContext.resolvedVLNV.isValid() ? componentContext.resolvedVLNV : componentVLNV);
            }
        }

        appendComponentDuplicateIssues(&result, componentNameCounts, componentSourceOrder);

        if (!design->getComponentInstances().isNull())
        {
            for (const QSharedPointer<AL_IPXACTModels::ComponentInstance>& instance : *design->getComponentInstances())
            {
                if (instance.isNull())
                {
                    continue;
                }

                const QString instanceId = instance->getInstanceName().trimmed();

                const int instanceNameCount = componentNameCounts.value(instanceId, 0);
                
                const SchematicDesignIsPresentEvaluator::Result presence =
                    SchematicDesignIsPresentEvaluator::evaluate(instance->getIsPresent(), design->getParameters());

                if (presence == SchematicDesignIsPresentEvaluator::Result::Invalid)
                {
                    appendComponentIsPresentInvalidIssue(&result,
                        instanceId,
                        instanceNameCount,
                        designVLNV.toString());

                    if (!instanceId.isEmpty() && instanceNameCount == 1)
                    {
                        invalidIsPresentComponentInstanceIds.insert(instanceId);
                    }
                }
                else if (presence == SchematicDesignIsPresentEvaluator::Result::Absent && !instanceId.isEmpty() && instanceNameCount == 1)
                {
                    intentionallyAbsentComponentInstanceIds.insert(instanceId);
                }
            }
        }

        for (const QString& instanceId : componentSourceOrder)
        {
            const int instanceNameCount = componentNameCounts.value(instanceId, 0);

            if (instanceNameCount == 1 && componentModelCandidates.contains(instanceId) && !intentionallyAbsentComponentInstanceIds.contains(instanceId))
            {
                componentModels.insert(instanceId, componentModelCandidates.value(instanceId));
            }
            else if (instanceNameCount > 1)
            {
                componentModels.remove(instanceId);

                componentContexts.remove(instanceId);

                ambiguousComponentInstanceIds.insert(instanceId);
            }
        }

        if (!design->getInterconnections().isNull())
        {
            QMap<QString, int> connectionNameCounts;
            QList<QString> connectionSourceOrder;

            for (const QSharedPointer<AL_IPXACTModels::Interconnection>& interconnection : *design->getInterconnections())
            {
                if (interconnection.isNull())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM006_CONNECTION_RECONSTRUCTION_FAILURE"),
                        QStringLiteral("Error"),
                        QStringLiteral("Connection"),
                        QString(),
                        QStringLiteral("A null interconnection was found in the Design."));

                    continue;
                }

                const QString connectionId = interconnection->name().trimmed();

                if (connectionId.isEmpty())
                {
                    appendIssue(
                        &result,
                        QStringLiteral("AWM_DESIGN_INTERCONNECTION_NAME_MISSING"),
                        QStringLiteral("Error"),
                        QStringLiteral("Design"),
                        designVLNV.toString(),
                        QStringLiteral("An interconnection has no name."),
                        QStringLiteral("Assign a unique interconnection name."));

                    continue;
                }

                connectionSourceOrder.append(connectionId);
                connectionNameCounts[connectionId] = connectionNameCounts.value(connectionId, 0) + 1;
            }

            appendInterconnectionDuplicateIssues(&result, connectionNameCounts, connectionSourceOrder);

            for (const QSharedPointer<AL_IPXACTModels::Interconnection>& interconnection : *design->getInterconnections())
            {
                if (interconnection.isNull())
                {
                    continue;
                }

                const QString connectionId = interconnection->name().trimmed();

                const SchematicDesignIsPresentEvaluator::Result connectionPresence =
                    SchematicDesignIsPresentEvaluator::evaluate(interconnection->getIsPresent(), design->getParameters());

                if (connectionPresence == SchematicDesignIsPresentEvaluator::Result::Invalid)
                {
                    appendInterconnectionIsPresentInvalidIssue(
                        &result,
                        connectionId,
                        connectionNameCounts.value(connectionId, 0),
                        designVLNV.toString());

                    continue;
                }
                if (connectionPresence == SchematicDesignIsPresentEvaluator::Result::Absent)
                {
                    continue;
                }

                QList<QSharedPointer<AL_IPXACTModels::ActiveInterface> > activeInterfaces;

                if (!interconnection->getStartInterface().isNull())
                {
                    activeInterfaces.append(interconnection->getStartInterface());
                }

                if (!interconnection->getActiveInterfaces().isNull())
                {
                    activeInterfaces.append(*interconnection->getActiveInterfaces());
                }

                QMap<QString, int> activeEndpointCounts;

                QList<EndpointOccurrence> activeEndpointSourceOrder;

                QSet<QString> awm019IssueKeys;

                for (const QSharedPointer<AL_IPXACTModels::ActiveInterface>& activeInterface : activeInterfaces)
                {
                    if (activeInterface.isNull())
                    {
                        appendConnectionOrDesignDiagnosticIssue(
                            &result,
                            QStringLiteral("AWM006_MISSING_INTERCONNECTION_ENDPOINT"),
                            connectionId,
                            designVLNV.toString(),
                            QStringLiteral("The interconnection contains a null endpoint."),
                            QStringLiteral("Correct the interconnection endpoint.")
                        );

                        continue;
                    }

                    const QString componentId = activeInterface->getComponentReference().trimmed();
                    const QString busInterfaceName = activeInterface->getBusReference().trimmed();

                    if (componentId.isEmpty())
                    {
                        appendConnectionOrDesignDiagnosticIssue(
                            &result,
                            QStringLiteral("AWM_DESIGN_ENDPOINT_COMPONENT_REF_MISSING"),
                            connectionId,
                            designVLNV.toString(),
                            QStringLiteral("An active endpoint has no component reference."),
                            QStringLiteral("Correct the endpoint component reference."),
                            busInterfaceName);

                        continue;
                    }

                    if (!componentInstanceIds.contains(componentId))
                    {
                        appendConnectionOrDesignDiagnosticIssue(
                            &result,
                            QStringLiteral("AWM_DESIGN_REFERENCED_COMPONENT_INSTANCE_MISSING"),
                            connectionId,
                            designVLNV.toString(),
                            QStringLiteral("An active endpoint references a component instance that does not exist in the Design."),
                            QStringLiteral("Correct the endpoint component reference."),
                            busInterfaceName);

                        continue;
                    }

                    if (busInterfaceName.isEmpty())
                    {
                        appendConnectionOrDesignDiagnosticIssue(
                            &result,
                            QStringLiteral("AWM_DESIGN_ENDPOINT_BUS_REF_MISSING"),
                            connectionId,
                            designVLNV.toString(),
                            QStringLiteral("An active endpoint has no bus interface reference."),
                            QStringLiteral("Correct the endpoint bus interface reference."));

                        appendIssue(&result,
                            QStringLiteral("AWM_DESIGN_ENDPOINT_BUS_REF_MISSING"),
                            QStringLiteral("Error"),
                            QStringLiteral("ComponentBlock"),
                            componentId,
                            QStringLiteral("Related component for an endpoint with a missing bus reference."),
                            QStringLiteral("Review the endpoint bus interface reference."),
                            VLNV(),
                            QString(),
                            connectionId,
                            false,
                            QStringLiteral("Related"),
                            QStringLiteral("RelatedEndpoint"),
                            false);

                        continue;
                    }

                    if (intentionallyAbsentComponentInstanceIds.contains(componentId))
                    {
                        continue;
                    }

                    EndpointOccurrence occurrence;
                    occurrence.componentRef = componentId;
                    occurrence.busRef = busInterfaceName;
                    occurrence.connectionId = connectionId;

                    const QString endpointKey = activeEndpointKey(componentId, busInterfaceName);

                    if (ambiguousComponentInstanceIds.contains(componentId) || !componentModels.contains(componentId))
                    {
                        activeEndpointSourceOrder.append(occurrence);

                        activeEndpointCounts[endpointKey] = activeEndpointCounts.value(endpointKey, 0) + 1;

                        continue;
                    }

                    if (!busInterfaceNames(componentModels.value(componentId)).contains(busInterfaceName))
                    {
                        appendConnectionOrDesignDiagnosticIssue(
                            &result,
                            QStringLiteral("AWM_DESIGN_REFERENCED_BUS_INTERFACE_MISSING"),
                            connectionId,
                            designVLNV.toString(),
                            QStringLiteral("The referenced bus interface does not exist on the component."),
                            QStringLiteral("Correct the bus interface reference."),
                            busInterfaceName);

                        appendIssue(
                            &result,
                            QStringLiteral("AWM_DESIGN_REFERENCED_BUS_INTERFACE_MISSING"),
                            QStringLiteral("Error"),
                            QStringLiteral("ComponentBlock"),
                            componentId,
                            QStringLiteral("Related component for an endpoint that references a missing bus interface."),
                            QStringLiteral("Review the endpoint bus interface reference."),
                            VLNV(),
                            busInterfaceName,
                            connectionId,
                            false,
                            QStringLiteral("Related"),
                            QStringLiteral("RelatedEndpoint"),
                            false);

                        activeEndpointSourceOrder.append(occurrence);
                        activeEndpointCounts[endpointKey] = activeEndpointCounts.value(endpointKey, 0) + 1;
                        
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::BusInterface> endpointBusInterface = busInterfaceByName(componentModels.value(componentId), busInterfaceName);

                    const ResolvedComponentContext componentContext = componentContexts.value(componentId);
                    const VLNV componentVLNV = componentVlnvs.value(componentId);

                    bool dependencySemanticAuthorityAvailable = false;

                    if (!endpointBusInterface.isNull() && componentContext.authorityLibrary != nullptr)
                    {
                        dependencySemanticAuthorityAvailable =
                            appendPreOpenDependencyIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentVLNV,
                                endpointBusInterface,
                                connectionId,
                                endpointKey);
                    }
                    else if (!endpointBusInterface.isNull())
                    {
                        appendDependencyAuthorityUnresolvedIssueForEndpoint(
                            &result,
                            &awm019IssueKeys,
                            componentVLNV,
                            busInterfaceName,
                            connectionId,
                            endpointKey);
                    }

                    if (!endpointBusInterface.isNull() &&
                        (endpointBusInterface->getAllPortMaps().isNull() || endpointBusInterface->getAllPortMaps()->isEmpty()))
                    {
                        appendEmptyPortMapIssueForEndpoint(
                            &result,
                            &awm019IssueKeys,
                            componentVLNV,
                            busInterfaceName,
                            connectionId,
                            endpointKey);
                    }

                    appendMissingPhysicalPortIssuesForEndpoint(
                        &result,
                        &awm019IssueKeys,
                        componentModels.value(componentId),
                        endpointBusInterface,
                        componentVLNV,
                        busInterfaceName,
                        connectionId,
                        endpointKey);

                    if (!endpointBusInterface.isNull() && componentContext.authorityLibrary != nullptr)
                    {
                        appendMissingLogicalPortIssuesForEndpoint(
                            &result,
                            &awm019IssueKeys,
                            componentContext.authorityLibrary,
                            endpointBusInterface,
                            componentVLNV,
                            busInterfaceName,
                            connectionId,
                            endpointKey);

                        if (dependencySemanticAuthorityAvailable && !invalidIsPresentComponentInstanceIds.contains(componentId))
                        {
                            appendPhysicalPartSelectInvalidIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentModels.value(componentId),
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);

                            appendLogicalRangeInvalidIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentModels.value(componentId),
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);

                            appendRequiredLogicalPortUnmappedIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);

                            appendPortTypeIncompatibilityIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentModels.value(componentId),
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);

                            appendWireDirectionIncompatibilityIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentModels.value(componentId),
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);

                            appendTransactionalInitiativeIncompatibilityIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentModels.value(componentId),
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);

                            appendMappedWidthIncompatibilityIssuesForEndpoint(
                                &result,
                                &awm019IssueKeys,
                                componentContext.authorityLibrary,
                                componentModels.value(componentId),
                                endpointBusInterface,
                                componentVLNV,
                                busInterfaceName,
                                connectionId,
                                endpointKey);
                        }
                    }

                    occurrence.graphicsTargetResolvable = true;

                    activeEndpointSourceOrder.append(occurrence);

                    activeEndpointCounts[endpointKey] = activeEndpointCounts.value(endpointKey, 0) + 1;
                }

                appendActiveEndpointDuplicateIssues(
                    &result,
                    activeEndpointCounts,
                    activeEndpointSourceOrder,
                    designVLNV.toString());

                if (!interconnection->getHierInterfaces().isNull())
                {
                    const QSet<QString> topBusInterfaceNames = busInterfaceNames(topComponent);

                    QMap<QString, int> hierEndpointCounts;
                    QList<HierEndpointOccurrence> hierEndpointSourceOrder;

                    for (const QSharedPointer<AL_IPXACTModels::HierInterface>& hierInterface : *interconnection->getHierInterfaces())
                    {
                        if (hierInterface.isNull())
                        {
                            appendConnectionOrDesignDiagnosticIssue(
                                &result,
                                QStringLiteral("AWM006_MISSING_INTERCONNECTION_ENDPOINT"),
                                connectionId,
                                designVLNV.toString(),
                                QStringLiteral("The interconnection contains a null hierarchical endpoint."),
                                QStringLiteral("Correct the hierarchical endpoint."));

                            continue;
                        }

                        const QString busInterfaceName = hierInterface->getBusReference().trimmed();

                        if (busInterfaceName.isEmpty())
                        {
                            appendConnectionOrDesignDiagnosticIssue(
                                &result,
                                QStringLiteral("AWM_DESIGN_ENDPOINT_BUS_REF_MISSING"),
                                connectionId,
                                designVLNV.toString(),
                                QStringLiteral("A hierarchical endpoint has no bus interface reference."),
                                QStringLiteral("Correct the hierarchical endpoint bus interface reference."));

                            continue;
                        }

                        HierEndpointOccurrence occurrence;
                        occurrence.busRef = busInterfaceName;
                        occurrence.connectionId = connectionId;
                        occurrence.graphicsTargetResolvable = topBusInterfaceNames.contains(busInterfaceName);

                        hierEndpointSourceOrder.append(occurrence);

                        hierEndpointCounts[busInterfaceName] = hierEndpointCounts.value(busInterfaceName, 0) + 1;
                    }

                    appendHierEndpointDuplicateIssues(
                        &result,
                        hierEndpointCounts,
                        hierEndpointSourceOrder,
                        designVLNV.toString());
                }
            }
        }

        int designFallbackCount = 0;
        int connectionDiagnosticCount = 0;
        int componentBlockTargetCount = 0;
        int busInterfaceTargetCount = 0;

        for (const SchematicDesignAbnormalIssue& issue : result.issues)
        {
            if (issue.targetKind == QStringLiteral("Design"))
            {
                ++designFallbackCount;
            }
            else if (issue.targetKind == QStringLiteral("Connection"))
            {
                ++connectionDiagnosticCount;
            }
            else if (issue.targetKind == QStringLiteral("ComponentBlock"))
            {
                ++componentBlockTargetCount;
            }
            else if (issue.targetKind == QStringLiteral("BusInterface"))
            {
                ++busInterfaceTargetCount;
            }
        }

        //qInfo("AWM006_E5_TARGET_REFINEMENT_SUMMARY "
        //    "issueCount=%d "
        //    "refinedCount=%d "
        //    "designFallbackCount=%d "
        //    "connectionDiagnosticCount=%d "
        //    "componentBlockTargetCount=%d "
        //    "busInterfaceTargetCount=%d "
        //    "unsafeGuessBlockedCount=%d",
        //    result.issueCount,
        //    e5RefinedCount,
        //    designFallbackCount,
        //    connectionDiagnosticCount,
        //    componentBlockTargetCount,
        //    busInterfaceTargetCount,
        //    e5UnsafeGuessBlockedCount);

        //qInfo("AWM006_E5_BOUNDARY_GUARD "
        //    "diagnosticEnrichmentTouched=true "
        //    "colorMarkingTouched=false "
        //    "abnormalInteractionGuardTouched=false "
        //    "actualNavigationTouched=false "
        //    "actualWindowOpen=false "
        //    "tabCreationFromScene=false "
        //    "tabCreationFromWidget=false "
        //    "sourceXmlMutation=false "
        //    "writebackTouched=false "
        //    "routeGeometryTouched=false "
        //    "undoRedoTouched=false "
        //    "saveAsTouched=false "
        //    "autosaveTouched=false "
        //    "autoConnectorTouched=false "
        //    "awm003Reopened=false "
        //    "awm004Reopened=false "
        //    "awm005Reopened=false "
        //    "selectionMutation=false");

        return result;
    }
}
