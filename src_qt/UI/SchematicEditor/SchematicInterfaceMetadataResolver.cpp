#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInterfaceMetadataResolver.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3MetadataResolver, "phase3.metadataresolver")

    SchematicInterfaceMetadataResolver::SchematicInterfaceMetadataResolver()
    {

    }

    VLNV SchematicInterfaceMetadataResolver::resolveComponentVLNVFromDropPayload(const VLNV& payloadVLNV) const
    {
        if (!payloadVLNV.isValid())
        {
            qCritical(lcPhase3MetadataResolver) << "[PHASE3][ERROR]"
                << "type=UnresolvedVLNV"
                << "componentVLNV=" << payloadVLNV.toString();

            return VLNV();
        }

        return payloadVLNV;
    }

    bool SchematicInterfaceMetadataResolver::resolveInterfaceDescriptorsFromComponent(
        const QString& componentInstanceId,
        const VLNV& componentVLNV,
        const QList<SchematicInterfaceDescriptor>& descriptors,
        SchematicComponentVLNVRegistry* registry,
        SchematicInterfaceBindingModel* bindingModel) const
    {
        if (registry == nullptr || bindingModel == nullptr || componentInstanceId.isEmpty() || !componentVLNV.isValid())
        {
            qCritical(lcPhase3MetadataResolver) << "[PHASE3][ERROR]"
                << "type=IncompleteMetadata"
                << "instance=" << componentInstanceId
                << "componentVLNV=" << componentVLNV.toString();

            return false;
        }

        if (!registry->bindComponentVLNV(componentInstanceId, componentVLNV))
        {
            return false;
        }

        bool ok = true;

        for (int i = 0; i < descriptors.size(); ++i)
        {
            const SchematicInterfaceDescriptor descriptor = descriptors.at(i);

            if (descriptor.componentInstanceId != componentInstanceId || !(descriptor.componentVLNV == componentVLNV))
            {
                qCritical(lcPhase3MetadataResolver) << "[PHASE3][ERROR]"
                    << "type=AmbiguousBinding"
                    << "instance=" << componentInstanceId
                    << "interface=" << descriptor.interfacePath;

                ok = false;

                continue;
            }

            if (!bindingModel->registerInterfaceDescriptor(descriptor))
            {
                ok = false;
            }
        }

        return ok && bindingModel->validateUniqueness(componentInstanceId);
    }

    bool SchematicInterfaceMetadataResolver::resolveConnectorBinding(
        const QString& componentInstanceId,
        const QString& connectorId,
        const QString& interfacePath,
        SchematicInterfaceBindingModel* bindingModel,
        SchematicConnectorInterfaceMap* connectorMap) const
    {
        if (bindingModel == nullptr || connectorMap == nullptr)
        {
            qCritical(lcPhase3MetadataResolver) << "[PHASE3][ERROR]"
                << "type=IncompleteMetadata"
                << "instance=" << componentInstanceId
                << "connector=" << connectorId
                << "interface=" << interfacePath;

            return false;
        }

        const SchematicInterfaceDescriptor descriptor = bindingModel->findByInterfacePath(componentInstanceId, interfacePath);

        if (!descriptor.isSemanticallyBound())
        {
            qCritical(lcPhase3MetadataResolver) << "[PHASE3][ERROR]"
                << "type=IncompleteMetadata"
                << "instance=" << componentInstanceId
                << "connector=" << connectorId
                << "interface=" << interfacePath;

            return false;
        }

        return connectorMap->bindConnectorToInterface(componentInstanceId, connectorId, descriptor);
    }

    bool SchematicInterfaceMetadataResolver::rebuildBindingsForLoadedComponent(
        const QString& componentInstanceId,
        const VLNV& componentVLNV,
        const QList<SchematicInterfaceDescriptor>& descriptors,
        SchematicComponentVLNVRegistry* registry,
        SchematicInterfaceBindingModel* bindingModel,
        SchematicConnectorInterfaceMap* connectorMap) const
    {
        if (bindingModel != nullptr)
        {
            bindingModel->clearComponent(componentInstanceId);
        }

        if (connectorMap != nullptr)
        {
            connectorMap->clearComponentBindings(componentInstanceId);
        }

        if (!resolveInterfaceDescriptorsFromComponent(
            componentInstanceId,
            componentVLNV,
            descriptors,
            registry,
            bindingModel))
        {
            return false;
        }

        if (connectorMap == nullptr)
        {
            return true;
        }

        bool ok = true;

        for (const SchematicInterfaceDescriptor& descriptor : descriptors)
        {
            if (descriptor.componentInstanceId != componentInstanceId)
            {
                continue;
            }

            if (!descriptor.isSemanticallyBound())
            {
                qWarning(lcPhase3MetadataResolver)
                    << "[PHASE3][CONNECTOR_BINDING_SKIP]"
                    << "instance="
                    << componentInstanceId
                    << "interfaceName="
                    << descriptor.interfaceName
                    << "interfacePath="
                    << descriptor.interfacePath
                    << "reason=descriptor-not-semantically-bound";

                ok = false;

                continue;
            }

            const QString connectorId = descriptor.interfaceName.trimmed();

            if (connectorId.isEmpty())
            {
                qWarning(lcPhase3MetadataResolver)
                    << "[PHASE3][CONNECTOR_BINDING_SKIP]"
                    << "instance="
                    << componentInstanceId
                    << "interfacePath="
                    << descriptor.interfacePath
                    << "reason=empty-interface-name";

                ok = false;

                continue;
            }

            if (!resolveConnectorBinding(
                componentInstanceId,
                connectorId,
                descriptor.interfacePath,
                bindingModel,
                connectorMap))
            {
                qWarning(lcPhase3MetadataResolver)
                    << "[PHASE3][CONNECTOR_BINDING]"
                    << "instance="
                    << componentInstanceId
                    << "connector="
                    << connectorId
                    << "interfaceName="
                    << descriptor.interfaceName
                    << "interfacePath="
                    << descriptor.interfacePath
                    << "binding=FAILED";

                ok = false;

                continue;
            }

            //qInfo(lcPhase3MetadataResolver)
            //    << "[PHASE3][CONNECTOR_BINDING]"
            //    << "instance="
            //    << componentInstanceId
            //    << "connector="
            //    << connectorId
            //    << "interfaceName="
            //    << descriptor.interfaceName
            //    << "interfacePath="
            //    << descriptor.interfacePath
            //    << "busDefVLNV="
            //    << descriptor.busDefVLNV.toString()
            //    << "absDefVLNV="
            //    << descriptor.absDefVLNV.toString()
            //    << "binding=SUCCESS";
        }

        return ok;
    }

    bool SchematicInterfaceMetadataResolver::rebuildBindingsForReplacementComponent(
        const QString& componentInstanceId,
        const VLNV& componentVLNV,
        const QList<SchematicInterfaceDescriptor>& descriptors,
        SchematicComponentVLNVRegistry* registry,
        SchematicInterfaceBindingModel* bindingModel,
        SchematicConnectorInterfaceMap* connectorMap) const
    {
        if (bindingModel != nullptr)
        {
            bindingModel->clearComponent(componentInstanceId);
        }

        if (connectorMap != nullptr)
        {
            connectorMap->clearComponentBindings(componentInstanceId);
        }

        if (!resolveInterfaceDescriptorsFromComponent(
            componentInstanceId,
            componentVLNV,
            descriptors,
            registry,
            bindingModel))
        {
            return false;
        }

        if (connectorMap == nullptr)
        {
            return true;
        }

        bool ok = true;

        for (const SchematicInterfaceDescriptor& descriptor : descriptors)
        {
            if (descriptor.componentInstanceId != componentInstanceId)
            {
                continue;
            }

            if (!descriptor.isSemanticallyBound())
            {
                qWarning(lcPhase3MetadataResolver)
                    << "[PHASE3][REPLACEMENT_CONNECTOR_BINDING_SKIP]"
                    << "instance="
                    << componentInstanceId
                    << "interfaceName="
                    << descriptor.interfaceName
                    << "interfacePath="
                    << descriptor.interfacePath
                    << "reason=descriptor-not-semantically-bound";

                ok = false;

                continue;
            }

            const QString connectorId = descriptor.interfaceName.trimmed();

            if (connectorId.isEmpty())
            {
                qWarning(lcPhase3MetadataResolver)
                    << "[PHASE3][REPLACEMENT_CONNECTOR_BINDING_SKIP]"
                    << "instance="
                    << componentInstanceId
                    << "interfacePath="
                    << descriptor.interfacePath
                    << "reason=empty-interface-name";

                ok = false;

                continue;
            }

            if (!resolveConnectorBinding(
                componentInstanceId,
                connectorId,
                descriptor.interfacePath,
                bindingModel,
                connectorMap))
            {
                qWarning(lcPhase3MetadataResolver)
                    << "[PHASE3][REPLACEMENT_CONNECTOR_BINDING]"
                    << "instance="
                    << componentInstanceId
                    << "connector="
                    << connectorId
                    << "interfaceName="
                    << descriptor.interfaceName
                    << "interfacePath="
                    << descriptor.interfacePath
                    << "binding=FAILED";

                ok = false;

                continue;
            }

            //qInfo(lcPhase3MetadataResolver)
            //    << "[PHASE3][REPLACEMENT_CONNECTOR_BINDING]"
            //    << "instance="
            //    << componentInstanceId
            //    << "connector="
            //    << connectorId
            //    << "interfaceName="
            //    << descriptor.interfaceName
            //    << "interfacePath="
            //    << descriptor.interfacePath
            //    << "busDefVLNV="
            //    << descriptor.busDefVLNV.toString()
            //    << "absDefVLNV="
            //    << descriptor.absDefVLNV.toString()
            //    << "binding=SUCCESS";
        }

        return ok;
    }
}
