#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicConnectorInterfaceMap.h>

#include <UI/SchematicEditor/SchematicInterfaceDescriptor.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3ConnectorBinding, "phase3.connectorbinding")

    SchematicConnectorInterfaceBinding::SchematicConnectorInterfaceBinding()
    : componentInstanceId()
    , connectorId()
    , interfacePath()
    , interfaceName()
    , componentVLNV()
    , busDefVLNV()
    , absDefVLNV()
    , broken(true)
    {

    }

    QString SchematicConnectorInterfaceBinding::canonicalIdentity() const
    {
        if (componentInstanceId.isEmpty() || connectorId.isEmpty() || interfacePath.isEmpty())
        {
            return QString();
        }

        return componentInstanceId + QStringLiteral("::") + connectorId + QStringLiteral("::") + interfacePath;
    }

    bool SchematicConnectorInterfaceBinding::isComplete() const
    {
        return !componentInstanceId.isEmpty() &&
            !connectorId.isEmpty() &&
            !interfacePath.isEmpty() &&
            !interfaceName.isEmpty() &&
            componentVLNV.isValid() &&
            busDefVLNV.isValid() &&
            absDefVLNV.isValid() &&
            !broken;
    }

    SchematicConnectorInterfaceMap::SchematicConnectorInterfaceMap()
        : bindingsByConnector_()
    {

    }

    bool SchematicConnectorInterfaceMap::bindConnectorToInterface(const QString& componentInstanceId,
        const QString& connectorId,
        const SchematicInterfaceDescriptor& descriptor)
    {
        if (componentInstanceId.isEmpty() || connectorId.isEmpty())
        {
            //qCritical(lcPhase3ConnectorBinding) << "[PHASE3][ERROR]"
            //    << "type=IncompleteMetadata"
            //    << "componentInstanceId=" << componentInstanceId
            //    << "connectorId=" << connectorId;

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while binding Connector (%1) on Instance (%2). Incomplete metadata.").arg(connectorId).arg(componentInstanceId)); // DEV FEATURE

            return false;
        }

        if (descriptor.componentInstanceId != componentInstanceId)
        {
            //qCritical(lcPhase3ConnectorBinding) << "[PHASE3][ERROR]"
            //    << "type=AmbiguousBinding"
            //    << "componentInstanceId=" << componentInstanceId
            //    << "descriptorInstanceId=" << descriptor.componentInstanceId
            //    << "connectorId=" << connectorId;

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while binding Connector (%1) on Instance (%2). Ambiguous binding.").arg(connectorId).arg(componentInstanceId)); // DEV FEATURE

            return false;
        }

        SchematicConnectorInterfaceBinding binding;
        binding.componentInstanceId = componentInstanceId;
        binding.connectorId = connectorId;
        binding.interfacePath = descriptor.interfacePath;
        binding.interfaceName = descriptor.interfaceName;
        binding.componentVLNV = descriptor.componentVLNV;
        binding.busDefVLNV = descriptor.busDefVLNV;
        binding.absDefVLNV = descriptor.absDefVLNV;
        binding.broken = descriptor.isBroken();

        if (binding.canonicalIdentity().isEmpty())
        {
            //qCritical(lcPhase3ConnectorBinding) << "[PHASE3][ERROR]"
            //    << "type=IncompleteMetadata"
            //    << "componentInstanceId=" << componentInstanceId
            //    << "connectorId=" << connectorId
            //    << "interfacePath=" << descriptor.interfacePath;

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while binding Connector (%1) on Instance (%2). Incomplete metadata.").arg(connectorId).arg(componentInstanceId)); // DEV FEATURE

            return false;
        }

        const QString key = connectorKey(componentInstanceId, connectorId);

        if (bindingsByConnector_.contains(key))
        {
            //qCritical(lcPhase3ConnectorBinding) << "[PHASE3][ERROR]"
            //    << "type=AmbiguousBinding"
            //    << "connector=" << key
            //    << "interface=" << descriptor.interfacePath;

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while binding Connector (%1) to I/O (%2). Ambiguous binding.").arg(key).arg(descriptor.interfacePath)); // DEV FEATURE

            return false;
        }

        bindingsByConnector_.insert(key, binding);

        //qInfo(lcPhase3ConnectorBinding) << "[PHASE3][CONNECTOR_BIND]"
        //    << "connector=" << binding.canonicalIdentity()
        //    << "interface=" << descriptor.interfacePath
        //    << "binding=SUCCESS";

        return true;
    }

    bool SchematicConnectorInterfaceMap::hasBindingForConnector(const QString& componentInstanceId, const QString& connectorId) const
    {
        return bindingsByConnector_.contains(connectorKey(componentInstanceId, connectorId));
    }

    SchematicConnectorInterfaceBinding SchematicConnectorInterfaceMap::bindingForConnector(const QString& componentInstanceId, const QString& connectorId) const
    {
        return bindingsByConnector_.value(connectorKey(componentInstanceId, connectorId), SchematicConnectorInterfaceBinding());
    }

    bool SchematicConnectorInterfaceMap::requireSingleBinding(const QString& componentInstanceId, const QString& connectorId) const
    {
        return bindingsByConnector_.contains(connectorKey(componentInstanceId, connectorId));
    }

    void SchematicConnectorInterfaceMap::clearConnectorBinding(const QString& componentInstanceId, const QString& connectorId)
    {
        bindingsByConnector_.remove(connectorKey(componentInstanceId, connectorId));
    }

    void SchematicConnectorInterfaceMap::clearAll()
    {
        bindingsByConnector_.clear();
    }

    void SchematicConnectorInterfaceMap::clearComponentBindings(const QString& componentInstanceId)
    {
        const QString prefix = componentInstanceId + QStringLiteral("::");

        QList<QString> keysToRemove;

        for (auto it = bindingsByConnector_.constBegin(); it != bindingsByConnector_.constEnd(); ++it)
        {
            if (it.key().startsWith(prefix))
            {
                keysToRemove.append(it.key());
            }
        }

        for (const QString& key : keysToRemove)
        {
            bindingsByConnector_.remove(key);
        }
    }

    QString SchematicConnectorInterfaceMap::connectorKey(const QString& componentInstanceId, const QString& connectorId) const
    {
        return componentInstanceId + QStringLiteral("::") + connectorId;
    }
}
