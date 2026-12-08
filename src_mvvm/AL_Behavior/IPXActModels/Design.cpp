#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/Design.h>












namespace AL_Behavior
{
    namespace IPXActModels
    {
        namespace
        {
            QString FormatPortReference(const QSharedPointer<AL_IPXACTModels::PortReference>& portRef)
            {
                if (!portRef) {
                    return QString();
                }

                if (portRef->getComponentRef().isEmpty()) {
                    return portRef->getPortRef();
                }

                return portRef->getComponentRef() + QLatin1Char('/') + portRef->getPortRef();
            }

            QString FormatAdHocConnectionLine(const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection)
            {
                if (!connection) {
                    return QString();
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> internalRefs =
                    connection->getInternalPortReferences();
                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> externalRefs =
                    connection->getExternalPortReferences();

                const bool hasInternal = internalRefs && !internalRefs->isEmpty();
                const bool hasExternal = externalRefs && !externalRefs->isEmpty();
                if (!hasInternal && !hasExternal) {
                    return QString();
                }

                QString line = QStringLiteral("[%1]").arg(connection->name());
                if (hasExternal) {
                    line += QStringLiteral(", external");
                    if (hasInternal) {
                        for (const QSharedPointer<AL_IPXACTModels::PortReference>& portRef : *internalRefs) {
                            line += QStringLiteral(", ") + FormatPortReference(portRef);
                        }
                    }
                }
                else if (hasInternal) {
                    for (const QSharedPointer<AL_IPXACTModels::PortReference>& portRef : *internalRefs) {
                        line += QStringLiteral(", ") + FormatPortReference(portRef);
                    }
                }

                return line;
            }

            bool AdHocConnectionLinksBothInstances(
                const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection,
                const QString& componentInstanceA,
                const QString& componentInstanceB)
            {
                if (!connection || componentInstanceA.isEmpty() || componentInstanceB.isEmpty()) {
                    return false;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> internalRefs =
                    connection->getInternalPortReferences();
                if (!internalRefs || internalRefs->isEmpty()) {
                    return false;
                }

                QSet<QString> componentRefs;
                for (const QSharedPointer<AL_IPXACTModels::PortReference>& portRef : *internalRefs) {
                    if (!portRef) {
                        continue;
                    }

                    const QString componentRef = portRef->getComponentRef();
                    if (!componentRef.isEmpty()) {
                        componentRefs.insert(componentRef);
                    }
                }

                return componentRefs.contains(componentInstanceA) && componentRefs.contains(componentInstanceB);
            }

            bool InternalPortReferenceMatches(
                const QSharedPointer<AL_IPXACTModels::PortReference>& portRef,
                const QString& componentInstance,
                const QString& portName)
            {
                if (!portRef || componentInstance.isEmpty()) {
                    return false;
                }

                if (portRef->getComponentRef() != componentInstance) {
                    return false;
                }

                if (portName.isEmpty()) {
                    return true;
                }

                return portRef->getPortRef() == portName;
            }

            bool AdHocConnectionReferencesComponentInstance(
                const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection,
                const QString& componentInstance)
            {
                if (!connection || componentInstance.isEmpty()) {
                    return false;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> internalRefs =
                    connection->getInternalPortReferences();
                if (!internalRefs) {
                    return false;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortReference>& portRef : *internalRefs) {
                    if (InternalPortReferenceMatches(portRef, componentInstance, QString())) {
                        return true;
                    }
                }

                return false;
            }

            bool AdHocConnectionReferencesPort(
                const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection,
                const QString& componentInstance,
                const QString& portName)
            {
                if (!connection || componentInstance.isEmpty() || portName.isEmpty()) {
                    return false;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> internalRefs =
                    connection->getInternalPortReferences();
                if (!internalRefs) {
                    return false;
                }

                for (const QSharedPointer<AL_IPXACTModels::PortReference>& portRef : *internalRefs) {
                    if (InternalPortReferenceMatches(portRef, componentInstance, portName)) {
                        return true;
                    }
                }

                return false;
            }

            bool AdHocConnectionLinksBothPorts(
                const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection,
                const QString& componentInstanceA,
                const QString& portRefA,
                const QString& componentInstanceB,
                const QString& portRefB)
            {
                if (!connection || componentInstanceA.isEmpty() || portRefA.isEmpty()
                    || componentInstanceB.isEmpty() || portRefB.isEmpty()) {
                    return false;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> internalRefs =
                    connection->getInternalPortReferences();
                if (!internalRefs || internalRefs->isEmpty()) {
                    return false;
                }

                bool hasPortA = false;
                bool hasPortB = false;
                for (const QSharedPointer<AL_IPXACTModels::PortReference>& portRef : *internalRefs) {
                    if (InternalPortReferenceMatches(portRef, componentInstanceA, portRefA)) {
                        hasPortA = true;
                    }
                    if (InternalPortReferenceMatches(portRef, componentInstanceB, portRefB)) {
                        hasPortB = true;
                    }
                }

                return hasPortA && hasPortB;
            }

            QSharedPointer<AL_IPXACTModels::Component> LoadComponentForInstance(
                const QSharedPointer<AL_IPXACTModels::Design>& design,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> libraryHandler,
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
                const QString& componentInstanceName)
            {
                if (!design || componentInstanceName.isEmpty()) {
                    return {};
                }

                const QSharedPointer<AL_IPXACTModels::ComponentInstance> instance =
                    design->findComponentInstance(componentInstanceName);
                if (!instance) {
                    return {};
                }

                const QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef =
                    instance->getComponentRef();
                if (!componentRef || !componentRef->isValid()) {
                    return {};
                }

                const VLNV componentVlnv = *componentRef;
                if (libraryHandler) {
                    const QSharedPointer<AL_IPXACTModels::Document> document = libraryHandler->getModel(componentVlnv);
                    const QSharedPointer<AL_IPXACTModels::Component> component =
                        document.dynamicCast<AL_IPXACTModels::Component>();
                    if (component) {
                        return component;
                    }
                }

                if (projectDesignHandler) {
                    const QSharedPointer<AL_IPXACTModels::Document> document = projectDesignHandler->getModel(componentVlnv);
                    const QSharedPointer<AL_IPXACTModels::Component> component =
                        document.dynamicCast<AL_IPXACTModels::Component>();
                    if (component) {
                        return component;
                    }
                }

                return {};
            }

            QStringList CollectPhysicalPortNamesFromBusInterface(
                const QSharedPointer<AL_IPXACTModels::Component>& component,
                const QString& busInterfaceName)
            {
                QStringList portNames;
                if (!component || busInterfaceName.isEmpty()) {
                    return portNames;
                }

                const QSharedPointer<AL_IPXACTModels::BusInterface> busInterface =
                    component->getBusInterface(busInterfaceName);
                if (!busInterface) {
                    return portNames;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps =
                    busInterface->getAllPortMaps();
                if (!portMaps) {
                    return portNames;
                }

                QSet<QString> uniqueNames;
                for (const QSharedPointer<AL_IPXACTModels::PortMap>& portMap : *portMaps) {
                    if (!portMap) {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort =
                        portMap->getPhysicalPort();
                    if (physicalPort && !physicalPort->name_.isEmpty()) {
                        uniqueNames.insert(physicalPort->name_);
                    }
                }

                portNames = uniqueNames.values();
                portNames.sort();
                return portNames;
            }

            void AppendUniqueAdHocLines(QStringList& destination, const QStringList& lines)
            {
                QSet<QString> seenLines;
                for (const QString& existingLine : destination) {
                    seenLines.insert(existingLine);
                }

                for (const QString& line : lines) {
                    if (!line.isEmpty() && !seenLines.contains(line)) {
                        seenLines.insert(line);
                        destination.append(line);
                    }
                }
            }

            QStringList CollectMatchingAdHocConnectionLines(
                const QSharedPointer<AL_IPXACTModels::Design>& design,
                const std::function<bool(const QSharedPointer<AL_IPXACTModels::AdHocConnection>&)>& predicate)
            {
                QStringList result;
                if (!design || !predicate) {
                    return result;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>> connections =
                    design->getAdHocConnections();
                if (!connections || connections->isEmpty()) {
                    return result;
                }

                for (const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection : *connections) {
                    if (!predicate(connection)) {
                        continue;
                    }

                    const QString line = FormatAdHocConnectionLine(connection);
                    if (!line.isEmpty()) {
                        result.append(line);
                    }
                }

                return result;
            }

            void RemoveRoutesForConnectionName(
                const QSharedPointer<AL_IPXACTModels::Design>& design,
                const QString& connectionName)
            {
                if (!design || connectionName.isEmpty()) {
                    return;
                }

                QList<QSharedPointer<AL_IPXACTModels::ConnectionRoute>> routesToRemove;
                for (const QSharedPointer<AL_IPXACTModels::ConnectionRoute>& route : design->getRoutes()) {
                    if (route && route->name() == connectionName) {
                        routesToRemove.append(route);
                    }
                }

                for (const QSharedPointer<AL_IPXACTModels::ConnectionRoute>& route : routesToRemove) {
                    design->removeRoute(route);
                }
            }

            QStringList RemoveMatchingAdHocConnections(
                const QSharedPointer<AL_IPXACTModels::Design>& design,
                const std::function<bool(const QSharedPointer<AL_IPXACTModels::AdHocConnection>&)>& predicate)
            {
                QStringList deletedNames;
                if (!design || !predicate) {
                    return deletedNames;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>> connections =
                    design->getAdHocConnections();
                if (!connections) {
                    return deletedNames;
                }

                for (int index = connections->size() - 1; index >= 0; --index) {
                    const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection = connections->at(index);
                    if (!connection) {
                        connections->removeAt(index);
                        continue;
                    }

                    if (!predicate(connection)) {
                        continue;
                    }

                    const QString connectionName = connection->name();
                    RemoveRoutesForConnectionName(design, connectionName);
                    connections->removeAt(index);
                    if (!connectionName.isEmpty()) {
                        deletedNames.append(connectionName);
                    }
                }

                return deletedNames;
            }

            bool AdHocConnectionExistsByName(
                const QSharedPointer<AL_IPXACTModels::Design>& design,
                const QString& connectionName)
            {
                if (!design || connectionName.isEmpty()) {
                    return false;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>> connections =
                    design->getAdHocConnections();
                if (!connections) {
                    return false;
                }

                for (const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection : *connections) {
                    if (connection && connection->name() == connectionName) {
                        return true;
                    }
                }

                return false;
            }

            QSharedPointer<AL_IPXACTModels::ConnectionRoute> FindOrCreateConnectionRoute(
                const QSharedPointer<AL_IPXACTModels::Design>& design,
                const QString& connectionName)
            {
                if (!design || connectionName.isEmpty()) {
                    return {};
                }

                for (const QSharedPointer<AL_IPXACTModels::ConnectionRoute>& route : design->getRoutes()) {
                    if (route && route->name() == connectionName) {
                        return route;
                    }
                }

                QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(
                    new AL_IPXACTModels::ConnectionRoute(connectionName));
                design->addRoute(route);
                return route;
            }

            bool ContainsVisitedVlnv(const QList<VLNV>& visited, const VLNV& designVlnv)
            {
                for (const VLNV& visitedVlnv : visited) {
                    if (visitedVlnv == designVlnv) {
                        return true;
                    }
                }
                return false;
            }

            void CollectNestedDesignVlnvsInOrder(
                const QSharedPointer<AL_KactusAPI::ProjectDesignHandler>& projectDesignHandler,
                const VLNV& designVlnv,
                QList<VLNV>& visited,
                QList<VLNV>& outOrder)
            {
                if (!projectDesignHandler || !designVlnv.isValid() || ContainsVisitedVlnv(visited, designVlnv)) {
                    return;
                }

                visited.append(designVlnv);
                outOrder.append(designVlnv);

                const QSharedPointer<AL_IPXACTModels::Document const> designDocument =
                    projectDesignHandler->getModelReadOnly(designVlnv);
                const QSharedPointer<AL_IPXACTModels::Design const> design =
                    designDocument.dynamicCast<AL_IPXACTModels::Design const>();
                if (!design) {
                    return;
                }

                const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> instances =
                    design->getComponentInstances();
                if (!instances) {
                    return;
                }

                for (const QSharedPointer<AL_IPXACTModels::ComponentInstance>& instance : *instances) {
                    if (!instance || instance->isDraft()) {
                        continue;
                    }

                    const QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef =
                        instance->getComponentRef();
                    if (!componentRef || !componentRef->isValid()) {
                        continue;
                    }

                    const VLNV componentVlnv = *componentRef;
                    const QSharedPointer<AL_IPXACTModels::Document const> componentDocument =
                        projectDesignHandler->getModelReadOnly(componentVlnv);
                    const QSharedPointer<AL_IPXACTModels::Component const> component =
                        componentDocument.dynamicCast<AL_IPXACTModels::Component const>();
                    if (!component) {
                        continue;
                    }

                    for (const VLNV& hierRef : component->getHierRefs()) {
                        if (!hierRef.isValid()) {
                            continue;
                        }

                        const VLNV childDesignVlnv = projectDesignHandler->getDesignVLNV(hierRef);
                        if (childDesignVlnv.isValid()) {
                            CollectNestedDesignVlnvsInOrder(
                                projectDesignHandler, childDesignVlnv, visited, outOrder);
                        }
                    }
                }
            }
        }

        Design::Design(
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            QSharedPointer<AL_IPXACTModels::Design> design)
            : _Design(design)
            , _ProjectLibraryHandler(projectLibraryHandler)
            , _ProjectDesignHandler(projectDesignHandler)
        {
            Q_ASSERT(projectDesignHandler);
            Q_ASSERT(design);
        }

        Design::Design(
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler,
            QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
            const VLNV& designVlnv)
            : _ProjectLibraryHandler(projectLibraryHandler)
            , _ProjectDesignHandler(projectDesignHandler)
        {
            Q_ASSERT(projectDesignHandler);
            Q_ASSERT(designVlnv.isValid());

            const QSharedPointer<AL_IPXACTModels::Design const> design =
                projectDesignHandler->getModelReadOnly(designVlnv).dynamicCast<AL_IPXACTModels::Design const>();
            Q_ASSERT_X(!design.isNull(), "IPXActModels::Design::Design",
                qPrintable(QString("Could not load design model for %1").arg(designVlnv.toDisplayString())));

            _Design = qSharedPointerConstCast<AL_IPXACTModels::Design>(design);
        }

        QStringList Design::GetAllAdHocConnectionsStringList() const
        {
            Q_ASSERT(_Design);

            QStringList result;
            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>> connections =
                _Design->getAdHocConnections();
            if (!connections || connections->isEmpty()) {
                return result;
            }

            for (const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection : *connections) {
                const QString line = FormatAdHocConnectionLine(connection);
                if (!line.isEmpty()) {
                    result.append(line);
                }
            }

            return result;
        }

        QStringList Design::GetAdHocConnectionsBetweenComponentInstancesStringList(
            const QString& componentInstanceA,
            const QString& componentInstanceB) const
        {
            Q_ASSERT(_Design);

            return CollectMatchingAdHocConnectionLines(_Design,
                [&](const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection) {
                    return AdHocConnectionLinksBothInstances(connection, componentInstanceA, componentInstanceB);
                });
        }

        QStringList Design::GetAdHocConnectionsForComponentInstanceStringList(
            const QString& componentInstance) const
        {
            Q_ASSERT(_Design);

            return CollectMatchingAdHocConnectionLines(_Design,
                [&](const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection) {
                    return AdHocConnectionReferencesComponentInstance(connection, componentInstance);
                });
        }

        QStringList Design::GetAdHocConnectionsForPortStringList(
            const QString& componentInstance,
            const QString& portRef) const
        {
            Q_ASSERT(_Design);

            return CollectMatchingAdHocConnectionLines(_Design,
                [&](const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection) {
                    return AdHocConnectionReferencesPort(connection, componentInstance, portRef);
                });
        }

        QStringList Design::GetAdHocConnectionsBetweenPortsStringList(
            const QString& componentInstanceA,
            const QString& portRefA,
            const QString& componentInstanceB,
            const QString& portRefB) const
        {
            Q_ASSERT(_Design);

            return CollectMatchingAdHocConnectionLines(_Design,
                [&](const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection) {
                    return AdHocConnectionLinksBothPorts(
                        connection, componentInstanceA, portRefA, componentInstanceB, portRefB);
                });
        }

        bool Design::ComponentInstanceHasBusInterface(
            const QString& componentInstanceName,
            const QString& busInterfaceName) const
        {
            Q_ASSERT(_Design);

            const QSharedPointer<AL_IPXACTModels::Component> component = LoadComponentForInstance(
                _Design, _ProjectLibraryHandler, _ProjectDesignHandler, componentInstanceName);
            if (!component || busInterfaceName.isEmpty()) {
                return false;
            }

            return component->getBusInterface(busInterfaceName) != nullptr;
        }

        QStringList Design::GetPhysicalPortNamesForBusInterface(
            const QString& componentInstanceName,
            const QString& busInterfaceName) const
        {
            Q_ASSERT(_Design);

            const QSharedPointer<AL_IPXACTModels::Component> component = LoadComponentForInstance(
                _Design, _ProjectLibraryHandler, _ProjectDesignHandler, componentInstanceName);
            if (!component) {
                return QStringList();
            }

            return CollectPhysicalPortNamesFromBusInterface(component, busInterfaceName);
        }

        QStringList Design::GetAdHocConnectionsForBusInterfaceStringList(
            const QString& componentInstanceName,
            const QString& busInterfaceName) const
        {
            Q_ASSERT(_Design);

            const QStringList physicalPortNames =
                GetPhysicalPortNamesForBusInterface(componentInstanceName, busInterfaceName);

            QStringList mergedLines;
            for (const QString& physicalPortName : physicalPortNames) {
                const QStringList portLines = GetAdHocConnectionsForPortStringList(
                    componentInstanceName, physicalPortName);
                AppendUniqueAdHocLines(mergedLines, portLines);
            }

            return mergedLines;
        }

        QStringList Design::DeleteAdHocConnectionsForPort(
            const QString& componentInstance,
            const QString& portRef)
        {
            Q_ASSERT(_Design);

            return RemoveMatchingAdHocConnections(_Design,
                [&](const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection) {
                    return AdHocConnectionReferencesPort(connection, componentInstance, portRef);
                });
        }

        QStringList Design::DeleteAdHocConnectionsBetweenPorts(
            const QString& componentInstanceA,
            const QString& portRefA,
            const QString& componentInstanceB,
            const QString& portRefB)
        {
            Q_ASSERT(_Design);

            return RemoveMatchingAdHocConnections(_Design,
                [&](const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection) {
                    return AdHocConnectionLinksBothPorts(
                        connection, componentInstanceA, portRefA, componentInstanceB, portRefB);
                });
        }

        bool Design::SetBusPhysicalPortsAdHocVisible(
            const QString& componentInstanceName,
            const QString& busInterfaceName,
            bool visible,
            QStringList& changedPortNames)
        {
            Q_ASSERT(_Design);

            changedPortNames.clear();

            const QSharedPointer<AL_IPXACTModels::Component> component = LoadComponentForInstance(
                _Design, _ProjectLibraryHandler, _ProjectDesignHandler, componentInstanceName);
            if (!component) {
                return false;
            }

            const QStringList physicalPortNames =
                CollectPhysicalPortNamesFromBusInterface(component, busInterfaceName);
            if (physicalPortNames.isEmpty()) {
                return true;
            }

            for (const QString& portName : physicalPortNames) {
                const QSharedPointer<AL_IPXACTModels::Port> port = component->getPort(portName);
                if (!port) {
                    continue;
                }

                if (port->isAdHocVisible() != visible) {
                    port->setAdHocVisible(visible);
                    changedPortNames.append(portName);
                }
            }

            if (changedPortNames.isEmpty()) {
                return true;
            }

            if (!_ProjectLibraryHandler) {
                return false;
            }

            return _ProjectLibraryHandler->writeModelToFile(component);
        }

        bool Design::SetAdHocConnectionRouteOffPage(const QString& connectionName, bool offPage)
        {
            Q_ASSERT(_Design);

            if (connectionName.isEmpty()) {
                return false;
            }

            if (!AdHocConnectionExistsByName(_Design, connectionName)) {
                return false;
            }

            const QSharedPointer<AL_IPXACTModels::ConnectionRoute> route =
                FindOrCreateConnectionRoute(_Design, connectionName);
            if (!route) {
                return false;
            }

            route->setOffpage(offPage);
            return true;
        }

        int Design::SetAllAdHocConnectionRoutesOffPage(bool offPage)
        {
            Q_ASSERT(_Design);

            int processedCount = 0;
            const QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>> connections =
                _Design->getAdHocConnections();
            if (!connections) {
                return processedCount;
            }

            for (const QSharedPointer<AL_IPXACTModels::AdHocConnection>& connection : *connections) {
                if (!connection || connection->name().isEmpty()) {
                    continue;
                }

                if (SetAdHocConnectionRouteOffPage(connection->name(), offPage)) {
                    ++processedCount;
                }
            }

            return processedCount;
        }

        int Design::SetAllAdHocConnectionRoutesOffPageRecursive(bool offPage, int* outDesignCount)
        {
            Q_ASSERT(_Design);
            Q_ASSERT(_ProjectDesignHandler);

            QList<VLNV> designVlnvs;
            QList<VLNV> visited;
            CollectNestedDesignVlnvsInOrder(
                _ProjectDesignHandler, _Design->getVlnv(), visited, designVlnvs);

            if (outDesignCount) {
                *outDesignCount = designVlnvs.size();
            }

            int totalProcessed = 0;
            for (const VLNV& designVlnv : designVlnvs) {
                const QSharedPointer<AL_IPXACTModels::Document> designDocument =
                    _ProjectDesignHandler->getModel(designVlnv);
                const QSharedPointer<AL_IPXACTModels::Design> design =
                    designDocument.dynamicCast<AL_IPXACTModels::Design>();
                if (!design) {
                    return -1;
                }

                Design designBehavior(_ProjectLibraryHandler, _ProjectDesignHandler, design);
                const int processedCount = designBehavior.SetAllAdHocConnectionRoutesOffPage(offPage);
                totalProcessed += processedCount;

                if (!_ProjectDesignHandler->writeModelToFile(design)) {
                    return -1;
                }
            }

            return totalProcessed;
        }
    }
}
