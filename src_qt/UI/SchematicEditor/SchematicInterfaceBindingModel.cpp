#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInterfaceBindingModel.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3InterfaceBindingModel, "phase3.interfacebindingmodel")

    SchematicInterfaceBindingModel::SchematicInterfaceBindingModel()
        : descriptorsByIdentity_()
        , identitiesByComponent_()
    {

    }

    bool SchematicInterfaceBindingModel::registerInterfaceDescriptor(const SchematicInterfaceDescriptor& descriptor)
    {
        if (!descriptor.isSemanticallyBound())
        {
            qCritical(lcPhase3InterfaceBindingModel) << "[PHASE3][ERROR]"
                << "type=IncompleteMetadata"
                << "instance=" << descriptor.componentInstanceId
                << "interface=" << descriptor.interfacePath;

            return false;
        }

        const QString key = descriptor.canonicalIdentity();

        if (key.isEmpty())
        {
            qCritical(lcPhase3InterfaceBindingModel) << "[PHASE3][ERROR]"
                << "type=DuplicateIdentity"
                << "instance=" << descriptor.componentInstanceId
                << "interface=" << descriptor.interfacePath;

            return false;
        }

        if (descriptorsByIdentity_.contains(key))
        {
            qCritical(lcPhase3InterfaceBindingModel) << "[PHASE3][ERROR]"
                << "type=DuplicateIdentity"
                << "identity=" << key;

            return false;
        }

        descriptorsByIdentity_.insert(key, descriptor);

        QList<QString> keys = identitiesByComponent_.value(descriptor.componentInstanceId);
        keys.append(key);

        identitiesByComponent_.insert(descriptor.componentInstanceId, keys);

        //qInfo(lcPhase3InterfaceBindingModel) << "[PHASE3][INTERFACE_DESCRIPTOR]"
        //    << "instance=" << descriptor.componentInstanceId
        //    << "interface=" << descriptor.interfacePath
        //    << "busDefVLNV=" << descriptor.busDefVLNV.toString()
        //    << "absDefVLNV=" << descriptor.absDefVLNV.toString()
        //    << "complete=" << descriptor.isComplete();

        return true;
    }

    QList<SchematicInterfaceDescriptor> SchematicInterfaceBindingModel::descriptorsForComponent(const QString& componentInstanceId) const
    {
        QList<SchematicInterfaceDescriptor> descriptors;

        const QList<QString> keys = identitiesByComponent_.value(componentInstanceId);

        for (int i = 0; i < keys.size(); ++i)
        {
            descriptors.append(descriptorsByIdentity_.value(keys.at(i)));
        }

        return descriptors;
    }

    SchematicInterfaceDescriptor SchematicInterfaceBindingModel::findByInterfacePath(const QString& componentInstanceId, const QString& interfacePath) const
    {
        return descriptorsByIdentity_.value(identityKey(componentInstanceId, interfacePath), SchematicInterfaceDescriptor());
    }

    bool SchematicInterfaceBindingModel::hasInterfacePath(const QString& componentInstanceId, const QString& interfacePath) const
    {
        return descriptorsByIdentity_.contains(identityKey(componentInstanceId, interfacePath));
    }

    bool SchematicInterfaceBindingModel::validateUniqueness(const QString& componentInstanceId) const
    {
        const QList<QString> keys = identitiesByComponent_.value(componentInstanceId);

        QHash<QString, bool> seen;

        for (int i = 0; i < keys.size(); ++i)
        {
            if (seen.contains(keys.at(i)))
            {
                qCritical(lcPhase3InterfaceBindingModel) << "[PHASE3][ERROR]"
                    << "type=DuplicateIdentity"
                    << "identity=" << keys.at(i);

                return false;
            }

            seen.insert(keys.at(i), true);
        }

        return true;
    }

    void SchematicInterfaceBindingModel::clearComponent(const QString& componentInstanceId)
    {
        const QList<QString> keys = identitiesByComponent_.value(componentInstanceId);

        for (int i = 0; i < keys.size(); ++i)
        {
            descriptorsByIdentity_.remove(keys.at(i));
        }

        identitiesByComponent_.remove(componentInstanceId);
    }

    void SchematicInterfaceBindingModel::clearAll()
    {
        descriptorsByIdentity_.clear();
        identitiesByComponent_.clear();
    }

    QString SchematicInterfaceBindingModel::identityKey(const QString& componentInstanceId, const QString& interfacePath) const
    {
        if (componentInstanceId.isEmpty() || interfacePath.isEmpty())
        {
            return QString();
        }

        return componentInstanceId + QStringLiteral("::") + interfacePath;
    }
}
