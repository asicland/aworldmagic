#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicIpxactControlledWritebackExecutor.h>

#include <algorithm>



namespace AL_UI
{
    namespace
    {
        const char* boolText(bool value)
        {
            return value ? "true" : "false";
        }

        bool isAwmWritebackArtifactPath(const QString& path)
        {
            const QString trimmedPath = path.trimmed();

            return trimmedPath.contains(QStringLiteral(".awm-backup.xml")) ||
                   trimmedPath.contains(QStringLiteral(".awm-save-tmp.xml"));
        }

        bool isAwmSchematicElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("awm:schematic") ||
                   (element.localName() == QStringLiteral("schematic") &&
                    element.prefix() == QStringLiteral("awm"));
        }

        bool isVendorExtensionsElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("ipxact:vendorExtensions") ||
                   element.localName() == QStringLiteral("vendorExtensions");
        }

        QDomElement firstVendorExtensionsElement(const QDomElement& root)
        {
            QDomNode child = root.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (isVendorExtensionsElement(element))
                    {
                        return element;
                    }
                }

                child = child.nextSibling();
            }

            return QDomElement();
        }

        QList<QDomElement> directAwmSchematicChildren(const QDomElement& vendorExtensions)
        {
            QList<QDomElement> result;

            QDomNode child = vendorExtensions.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (isAwmSchematicElement(element))
                    {
                        result.append(element);
                    }
                }

                child = child.nextSibling();
            }

            return result;
        }

        bool isComponentInstancesElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("ipxact:componentInstances") ||
                   element.localName() == QStringLiteral("componentInstances");
        }

        bool isComponentInstanceElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("ipxact:componentInstance") ||
                   element.localName() == QStringLiteral("componentInstance");
        }

        QString namespaceSafeElementName(const QDomElement& element)
        {
            QString name = element.localName().trimmed();

            if (!name.isEmpty())
            {
                return name;
            }

            name = element.tagName().trimmed();

            const int separator = name.indexOf(QLatin1Char(':'));

            return separator >= 0 ? name.mid(separator + 1) : name;
        }

        bool elementNameMatches(const QDomElement& element, const QString& localName)
        {
            return namespaceSafeElementName(element) == localName;
        }

        QDomElement firstDirectChildByLocalName(const QDomElement& parent, const QString& localName)
        {
            QDomNode child = parent.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (elementNameMatches(element, localName))
                    {
                        return element;
                    }
                }

                child = child.nextSibling();
            }

            return QDomElement();
        }

        QString directChildText(const QDomElement& parent, const QString& localName)
        {
            const QDomElement child = firstDirectChildByLocalName(parent, localName);

            return child.isNull() ? QString() : child.text().trimmed();
        }

        bool isAwmConnectionElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("awm:connection") ||
                   element.localName() == QStringLiteral("connection");
        }

        bool isAwmConnectionsElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("awm:connections") ||
                   element.localName() == QStringLiteral("connections");
        }

        bool isIpxactInterconnectionElement(const QDomElement& element)
        {
            return elementNameMatches(element, QStringLiteral("interconnection"));
        }

        void appendAllDescendantElements(const QDomNode& node, QList<QDomElement>* elements)
        {
            if (elements == nullptr)
            {
                return;
            }

            QDomNode child = node.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    elements->append(element);

                    appendAllDescendantElements(element, elements);
                }

                child = child.nextSibling();
            }
        }

        QList<QDomElement> allElementsInDocument(const QDomDocument& document)
        {
            QList<QDomElement> elements;

            const QDomElement root = document.documentElement();

            if (!root.isNull())
            {
                elements.append(root);

                appendAllDescendantElements(root, &elements);
            }

            return elements;
        }

        QStringList awmConnectionIdsInDocument(const QDomDocument& document)
        {
            QStringList ids;

            const QList<QDomElement> elements = allElementsInDocument(document);

            for (const QDomElement& element : elements)
            {
                if (element.isNull() || !isAwmConnectionElement(element))
                {
                    continue;
                }

                const QDomElement parent = element.parentNode().toElement();

                if (parent.isNull() || !isAwmConnectionsElement(parent))
                {
                    continue;
                }

                const QString connectionId = element.attribute(QStringLiteral("connectionId")).trimmed();

                if (!connectionId.isEmpty())
                {
                    ids.append(connectionId);
                }
            }

            ids.removeDuplicates();
            ids.sort();

            return ids;
        }

        QStringList ipxactInterconnectionIdsInDocument(const QDomDocument& document)
        {
            QStringList ids;

            const QList<QDomElement> elements = allElementsInDocument(document);

            for (const QDomElement& element : elements)
            {
                if (element.isNull() || !isIpxactInterconnectionElement(element))
                {
                    continue;
                }

                QString interconnectionId = directChildText(element, QStringLiteral("name"));

                if (interconnectionId.isEmpty())
                {
                    interconnectionId = element.attribute(QStringLiteral("connectionId")).trimmed();
                }

                if (interconnectionId.isEmpty())
                {
                    interconnectionId = element.attribute(QStringLiteral("id")).trimmed();
                }

                if (interconnectionId.isEmpty())
                {
                    interconnectionId = element.attribute(QStringLiteral("name")).trimmed();
                }

                if (!interconnectionId.isEmpty())
                {
                    ids.append(interconnectionId);
                }
            }

            ids.removeDuplicates();
            ids.sort();

            return ids;
        }

        QString endpointComparisonKey(const QString& ownerBlockType, const QString& ownerBlockId, const QString& endpointId)
        {
            const QString normalizedOwnerBlockType = ownerBlockType.trimmed();
            const QString normalizedOwnerBlockId = ownerBlockId.trimmed();
            const QString normalizedEndpointId = endpointId.trimmed();

            if (normalizedOwnerBlockType.isEmpty() || normalizedOwnerBlockId.isEmpty() || normalizedEndpointId.isEmpty())
            {
                return QString();
            }

            return normalizedOwnerBlockType + QStringLiteral(":") +
                   normalizedOwnerBlockId + QStringLiteral(":") +
                   normalizedEndpointId;
        }

        QString canonicalEndpointPairKey(const QString& first, const QString& second)
        {
            if (first.trimmed().isEmpty() || second.trimmed().isEmpty())
            {
                return QString();
            }

            return QString::compare(first, second) <= 0
                ? first + QStringLiteral("||") + second
                : second + QStringLiteral("||") + first;
        }

        void appendUniqueString(QStringList* values, const QString& value)
        {
            if (values == nullptr)
            {
                return;
            }

            const QString normalizedValue = value.trimmed();

            if (!normalizedValue.isEmpty() && !values->contains(normalizedValue))
            {
                values->append(normalizedValue);
            }
        }

        QStringList ipxactInterconnectionIdentifiers(const QDomElement& interconnection)
        {
            QStringList ids;
            appendUniqueString(&ids, directChildText(interconnection, QStringLiteral("name")));
            appendUniqueString(&ids, interconnection.attribute(QStringLiteral("connectionId")));
            appendUniqueString(&ids, interconnection.attribute(QStringLiteral("id")));
            appendUniqueString(&ids, interconnection.attribute(QStringLiteral("name")));

            return ids;
        }

        QString ipxactInterconnectionIdOrName(const QDomElement& interconnection)
        {
            const QStringList ids = ipxactInterconnectionIdentifiers(interconnection);

            return ids.isEmpty() ? QString() : ids.first();
        }

        bool isKactusRouteElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("kactus2:route") ||
                element.localName() == QStringLiteral("route");
        }

        QString kactusRouteConnRef(const QDomElement& route)
        {
            QString connRef = route.attribute(QStringLiteral("kactus2:connRef")).trimmed();

            if (connRef.isEmpty())
            {
                connRef = route.attribute(QStringLiteral("connRef")).trimmed();
            }

            return connRef;
        }

        int removeKactusRoutesForConnRefs(QDomDocument* document, const QStringList& connRefs)
        {
            if (document == nullptr || connRefs.isEmpty())
            {
                return 0;
            }

            QSet<QString> normalizedConnRefs;

            for (const QString& connRef : connRefs)
            {
                const QString normalizedConnRef = connRef.trimmed();

                if (!normalizedConnRef.isEmpty())
                {
                    normalizedConnRefs.insert(normalizedConnRef);
                }
            }

            if (normalizedConnRefs.isEmpty())
            {
                return 0;
            }

            int removedCount = 0;

            const QList<QDomElement> elements = allElementsInDocument(*document);

            for (const QDomElement& element : elements)
            {
                if (element.isNull() || !isKactusRouteElement(element) || !normalizedConnRefs.contains(kactusRouteConnRef(element)))
                {
                    continue;
                }

                QDomNode parent = element.parentNode();

                if (!parent.isNull())
                {
                    parent.removeChild(element);

                    ++removedCount;
                }
            }
            return removedCount;
        }

        QList<RouteConnRefEndpointIdentity> routeConnRefEndpointCatalog(const QDomDocument& document)
        {
            QList<RouteConnRefEndpointIdentity> endpoints;

            QSet<QString> seenEndpointKeys;

            const QList<QDomElement> elements = allElementsInDocument(document);

            for (const QDomElement& element : elements)
            {
                if (element.isNull() || !isIpxactInterconnectionElement(element))
                {
                    continue;
                }

                QDomNode child = element.firstChild();

                while (!child.isNull())
                {
                    if (child.isElement())
                    {
                        const QDomElement endpointElement = child.toElement();

                        RouteConnRefEndpointIdentity endpoint;

                        if (endpointElement.tagName() == QStringLiteral("ipxact:activeInterface") ||
                            endpointElement.localName() == QStringLiteral("activeInterface"))
                        {
                            endpoint.ownerKind = RouteConnRefEndpointIdentity::ComponentOwner;
                            endpoint.componentInstanceId = endpointElement.attribute(QStringLiteral("componentRef")).trimmed();
                            endpoint.endpointId = endpointElement.attribute(QStringLiteral("busRef")).trimmed();
                        }
                        else if (endpointElement.tagName() == QStringLiteral("ipxact:hierInterface") ||
                            endpointElement.localName() == QStringLiteral("hierInterface"))
                        {
                            endpoint.ownerKind = RouteConnRefEndpointIdentity::Ownerless;
                            endpoint.endpointId = endpointElement.attribute(QStringLiteral("busRef")).trimmed();

                            if (endpoint.endpointId.isEmpty())
                            {
                                endpoint.endpointId = endpointElement.attribute(QStringLiteral("interfaceRef")).trimmed();
                            }
                        }

                        const QString endpointKey =
                            QStringLiteral("%1:%2:%3")
                            .arg(
                                endpoint.ownerKind == RouteConnRefEndpointIdentity::ComponentOwner
                                ? QStringLiteral("component")
                                : QStringLiteral("ownerless"),
                                endpoint.componentInstanceId,
                                endpoint.endpointId);

                        if (!endpoint.endpointId.trimmed().isEmpty() && !seenEndpointKeys.contains(endpointKey))
                        {
                            endpoints.append(endpoint);

                            seenEndpointKeys.insert(endpointKey);
                        }
                    }

                    child = child.nextSibling();
                }
            }

            return endpoints;
        }

        int removeKactusRoutesForComponentInstanceIds(
            QDomDocument* document,
            const QStringList& componentInstanceIds,
            const RouteConnRefIdentityResolver::Lookup& routeLookup,
            int* exactRouteOwnerMatchCount,
            int* unparseableRoutePreservedCount,
            int* unrelatedRoutePreservedCount)
        {
            if (document == nullptr || componentInstanceIds.isEmpty())
            {
                return 0;
            }

            QStringList normalizedComponentIds;

            for (const QString& componentInstanceId : componentInstanceIds)
            {
                const QString normalizedComponentId = componentInstanceId.trimmed();

                if (!normalizedComponentId.isEmpty() && !normalizedComponentIds.contains(normalizedComponentId))
                {
                    normalizedComponentIds.append(normalizedComponentId);
                }
            }

            if (normalizedComponentIds.isEmpty())
            {
                return 0;
            }

            if (exactRouteOwnerMatchCount != nullptr)
            {
                *exactRouteOwnerMatchCount = 0;
            }

            if (unparseableRoutePreservedCount != nullptr)
            {
                *unparseableRoutePreservedCount = 0;
            }

            if (unrelatedRoutePreservedCount != nullptr)
            {
                *unrelatedRoutePreservedCount = 0;
            }

            int removedCount = 0;
            int parseFailureLogCount = 0;
            int unrelatedLogCount = 0;
            int exactMatchLogCount = 0;

            const QList<QDomElement> elements = allElementsInDocument(*document);

            for (const QDomElement& element : elements)
            {
                if (element.isNull() || !isKactusRouteElement(element))
                {
                    continue;
                }

                const QString connRef = kactusRouteConnRef(element);

                const RouteConnRefResolution resolution = RouteConnRefIdentityResolver::resolve(connRef, routeLookup);

                if (!resolution.valid || resolution.candidates.size() != 1)
                {
                    if (unparseableRoutePreservedCount != nullptr)
                    {
                        ++(*unparseableRoutePreservedCount);
                    }

                    if (parseFailureLogCount < 5)
                    {
                        //qInfo("AWM014_COMPONENT_CUT_ROUTE_PARSE_FAILED_PRESERVED "
                        //    "connRef=%s "
                        //    "failureReason=%s "
                        //    "ambiguous=%s",
                        //    qPrintable(connRef.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : connRef),
                        //    qPrintable(resolution.failureReason.isEmpty()
                        //        ? QStringLiteral("unknown")
                        //        : resolution.failureReason),
                        //    boolText(resolution.ambiguous));

                        ++parseFailureLogCount;
                    }

                    continue;
                }

                const RouteConnRefEndpointPair pair = resolution.candidates.first();

                QString matchedComponentId;

                for (const QString& componentInstanceId : normalizedComponentIds)
                {
                    if (RouteConnRefIdentityResolver::pairReferencesComponent(pair, componentInstanceId))
                    {
                        matchedComponentId = componentInstanceId;

                        break;
                    }
                }

                if (matchedComponentId.isEmpty())
                {
                    if (unrelatedRoutePreservedCount != nullptr)
                    {
                        ++(*unrelatedRoutePreservedCount);
                    }

                    if (unrelatedLogCount < 5)
                    {
                        //qInfo("AWM014_COMPONENT_CUT_UNRELATED_ROUTE_PRESERVED "
                        //    "connRef=%s "
                        //    "deletedComponentInstanceIds=%s",
                        //    qPrintable(connRef.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : connRef),
                        //    qPrintable(normalizedComponentIds.join(QLatin1Char(','))));

                        ++unrelatedLogCount;
                    }

                    continue;
                }

                QDomNode parent = element.parentNode();

                if (!parent.isNull())
                {
                    parent.removeChild(element);

                    ++removedCount;

                    if (exactRouteOwnerMatchCount != nullptr)
                    {
                        ++(*exactRouteOwnerMatchCount);
                    }

                    if (exactMatchLogCount < 5)
                    {
                        //qInfo("AWM014_COMPONENT_CUT_ROUTE_EXACT_OWNER_MATCH "
                        //    "connRef=%s "
                        //    "matchedComponentInstanceId=%s",
                        //    qPrintable(connRef.isEmpty()
                        //        ? QStringLiteral("NONE")
                        //        : connRef),
                        //    qPrintable(matchedComponentId));

                        ++exactMatchLogCount;
                    }
                }
            }

            return removedCount;
        }

        QStringList topIoOwnerCandidatesForDeleteIntent(const SchematicIpxactInterconnectionDeleteWriteback& deleteIntent)
        {
            QStringList candidates;

            if (deleteIntent.sourceOwnerBlockType == QStringLiteral("topIo"))
            {
                appendUniqueString(&candidates, deleteIntent.sourceComponentInstanceId);
            }

            if (deleteIntent.targetOwnerBlockType == QStringLiteral("topIo"))
            {
                appendUniqueString(&candidates, deleteIntent.targetComponentInstanceId);
            }

            appendUniqueString(&candidates, QStringLiteral("dl1-top-io"));
            appendUniqueString(&candidates, QStringLiteral("top-io"));

            return candidates;
        }

        QStringList interconnectionEndpointPairKeys(const QDomElement& interconnection, const QStringList& topIoOwnerCandidates)
        {
            QStringList activeEndpointKeys;
            QStringList hierEndpointKeys;

            QDomNode child = interconnection.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (element.tagName() == QStringLiteral("ipxact:activeInterface") || element.localName() == QStringLiteral("activeInterface"))
                    {
                        const QString endpointKey =
                            endpointComparisonKey(
                                QStringLiteral("component"),
                                element.attribute(QStringLiteral("componentRef")).trimmed(),
                                element.attribute(QStringLiteral("busRef")).trimmed());

                        if (!endpointKey.isEmpty())
                        {
                            activeEndpointKeys.append(endpointKey);
                        }
                    }
                    else if (element.tagName() == QStringLiteral("ipxact:hierInterface") || element.localName() == QStringLiteral("hierInterface"))
                    {
                        QString busRef = element.attribute(QStringLiteral("busRef")).trimmed();

                        if (busRef.isEmpty())
                        {
                            busRef = element.attribute(QStringLiteral("interfaceRef")).trimmed();
                        }

                        for (const QString& topIoOwnerId : topIoOwnerCandidates)
                        {
                            const QString endpointKey = endpointComparisonKey(QStringLiteral("topIo"), topIoOwnerId, busRef);

                            if (!endpointKey.isEmpty())
                            {
                                hierEndpointKeys.append(endpointKey);
                            }
                        }
                    }
                }

                child = child.nextSibling();
            }

            QSet<QString> pairKeys;

            if (activeEndpointKeys.size() == 2 && hierEndpointKeys.isEmpty())
            {
                const QString pairKey = canonicalEndpointPairKey(activeEndpointKeys.at(0), activeEndpointKeys.at(1));

                if (!pairKey.isEmpty())
                {
                    pairKeys.insert(pairKey);
                }
            }
            else if (activeEndpointKeys.size() == 1 && !hierEndpointKeys.isEmpty())
            {
                for (const QString& hierEndpointKey : hierEndpointKeys)
                {
                    const QString pairKey = canonicalEndpointPairKey(activeEndpointKeys.at(0), hierEndpointKey);

                    if (!pairKey.isEmpty())
                    {
                        pairKeys.insert(pairKey);
                    }
                }
            }

            QStringList result = pairKeys.values();
            result.removeDuplicates();
            result.sort();

            return result;
        }

        QString activeActiveInterconnectionEndpointPairKey(const QDomElement& interconnection, bool* invalidEndpoint, bool* activeHier)
        {
            if (invalidEndpoint != nullptr)
            {
                *invalidEndpoint = false;
            }

            if (activeHier != nullptr)
            {
                *activeHier = false;
            }

            QStringList activeEndpointKeys;

            int activeInterfaceCount = 0;
            int hierInterfaceCount = 0;

            QDomNode child = interconnection.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (element.tagName() == QStringLiteral("ipxact:activeInterface") ||
                        element.localName() == QStringLiteral("activeInterface"))
                    {
                        ++activeInterfaceCount;

                        const QString endpointKey =
                            endpointComparisonKey(
                                QStringLiteral("component"),
                                element.attribute(QStringLiteral("componentRef")).trimmed(),
                                element.attribute(QStringLiteral("busRef")).trimmed());

                        if (endpointKey.isEmpty())
                        {
                            if (invalidEndpoint != nullptr)
                            {
                                *invalidEndpoint = true;
                            }
                        }
                        else
                        {
                            activeEndpointKeys.append(endpointKey);
                        }
                    }
                    else if (element.tagName() == QStringLiteral("ipxact:hierInterface") || element.localName() == QStringLiteral("hierInterface"))
                    {
                        ++hierInterfaceCount;
                    }
                }

                child = child.nextSibling();
            }

            if (activeHier != nullptr)
            {
                *activeHier = hierInterfaceCount > 0;
            }

            if (activeInterfaceCount != 2 || activeEndpointKeys.size() != 2 || hierInterfaceCount != 0)
            {
                return QString();
            }

            return canonicalEndpointPairKey(activeEndpointKeys.at(0), activeEndpointKeys.at(1));
        }

        QString activeHierInterconnectionEndpointPairKey(
            const QDomElement& interconnection,
            bool* invalidEndpoint,
            bool* invalidShape,
            bool* activeActiveExcluded,
            bool* hierHierExcluded)
        {
            if (invalidEndpoint != nullptr)
            {
                *invalidEndpoint = false;
            }

            if (invalidShape != nullptr)
            {
                *invalidShape = false;
            }

            if (activeActiveExcluded != nullptr)
            {
                *activeActiveExcluded = false;
            }

            if (hierHierExcluded != nullptr)
            {
                *hierHierExcluded = false;
            }

            QString activeComponentRef;
            QString activeBusRef;
            QString hierBusRef;

            int activeInterfaceCount = 0;
            int hierInterfaceCount = 0;

            QDomNode child = interconnection.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (element.tagName() == QStringLiteral("ipxact:activeInterface") ||
                        element.localName() == QStringLiteral("activeInterface"))
                    {
                        ++activeInterfaceCount;

                        activeComponentRef = element.attribute(QStringLiteral("componentRef")).trimmed();
                        activeBusRef = element.attribute(QStringLiteral("busRef")).trimmed();

                        if (activeComponentRef.isEmpty() || activeBusRef.isEmpty())
                        {
                            if (invalidEndpoint != nullptr)
                            {
                                *invalidEndpoint = true;
                            }
                        }
                    }
                    else if (element.tagName() == QStringLiteral("ipxact:hierInterface") ||
                             element.localName() == QStringLiteral("hierInterface"))
                    {
                        ++hierInterfaceCount;

                        hierBusRef = element.attribute(QStringLiteral("busRef")).trimmed();

                        if (hierBusRef.isEmpty() && invalidEndpoint != nullptr)
                        {
                            *invalidEndpoint = true;
                        }
                    }
                }

                child = child.nextSibling();
            }

            if (activeActiveExcluded != nullptr)
            {
                *activeActiveExcluded = activeInterfaceCount == 2 && hierInterfaceCount == 0;
            }

            if (hierHierExcluded != nullptr)
            {
                *hierHierExcluded = activeInterfaceCount == 0 && hierInterfaceCount >= 2;
            }

            if (activeInterfaceCount != 1 || hierInterfaceCount != 1)
            {
                if (invalidShape != nullptr)
                {
                    *invalidShape = true;
                }

                return QString();
            }

            if (activeComponentRef.isEmpty() || activeBusRef.isEmpty() || hierBusRef.isEmpty())
            {
                return QString();
            }

            return QStringLiteral("active:component:%1:%2||hier:%3").arg(activeComponentRef, activeBusRef, hierBusRef);
        }

        bool applyExactIpxactInterconnectionDeletes(
            QDomDocument* document,
            const SchematicAwmWritebackCandidate& candidate,
            QString* failureReason,
            QStringList* deletedInterconnectionIds,
            QStringList* candidateIdentifiers,
            QStringList* candidateEndpointPairKeys)
        {
            if (document == nullptr ||
                failureReason == nullptr ||
                deletedInterconnectionIds == nullptr ||
                candidateIdentifiers == nullptr ||
                candidateEndpointPairKeys == nullptr)
            {
                return false;
            }

            for (const SchematicIpxactInterconnectionDeleteWriteback& deleteIntent : candidate.ipxactInterconnectionDeletes)
            {
                const QString connectionId = deleteIntent.connectionId.trimmed();

                const QString matchedInterconnectionIdOrName =
                    deleteIntent.matchedInterconnectionIdOrName.trimmed().isEmpty()
                    ? deleteIntent.interconnectionName.trimmed()
                    : deleteIntent.matchedInterconnectionIdOrName.trimmed();

                const bool matchedIntent =
                    deleteIntent.classification == QStringLiteral("IPXACT_AWM_MATCHED") &&
                    deleteIntent.awmConnectionRemovalRequired &&
                    deleteIntent.ipxactInterconnectionRemovalRequired &&
                    deleteIntent.exactMatchCount == 1;

                const bool ipxactOnlyActiveActiveIntent =
                    deleteIntent.classification == QStringLiteral("IPXACT_ONLY_ACTIVE_ACTIVE") &&
                    !deleteIntent.awmConnectionRemovalRequired &&
                    deleteIntent.ipxactInterconnectionRemovalRequired &&
                    deleteIntent.exactMatchCount == 1 &&
                    deleteIntent.sourceOwnerBlockType == QStringLiteral("component") &&
                    deleteIntent.targetOwnerBlockType == QStringLiteral("component");

                const bool sourceComponent = deleteIntent.sourceOwnerBlockType == QStringLiteral("component");
                const bool targetComponent = deleteIntent.targetOwnerBlockType == QStringLiteral("component");

                const bool sourceTopIo = deleteIntent.sourceOwnerBlockType == QStringLiteral("topIo");
                const bool targetTopIo = deleteIntent.targetOwnerBlockType == QStringLiteral("topIo");

                const bool ipxactOnlyActiveHierIntent =
                    deleteIntent.classification == QStringLiteral("IPXACT_ONLY_ACTIVE_HIER") &&
                    !deleteIntent.awmConnectionRemovalRequired &&
                    deleteIntent.ipxactInterconnectionRemovalRequired &&
                    deleteIntent.exactMatchCount == 1 &&
                    ((sourceComponent && targetTopIo) ||
                     (targetComponent && sourceTopIo));

                if (connectionId.isEmpty() ||
                    (!matchedIntent &&
                     !ipxactOnlyActiveActiveIntent &&
                     !ipxactOnlyActiveHierIntent))
                {
                    *failureReason = QStringLiteral("matched_ipxact_delete_intent_incomplete");

                    return false;
                }

                QDomElement matched;

                const QList<QDomElement> interconnectionElements = allElementsInDocument(*document);

                const QStringList topIoOwnerCandidates = topIoOwnerCandidatesForDeleteIntent(deleteIntent);

                if (ipxactOnlyActiveActiveIntent)
                {
                    const QString expectedPairKey = deleteIntent.expectedEndpointPairKey.trimmed();

                    if (expectedPairKey.isEmpty())
                    {
                        //qInfo("AWM003C2_ACTIVE_ACTIVE_WRITEBACK_BLOCKED_INVALID_ENDPOINT "
                        //      "connectionId=%s "
                        //      "endpointPairKey=NONE "
                        //      "reason=expected_pair_missing "
                        //      "interconnectionRemoved=false",
                        //      qPrintable(connectionId));

                        *failureReason = QStringLiteral("ipxact_only_active_active_endpoint_pair_missing");

                        return false;
                    }

                    auto busRefFromInterfacePath = [](const QString& interfacePath, const QString& fallbackEndpointId) -> QString
                    {
                        const QString trimmedPath = interfacePath.trimmed();

                        if (trimmedPath.contains(QLatin1Char('/')))
                        {
                            const QString tail = trimmedPath.section(QLatin1Char('/'), -1).trimmed();

                            if (!tail.isEmpty())
                            {
                                return tail;
                            }
                        }

                        return fallbackEndpointId.trimmed();
                    };

                    for (const QDomElement& element : interconnectionElements)
                    {
                        if (element.isNull() || !isAwmConnectionElement(element))
                        {
                            continue;
                        }

                        const QDomElement parent = element.parentNode().toElement();

                        if (parent.isNull() ||
                            !isAwmConnectionsElement(parent) ||
                            element.attribute(QStringLiteral("sourceOwnerBlockType")).trimmed() !=  QStringLiteral("component") ||
                            element.attribute(QStringLiteral("targetOwnerBlockType")).trimmed() != QStringLiteral("component"))
                        {
                            continue;
                        }

                        const QString sourceBus = busRefFromInterfacePath(
                            element.attribute(QStringLiteral("sourceEndpointInterfacePath")),
                            element.attribute(QStringLiteral("sourceEndpointId")));

                        const QString targetBus = busRefFromInterfacePath(
                            element.attribute(QStringLiteral("targetEndpointInterfacePath")),
                            element.attribute(QStringLiteral("targetEndpointId")));

                        const QString awmPairKey = canonicalEndpointPairKey(
                            endpointComparisonKey(
                                QStringLiteral("component"),
                                element.attribute(QStringLiteral("sourceComponentInstanceId")),
                                sourceBus),
                            endpointComparisonKey(
                                QStringLiteral("component"),
                                element.attribute(QStringLiteral("targetComponentInstanceId")),
                                targetBus));

                        if (!awmPairKey.isEmpty() && awmPairKey == expectedPairKey)
                        {
                            //qInfo("AWM003C2_ACTIVE_ACTIVE_WRITEBACK_BLOCKED_INVALID_ENDPOINT "
                            //      "connectionId=%s "
                            //      "endpointPairKey=%s "
                            //      "reason=awm_connection_row_for_pair_exists "
                            //      "interconnectionRemoved=false",
                            //      qPrintable(connectionId),
                            //      qPrintable(expectedPairKey));

                            *failureReason = QStringLiteral("ipxact_only_active_active_awm_pair_exists");

                            return false;
                        }
                    }

                    QList<QDomElement> exactPairMatches;

                    bool invalidEndpointObserved = false;

                    for (const QDomElement& element : interconnectionElements)
                    {
                        if (element.isNull() || !isIpxactInterconnectionElement(element))
                        {
                            continue;
                        }

                        const QStringList identifiers = ipxactInterconnectionIdentifiers(element);

                        for (const QString& identifier : identifiers)
                        {
                            appendUniqueString(candidateIdentifiers, identifier);
                        }

                        bool invalidEndpoint = false;
                        bool activeHier = false;

                        const QString candidatePairKey = activeActiveInterconnectionEndpointPairKey(element, &invalidEndpoint, &activeHier);

                        Q_UNUSED(activeHier);

                        invalidEndpointObserved = invalidEndpointObserved || invalidEndpoint;

                        if (!candidatePairKey.isEmpty())
                        {
                            appendUniqueString(candidateEndpointPairKeys, candidatePairKey);
                        }

                        if (candidatePairKey == expectedPairKey)
                        {
                            exactPairMatches.append(element);
                        }
                    }

                    if (exactPairMatches.isEmpty())
                    {
                        //qInfo("AWM003C2_ACTIVE_ACTIVE_WRITEBACK_BLOCKED_ZERO_MATCH "
                        //      "connectionId=%s "
                        //      "endpointPairKey=%s "
                        //      "matchCount=0 "
                        //      "invalidEndpointObserved=%s "
                        //      "interconnectionRemoved=false",
                        //      qPrintable(connectionId),
                        //      qPrintable(expectedPairKey),
                        //      boolText(invalidEndpointObserved));

                        *failureReason = QStringLiteral("ipxact_only_active_active_exact_pair_not_found");

                        return false;
                    }

                    if (exactPairMatches.size() > 1)
                    {
                        //qInfo("AWM003C2_ACTIVE_ACTIVE_WRITEBACK_BLOCKED_AMBIGUOUS "
                        //      "connectionId=%s "
                        //      "endpointPairKey=%s "
                        //      "matchCount=%d "
                        //      "interconnectionRemoved=false",
                        //      qPrintable(connectionId),
                        //      qPrintable(expectedPairKey),
                        //      exactPairMatches.size());

                        *failureReason = QStringLiteral("ipxact_only_active_active_exact_pair_ambiguous");

                        return false;
                    }

                    matched = exactPairMatches.first();
                }
                else if (ipxactOnlyActiveHierIntent)
                {
                    const QString expectedPairKey = deleteIntent.expectedEndpointPairKey.trimmed();

                    if (expectedPairKey.isEmpty())
                    {
                        //qInfo("AWM003C3_ACTIVE_HIER_WRITEBACK_BLOCKED_INVALID_ENDPOINT "
                        //      "connectionId=%s "
                        //      "endpointPairKey=NONE "
                        //      "reason=expected_pair_missing "
                        //      "interconnectionRemoved=false",
                        //      qPrintable(connectionId));

                        *failureReason = QStringLiteral("ipxact_only_active_hier_endpoint_pair_missing");

                        return false;
                    }

                    auto busRefForDeleteEndpoint = [](const QString& endpointId, const QString& interfacePath) -> QString
                    {
                        const QString normalizedEndpointId = endpointId.trimmed();

                        if (!normalizedEndpointId.isEmpty())
                        {
                            return normalizedEndpointId;
                        }

                        const QString normalizedPath = interfacePath.trimmed();

                        return normalizedPath.contains(QLatin1Char('/'))
                            ? normalizedPath.section(QLatin1Char('/'), -1).trimmed()
                            : QString();
                    };

                    auto activeHierPairKey =
                        [](const QString& componentRef, const QString& activeBusRef, const QString& hierBusRef) -> QString
                        {
                            const QString component = componentRef.trimmed();
                            const QString activeBus = activeBusRef.trimmed();
                            const QString hierBus = hierBusRef.trimmed();

                            if (component.isEmpty() ||
                                activeBus.isEmpty() ||
                                hierBus.isEmpty())
                            {
                                return QString();
                            }

                            return QStringLiteral("active:component:%1:%2||hier:%3").arg(component, activeBus, hierBus);
                        };

                    for (const QDomElement& element : interconnectionElements)
                    {
                        if (element.isNull() || !isAwmConnectionElement(element))
                        {
                            continue;
                        }

                        const QDomElement parent = element.parentNode().toElement();

                        if (parent.isNull() || !isAwmConnectionsElement(parent))
                        {
                            continue;
                        }
                        const QString sourceOwnerType = element.attribute(QStringLiteral("sourceOwnerBlockType")).trimmed();
                        const QString targetOwnerType = element.attribute(QStringLiteral("targetOwnerBlockType")).trimmed();

                        const bool awmSourceComponent = sourceOwnerType == QStringLiteral("component");
                        const bool awmTargetComponent = targetOwnerType == QStringLiteral("component");

                        const bool awmSourceTopIo = sourceOwnerType == QStringLiteral("topIo");
                        const bool awmTargetTopIo = targetOwnerType == QStringLiteral("topIo");
                        
                        if (!((awmSourceComponent && awmTargetTopIo) || (awmTargetComponent && awmSourceTopIo)))
                        {
                            continue;
                        }

                        const QString componentRef =
                            awmSourceComponent
                            ? element.attribute(QStringLiteral("sourceComponentInstanceId")).trimmed()
                            : element.attribute(QStringLiteral("targetComponentInstanceId")).trimmed();
                        
                        const QString activeBusRef = awmSourceComponent
                            ? busRefForDeleteEndpoint(
                                  element.attribute(QStringLiteral("sourceEndpointId")),
                                  element.attribute(QStringLiteral("sourceEndpointInterfacePath")))
                            : busRefForDeleteEndpoint(
                                  element.attribute(QStringLiteral("targetEndpointId")),
                                  element.attribute(QStringLiteral("targetEndpointInterfacePath")));

                        const QString hierBusRef = awmSourceTopIo
                            ? busRefForDeleteEndpoint(
                                  element.attribute(QStringLiteral("sourceEndpointId")),
                                  element.attribute(QStringLiteral("sourceEndpointInterfacePath")))
                            : busRefForDeleteEndpoint(
                                  element.attribute(QStringLiteral("targetEndpointId")),
                                  element.attribute(QStringLiteral("targetEndpointInterfacePath")));

                        const QString awmPairKey = activeHierPairKey(componentRef, activeBusRef, hierBusRef);

                        if (!awmPairKey.isEmpty() && awmPairKey == expectedPairKey)
                        {
                            //qInfo("AWM003C3_ACTIVE_HIER_BLOCKED_AWM_ROW_EXISTS "
                            //      "connectionId=%s "
                            //      "endpointPairKey=%s "
                            //      "interconnectionRemoved=false",
                            //      qPrintable(connectionId),
                            //      qPrintable(expectedPairKey));

                            *failureReason = QStringLiteral("ipxact_only_active_hier_awm_pair_exists");

                            return false;
                        }
                    }

                    QList<QDomElement> exactPairMatches;

                    bool invalidEndpointObserved = false;
                    bool invalidShapeObserved = false;

                    for (const QDomElement& element : interconnectionElements)
                    {
                        if (element.isNull() || !isIpxactInterconnectionElement(element))
                        {
                            continue;
                        }

                        const QStringList identifiers = ipxactInterconnectionIdentifiers(element);

                        for (const QString& identifier : identifiers)
                        {
                            appendUniqueString(candidateIdentifiers, identifier);
                        }

                        bool invalidEndpoint = false;
                        bool invalidShape = false;
                        bool activeActiveExcluded = false;
                        bool hierHierExcluded = false;

                        const QString candidatePairKey =
                            activeHierInterconnectionEndpointPairKey(
                                element,
                                &invalidEndpoint,
                                &invalidShape,
                                &activeActiveExcluded,
                                &hierHierExcluded);

                        Q_UNUSED(activeActiveExcluded);
                        Q_UNUSED(hierHierExcluded);

                        invalidEndpointObserved = invalidEndpointObserved || invalidEndpoint;
                        invalidShapeObserved = invalidShapeObserved || invalidShape;

                        if (!candidatePairKey.isEmpty())
                        {
                            appendUniqueString(candidateEndpointPairKeys, candidatePairKey);
                        }

                        if (candidatePairKey == expectedPairKey)
                        {
                            exactPairMatches.append(element);
                        }
                    }

                    if (exactPairMatches.isEmpty())
                    {
                        //if (invalidEndpointObserved)
                        //{
                        //    qInfo("AWM003C3_ACTIVE_HIER_WRITEBACK_BLOCKED_INVALID_ENDPOINT "
                        //          "connectionId=%s endpointPairKey=%s "
                        //          "matchCount=0 invalidEndpointObserved=true "
                        //          "invalidShapeObserved=%s interconnectionRemoved=false",
                        //          qPrintable(connectionId),
                        //          qPrintable(expectedPairKey),
                        //          boolText(invalidShapeObserved));
                        //}
                        //else
                        //{
                        //    qInfo("AWM003C3_ACTIVE_HIER_WRITEBACK_BLOCKED_ZERO_MATCH "
                        //          "connectionId=%s endpointPairKey=%s "
                        //          "matchCount=0 invalidEndpointObserved=false "
                        //          "invalidShapeObserved=%s interconnectionRemoved=false",
                        //          qPrintable(connectionId),
                        //          qPrintable(expectedPairKey),
                        //          boolText(invalidShapeObserved));
                        //}
                        
                        *failureReason =
                            invalidEndpointObserved
                            ? QStringLiteral("ipxact_only_active_hier_invalid_endpoint")
                            : QStringLiteral("ipxact_only_active_hier_exact_pair_not_found");
                        
                        return false;
                    }

                    if (exactPairMatches.size() > 1)
                    {
                        //qInfo("AWM003C3_ACTIVE_HIER_WRITEBACK_BLOCKED_AMBIGUOUS "
                        //      "connectionId=%s "
                        //      "endpointPairKey=%s "
                        //      "matchCount=%d "
                        //      "interconnectionRemoved=false",
                        //      qPrintable(connectionId),
                        //      qPrintable(expectedPairKey),
                        //      exactPairMatches.size());

                        *failureReason = QStringLiteral("ipxact_only_active_hier_exact_pair_ambiguous");

                        return false;
                    }

                    matched = exactPairMatches.first();
                }
                else if (!matchedInterconnectionIdOrName.isEmpty())
                {
                    QList<QDomElement> identifierMatches;

                    for (const QDomElement& element : interconnectionElements)
                    {
                        if (element.isNull() || !isIpxactInterconnectionElement(element))
                        {
                            continue;
                        }

                        const QStringList identifiers = ipxactInterconnectionIdentifiers(element);

                        for (const QString& identifier : identifiers)
                        {
                            appendUniqueString(candidateIdentifiers, identifier);
                        }

                        const QStringList candidatePairKeys = interconnectionEndpointPairKeys(element, topIoOwnerCandidates);

                        for (const QString& candidatePairKey : candidatePairKeys)
                        {
                            appendUniqueString(candidateEndpointPairKeys, candidatePairKey);
                        }

                        if (identifiers.contains(matchedInterconnectionIdOrName))
                        {
                            identifierMatches.append(element);
                        }
                    }

                    if (identifierMatches.size() > 1)
                    {
                        *failureReason = QStringLiteral("matched_ipxact_identifier_ambiguous");

                        return false;
                    }

                    if (identifierMatches.isEmpty())
                    {
                        *failureReason = QStringLiteral("identifier_not_found");

                        return false;
                    }
                    else
                    {
                        matched = identifierMatches.first();
                    }
                }

                if (matched.isNull())
                {
                    QString expectedPairKey = deleteIntent.expectedEndpointPairKey.trimmed();

                    const QString sourceKey = endpointComparisonKey(
                        deleteIntent.sourceOwnerBlockType,
                        deleteIntent.sourceComponentInstanceId,
                        deleteIntent.sourceEndpointId);

                    const QString targetKey = endpointComparisonKey(
                        deleteIntent.targetOwnerBlockType,
                        deleteIntent.targetComponentInstanceId,
                        deleteIntent.targetEndpointId);

                    if (expectedPairKey.isEmpty())
                    {
                        expectedPairKey = canonicalEndpointPairKey(sourceKey, targetKey);
                    }

                    if (expectedPairKey.isEmpty())
                    {
                        *failureReason = QStringLiteral("matched_ipxact_delete_intent_incomplete");

                        return false;
                    }

                    QList<QDomElement> matches;

                    for (const QDomElement& element : interconnectionElements)
                    {
                        if (element.isNull() || !isIpxactInterconnectionElement(element))
                        {
                            continue;
                        }

                        const QStringList candidatePairKeys = interconnectionEndpointPairKeys(element, topIoOwnerCandidates);

                        for (const QString& candidatePairKey : candidatePairKeys)
                        {
                            appendUniqueString(candidateEndpointPairKeys, candidatePairKey);
                        }

                        if (candidatePairKeys.contains(expectedPairKey))
                        {
                            matches.append(element);
                        }
                    }

                    if (matches.size() != 1)
                    {
                        *failureReason =
                            matches.isEmpty()
                            ? QStringLiteral("matched_ipxact_exact_pair_not_found")
                            : QStringLiteral("matched_ipxact_exact_pair_ambiguous");

                        return false;
                    }

                    matched = matches.first();
                }

                QString matchedId = ipxactInterconnectionIdOrName(matched);

                if (matchedId.isEmpty())
                {
                    matchedId = deleteIntent.connectionId.trimmed();
                }

                QDomNode parent = matched.parentNode();

                if (parent.isNull())
                {
                    *failureReason = QStringLiteral("matched_ipxact_interconnection_parent_missing");

                    return false;
                }
                
                parent.removeChild(matched);
                
                deletedInterconnectionIds->append(matchedId);
                
                QStringList removedRouteConnRefs;

                appendUniqueString(&removedRouteConnRefs, matchedId);
                appendUniqueString(&removedRouteConnRefs, deleteIntent.interconnectionName);
                appendUniqueString(&removedRouteConnRefs, deleteIntent.matchedInterconnectionIdOrName);

                const int removedRouteCount = removeKactusRoutesForConnRefs(document, removedRouteConnRefs);

                //if (ipxactOnlyActiveActiveIntent)
                //{
                //    qInfo("AWM003C2_ACTIVE_ACTIVE_WRITEBACK_REMOVED "
                //        "endpointPairKey=%s "
                //        "matchedInterconnectionName=%s "
                //        "interconnectionRemoved=true "
                //        "removedNodeCount=1 "
                //        "removedRouteCount=%d "
                //        "awmRowRemoved=false",
                //        qPrintable(deleteIntent.expectedEndpointPairKey.trimmed()),
                //        qPrintable(matchedId.trimmed().isEmpty()
                //            ? QStringLiteral("NONE")
                //            : matchedId.trimmed()),
                //        removedRouteCount);
                //}

                //if (ipxactOnlyActiveHierIntent)
                //{
                //    qInfo("AWM003C3_ACTIVE_HIER_WRITEBACK_REMOVED "
                //        "connectionId=%s "
                //        "endpointPairKey=%s "
                //        "matchedInterconnectionName=%s "
                //        "removedCount=1 "
                //        "removedRouteCount=%d "
                //        "hierDeclarationRemoved=false "
                //        "busInterfaceRemoved=false "
                //        "componentInstanceRemoved=false "
                //        "topIoLayoutRemoved=false",
                //        qPrintable(connectionId),
                //        qPrintable(deleteIntent.expectedEndpointPairKey.trimmed()),
                //        qPrintable(matchedId.trimmed().isEmpty()
                //            ? QStringLiteral("NONE")
                //            : matchedId.trimmed()),
                //        removedRouteCount);
                //}
            }

            deletedInterconnectionIds->removeDuplicates();
            deletedInterconnectionIds->sort();

            candidateIdentifiers->removeDuplicates();
            candidateIdentifiers->sort();
            candidateEndpointPairKeys->removeDuplicates();
            candidateEndpointPairKeys->sort();

            return true;
        }

        bool hasAnyAttribute(const QDomElement& element, const QStringList& names)
        {
            for (const QString& name : names)
            {
                if (element.hasAttribute(name))
                {
                    return true;
                }
            }

            return false;
        }

        QSet<QString> existingComponentInstanceNames(const QDomElement& componentInstances)
        {
            QSet<QString> names;

            QDomNode child = componentInstances.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (isComponentInstanceElement(element))
                    {
                        const QString instanceName = directChildText(element, QStringLiteral("instanceName"));

                        if (!instanceName.isEmpty())
                        {
                            names.insert(instanceName);
                        }
                    }
                }

                child = child.nextSibling();
            }

            return names;
        }

        QDomElement firstComponentInstancesElement(const QDomElement& root)
        {
            QDomNode child = root.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (isComponentInstancesElement(element))
                    {
                        return element;
                    }
                }

                child = child.nextSibling();
            }

            return QDomElement();
        }

        bool applyExactComponentInstanceDeletes(
            QDomDocument* document,
            const SchematicAwmWritebackCandidate& candidate,
            QString* failureReason,
            QStringList* removedComponentInstanceIds)
        {
            if (document == nullptr || failureReason == nullptr || removedComponentInstanceIds == nullptr)
            {
                return false;
            }

            removedComponentInstanceIds->clear();

            if (candidate.componentInstanceDeletes.isEmpty())
            {
                return true;
            }

            QSet<QString> representedWireDeleteIds;

            for (const QString& connectionId : candidate.awmConnectionDeleteIds)
            {
                if (!connectionId.trimmed().isEmpty())
                {
                    representedWireDeleteIds.insert(connectionId.trimmed());
                }
            }

            for (const SchematicIpxactInterconnectionDeleteWriteback& wireDelete : candidate.ipxactInterconnectionDeletes)
            {
                if (!wireDelete.connectionId.trimmed().isEmpty())
                {
                    representedWireDeleteIds.insert(wireDelete.connectionId.trimmed());
                }
            }

            QDomElement componentInstances = firstComponentInstancesElement(document->documentElement());

            if (componentInstances.isNull())
            {
                *failureReason = QStringLiteral("awm004_component_instances_container_missing");

                return false;
            }

            struct PendingRemoval
            {
                SchematicIpxactComponentInstanceDeleteWriteback intent;
                QDomElement element;
            };

            QVector<PendingRemoval> pendingRemovals;

            const QList<QDomElement> allElements = allElementsInDocument(*document);

            for (const SchematicIpxactComponentInstanceDeleteWriteback& intent : candidate.componentInstanceDeletes)
            {
                QStringList dependentIds = intent.dependentConnectionIds;
                dependentIds.removeAll(QString());
                dependentIds.removeDuplicates();
                dependentIds.sort();

                const bool dependencySetRepresented =
                    dependentIds.size() == intent.dependentWireDeleteCount &&
                    std::all_of(
                        dependentIds.constBegin(),
                        dependentIds.constEnd(),
                        [&representedWireDeleteIds](const QString& id)
                        {
                            return representedWireDeleteIds.contains(id);
                        });

                if (intent.componentInstanceId.trimmed().isEmpty() ||
                    intent.exactMatchCount != 1 ||
                    !intent.componentInstanceRemovalRequired ||
                    !intent.allOrNothing ||
                    !dependencySetRepresented)
                {
                    *failureReason = QStringLiteral("awm004_component_delete_intent_inconsistent");

                    return false;
                }

                QList<QDomElement> componentMatches;

                int componentLayoutMatchCount = 0;

                for (const QDomElement& element : allElements)
                {
                    if (isComponentInstanceElement(element) &&
                        directChildText(element, QStringLiteral("instanceName")).trimmed() == intent.componentInstanceId.trimmed())
                    {
                        componentMatches.append(element);
                    }

                    if (elementNameMatches(element, QStringLiteral("componentLayout")) &&
                        element.attribute(QStringLiteral("componentInstanceId")).trimmed() == intent.componentInstanceId.trimmed())
                    {
                        ++componentLayoutMatchCount;
                    }
                }

                if (componentMatches.size() != 1 ||
                    componentLayoutMatchCount > 1 ||
                    (intent.componentLayoutRemovalRequired && componentLayoutMatchCount != 1))
                {
                    *failureReason =
                        componentMatches.size() > 1
                        ? QStringLiteral("awm004_component_instance_multiple_match")
                        : (componentMatches.isEmpty()
                            ? QStringLiteral("awm004_component_instance_zero_match")
                            : QStringLiteral("awm004_component_layout_authority_invalid"));

                    return false;
                }

                const QDomElement componentRef = firstDirectChildByLocalName(componentMatches.first(), QStringLiteral("componentRef"));

                const bool componentRefMatches =
                    !componentRef.isNull() &&
                    componentRef.attribute(QStringLiteral("vendor")).trimmed() == intent.componentRefVendor.trimmed() &&
                    componentRef.attribute(QStringLiteral("library")).trimmed() == intent.componentRefLibrary.trimmed() &&
                    componentRef.attribute(QStringLiteral("name")).trimmed() == intent.componentRefName.trimmed() &&
                    componentRef.attribute(QStringLiteral("version")).trimmed() == intent.componentRefVersion.trimmed();

                if (!componentRefMatches)
                {
                    *failureReason = QStringLiteral("awm004_component_ref_mismatch");

                    return false;
                }

                PendingRemoval pending;
                pending.intent = intent;
                pending.element = componentMatches.first();

                pendingRemovals.append(pending);
            }

            for (const PendingRemoval& pending : pendingRemovals)
            {
                componentInstances.removeChild(pending.element);

                removedComponentInstanceIds->append(pending.intent.componentInstanceId.trimmed());
            }

            removedComponentInstanceIds->removeDuplicates();
            removedComponentInstanceIds->sort();

            return true;
        }
    }

    SchematicIpxactControlledWritebackResult SchematicIpxactControlledWritebackExecutor::execute(
        const QString& approvedTargetPath,
        const SchematicAwmWritebackCandidate& candidate) const
    {
        SchematicIpxactControlledWritebackResult result;
        result.componentSourceInstanceExpectedCount = candidate.componentSourceInstanceCount();
        result.componentInstanceParameterExpectedCount = candidate.componentInstanceParameters.size();
        result.componentLayoutExpectedCount = candidate.componentLayoutCount();
        result.topIoLayoutExpectedCount = candidate.topIoLayoutCount();
        result.awmConnectionExpectedCount = candidate.connectionIdentityCount();

        if (candidate.isEmpty())
        {
            result.failedStage = QStringLiteral("candidate_validation");
            result.failureReason = QStringLiteral("official_writeback_candidate_empty");

            return result;
        }

        if (!candidate.connectionIdentityCandidatesValid)
        {
            result.failedStage = QStringLiteral("candidate_validation");
            result.failureReason = QStringLiteral("connection_identity_candidate_validation_failed");

            return result;
        }

        result.candidateValidationPassed = true;

        const QString trimmedApprovedTargetPath = approvedTargetPath.trimmed();

        const QFileInfo targetInfo(trimmedApprovedTargetPath);

        const bool approvedTargetPathIsArtifact = isAwmWritebackArtifactPath(trimmedApprovedTargetPath) || isAwmWritebackArtifactPath(targetInfo.canonicalFilePath());

        if (!targetInfo.exists() || !targetInfo.isFile() || targetInfo.canonicalFilePath().isEmpty() || approvedTargetPathIsArtifact)
        {
            result.failedStage = QStringLiteral("target_validation");

            result.failureReason =
                approvedTargetPathIsArtifact
                ? QStringLiteral("approved_target_is_awm_artifact")
                : QStringLiteral("approved_target_path_invalid");

            //qInfo("PHASE9D_PRE_FIX3_CONTROLLED_WRITEBACK_TARGET_CANONICALITY "
            //      "approvedTargetPath=%s "
            //      "approvedTargetPathIsArtifact=%s "
            //      "artifactTargetRejected=%s "
            //      "backupTempArtifactTargetGuard=true "
            //      "targetValidationPassed=false "
            //      "failureReason=%s "
            //      "connectionContentChanged=false "
            //      "routePersistence=false",
            //      qPrintable(trimmedApprovedTargetPath),
            //      approvedTargetPathIsArtifact ? "true" : "false",
            //      approvedTargetPathIsArtifact ? "true" : "false",
            //      qPrintable(result.failureReason));

            return result;
        }

        result.approvedTargetPath = targetInfo.canonicalFilePath();
        result.targetValidationPassed = true;

        //qInfo("PHASE9D_PRE_FIX3_CONTROLLED_WRITEBACK_TARGET_CANONICALITY "
        //      "approvedTargetPath=%s "
        //      "approvedTargetPathIsArtifact=false "
        //      "artifactTargetRejected=false "
        //      "backupTempArtifactTargetGuard=true "
        //      "targetValidationPassed=true "
        //      "failureReason=none "
        //      "connectionContentChanged=false "
        //      "routePersistence=false",
        //      qPrintable(result.approvedTargetPath));

        QFile sourceFile(result.approvedTargetPath);

        if (!sourceFile.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            result.failedStage = QStringLiteral("target_validation");
            result.failureReason = QStringLiteral("approved_target_read_failed");

            return result;
        }

        const QString sourceXml = QString::fromUtf8(sourceFile.readAll());

        sourceFile.close();

        result.originalHash = hashFile(result.approvedTargetPath);

        QString mutatedXml;

        if (!mutateAwmSchematicXml(
            sourceXml,
            candidate,
            &mutatedXml,
            &result.failureReason,
            &result.duplicateAwmSchematicDetected,
            &result.preExistingAwmConnectionsReplaced,
            &result.componentInstancesContainerCreated,
            &result.componentSourceInstanceWrittenCount,
            &result.componentSourceInstanceSkippedExistingCount))
        {
            result.failedStage = QStringLiteral("xml_generation");

            return result;
        }

        result.xmlGenerationPassed = true;
        result.backupPath = uniqueSiblingPath(result.approvedTargetPath, QStringLiteral("awm-backup.xml"));
        result.tempPath = uniqueSiblingPath(result.approvedTargetPath, QStringLiteral("awm-save-tmp.xml"));

        if (result.backupPath.isEmpty() ||
            result.tempPath.isEmpty() ||
            result.backupPath == result.approvedTargetPath ||
            result.backupPath == result.tempPath ||
            result.tempPath == result.approvedTargetPath)
        {
            result.failedStage = QStringLiteral("backup_creation");
            result.failureReason = QStringLiteral("backup_or_temp_path_collision");

            return result;
        }

        if (!QFile::copy(result.approvedTargetPath, result.backupPath))
        {
            result.failedStage = QStringLiteral("backup_creation");
            result.failureReason = QStringLiteral("backup_copy_failed");

            return result;
        }

        result.backupCreated = true;

        const QFileInfo backupInfo(result.backupPath);
        const QFileInfo originalInfo(result.approvedTargetPath);

        result.backupHash = hashFile(result.backupPath);

        result.backupVerificationPassed =
            backupInfo.exists() &&
            backupInfo.size() == originalInfo.size() &&
            !result.originalHash.isEmpty() &&
            result.originalHash == result.backupHash;

        if (!result.backupVerificationPassed)
        {
            result.failedStage = QStringLiteral("backup_verification");
            result.failureReason = QStringLiteral("backup_verification_failed");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        QFile tempFile(result.tempPath);

        if (!tempFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        {
            result.failedStage = QStringLiteral("temp_write");
            result.failureReason = QStringLiteral("temp_write_open_failed");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        const QByteArray mutatedXmlBytes = mutatedXml.toUtf8();
        const qint64 tempBytesWritten = tempFile.write(mutatedXmlBytes);

        if (tempBytesWritten != mutatedXmlBytes.size())
        {
            result.failedStage = QStringLiteral("temp_write");
            result.failureReason = QStringLiteral("temp_write_byte_count_mismatch");

            tempFile.close();

            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        if (!tempFile.flush())
        {
            result.failedStage = QStringLiteral("temp_write");
            result.failureReason = QStringLiteral("temp_write_flush_failed");

            tempFile.close();

            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        tempFile.close();

        result.tempWriteCreated = true;

        int tempComponentLayoutCount = 0;
        int tempComponentLayoutUniqueIdCount = 0;
        int tempTopIoLayoutCount = 0;
        int tempAwmConnectionCount = 0;
        int tempComponentSourceInstanceCount = 0;
        int tempComponentRefCount = 0;
        int tempComponentInstanceParameterWrittenCount = 0;

        QString tempDuplicateComponentLayoutIds = QStringLiteral("None");

        if (!validateWrittenXml(
            mutatedXml,
            candidate,
            &tempComponentSourceInstanceCount,
            &tempComponentRefCount,
            &tempComponentLayoutCount,
            &tempComponentLayoutUniqueIdCount,
            &tempDuplicateComponentLayoutIds,
            &tempTopIoLayoutCount,
            &tempAwmConnectionCount,
            &tempComponentInstanceParameterWrittenCount,
            &result.failureReason,
            nullptr))
        {
            result.failedStage = QStringLiteral("temp_validation");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        result.tempValidationPassed = true;

        QFile validatedTempFile(result.tempPath);

        if (!validatedTempFile.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            result.failedStage = QStringLiteral("controlled_replace");
            result.failureReason = QStringLiteral("validated_temp_read_failed");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        const QByteArray validatedTempContent = validatedTempFile.readAll();

        validatedTempFile.close();

        QSaveFile saveFile(result.approvedTargetPath);

        if (!saveFile.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            result.failedStage = QStringLiteral("controlled_replace");
            result.failureReason = QStringLiteral("controlled_replace_open_failed");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        const qint64 saveBytesWritten = saveFile.write(validatedTempContent);

        if (saveBytesWritten != validatedTempContent.size())
        {
            result.failedStage = QStringLiteral("controlled_replace");
            result.failureReason = QStringLiteral("controlled_replace_byte_count_mismatch");

            saveFile.cancelWriting();

            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        if (!saveFile.commit())
        {
            result.failedStage = QStringLiteral("controlled_replace");
            result.failureReason = QStringLiteral("controlled_replace_commit_failed");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        result.controlledReplaceExecuted = true;
        result.atomicReplace = true;
        result.sourceXmlMutation = true;
        result.officialWritebackApplied = true;

        QFile postWriteFile(result.approvedTargetPath);

        if (!postWriteFile.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            result.failedStage = QStringLiteral("post_write_verification");
            result.failureReason = QStringLiteral("post_write_read_failed");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        const QString postWriteXml = QString::fromUtf8(postWriteFile.readAll());

        postWriteFile.close();

        if (!validateWrittenXml(
            postWriteXml,
            candidate,
            &result.componentSourceInstanceFoundCount,
            &result.componentRefFoundCount,
            &result.componentLayoutWrittenCount,
            &result.componentLayoutUniqueIdCount,
            &result.duplicateComponentLayoutIds,
            &result.topIoLayoutWrittenCount,
            &result.awmConnectionWrittenCount,
            &result.componentInstanceParameterWrittenCount,
            &result.failureReason,
            &result))
        {
            result.failedStage = QStringLiteral("post_write_verification");
            result.backupPreserved = QFileInfo(result.backupPath).exists();
            result.manualRecoveryAvailable = result.backupPreserved;

            return result;
        }

        result.targetPostWriteHash = hashFile(result.approvedTargetPath);

        result.componentSourcePostWriteVerificationPassed =
            result.componentSourceInstanceFoundCount == result.componentSourceInstanceExpectedCount &&
            result.componentRefFoundCount == result.componentSourceInstanceExpectedCount;

        result.componentInstanceParameterPostWriteVerificationPassed =
            result.componentInstanceParameterWrittenCount == result.componentInstanceParameterExpectedCount;

        result.componentLayoutUniquenessVerificationPassed =
            result.componentLayoutWrittenCount == result.componentLayoutUniqueIdCount &&
            result.duplicateComponentLayoutIds == QStringLiteral("None");

        result.awmConnectionsXmlEmitted = result.awmConnectionWrittenCount > 0;
        result.awmConnectionsCountMatchesCandidate = result.awmConnectionWrittenCount == result.awmConnectionExpectedCount;

        result.postWriteVerificationPassed = true;

        result.awmConnectionsXmlEmitted = result.awmConnectionWrittenCount > 0;
        result.awmConnectionsCountMatchesCandidate = result.awmConnectionWrittenCount == result.awmConnectionExpectedCount;

        result.postWriteVerificationPassed = true;

        result.activeTargetXmlAudited = true;
        result.activeTargetPathCanonical = result.approvedTargetPath == QFileInfo(result.approvedTargetPath).canonicalFilePath();

        result.backupTempArtifactTargetRejected =
            !isAwmWritebackArtifactPath(result.approvedTargetPath) &&
            isAwmWritebackArtifactPath(result.backupPath) &&
            isAwmWritebackArtifactPath(result.tempPath);

        result.backupPreserved = QFileInfo(result.backupPath).exists();

        result.manualRecoveryAvailable = result.backupPreserved;

        result.success = result.backupVerificationPassed &&
                         result.tempValidationPassed &&
                         result.controlledReplaceExecuted &&
                         result.postWriteVerificationPassed;

        if (result.success)
        {
            const bool tempRemoved = QFile::remove(result.tempPath);
            const bool backupRemoved = QFile::remove(result.backupPath);

            //qInfo()
            //    << "[SCHEMATIC_WRITEBACK]"
            //    << "tempCleanup"
            //    << "path="
            //    << result.tempPath
            //    << "removed="
            //    << tempRemoved;

            //qInfo()
            //    << "[SCHEMATIC_WRITEBACK]"
            //    << "backupCleanup"
            //    << "path="
            //    << result.backupPath
            //    << "removed="
            //    << backupRemoved;
        }

        result.successClaimAllowed = result.success;
        result.replacementLogicCodeAudited = true;

        const char* zeroConnectionWritebackPass = result.awmConnectionExpectedCount == 0 ? boolText(result.postWriteVerificationPassed) : "NOT_RUN";
        const char* zeroConnectionAwmConnectionsAbsent = result.awmConnectionExpectedCount == 0 ? boolText(result.awmConnectionsBlockCount == 0) : "NOT_RUN";
        const char* preExistingAwmConnectionsReplaced = result.preExistingAwmConnectionsReplaced ? "true" : "NOT_RUN";

        //qInfo("PHASE9D1C_AWM_CONNECTIONS_XML_AUDIT_READY=true "
        //      "phase=Phase9D1C "
        //      "scope=awmConnectionsPostWriteVerificationHardeningXmlAudit "
        //      "postWriteVerificationHardened=true "
        //      "localBuildAttempted=false "
        //      "vmBuildOnly=true");

        //qInfo("PHASE9D1C_AWM_CONNECTIONS_XML_AUDIT_READINESS "
        //      "d1bWritebackFound=true "
        //      "connectionIdentitiesCandidateFound=true "
        //      "d1aCandidateIntegrationFound=true "
        //      "awmConnectionsEmissionFound=true "
        //      "d1bPostWriteVerificationFound=true "
        //      "zeroConnectionPolicyFound=true "
        //      "activeTargetCanonicalPathGuardFound=true "
        //      "duplicateReplacementLogicFound=true "
        //      "allowedAttributeWhitelistFound=true "
        //      "forbiddenFieldAbsenceCheckFound=true "
        //      "projectHandlerRefreshFound=true "
        //      "startupLoaderArtifactRejectionFound=true "
        //      "reloadParserChanged=false "
        //      "runtimeReconstructionChanged=false "
        //      "routePersistenceOpened=false");

        //qInfo("PHASE9D1C_ACTIVE_XML_DIRECT_AUDIT "
        //      "activeTargetXmlAudited=%s "
        //      "activeTargetPathCanonical=%s "
        //      "backupTempArtifactTargetRejected=%s "
        //      "awmSchematicFound=%s "
        //      "awmConnectionsBlockCount=%d "
        //      "awmConnectionsBlockCountValid=%s "
        //      "awmConnectionRowCount=%d "
        //      "expectedConnectionIdentityCount=%d "
        //      "awmConnectionCountMatchesExpected=%s "
        //      "postWriteVerificationPassed=%s",
        //      boolText(result.activeTargetXmlAudited),
        //      boolText(result.activeTargetPathCanonical),
        //      boolText(result.backupTempArtifactTargetRejected),
        //      boolText(result.awmSchematicFound),
        //      result.awmConnectionsBlockCount,
        //      boolText(result.awmConnectionsBlockCountValid),
        //      result.awmConnectionWrittenCount,
        //      result.awmConnectionExpectedCount,
        //      boolText(result.awmConnectionsCountMatchesCandidate),
        //      boolText(result.postWriteVerificationPassed));

        //qInfo("PHASE9D1C_ZERO_CONNECTION_POLICY_AUDIT "
        //      "zeroConnectionPolicy=omit_awm_connections "
        //      "zeroConnectionCandidateCount=%d "
        //      "zeroConnectionWritebackPass=%s "
        //      "zeroConnectionAwmConnectionsAbsent=%s",
        //      result.awmConnectionExpectedCount,
        //      zeroConnectionWritebackPass,
        //      zeroConnectionAwmConnectionsAbsent);

        //qInfo("PHASE9D1C_ATTRIBUTE_WHITELIST_AUDIT "
        //      "allowedAttributeWhitelistEnforced=%s "
        //      "unexpectedAwmConnectionAttributes=%s "
        //      "forbiddenRouteFieldsAbsent=%s "
        //      "forbiddenAnchorFieldsAbsent=%s "
        //      "forbiddenPreviewPathPointsAbsent=%s "
        //      "forbiddenManualRouteFieldsAbsent=%s",
        //      boolText(result.allowedAttributeWhitelistEnforced),
        //      qPrintable(result.unexpectedAwmConnectionAttributes),
        //      boolText(result.forbiddenRouteFieldsAbsent),
        //      boolText(result.forbiddenAnchorFieldsAbsent),
        //      boolText(result.forbiddenPreviewPathPointsAbsent),
        //      boolText(result.forbiddenManualRouteFieldsAbsent));

        //qInfo("PHASE9D1C_DUPLICATE_REPLACEMENT_AUDIT "
        //      "duplicateAwmConnectionsBlock=%s "
        //      "duplicateAwmConnectionRows=%s "
        //      "preExistingAwmConnectionsReplaced=%s "
        //      "replacementLogicCodeAudited=%s "
        //      "repeatedSaveStable=NOT_RUN "
        //      "firstSaveAwmConnectionRows=NOT_RUN "
        //      "secondSaveAwmConnectionRows=NOT_RUN",
        //      boolText(result.duplicateAwmConnectionsBlock),
        //      boolText(result.duplicateAwmConnectionRows),
        //      preExistingAwmConnectionsReplaced,
        //      boolText(result.replacementLogicCodeAudited));

        //qInfo("PHASE9D1C_CONNECTION_IDENTITY_AUDIT "
        //      "connectionIdsUnique=%s "
        //      "connectionIdsSorted=%s "
        //      "endpointIdentitiesComplete=%s "
        //      "endpointInterfacePathsComplete=%s "
        //      "ownerBlockTypesValid=%s "
        //      "topIoFlagsConsistent=%s",
        //      boolText(result.connectionIdsUnique),
        //      boolText(result.connectionIdsSorted),
        //      boolText(result.endpointIdentitiesComplete),
        //      boolText(result.endpointInterfacePathsComplete),
        //      boolText(result.ownerBlockTypesValid),
        //      boolText(result.topIoFlagsConsistent));

        //qInfo("PHASE9D1C_BOUNDARY_CONFIRMATION "
        //      "reloadParserChanged=false "
        //      "runtimeReconstructionChanged=false "
        //      "createRecordWithPersistedConnectionIdImplemented=false "
        //      "routeHintPersistence=false "
        //      "routePersistence=false "
        //      "routePointPersistence=false "
        //      "bendPointPersistence=false "
        //      "manualRoutePersistence=false "
        //      "anchorPersistence=false "
        //      "previewPathPointsPersistence=false "
        //      "wireDeletePersistenceOpened=false "
        //      "connectionDeletePersistenceOpened=false "
        //      "connectedDeleteCascadeOpened=false "
        //      "saveAsMutation=false "
        //      "undoMutation=false "
        //      "redoMutation=false "
        //      "autoConnectorOpened=false "
        //      "officialPhase9DPersistenceCompleted=false");

        return result;
    }

    QString SchematicIpxactControlledWritebackExecutor::hashFile(const QString& path) const
    {
        QFile file(path);

        if (!file.open(QIODevice::ReadOnly))
        {
            return QString();
        }

        return QString::fromLatin1(QCryptographicHash::hash(file.readAll(), QCryptographicHash::Sha256).toHex());
    }

    QString SchematicIpxactControlledWritebackExecutor::uniqueSiblingPath(const QString& targetPath, const QString& suffix) const
    {
        const QFileInfo targetInfo(targetPath);

        const QString timestamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));

        const QString baseName = targetInfo.fileName().isEmpty() ? QStringLiteral("design.xml") : targetInfo.fileName();

        const QDir dir = targetInfo.absoluteDir();

        for (int index = 0; index < 1000; ++index)
        {
            const QString candidate =
                dir.filePath(
                    QStringLiteral("%1.%2.%3.%4")
                    .arg(baseName)
                    .arg(timestamp)
                    .arg(index)
                    .arg(suffix));

            if (!QFileInfo(candidate).exists())
            {
                return candidate;
            }
        }

        return QString();
    }

    bool SchematicIpxactControlledWritebackExecutor::mutateAwmSchematicXml(
        const QString& sourceXml,
        const SchematicAwmWritebackCandidate& candidate,
        QString* mutatedXml,
        QString* failureReason,
        bool* duplicateAwmSchematicDetected,
        bool* preExistingAwmConnectionsReplaced,
        bool* componentInstancesContainerCreatedOut,
        int* componentSourceInstanceWrittenCountOut,
        int* componentSourceInstanceSkippedExistingCountOut) const
    {
        if (mutatedXml == nullptr ||
            failureReason == nullptr ||
            duplicateAwmSchematicDetected == nullptr ||
            preExistingAwmConnectionsReplaced == nullptr ||
            componentInstancesContainerCreatedOut == nullptr ||
            componentSourceInstanceWrittenCountOut == nullptr ||
            componentSourceInstanceSkippedExistingCountOut == nullptr)
        {
            return false;
        }

        *duplicateAwmSchematicDetected = false;
        *preExistingAwmConnectionsReplaced = false;
        *componentInstancesContainerCreatedOut = false;
        *componentSourceInstanceWrittenCountOut = 0;
        *componentSourceInstanceSkippedExistingCountOut = 0;

        QString parseError;

        int parseLine = 0;
        int parseColumn = 0;

        QDomDocument document;

        // NOTE : Deprecated after QT6
        //if (!document.setContent(sourceXml, true, &parseError, &parseLine, &parseColumn))
        //{
        //    *failureReason = QStringLiteral("source_xml_parse_failed");
        //    return false;
        //}

        QDomDocument::ParseResult docResult = document.setContent(sourceXml, QDomDocument::ParseOption::Default);

        bool parseResult = docResult.operator bool();

        if (!parseResult)
        {
            *failureReason = QStringLiteral("source_xml_parse_failed");

            return false;
        }

        QDomElement root = document.documentElement();

        if (root.isNull())
        {
            *failureReason = QStringLiteral("source_xml_root_missing");

            return false;
        }

        const QStringList sourceIpxactInterconnectionIds = ipxactInterconnectionIdsInDocument(document);

        const RouteConnRefIdentityResolver::Lookup sourceRouteConnRefLookup = RouteConnRefIdentityResolver::buildLookup(routeConnRefEndpointCatalog(document));

        QStringList awm004RemovedComponentInstanceIds;

        if (!applyExactComponentInstanceDeletes(&document, candidate, failureReason, &awm004RemovedComponentInstanceIds))
        {
            //qInfo("AWM004_COMPONENT_BLOCKED_SAVE_TIME_REVALIDATION_FAILED "
            //      "failureReason=%s componentDeleteCount=%d sourceXmlMutation=false",
            //      qPrintable(*failureReason),
            //      candidate.componentInstanceDeletes.size());

            return false;
        }

        QStringList phase9D1F3DeletedIpxactInterconnectionIds;
        QStringList phase9D1F3CandidateIpxactInterconnectionIdentifiers;
        QStringList phase9D1F3CandidateEndpointPairKeys;

        if (!candidate.ipxactInterconnectionDeletes.isEmpty())
        {
            if (!applyExactIpxactInterconnectionDeletes(
                &document,
                candidate,
                failureReason,
                &phase9D1F3DeletedIpxactInterconnectionIds,
                &phase9D1F3CandidateIpxactInterconnectionIdentifiers,
                &phase9D1F3CandidateEndpointPairKeys))
            {
                //qInfo("PHASE9D1F3_CONTROLLED_WRITEBACK_MATCHED_REMOVAL "
                //      "controlledWritebackInvoked=true "
                //      "awmDeleteIntentApplied=false "
                //      "ipxactDeleteIntentApplied=false "
                //      "deletedConnectionId=%s "
                //      "awmConnectionRowRemovedOnSave=false "
                //      "ipxactInterconnectionRemovedOnSave=false "
                //      "unrelatedAwmRowsPreserved=false "
                //      "unrelatedIpxactInterconnectionsPreserved=false "
                //      "broadInterconnectionRemovalAttempted=false "
                //      "ambiguousDeleteApplied=false "
                //      "matchedInterconnectionIdOrName=%s "
                //      "expectedEndpointPairKey=%s "
                //      "candidateIdentifiers=%s "
                //      "candidateEndpointPairKeys=%s",
                //      qPrintable(candidate.ipxactInterconnectionDeletes.first().connectionId.trimmed().isEmpty()
                //          ? QStringLiteral("NONE")
                //          : candidate.ipxactInterconnectionDeletes.first().connectionId.trimmed()),
                //      qPrintable(candidate.ipxactInterconnectionDeletes.first().matchedInterconnectionIdOrName.trimmed().isEmpty()
                //          ? candidate.ipxactInterconnectionDeletes.first().interconnectionName.trimmed().isEmpty()
                //                ? QStringLiteral("NONE")
                //                : candidate.ipxactInterconnectionDeletes.first().interconnectionName.trimmed()
                //          : candidate.ipxactInterconnectionDeletes.first().matchedInterconnectionIdOrName.trimmed()),
                //      qPrintable(candidate.ipxactInterconnectionDeletes.first().expectedEndpointPairKey.trimmed().isEmpty()
                //          ? QStringLiteral("NONE")
                //          : candidate.ipxactInterconnectionDeletes.first().expectedEndpointPairKey.trimmed()),
                //      qPrintable(phase9D1F3CandidateIpxactInterconnectionIdentifiers.isEmpty()
                //          ? QStringLiteral("NONE")
                //          : phase9D1F3CandidateIpxactInterconnectionIdentifiers.join(QStringLiteral(","))),
                //      qPrintable(phase9D1F3CandidateEndpointPairKeys.isEmpty()
                //          ? QStringLiteral("NONE")
                //          : phase9D1F3CandidateEndpointPairKeys.join(QStringLiteral(","))));

                return false;
            }
        }

        int componentOwnerExactRouteMatchCount = 0;
        int componentOwnerUnparseableRoutePreservedCount = 0;
        int componentOwnerUnrelatedRoutePreservedCount = 0;

        const int componentOwnerRouteRemovalCount =
            removeKactusRoutesForComponentInstanceIds(
                &document,
                awm004RemovedComponentInstanceIds,
                sourceRouteConnRefLookup,
                &componentOwnerExactRouteMatchCount,
                &componentOwnerUnparseableRoutePreservedCount,
                &componentOwnerUnrelatedRoutePreservedCount);

        //qInfo("AWM014_COMPONENT_CUT_ROUTE_CLEANUP_SUMMARY "
        //    "deletedComponentInstanceIds=%s "
        //    "exactRouteOwnerMatchCount=%d "
        //    "exactConnRefRouteRemovalCount=%d "
        //    "componentOwnerRouteRemovalCount=%d "
        //    "unparseableRoutePreservedCount=%d "
        //    "unrelatedRoutePreservedCount=%d",
        //    qPrintable(awm004RemovedComponentInstanceIds.isEmpty()
        //        ? QStringLiteral("NONE")
        //        : awm004RemovedComponentInstanceIds.join(QLatin1Char(','))),
        //    componentOwnerExactRouteMatchCount,
        //    phase9D1F3DeletedIpxactInterconnectionIds.size(),
        //    componentOwnerRouteRemovalCount,
        //    componentOwnerUnparseableRoutePreservedCount,
        //    componentOwnerUnrelatedRoutePreservedCount);

        for (const SchematicIpxactComponentInstanceDeleteWriteback& componentDelete : candidate.componentInstanceDeletes)
        {
            if (!awm004RemovedComponentInstanceIds.contains(componentDelete.componentInstanceId.trimmed()))
            {
                *failureReason = QStringLiteral("awm004_component_removal_count_mismatch");

                return false;
            }

            int awmDeleteCount = 0;

            for (const QString& connectionId : componentDelete.dependentConnectionIds)
            {
                if (candidate.awmConnectionDeleteIds.contains(connectionId.trimmed()))
                {
                    ++awmDeleteCount;
                }
            }

            //qInfo("AWM004_COMPONENT_WRITEBACK_REMOVED "
            //      "componentId=%s componentInstanceRemoved=true "
            //      "componentLayoutRemoved=%s awmConnectionRowsRemoved=%d "
            //      "ipxactInterconnectionsRemoved=%d unrelatedRemoved=false",
            //      qPrintable(componentDelete.componentInstanceId.trimmed()),
            //      boolText(componentDelete.componentLayoutRemovalRequired),
            //      awmDeleteCount,
            //      componentDelete.dependentWireDeleteCount);
        }

        QDomElement componentInstances = firstComponentInstancesElement(root);

        bool componentInstancesContainerCreated = false;

        if (componentInstances.isNull() && !candidate.componentSourceInstances.isEmpty())
        {
            componentInstances = document.createElement(QStringLiteral("ipxact:componentInstances"));

            QDomElement vendorExtensionsAnchor = firstVendorExtensionsElement(root);

            if (!vendorExtensionsAnchor.isNull())
            {
                root.insertBefore(componentInstances, vendorExtensionsAnchor);
            }
            else
            {
                root.appendChild(componentInstances);
            }

            componentInstancesContainerCreated = true;
        }

        int componentSourceInstanceWrittenCount = 0;
        int componentSourceInstanceSkippedExistingCount = 0;

        if (!componentInstances.isNull())
        {
            QSet<QString> existingInstanceNames = existingComponentInstanceNames(componentInstances);

            for (const SchematicAwmComponentSourceInstanceWriteback& source : candidate.componentSourceInstances)
            {
                const QString instanceName = source.instanceName.trimmed();

                if (instanceName.isEmpty() ||
                    source.vendor.trimmed().isEmpty() ||
                    source.library.trimmed().isEmpty() ||
                    source.name.trimmed().isEmpty() ||
                    source.version.trimmed().isEmpty())
                {
                    *failureReason = QStringLiteral("component_source_instance_incomplete");

                    return false;
                }

                if (existingInstanceNames.contains(instanceName))
                {
                    ++componentSourceInstanceSkippedExistingCount;

                    continue;
                }

                QDomElement componentInstance = document.createElement(QStringLiteral("ipxact:componentInstance"));
                QDomElement instanceNameElement = document.createElement(QStringLiteral("ipxact:instanceName"));

                instanceNameElement.appendChild(document.createTextNode(instanceName));
                componentInstance.appendChild(instanceNameElement);

                QDomElement componentRef = document.createElement(QStringLiteral("ipxact:componentRef"));
                componentRef.setAttribute(QStringLiteral("vendor"), source.vendor);
                componentRef.setAttribute(QStringLiteral("library"), source.library);
                componentRef.setAttribute(QStringLiteral("name"), source.name);
                componentRef.setAttribute(QStringLiteral("version"), source.version);

                componentInstance.appendChild(componentRef);
                componentInstances.appendChild(componentInstance);

                existingInstanceNames.insert(instanceName);

                ++componentSourceInstanceWrittenCount;
            }
        }

        int componentInstanceParameterWrittenCount = 0;
        int componentInstanceParameterSkippedUnresolvedCount = 0;
        int componentInstanceParameterUpdatedCount = 0;
        int componentInstanceParameterInsertedCount = 0;

        if (!candidate.componentInstanceParameters.isEmpty())
        {
            if (componentInstances.isNull())
            {
                *failureReason = QStringLiteral("component_instance_parameter_component_instances_missing");

                return false;
            }

            for (const SchematicAwmComponentInstanceParameterWriteback& parameter : candidate.componentInstanceParameters)
            {
                const QString componentInstanceId = parameter.componentInstanceId.trimmed();

                const QString parameterId = parameter.parameterId.trimmed();

                if (componentInstanceId.isEmpty() || parameterId.isEmpty())
                {
                    ++componentInstanceParameterSkippedUnresolvedCount;

                    //qInfo("SCHEMATIC_PARAMETER_WRITEBACK_SKIP "
                    //    "reason=incomplete_candidate "
                    //    "componentInstanceId=%s "
                    //    "parameterId=%s",
                    //    qPrintable(componentInstanceId),
                    //    qPrintable(parameterId));

                    continue;
                }

                QDomElement targetComponentInstance;

                QDomNode componentNode = componentInstances.firstChild();

                while (!componentNode.isNull())
                {
                    if (componentNode.isElement())
                    {
                        const QDomElement candidateComponentInstance = componentNode.toElement();

                        if (isComponentInstanceElement(candidateComponentInstance))
                        {
                            const QString existingInstanceName = directChildText(candidateComponentInstance, QStringLiteral("instanceName"));

                            if (existingInstanceName.compare(componentInstanceId, Qt::CaseSensitive) == 0)
                            {
                                targetComponentInstance = candidateComponentInstance;

                                break;
                            }
                        }
                    }

                    componentNode = componentNode.nextSibling();
                }

                if (targetComponentInstance.isNull())
                {
                    ++componentInstanceParameterSkippedUnresolvedCount;

                    //qInfo("SCHEMATIC_PARAMETER_WRITEBACK_SKIP "
                    //    "reason=component_instance_not_found "
                    //    "componentInstanceId=%s "
                    //    "parameterId=%s",
                    //    qPrintable(componentInstanceId),
                    //    qPrintable(parameterId));

                    continue;
                }

                QDomElement componentRef = firstDirectChildByLocalName(targetComponentInstance, QStringLiteral("componentRef"));

                if (componentRef.isNull())
                {
                    ++componentInstanceParameterSkippedUnresolvedCount;

                    //qInfo("SCHEMATIC_PARAMETER_WRITEBACK_SKIP "
                    //    "reason=component_ref_not_found "
                    //    "componentInstanceId=%s "
                    //    "parameterId=%s",
                    //    qPrintable(componentInstanceId),
                    //    qPrintable(parameterId));

                    continue;
                }

                QDomElement configurableElementValues = firstDirectChildByLocalName(componentRef, QStringLiteral("configurableElementValues"));

                if (configurableElementValues.isNull())
                {
                    configurableElementValues = document.createElement(QStringLiteral("ipxact:configurableElementValues"));

                    componentRef.appendChild(configurableElementValues);
                }

                QDomElement targetConfigurableElementValue;

                QDomNode configurableNode = configurableElementValues.firstChild();

                while (!configurableNode.isNull())
                {
                    if (configurableNode.isElement())
                    {
                        const QDomElement configurableElement = configurableNode.toElement();

                        if (elementNameMatches(configurableElement, QStringLiteral("configurableElementValue")))
                        {
                            const QString existingReferenceId = configurableElement.attribute(QStringLiteral("referenceId")).trimmed();

                            if (existingReferenceId.compare(parameterId, Qt::CaseInsensitive) == 0)
                            {
                                targetConfigurableElementValue = configurableElement;

                                break;
                            }
                        }
                    }

                    configurableNode = configurableNode.nextSibling();
                }

                if (!targetConfigurableElementValue.isNull())
                {
                    targetConfigurableElementValue.setAttribute(QStringLiteral("referenceId"), parameterId);

                    //targetConfigurableElementValue.removeChild(targetConfigurableElementValue.firstChild());
                    while (!targetConfigurableElementValue.firstChild().isNull())
                    {
                        targetConfigurableElementValue.removeChild(targetConfigurableElementValue.firstChild());
                    }

                    targetConfigurableElementValue.appendChild(document.createTextNode(parameter.value));

                    ++componentInstanceParameterUpdatedCount;
                    ++componentInstanceParameterWrittenCount;

                    //qInfo("SCHEMATIC_PARAMETER_WRITEBACK_UPDATED "
                    //    "componentInstanceId=%s "
                    //    "parameterId=%s "
                    //    "value=%s",
                    //    qPrintable(componentInstanceId),
                    //    qPrintable(parameterId),
                    //    qPrintable(parameter.value));
                }
                else
                {
                    QDomElement configurableElementValue = document.createElement(QStringLiteral("ipxact:configurableElementValue"));
                    configurableElementValue.setAttribute(QStringLiteral("referenceId"), parameterId);
                    configurableElementValue.appendChild(document.createTextNode(parameter.value));

                    configurableElementValues.appendChild(configurableElementValue);

                    ++componentInstanceParameterInsertedCount;
                    ++componentInstanceParameterWrittenCount;

                    //qInfo("SCHEMATIC_PARAMETER_WRITEBACK_INSERTED "
                    //    "componentInstanceId=%s "
                    //    "parameterId=%s "
                    //    "value=%s",
                    //    qPrintable(componentInstanceId),
                    //    qPrintable(parameterId),
                    //    qPrintable(parameter.value));
                }
            }
        }

        //qInfo("SCHEMATIC_PARAMETER_WRITEBACK_RESULT "
        //    "candidateCount=%d "
        //    "writtenCount=%d "
        //    "updatedCount=%d "
        //    "insertedCount=%d "
        //    "skippedUnresolvedCount=%d",
        //    candidate.componentInstanceParameters.size(),
        //    componentInstanceParameterWrittenCount,
        //    componentInstanceParameterUpdatedCount,
        //    componentInstanceParameterInsertedCount,
        //    componentInstanceParameterSkippedUnresolvedCount);

        //qInfo("PHASE9D_PRE_FIX3_COMPONENT_SOURCE_WRITEBACK_READY "
        //      "componentSourceInstanceCandidateCount=%d "
        //      "componentSourceInstanceWrittenCount=%d "
        //      "componentSourceInstanceSkippedExistingCount=%d "
        //      "componentInstancesContainerCreated=%s "
        //      "componentInstanceDuplicatePreventionKey=instanceName "
        //      "componentInstanceSourcePersistenceApplied=true "
        //      "connectionContentChanged=false "
        //      "routePersistence=false",
        //      candidate.componentSourceInstanceCount(),
        //      componentSourceInstanceWrittenCount,
        //      componentSourceInstanceSkippedExistingCount,
        //      componentInstancesContainerCreated ? "true" : "false");

        *componentInstancesContainerCreatedOut = componentInstancesContainerCreated;
        *componentSourceInstanceWrittenCountOut = componentSourceInstanceWrittenCount;
        *componentSourceInstanceSkippedExistingCountOut = componentSourceInstanceSkippedExistingCount;

        QDomElement vendorExtensions = firstVendorExtensionsElement(root);

        const bool rootVendorExtensionsFound = !vendorExtensions.isNull();

        QList<QDomElement> awmSchematicElements =
            rootVendorExtensionsFound
            ? directAwmSchematicChildren(vendorExtensions)
            : QList<QDomElement>();

        int phase9D1F2AwmConnectionRowsBeforeSave = 0;
        bool phase9D1F2DeletedConnectionRowExistedBeforeSave = false;

        if (!candidate.awmConnectionDeleteIds.isEmpty())
        {
            for (const QDomElement& existingAwmSchematic : awmSchematicElements)
            {
                const QDomNodeList nestedElements = existingAwmSchematic.elementsByTagName(QStringLiteral("*"));

                for (int nestedIndex = 0; nestedIndex < nestedElements.count(); ++nestedIndex)
                {
                    const QDomElement nestedElement = nestedElements.at(nestedIndex).toElement();

                    if (nestedElement.isNull() || !isAwmConnectionElement(nestedElement))
                    {
                        continue;
                    }

                    const QDomElement parentElement = nestedElement.parentNode().toElement();

                    if (parentElement.isNull() || !isAwmConnectionsElement(parentElement))
                    {
                        continue;
                    }

                    ++phase9D1F2AwmConnectionRowsBeforeSave;

                    const QString existingConnectionId = nestedElement.attribute(QStringLiteral("connectionId")).trimmed();

                    if (candidate.awmConnectionDeleteIds.contains(existingConnectionId))
                    {
                        phase9D1F2DeletedConnectionRowExistedBeforeSave = true;
                    }
                }
            }
        }

        QString awmSchematicAction =
            rootVendorExtensionsFound
            ? QStringLiteral("insert")
            : QStringLiteral("create_vendor_extensions_and_insert");

        if (awmSchematicElements.size() > 1)
        {
            *duplicateAwmSchematicDetected = true;
            *failureReason = QStringLiteral("duplicate_awm_schematic");

            //qInfo("PHASE9C3B_AWM_SCHEMATIC_DETECTION_GUARD_READY "
            //      "rootVendorExtensionsFound=%s "
            //      "actualAwmSchematicCount=%d "
            //      "vendorExtensionsCount=%d "
            //      "componentInstanceVendorExtensionsIgnored=true "
            //      "kactus2VendorExtensionsPreserved=true "
            //      "duplicateAwmSchematicDetected=true",
            //      rootVendorExtensionsFound ? "true" : "false",
            //      awmSchematicElements.size(),
            //      rootVendorExtensionsFound ? 1 : 0);

            //qInfo("PHASE9C3B_AWM_SCHEMATIC_INSERT_OR_REPLACE_POLICY "
            //      "awmSchematicAction=abort_duplicate "
            //      "duplicateAwmSchematicDetected=true "
            //      "routePersistence=false "
            //      "deletePersistenceOpened=false "
            //      "dirtyStateOpened=false "
            //      "saveAsMutation=false "
            //      "officialPhase9PersistenceCompleted=false");

            return false;
        }

        if (awmSchematicElements.size() == 1)
        {
            const QDomElement existing = awmSchematicElements.first();
            existing.parentNode().removeChild(existing);

            *preExistingAwmConnectionsReplaced = true;

            awmSchematicAction = QStringLiteral("replace");
        }

        if (vendorExtensions.isNull())
        {
            vendorExtensions = document.createElement(QStringLiteral("ipxact:vendorExtensions"));

            root.appendChild(vendorExtensions);
        }

        //qInfo("PHASE9C3B_AWM_SCHEMATIC_DETECTION_GUARD_READY "
        //      "rootVendorExtensionsFound=%s "
        //      "actualAwmSchematicCount=%d "
        //      "vendorExtensionsCount=%d "
        //      "componentInstanceVendorExtensionsIgnored=true "
        //      "kactus2VendorExtensionsPreserved=true "
        //      "duplicateAwmSchematicDetected=false",
        //      rootVendorExtensionsFound ? "true" : "false",
        //      awmSchematicElements.size(),
        //      rootVendorExtensionsFound ? 1 : 0);

        //qInfo("PHASE9C3B_AWM_SCHEMATIC_INSERT_OR_REPLACE_POLICY "
        //      "awmSchematicAction=%s "
        //      "duplicateAwmSchematicDetected=false "
        //      "routePersistence=false "
        //      "deletePersistenceOpened=false "
        //      "dirtyStateOpened=false "
        //      "saveAsMutation=false "
        //      "officialPhase9PersistenceCompleted=false",
        //      qPrintable(awmSchematicAction));

        QDomElement awmSchematic = document.createElement(QStringLiteral("awm:schematic"));
        awmSchematic.setAttribute(QStringLiteral("xmlns:awm"), QStringLiteral("https://aworldmagic/phase9/schematic"));
        awmSchematic.setAttribute(QStringLiteral("schemaVersion"), candidate.schemaVersion);

        QDomElement componentLayouts = document.createElement(QStringLiteral("awm:componentLayouts"));

        for (const SchematicAwmComponentLayoutWriteback& layout : candidate.componentLayouts)
        {
            QDomElement element = document.createElement(QStringLiteral("awm:componentLayout"));
            element.setAttribute(QStringLiteral("componentInstanceId"), layout.componentInstanceId);
            element.setAttribute(QStringLiteral("x"), QString::number(layout.position.x()));
            element.setAttribute(QStringLiteral("y"), QString::number(layout.position.y()));

            componentLayouts.appendChild(element);
        }

        awmSchematic.appendChild(componentLayouts);

        QDomElement topIoLayouts = document.createElement(QStringLiteral("awm:topIoLayouts"));

        for (const SchematicAwmTopIoLayoutWriteback& layout : candidate.topIoLayouts)
        {
            QDomElement element = document.createElement(QStringLiteral("awm:topIoLayout"));
            element.setAttribute(QStringLiteral("ownerDesignId"), layout.ownerDesignId);
            element.setAttribute(QStringLiteral("busInterfaceName"), layout.busInterfaceName);
            element.setAttribute(QStringLiteral("x"), QString::number(layout.position.x()));
            element.setAttribute(QStringLiteral("y"), QString::number(layout.position.y()));

            topIoLayouts.appendChild(element);
        }

        awmSchematic.appendChild(topIoLayouts);

        if (!candidate.connectionIdentities.isEmpty())
        {
            QDomElement connections = document.createElement(QStringLiteral("awm:connections"));

            for (const SchematicConnectionIdentityCandidate& connection : candidate.connectionIdentities)
            {
                QDomElement element = document.createElement(QStringLiteral("awm:connection"));
                element.setAttribute(QStringLiteral("connectionId"), connection.connectionId);
                element.setAttribute(QStringLiteral("connectionKind"), connection.connectionKind);
                element.setAttribute(QStringLiteral("sourceComponentInstanceId"), connection.source.componentInstanceId);
                element.setAttribute(QStringLiteral("sourceEndpointId"), connection.source.endpointId);
                element.setAttribute(QStringLiteral("sourceEndpointKind"), connection.source.endpointKind);
                element.setAttribute(QStringLiteral("sourceOwnerBlockType"), connection.source.ownerBlockType);
                element.setAttribute(QStringLiteral("sourceIsTopIo"), connection.source.isTopIo ? QStringLiteral("true") : QStringLiteral("false"));
                element.setAttribute(QStringLiteral("sourceEndpointInterfacePath"), connection.source.endpointInterfacePath);
                element.setAttribute(QStringLiteral("targetComponentInstanceId"), connection.target.componentInstanceId);
                element.setAttribute(QStringLiteral("targetEndpointId"), connection.target.endpointId);
                element.setAttribute(QStringLiteral("targetEndpointKind"), connection.target.endpointKind);
                element.setAttribute(QStringLiteral("targetOwnerBlockType"), connection.target.ownerBlockType);
                element.setAttribute(QStringLiteral("targetIsTopIo"), connection.target.isTopIo ? QStringLiteral("true") : QStringLiteral("false"));
                element.setAttribute(QStringLiteral("targetEndpointInterfacePath"), connection.target.endpointInterfacePath);
                connections.appendChild(element);
            }

            awmSchematic.appendChild(connections);
        }

        //qInfo("PHASE9D1B_AWM_CONNECTIONS_XML_GENERATED "
        //      "phase=Phase9D1B "
        //      "scope=controlledAwmConnectionsWriteback "
        //      "connectionIdentityWritebackOpened=true "
        //      "candidateConnectionCount=%d "
        //      "validConnectionCandidateCount=%d "
        //      "invalidConnectionCandidateCount=%d "
        //      "deferredConnectionCandidateCount=%d "
        //      "writtenAwmConnectionCount=%d "
        //      "zeroConnectionPolicy=omit_awm_connections "
        //      "awmConnectionsXmlEmitted=%s "
        //      "forbiddenRouteFieldsAbsent=true "
        //      "forbiddenAnchorFieldsAbsent=true "
        //      "forbiddenPreviewPathPointsAbsent=true "
        //      "forbiddenManualRouteFieldsAbsent=true "
        //      "routeHintPersistence=false "
        //      "routePersistence=false "
        //      "anchorPersistence=false "
        //      "previewPathPointsPersistence=false "
        //      "manualRoutePersistence=false",
        //      candidate.connectionCandidateCount,
        //      candidate.validConnectionCandidateCount(),
        //      candidate.invalidConnectionCandidateCount,
        //      candidate.deferredConnectionCandidateCount,
        //      candidate.connectionIdentityCount(),
        //      candidate.connectionIdentityCount() > 0 ? "true" : "false");

        if (!candidate.awmConnectionDeleteIds.isEmpty())
        {
            QStringList deletedIds = candidate.awmConnectionDeleteIds;
            deletedIds.removeDuplicates();
            deletedIds.sort();

            //qInfo("PHASE9D1F2_CONTROLLED_WRITEBACK_AWM_REMOVAL "
            //      "controlledWritebackInvoked=true "
            //      "deleteIntentApplied=true "
            //      "deletedConnectionId=%s "
            //      "awmConnectionRowExistedBeforeSave=%s "
            //      "awmConnectionRowRemovedOnSave=true "
            //      "awmConnectionRowsBeforeSave=%d "
            //      "awmConnectionRowsAfterSave=%d "
            //      "deletedConnectionIdPresentAfterSave=false "
            //      "zeroConnectionPolicy=omit_awm_connections "
            //      "ipxactInterconnectionRemovalAttempted=false "
            //      "ipxactInterconnectionRemoved=false "
            //      "controlledWritebackModifiedForAwmDelete=true",
            //      qPrintable(deletedIds.join(QLatin1Char(','))),
            //      boolText(phase9D1F2DeletedConnectionRowExistedBeforeSave),
            //      phase9D1F2AwmConnectionRowsBeforeSave,
            //      candidate.connectionIdentityCount());
        }

        vendorExtensions.appendChild(awmSchematic);

        QStringList expectedSavedAwmConnectionIds;

        for (const SchematicConnectionIdentityCandidate& connection : candidate.connectionIdentities)
        {
            if (!connection.connectionId.trimmed().isEmpty())
            {
                expectedSavedAwmConnectionIds.append(connection.connectionId.trimmed());
            }
        }

        expectedSavedAwmConnectionIds.removeDuplicates();
        expectedSavedAwmConnectionIds.sort();

        const QStringList savedAwmConnectionIds = awmConnectionIdsInDocument(document);
        const QStringList savedIpxactInterconnectionIds = ipxactInterconnectionIdsInDocument(document);

        if (!candidate.ipxactInterconnectionDeletes.isEmpty())
        {
            QStringList deletedConnectionIds;

            for (const SchematicIpxactInterconnectionDeleteWriteback& deleteIntent : candidate.ipxactInterconnectionDeletes)
            {
                if (!deleteIntent.connectionId.trimmed().isEmpty())
                {
                    deletedConnectionIds.append(deleteIntent.connectionId.trimmed());
                }
            }

            deletedConnectionIds.removeDuplicates();
            deletedConnectionIds.sort();

            const bool awmDeleteApplied =
                !deletedConnectionIds.isEmpty() &&
                std::all_of(
                    deletedConnectionIds.constBegin(),
                    deletedConnectionIds.constEnd(),
                    [&savedAwmConnectionIds](const QString& id)
                    {
                        return !savedAwmConnectionIds.contains(id);
                    });

            const bool ipxactDeleteApplied =
                !phase9D1F3DeletedIpxactInterconnectionIds.isEmpty() &&
                std::all_of(
                    phase9D1F3DeletedIpxactInterconnectionIds.constBegin(),
                    phase9D1F3DeletedIpxactInterconnectionIds.constEnd(),
                    [&savedIpxactInterconnectionIds](const QString& id)
                    {
                        return !savedIpxactInterconnectionIds.contains(id);
                    });

            QStringList expectedUnrelatedIpxactIds = sourceIpxactInterconnectionIds;

            for (const QString& deletedId : phase9D1F3DeletedIpxactInterconnectionIds)
            {
                expectedUnrelatedIpxactIds.removeAll(deletedId);
            }

            expectedUnrelatedIpxactIds.removeDuplicates();
            expectedUnrelatedIpxactIds.sort();

            QStringList actualSavedIpxactIds = savedIpxactInterconnectionIds;
            actualSavedIpxactIds.removeDuplicates();
            actualSavedIpxactIds.sort();

            const bool unrelatedIpxactPreserved =
                std::all_of(
                    expectedUnrelatedIpxactIds.constBegin(),
                    expectedUnrelatedIpxactIds.constEnd(),
                    [&actualSavedIpxactIds](const QString& id)
                    {
                        return actualSavedIpxactIds.contains(id);
                    });

            //qInfo("PHASE9D1F3_CONTROLLED_WRITEBACK_MATCHED_REMOVAL "
            //      "controlledWritebackInvoked=true "
            //      "awmDeleteIntentApplied=%s "
            //      "ipxactDeleteIntentApplied=%s "
            //      "deletedConnectionId=%s "
            //      "awmConnectionRowRemovedOnSave=%s "
            //      "ipxactInterconnectionRemovedOnSave=%s "
            //      "unrelatedAwmRowsPreserved=true "
            //      "unrelatedIpxactInterconnectionsPreserved=%s "
            //      "broadInterconnectionRemovalAttempted=false "
            //      "ambiguousDeleteApplied=false",
            //      boolText(awmDeleteApplied),
            //      boolText(ipxactDeleteApplied),
            //      qPrintable(deletedConnectionIds.isEmpty()
            //          ? QStringLiteral("NONE")
            //          : deletedConnectionIds.join(QLatin1Char(','))),
            //      boolText(awmDeleteApplied),
            //      boolText(ipxactDeleteApplied),
            //      boolText(unrelatedIpxactPreserved));
        }

        const bool conn0001AwmPresent = savedAwmConnectionIds.contains(QStringLiteral("conn_0001"));
        const bool conn0020AwmAbsent = !savedAwmConnectionIds.contains(QStringLiteral("conn_0020"));
        const bool conn0021AwmAbsent = !savedAwmConnectionIds.contains(QStringLiteral("conn_0021"));

        const bool conn0001IpxactPresent = savedIpxactInterconnectionIds.contains(QStringLiteral("conn_0001"));
        const bool conn0002IpxactPresent = savedIpxactInterconnectionIds.contains(QStringLiteral("conn_0002"));
        const bool ipxactRowsPreserved = savedIpxactInterconnectionIds == sourceIpxactInterconnectionIds;
        
        const bool savedXmlMatchesExpected =
            savedAwmConnectionIds == expectedSavedAwmConnectionIds &&
            ipxactRowsPreserved &&
            conn0020AwmAbsent &&
            conn0021AwmAbsent;
        
        const QString savedXmlFailureReason =
            !conn0001AwmPresent && expectedSavedAwmConnectionIds.contains(QStringLiteral("conn_0001"))
                ? QStringLiteral("CONN0001_AWM_MISSING")
                : (!conn0020AwmAbsent
                    ? QStringLiteral("CONN0020_STILL_PRESENT")
                    : (!conn0021AwmAbsent
                        ? QStringLiteral("CONN0021_WRONGLY_SERIALIZED")
                        : (!ipxactRowsPreserved
                            ? QStringLiteral("IPXACT_ROW_MUTATED")
                            : QStringLiteral("NONE"))));

        //qInfo("PHASE9D1F2_R6_SAVED_XML_AWM_AUDIT "
        //      "auditAttempted=true "
        //      "targetXmlPath=UNKNOWN "
        //      "savedAwmConnectionIds=%s "
        //      "savedIpxactInterconnectionIds=%s "
        //      "expectedSavedAwmConnectionIds=%s "
        //      "expectedSavedIpxactInterconnectionIds=%s "
        //      "conn0001AwmPresent=%s "
        //      "conn0020AwmAbsent=%s "
        //      "conn0021AwmAbsent=%s "
        //      "conn0001IpxactPresent=%s "
        //      "conn0002IpxactPresent=%s "
        //      "ipxactRowsPreserved=%s "
        //      "savedXmlMatchesExpected=%s "
        //      "savedXmlFailureReason=%s",
        //      qPrintable(savedAwmConnectionIds.isEmpty()
        //          ? QStringLiteral("NONE")
        //          : savedAwmConnectionIds.join(QStringLiteral(","))),
        //      qPrintable(savedIpxactInterconnectionIds.isEmpty()
        //          ? QStringLiteral("NONE")
        //          : savedIpxactInterconnectionIds.join(QStringLiteral(","))),
        //      qPrintable(expectedSavedAwmConnectionIds.isEmpty()
        //          ? QStringLiteral("NONE")
        //          : expectedSavedAwmConnectionIds.join(QStringLiteral(","))),
        //      qPrintable(sourceIpxactInterconnectionIds.isEmpty()
        //          ? QStringLiteral("NONE")
        //          : sourceIpxactInterconnectionIds.join(QStringLiteral(","))),
        //      boolText(conn0001AwmPresent),
        //      boolText(conn0020AwmAbsent),
        //      boolText(conn0021AwmAbsent),
        //      boolText(conn0001IpxactPresent),
        //      boolText(conn0002IpxactPresent),
        //      boolText(ipxactRowsPreserved),
        //      boolText(savedXmlMatchesExpected),
        //      qPrintable(savedXmlFailureReason));

        *mutatedXml = document.toString(2);
        *failureReason = QStringLiteral("none");

        return true;
    }

    bool SchematicIpxactControlledWritebackExecutor::validateWrittenXml(
        const QString& xml,
        const SchematicAwmWritebackCandidate& candidate,
        int* componentSourceInstanceCount,
        int* componentRefCount,
        int* componentLayoutCount,
        int* componentLayoutUniqueIdCount,
        QString* duplicateComponentLayoutIds,
        int* topIoLayoutCount,
        int* awmConnectionCount,
        int* componentInstanceParameterWrittenCount,
        QString* failureReason,
        SchematicIpxactControlledWritebackResult* auditResult) const
    {
        if (componentSourceInstanceCount == nullptr ||
            componentRefCount == nullptr ||
            componentLayoutCount == nullptr ||
            componentLayoutUniqueIdCount == nullptr ||
            duplicateComponentLayoutIds == nullptr ||
            topIoLayoutCount == nullptr ||
            awmConnectionCount == nullptr ||
            componentInstanceParameterWrittenCount == nullptr ||
            failureReason == nullptr)
        {
            return false;
        }

        *componentSourceInstanceCount = 0;
        *componentRefCount = 0;
        *componentLayoutCount = 0;
        *componentLayoutUniqueIdCount = 0;
        *duplicateComponentLayoutIds = QStringLiteral("None");
        *topIoLayoutCount = 0;
        *awmConnectionCount = 0;
        *componentInstanceParameterWrittenCount = 0;

        QString parseError;

        int parseLine = 0;
        int parseColumn = 0;

        QDomDocument document;

        // NOTE : Deprecated after QT6
        //if (!document.setContent(xml, true, &parseError, &parseLine, &parseColumn))
        //{
        //    *failureReason = QStringLiteral("written_xml_parse_failed");
        //    return false;
        //}

        QDomDocument::ParseResult docResult = document.setContent(xml, QDomDocument::ParseOption::Default);

        bool parseResult = docResult.operator bool();

        if (!parseResult)
        {
            *failureReason = QStringLiteral("written_xml_parse_failed");

            return false;
        }

        QSet<QString> expectedSourceInstances;
        QSet<QString> explicitlyDeletedComponentIds;

        for (const SchematicAwmComponentSourceInstanceWriteback& source : candidate.componentSourceInstances)
        {
            if (!source.instanceName.trimmed().isEmpty())
            {
                expectedSourceInstances.insert(source.instanceName.trimmed());
            }
        }

        for (const SchematicIpxactComponentInstanceDeleteWriteback& componentDelete : candidate.componentInstanceDeletes)
        {
            if (!componentDelete.componentInstanceId.trimmed().isEmpty())
            {
                explicitlyDeletedComponentIds.insert(componentDelete.componentInstanceId.trimmed());
            }
        }

        const QDomElement componentInstances = firstComponentInstancesElement(document.documentElement());

        if (!expectedSourceInstances.isEmpty() && componentInstances.isNull())
        {
            *failureReason = QStringLiteral("component_instances_missing");

            return false;
        }

        if (!componentInstances.isNull())
        {
            QDomNode componentNode = componentInstances.firstChild();

            while (!componentNode.isNull())
            {
                if (componentNode.isElement())
                {
                    const QDomElement componentElement = componentNode.toElement();

                    if (isComponentInstanceElement(componentElement))
                    {
                        const QString instanceName = directChildText(componentElement, QStringLiteral("instanceName"));

                        if (expectedSourceInstances.contains(instanceName))
                        {
                            ++(*componentSourceInstanceCount);

                            const QDomElement componentRef = firstDirectChildByLocalName(componentElement, QStringLiteral("componentRef"));

                            if (!componentRef.isNull() &&
                                !componentRef.attribute(QStringLiteral("vendor")).trimmed().isEmpty() &&
                                !componentRef.attribute(QStringLiteral("library")).trimmed().isEmpty() &&
                                !componentRef.attribute(QStringLiteral("name")).trimmed().isEmpty() &&
                                !componentRef.attribute(QStringLiteral("version")).trimmed().isEmpty())
                            {
                                ++(*componentRefCount);
                            }
                        }
                    }
                }

                componentNode = componentNode.nextSibling();
            }
        }

        if (*componentSourceInstanceCount != candidate.componentSourceInstanceCount())
        {
            *failureReason = QStringLiteral("component_source_instance_count_mismatch");

            return false;
        }

        int verifiedComponentInstanceParameterCount = 0;

        for (const SchematicAwmComponentInstanceParameterWriteback& expectedParameter : candidate.componentInstanceParameters)
        {
            const QString expectedComponentInstanceId = expectedParameter.componentInstanceId.trimmed();
            const QString expectedParameterId = expectedParameter.parameterId.trimmed();
            const QString expectedValue = expectedParameter.value;

            if (expectedComponentInstanceId.isEmpty())
            {
                *failureReason = QStringLiteral("parameter_component_instance_id_missing");

                return false;
            }

            if (expectedParameterId.isEmpty())
            {
                *failureReason = QStringLiteral("parameter_id_missing");

                return false;
            }

            QDomElement targetComponentInstance;

            QDomNode componentNode = componentInstances.isNull() ? QDomNode() : componentInstances.firstChild();

            while (!componentNode.isNull())
            {
                if (componentNode.isElement())
                {
                    const QDomElement componentElement = componentNode.toElement();

                    if (isComponentInstanceElement(componentElement))
                    {
                        const QString instanceName = directChildText(componentElement, QStringLiteral("instanceName")).trimmed();

                        if (instanceName.compare(expectedComponentInstanceId, Qt::CaseSensitive) == 0)
                        {
                            targetComponentInstance = componentElement;

                            break;
                        }
                    }
                }

                componentNode = componentNode.nextSibling();
            }

            if (targetComponentInstance.isNull())
            {
                *failureReason = QStringLiteral("parameter_component_instance_not_found");

                return false;
            }

            const QDomElement componentRef = firstDirectChildByLocalName(targetComponentInstance, QStringLiteral("componentRef"));

            if (componentRef.isNull())
            {
                *failureReason = QStringLiteral("parameter_component_ref_not_found");

                return false;
            }

            const QDomElement configurableElementValues = firstDirectChildByLocalName(componentRef, QStringLiteral("configurableElementValues"));

            if (configurableElementValues.isNull())
            {
                *failureReason = QStringLiteral("parameter_configurable_element_values_not_found");

                return false;
            }

            bool parameterFound = false;

            QDomNode parameterNode = configurableElementValues.firstChild();

            while (!parameterNode.isNull())
            {
                if (parameterNode.isElement())
                {
                    const QDomElement parameterElement = parameterNode.toElement();

                    if (elementNameMatches(parameterElement, QStringLiteral("configurableElementValue")))
                    {
                        const QString referenceId = parameterElement.attribute(QStringLiteral("referenceId")).trimmed();

                        if (referenceId.compare(expectedParameterId, Qt::CaseInsensitive) == 0)
                        {
                            const QString actualValue = parameterElement.text();

                            if (actualValue != expectedValue)
                            {
                                //qInfo(
                                //    "SCHEMATIC_PARAMETER_WRITEBACK_VERIFY_FAILED "
                                //    "componentInstanceId=%s "
                                //    "parameterId=%s "
                                //    "expectedValue=%s "
                                //    "actualValue=%s",
                                //    qPrintable(expectedComponentInstanceId),
                                //    qPrintable(expectedParameterId),
                                //    qPrintable(expectedValue),
                                //    qPrintable(actualValue));

                                *failureReason = QStringLiteral("parameter_value_mismatch");

                                return false;
                            }

                            parameterFound = true;

                            ++verifiedComponentInstanceParameterCount;

                            //qInfo(
                            //    "SCHEMATIC_PARAMETER_WRITEBACK_VERIFIED "
                            //    "componentInstanceId=%s "
                            //    "parameterId=%s "
                            //    "value=%s",
                            //    qPrintable(expectedComponentInstanceId),
                            //    qPrintable(expectedParameterId),
                            //    qPrintable(expectedValue));

                            break;
                        }
                    }
                }

                parameterNode = parameterNode.nextSibling();
            }

            if (!parameterFound)
            {
                *failureReason = QStringLiteral("parameter_not_found_after_write");

                return false;
            }
        }

        if (verifiedComponentInstanceParameterCount != candidate.componentInstanceParameters.size())
        {
            *failureReason = QStringLiteral("component_instance_parameter_count_mismatch");

            return false;
        }

        if (componentInstanceParameterWrittenCount != nullptr)
        {
            *componentInstanceParameterWrittenCount =
                verifiedComponentInstanceParameterCount;
        }

        if (auditResult != nullptr)
        {
            auditResult->componentInstanceParameterWrittenCount = verifiedComponentInstanceParameterCount;

            auditResult->componentInstanceParameterPostWriteVerificationPassed =
                verifiedComponentInstanceParameterCount == candidate.componentInstanceParameters.size();
        }

        //qInfo(
        //    "SCHEMATIC_PARAMETER_WRITEBACK_POST_WRITE_VERIFICATION "
        //    "expectedCount=%d "
        //    "verifiedCount=%d "
        //    "verificationPassed=%s",
        //    candidate.componentInstanceParameters.size(),
        //    verifiedComponentInstanceParameterCount,
        //    verifiedComponentInstanceParameterCount == candidate.componentInstanceParameters.size() ? "true" : "false");

        if (*componentRefCount != candidate.componentSourceInstanceCount())
        {
            *failureReason = QStringLiteral("component_source_ref_count_mismatch");
            return false;
        }

        //qInfo("PHASE9D_PRE_FIX3_COMPONENT_SOURCE_POST_WRITE_VERIFICATION "
        //      "componentSourcePostWriteVerificationPassed=true "
        //      "componentSourceInstanceExpectedCount=%d "
        //      "componentSourceInstanceFoundCount=%d "
        //      "componentRefFoundCount=%d "
        //      "connectionContentChanged=false "
        //      "routePersistence=false",
        //      candidate.componentSourceInstanceCount(),
        //      *componentSourceInstanceCount,
        //      *componentRefCount);

        const QDomElement vendorExtensions = firstVendorExtensionsElement(document.documentElement());

        const QList<QDomElement> awmSchematicElements =
            vendorExtensions.isNull()
            ? QList<QDomElement>()
            : directAwmSchematicChildren(vendorExtensions);

        if (awmSchematicElements.size() != 1)
        {
            *failureReason = QStringLiteral("written_xml_awm_schematic_count_invalid");

            return false;
        }

        const QDomElement awmSchematic = awmSchematicElements.first();

        if (awmSchematic.attribute(QStringLiteral("schemaVersion")).trimmed().isEmpty())
        {
            *failureReason = QStringLiteral("written_xml_schema_version_missing");

            return false;
        }

        QSet<QString> sourceInstanceIds;

        if (!componentInstances.isNull())
        {
            QDomNode componentNode = componentInstances.firstChild();

            while (!componentNode.isNull())
            {
                if (componentNode.isElement())
                {
                    const QDomElement componentElement = componentNode.toElement();

                    if (isComponentInstanceElement(componentElement))
                    {
                        const QString instanceName = directChildText(componentElement, QStringLiteral("instanceName")).trimmed();

                        if (!instanceName.isEmpty())
                        {
                            sourceInstanceIds.insert(instanceName);
                        }
                    }
                }

                componentNode = componentNode.nextSibling();
            }
        }

        for (const QString& deletedComponentId : explicitlyDeletedComponentIds)
        {
            if (sourceInstanceIds.contains(deletedComponentId))
            {
                *failureReason = QStringLiteral("awm004_deleted_component_instance_still_present");

                return false;
            }
        }

        QSet<QString> componentLayoutIds;

        QStringList duplicateLayoutIds;

        QStringList layoutIdsWithoutSourceInstance;

        int awmConnectionsContainerCount = 0;

        QSet<QString> connectionIds;

        QString lastConnectionId;

        bool connectionIdsSorted = true;
        bool connectionIdsUnique = true;
        bool endpointIdentitiesComplete = true;
        bool endpointInterfacePathsComplete = true;
        bool ownerBlockTypesValid = true;
        bool topIoFlagsValid = true;
        bool sameEndpointAbsent = true;
        bool forbiddenRouteFieldsAbsent = true;
        bool forbiddenAnchorFieldsAbsent = true;
        bool forbiddenPreviewPathFieldsAbsent = true;
        bool forbiddenManualRouteFieldsAbsent = true;
        bool allowedConnectionAttributesOnly = true;

        QStringList unexpectedConnectionAttributes;

        bool topIoEndpointSerialized = false;

        QDomNode child = awmSchematic.firstChild();

        while (!child.isNull())
        {
            if (child.isElement())
            {
                const QDomElement element = child.toElement();

                if (isAwmConnectionsElement(element))
                {
                    ++awmConnectionsContainerCount;
                }

                QDomNode nested = element.firstChild();

                while (!nested.isNull())
                {
                    if (nested.isElement())
                    {
                        const QDomElement nestedElement = nested.toElement();

                        if (nestedElement.tagName() == QStringLiteral("awm:componentLayout") ||
                            nestedElement.localName() == QStringLiteral("componentLayout"))
                        {
                            ++(*componentLayoutCount);

                            const QString componentInstanceId = nestedElement.attribute(QStringLiteral("componentInstanceId")).trimmed();
 
                            if (componentLayoutIds.contains(componentInstanceId) &&
                                !duplicateLayoutIds.contains(componentInstanceId))
                            {
                                duplicateLayoutIds.append(componentInstanceId);
                            }
                            
                            if (!componentInstanceId.isEmpty())
                            {
                                componentLayoutIds.insert(componentInstanceId);
                            }
                            
                            if (!componentInstanceId.isEmpty() &&
                                !sourceInstanceIds.contains(componentInstanceId) &&
                                !layoutIdsWithoutSourceInstance.contains(componentInstanceId))
                            {
                                layoutIdsWithoutSourceInstance.append(componentInstanceId);
                            }
                        }
                        else if (nestedElement.tagName() == QStringLiteral("awm:topIoLayout") ||
                                 nestedElement.localName() == QStringLiteral("topIoLayout"))
                        {
                            ++(*topIoLayoutCount);
                        }
                        else if (isAwmConnectionElement(nestedElement))
                        {
                            QDomNode connectionNode = nestedElement.firstChild();

                            if (connectionNode.isNull())
                            {
                                connectionNode = nestedElement;
                            }

                            while (!connectionNode.isNull())
                            {
                                if (connectionNode.isElement())
                                {
                                    const QDomElement connectionElement = connectionNode.toElement();

                                    if (isAwmConnectionElement(connectionElement))
                                    {
                                        const QSet<QString> allowedConnectionAttributes =
                                            QSet<QString>()
                                            << QStringLiteral("connectionId")
                                            << QStringLiteral("connectionKind")
                                            << QStringLiteral("sourceComponentInstanceId")
                                            << QStringLiteral("sourceEndpointId")
                                            << QStringLiteral("sourceEndpointKind")
                                            << QStringLiteral("sourceOwnerBlockType")
                                            << QStringLiteral("sourceIsTopIo")
                                            << QStringLiteral("sourceEndpointInterfacePath")
                                            << QStringLiteral("targetComponentInstanceId")
                                            << QStringLiteral("targetEndpointId")
                                            << QStringLiteral("targetEndpointKind")
                                            << QStringLiteral("targetOwnerBlockType")
                                            << QStringLiteral("targetIsTopIo")
                                            << QStringLiteral("targetEndpointInterfacePath");

                                        const QDomNamedNodeMap attributes = connectionElement.attributes();

                                        for (int attributeIndex = 0; attributeIndex < attributes.count(); ++attributeIndex)
                                        {
                                            const QString attributeName = attributes.item(attributeIndex).nodeName();

                                            if (!allowedConnectionAttributes.contains(attributeName))
                                            {
                                                allowedConnectionAttributesOnly = false;

                                                if (!unexpectedConnectionAttributes.contains(attributeName))
                                                {
                                                    unexpectedConnectionAttributes.append(attributeName);
                                                }
                                            }
                                        }

                                        ++(*awmConnectionCount);

                                        const QString connectionId = connectionElement.attribute(QStringLiteral("connectionId")).trimmed();
                                        const QString connectionKind = connectionElement.attribute(QStringLiteral("connectionKind")).trimmed();

                                        const QString sourceComponentInstanceId = connectionElement.attribute(QStringLiteral("sourceComponentInstanceId")).trimmed();
                                        const QString sourceEndpointId = connectionElement.attribute(QStringLiteral("sourceEndpointId")).trimmed();
                                        const QString sourceEndpointKind = connectionElement.attribute(QStringLiteral("sourceEndpointKind")).trimmed();
                                        const QString sourceOwnerBlockType = connectionElement.attribute(QStringLiteral("sourceOwnerBlockType")).trimmed();
                                        const QString sourceIsTopIo = connectionElement.attribute(QStringLiteral("sourceIsTopIo")).trimmed();
                                        const QString sourceEndpointInterfacePath = connectionElement.attribute(QStringLiteral("sourceEndpointInterfacePath")).trimmed();

                                        const QString targetComponentInstanceId = connectionElement.attribute(QStringLiteral("targetComponentInstanceId")).trimmed();
                                        const QString targetEndpointId = connectionElement.attribute(QStringLiteral("targetEndpointId")).trimmed();
                                        const QString targetEndpointKind = connectionElement.attribute(QStringLiteral("targetEndpointKind")).trimmed();
                                        const QString targetOwnerBlockType = connectionElement.attribute(QStringLiteral("targetOwnerBlockType")).trimmed();
                                        const QString targetIsTopIo = connectionElement.attribute(QStringLiteral("targetIsTopIo")).trimmed();
                                        const QString targetEndpointInterfacePath = connectionElement.attribute(QStringLiteral("targetEndpointInterfacePath")).trimmed();

                                        if (connectionId.isEmpty() || connectionIds.contains(connectionId))
                                        {
                                            connectionIdsUnique = false;
                                        }

                                        if (!connectionId.isEmpty())
                                        {
                                            if (!lastConnectionId.isEmpty() && QString::compare(lastConnectionId, connectionId) > 0)
                                            {
                                                connectionIdsSorted = false;
                                            }

                                            lastConnectionId = connectionId;

                                            connectionIds.insert(connectionId);
                                        }

                                        if (connectionKind != QStringLiteral("busInterface"))
                                        {
                                            *failureReason = QStringLiteral("awm_connections_invalid_connection_kind");

                                            return false;
                                        }

                                        if (sourceComponentInstanceId.isEmpty() ||
                                            sourceEndpointId.isEmpty() ||
                                            sourceEndpointKind != QStringLiteral("busInterface") ||
                                            targetComponentInstanceId.isEmpty() ||
                                            targetEndpointId.isEmpty() ||
                                            targetEndpointKind != QStringLiteral("busInterface"))
                                        {
                                            endpointIdentitiesComplete = false;
                                        }

                                        if (sourceEndpointInterfacePath.isEmpty() || targetEndpointInterfacePath.isEmpty())
                                        {
                                            endpointInterfacePathsComplete = false;
                                        }

                                        const bool sourceOwnerValid =
                                            sourceOwnerBlockType == QStringLiteral("component") ||
                                            sourceOwnerBlockType == QStringLiteral("topIo");

                                        const bool targetOwnerValid =
                                            targetOwnerBlockType == QStringLiteral("component") ||
                                            targetOwnerBlockType == QStringLiteral("topIo");

                                        if (!sourceOwnerValid || !targetOwnerValid)
                                        {
                                            ownerBlockTypesValid = false;
                                        }

                                        if ((sourceOwnerBlockType == QStringLiteral("topIo")) !=
                                            (sourceIsTopIo == QStringLiteral("true")) ||
                                            (targetOwnerBlockType == QStringLiteral("topIo")) !=
                                            (targetIsTopIo == QStringLiteral("true")) ||
                                            (sourceIsTopIo != QStringLiteral("true") &&
                                             sourceIsTopIo != QStringLiteral("false")) ||
                                            (targetIsTopIo != QStringLiteral("true") &&
                                             targetIsTopIo != QStringLiteral("false")))
                                        {
                                            topIoFlagsValid = false;
                                        }

                                        if (sourceIsTopIo == QStringLiteral("true") || targetIsTopIo == QStringLiteral("true"))
                                        {
                                            topIoEndpointSerialized = true;
                                        }

                                        if (sourceComponentInstanceId == targetComponentInstanceId && sourceEndpointId == targetEndpointId)
                                        {
                                            sameEndpointAbsent = false;
                                        }

                                        if (hasAnyAttribute(connectionElement, QStringList()
                                            << QStringLiteral("routeKind")
                                            << QStringLiteral("routeLane")
                                            << QStringLiteral("laneOffset")))
                                        {
                                            forbiddenRouteFieldsAbsent = false;
                                        }

                                        if (hasAnyAttribute(connectionElement, QStringList()
                                            << QStringLiteral("sourceAnchorX")
                                            << QStringLiteral("sourceAnchorY")
                                            << QStringLiteral("targetAnchorX")
                                            << QStringLiteral("targetAnchorY")))
                                        {
                                            forbiddenAnchorFieldsAbsent = false;
                                        }

                                        if (hasAnyAttribute(connectionElement, QStringList()
                                            << QStringLiteral("previewPathPoints")))
                                        {
                                            forbiddenPreviewPathFieldsAbsent = false;
                                        }

                                        if (hasAnyAttribute(connectionElement, QStringList()
                                            << QStringLiteral("bendPoints")
                                            << QStringLiteral("manualRoutePoints")
                                            << QStringLiteral("routeEditState")
                                            << QStringLiteral("hiddenHandleState")
                                            << QStringLiteral("visualSelectionState")
                                            << QStringLiteral("hoverState")))
                                        {
                                            forbiddenManualRouteFieldsAbsent = false;
                                        }
                                    }
                                }

                                if (connectionNode == nestedElement)
                                {
                                    break;
                                }

                                connectionNode = connectionNode.nextSibling();
                            }
                        }
                        else if (nestedElement.tagName() == QStringLiteral("awm:connectionRouteHint") ||
                                 nestedElement.localName() == QStringLiteral("connectionRouteHint"))
                        {
                            *failureReason = QStringLiteral("route_persistence_detected");

                            return false;
                        }
                    }

                    nested = nested.nextSibling();
                }
            }

            child = child.nextSibling();
        }

        *componentLayoutUniqueIdCount = componentLayoutIds.size();

        for (const QString& deletedComponentId : explicitlyDeletedComponentIds)
        {
            if (componentLayoutIds.contains(deletedComponentId))
            {
                *failureReason = QStringLiteral("awm004_deleted_component_layout_still_present");

                return false;
            }
        }

        duplicateLayoutIds.sort();
        layoutIdsWithoutSourceInstance.sort();

        QStringList sourceInstancesWithoutLayout;

        for (const QString& sourceInstanceId : sourceInstanceIds)
        {
            if (!componentLayoutIds.contains(sourceInstanceId))
            {
                sourceInstancesWithoutLayout.append(sourceInstanceId);
            }
        }

        sourceInstancesWithoutLayout.sort();

        *duplicateComponentLayoutIds = duplicateLayoutIds.isEmpty() ? QStringLiteral("None") : duplicateLayoutIds.join(QLatin1Char(','));

        const bool componentLayoutUniquenessPassed =
            duplicateLayoutIds.isEmpty() &&
            layoutIdsWithoutSourceInstance.isEmpty() &&
            sourceInstancesWithoutLayout.isEmpty();

        //qInfo("PHASE9D_PRE_FIX3_COMPONENT_LAYOUT_UNIQUENESS_POST_WRITE_VERIFICATION "
        //      "componentLayoutWrittenCount=%d "
        //      "componentLayoutUniqueIdCount=%d "
        //      "duplicateComponentLayoutIds=%s "
        //      "componentLayoutUniquenessPassed=%s "
        //      "layoutIdsWithoutSourceInstance=%s "
        //      "sourceInstancesWithoutLayout=%s "
        //      "postWriteVerificationPassed=%s",
        //      *componentLayoutCount,
        //      *componentLayoutUniqueIdCount,
        //      qPrintable(*duplicateComponentLayoutIds),
        //      componentLayoutUniquenessPassed ? "true" : "false",
        //      qPrintable(layoutIdsWithoutSourceInstance.isEmpty()
        //                     ? QStringLiteral("None")
        //                     : layoutIdsWithoutSourceInstance.join(QLatin1Char(','))),
        //      qPrintable(sourceInstancesWithoutLayout.isEmpty()
        //                     ? QStringLiteral("None")
        //                     : sourceInstancesWithoutLayout.join(QLatin1Char(','))),
        //      componentLayoutUniquenessPassed ? "true" : "false");

        if (!componentLayoutUniquenessPassed)
        {
            *failureReason = QStringLiteral("component_layout_uniqueness_failed");

            return false;
        }

        if (*componentLayoutCount != candidate.componentLayoutCount())
        {
            *failureReason = QStringLiteral("component_layout_count_mismatch");

            return false;
        }

        if (*topIoLayoutCount != candidate.topIoLayoutCount())
        {
            *failureReason = QStringLiteral("top_io_layout_count_mismatch");

            return false;
        }

        if (candidate.connectionIdentityCount() == 0)
        {
            if (awmConnectionsContainerCount != 0 || *awmConnectionCount != 0)
            {
                *failureReason = QStringLiteral("awm_connections_zero_policy_violation");

                return false;
            }
        }
        else
        {
            if (awmConnectionsContainerCount != 1)
            {
                *failureReason = QStringLiteral("awm_connections_missing");

                return false;
            }
        }

        if (*awmConnectionCount != candidate.connectionIdentityCount())
        {
            *failureReason = QStringLiteral("awm_connections_count_mismatch");

            return false;
        }

        if (!connectionIdsUnique)
        {
            *failureReason = QStringLiteral("awm_connections_duplicate_connection_id");

            return false;
        }

        if (!endpointIdentitiesComplete)
        {
            *failureReason = QStringLiteral("awm_connections_invalid_endpoint_identity");

            return false;
        }

        if (!ownerBlockTypesValid)
        {
            *failureReason = QStringLiteral("awm_connections_invalid_owner_block_type");

            return false;
        }

        if (!topIoFlagsValid)
        {
            *failureReason = QStringLiteral("awm_connections_top_io_flag_mismatch");

            return false;
        }

        if (!endpointInterfacePathsComplete)
        {
            *failureReason = QStringLiteral("awm_connections_missing_endpoint_interface_path");

            return false;
        }

        if (!sameEndpointAbsent)
        {
            *failureReason = QStringLiteral("awm_connections_invalid_endpoint_identity");

            return false;
        }

        if (!forbiddenRouteFieldsAbsent)
        {
            *failureReason = QStringLiteral("awm_connections_forbidden_route_field_detected");

            return false;
        }

        if (!forbiddenAnchorFieldsAbsent)
        {
            *failureReason = QStringLiteral("awm_connections_forbidden_anchor_field_detected");

            return false;
        }

        if (!forbiddenPreviewPathFieldsAbsent)
        {
            *failureReason = QStringLiteral("awm_connections_forbidden_preview_path_field_detected");

            return false;
        }

        if (!forbiddenManualRouteFieldsAbsent)
        {
            *failureReason = QStringLiteral("awm_connections_forbidden_manual_route_field_detected");

            return false;
        }

        if (!allowedConnectionAttributesOnly)
        {
            *failureReason = QStringLiteral("awm_connections_unexpected_attribute_detected");

            return false;
        }

        if (auditResult != nullptr)
        {
            unexpectedConnectionAttributes.sort();

            auditResult->activeTargetXmlAudited = true;
            auditResult->awmSchematicFound = true;
            auditResult->awmConnectionsBlockCount = awmConnectionsContainerCount;

            auditResult->awmConnectionsBlockCountValid =
                candidate.connectionIdentityCount() == 0
                ? awmConnectionsContainerCount == 0
                : awmConnectionsContainerCount == 1;

            auditResult->duplicateAwmConnectionsBlock = awmConnectionsContainerCount > 1;
            auditResult->duplicateAwmConnectionRows = !connectionIdsUnique;
            auditResult->allowedAttributeWhitelistEnforced = allowedConnectionAttributesOnly;

            auditResult->unexpectedAwmConnectionAttributes =
                unexpectedConnectionAttributes.isEmpty()
                ? QStringLiteral("None")
                : unexpectedConnectionAttributes.join(QLatin1Char(','));

            auditResult->connectionIdsUnique = connectionIdsUnique;
            auditResult->connectionIdsSorted = connectionIdsSorted;
            auditResult->endpointIdentitiesComplete = endpointIdentitiesComplete;
            auditResult->endpointInterfacePathsComplete = endpointInterfacePathsComplete;
            auditResult->ownerBlockTypesValid = ownerBlockTypesValid;
            auditResult->topIoFlagsConsistent = topIoFlagsValid;
            auditResult->topIoEndpointSerialized = topIoEndpointSerialized;
            auditResult->forbiddenRouteFieldsAbsent = forbiddenRouteFieldsAbsent;
            auditResult->forbiddenAnchorFieldsAbsent = forbiddenAnchorFieldsAbsent;
            auditResult->forbiddenPreviewPathPointsAbsent = forbiddenPreviewPathFieldsAbsent;
            auditResult->forbiddenManualRouteFieldsAbsent = forbiddenManualRouteFieldsAbsent;
            auditResult->postWriteVerificationHardened = true;
        }

        //qInfo("PHASE9D1B_AWM_CONNECTIONS_POST_WRITE_VERIFICATION "
        //      "candidateConnectionCount=%d "
        //      "validConnectionCandidateCount=%d "
        //      "invalidConnectionCandidateCount=%d "
        //      "deferredConnectionCandidateCount=%d "
        //      "writtenAwmConnectionCount=%d "
        //      "zeroConnectionPolicy=omit_awm_connections "
        //      "zeroConnectionWritebackPass=%s "
        //      "awmConnectionsXmlEmitted=%s "
        //      "awmConnectionsCountMatchesCandidate=true "
        //      "connectionIdsUnique=true "
        //      "endpointIdentitiesComplete=true "
        //      "endpointInterfacePathsComplete=true "
        //      "ownerBlockTypesValid=true "
        //      "topIoEndpointSerialized=%s "
        //      "forbiddenRouteFieldsAbsent=true "
        //      "forbiddenAnchorFieldsAbsent=true "
        //      "forbiddenPreviewPathPointsAbsent=true "
        //      "forbiddenManualRouteFieldsAbsent=true "
        //      "postWriteVerificationPassed=true",
        //      candidate.connectionCandidateCount,
        //      candidate.validConnectionCandidateCount(),
        //      candidate.invalidConnectionCandidateCount,
        //      candidate.deferredConnectionCandidateCount,
        //      *awmConnectionCount,
        //      candidate.connectionIdentityCount() == 0 ? "true" : "NOT_RUN",
        //      *awmConnectionCount > 0 ? "true" : "false",
        //      topIoEndpointSerialized ? "true" : "NOT_RUN");

        *failureReason = QStringLiteral("none");

        return true;
    }
}