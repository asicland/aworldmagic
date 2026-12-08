#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/SchematicEditor/SchematicComponentVLNVRegistry.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3VlnvRegistry, "phase3.vlnvregistry")

    SchematicComponentVLNVRegistry::SchematicComponentVLNVRegistry()
        : componentBindings_()
        , nextIndexByVlnvKey_()
    {

    }

    bool SchematicComponentVLNVRegistry::bindComponentVLNV(const QString& componentInstanceId, const VLNV& componentVLNV)
    {
        if (componentInstanceId.isEmpty() || !componentVLNV.isValid())
        {
            //qCritical(lcPhase3VlnvRegistry) << "[PHASE3][ERROR]"
            //    << "type=UnresolvedVLNV"
            //    << "instance=" << componentInstanceId
            //    << "componentVLNV=" << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while binding VLNV (%1) on Instance (%2). Unresolved VLNV.").arg(componentVLNV.toString()).arg(componentInstanceId)); // DEV FEATURE

            return false;
        }

        if (componentBindings_.contains(componentInstanceId))
        {
            return componentBindings_.value(componentInstanceId) == componentVLNV;
        }

        componentBindings_.insert(componentInstanceId, componentVLNV);

        //qInfo(lcPhase3VlnvRegistry) << "[PHASE3][VLNV_BIND]"
        //    << "instance=" << componentInstanceId
        //    << "componentVLNV=" << componentVLNV.toString();

        return true;
    }

    bool SchematicComponentVLNVRegistry::hasComponent(const QString& componentInstanceId) const
    {
        return componentBindings_.contains(componentInstanceId);
    }

    VLNV SchematicComponentVLNVRegistry::componentVLNVOf(const QString& componentInstanceId) const
    {
        return componentBindings_.value(componentInstanceId, VLNV());
    }

    QHash<QString, VLNV> SchematicComponentVLNVRegistry::bindings() const
    {
        return componentBindings_;
    }

    void SchematicComponentVLNVRegistry::clearComponentBinding(const QString& componentInstanceId)
    {
        componentBindings_.remove(componentInstanceId);
    }

    void SchematicComponentVLNVRegistry::clear()
    {
        componentBindings_.clear();
        nextIndexByVlnvKey_.clear();
    }

    bool SchematicComponentVLNVRegistry::reserveComponentInstanceId(const QString& componentInstanceId, const VLNV& componentVLNV)
    {
        const QString normalizedId = componentInstanceId.trimmed();

        if (normalizedId.isEmpty() || !componentVLNV.isValid())
        {
            //qCritical(lcPhase3VlnvRegistry) << "[PHASE3][ERROR]"
            //    << "type=UnresolvedVLNV"
            //    << "instance=" << normalizedId
            //    << "componentVLNV=" << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while binding VLNV (%1) on Instance (%2). Unresolved VLNV.").arg(componentVLNV.toString()).arg(normalizedId)); // DEV FEATURE

            return false;
        }

        if (!bindComponentVLNV(normalizedId, componentVLNV))
        {
            return false;
        }

        const QString baseName = normalizedBaseName(componentVLNV.getName().trimmed());

        const int reservedIndex = reservedIndexForId(normalizedId, baseName);

        if (reservedIndex >= 0)
        {
            const QString key = vlnvKey(componentVLNV);

            nextIndexByVlnvKey_.insert(key, qMax(nextIndexByVlnvKey_.value(key, 0), reservedIndex + 1));
        }

        //qInfo(lcPhase3VlnvRegistry) << "PHASE9D_PRE_FIX3_COMPONENT_INSTANCE_ID_SEEDED"
        //    << "instanceName=" << normalizedId
        //    << "componentVLNV=" << componentVLNV.toString()
        //    << "issuerSeededFromReloadedInstance=true"
        //    << "nextIssueWillAvoidExistingId=true"
        //    << "connectionContentChanged=false"
        //    << "routePersistence=false";

        return true;
    }

    //QString SchematicComponentVLNVRegistry::issueNextComponentInstanceId(const QString& baseName, const VLNV& componentVLNV)
    //{
    //    if (baseName.isEmpty() || !componentVLNV.isValid())
    //    {
    //        qCritical(lcPhase3VlnvRegistry) << "[PHASE3][ERROR]"
    //            << "type=UnresolvedVLNV"
    //            << "baseName=" << baseName
    //            << "componentVLNV=" << componentVLNV.toString();

    //        return QString();
    //    }

    //    const QString key = vlnvKey(componentVLNV);

    //    int nextIndex = nextIndexByVlnvKey_.value(key, 0);

    //    QString candidateId;

    //    do
    //    {
    //        candidateId = QStringLiteral("%1_%2").arg(baseName).arg(nextIndex);

    //        ++nextIndex;
    //    } while (componentBindings_.contains(candidateId));

    //    nextIndexByVlnvKey_.insert(key, nextIndex);

    //    return candidateId;
    //}

    QString SchematicComponentVLNVRegistry::issueNextComponentInstanceId(const QString& baseName, const VLNV& componentVLNV)
    {
        if (baseName.isEmpty() || !componentVLNV.isValid())
        {
            //qCritical(lcPhase3VlnvRegistry)
            //    << "[PHASE3][ERROR]"
            //    << "type=UnresolvedVLNV"
            //    << "baseName="
            //    << baseName
            //    << "componentVLNV="
            //    << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while checking next Instance ID by using base name (%1) and VLNV (%2). Unresolved VLNV.").arg(baseName).arg(componentVLNV.toString())); // DEV FEATURE

            return QString();
        }

        const QString normalizedBaseName_ = normalizedBaseName(baseName);

        const QString prefix = normalizedBaseName_ + QLatin1Char('_');

        int maxIndex = -1;

        for (auto it = componentBindings_.constBegin(); it != componentBindings_.constEnd(); ++it)
        {
            const QString instanceId = it.key().trimmed();

            if (!instanceId.startsWith(prefix))
            {
                continue;
            }

            bool conversionSucceeded = false;

            const int index = instanceId.mid(prefix.size()).toInt(&conversionSucceeded);

            if (!conversionSucceeded || index < 0)
            {
                continue;
            }

            maxIndex = qMax(maxIndex, index);
        }

        if (maxIndex == std::numeric_limits<int>::max())
        {
            //qCritical(lcPhase3VlnvRegistry)
            //    << "[PHASE3][ERROR]"
            //    << "type=InstanceIdOverflow"
            //    << "baseName="
            //    << normalizedBaseName_
            //    << "componentVLNV="
            //    << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while checking next Instance ID by using base name (%1) and VLNV (%2). Unresolved VLNV.").arg(normalizedBaseName_).arg(componentVLNV.toString())); // DEV FEATURE

            return QString();
        }

        const int nextIndex = maxIndex + 1;

        const QString candidateId = prefix + QString::number(nextIndex);

        if (componentBindings_.contains(candidateId))
        {
            //qCritical(lcPhase3VlnvRegistry)
            //    << "[PHASE3][ERROR]"
            //    << "type=InstanceIdCollision"
            //    << "instance="
            //    << candidateId
            //    << "componentVLNV="
            //    << componentVLNV.toString();

            emit AwmSignal::GetInst()->signalLogWork(EWorkType::DesignDiagram_General, ELogType::Exception, QStringLiteral("Fatal failure while checking next Instance ID. Candidate Instance (%1) is already exist. Instance collision.").arg(candidateId).arg(componentVLNV.toString())); // DEV FEATURE

            return QString();
        }

        //qInfo(lcPhase3VlnvRegistry)
        //    << "[PHASE3][VLNV_INSTANCE_ID_ISSUED]"
        //    << "instance="
        //    << candidateId
        //    << "componentVLNV="
        //    << componentVLNV.toString()
        //    << "maxExistingIndex="
        //    << maxIndex
        //    << "nextIndex="
        //    << nextIndex
        //    << "allocatorPolicy=current-runtime-bindings-only";

        return candidateId;
    }

    QString SchematicComponentVLNVRegistry::vlnvKey(const VLNV& componentVLNV) const
    {
        return componentVLNV.toString();
    }

    QString SchematicComponentVLNVRegistry::normalizedBaseName(const QString& baseName) const
    {
        QString normalized = baseName.trimmed();

        if (normalized.isEmpty())
        {
            normalized = QStringLiteral("component");
        }

        for (int i = 0; i < normalized.size(); ++i)
        {
            const QChar character = normalized.at(i);

            if (!character.isLetterOrNumber() && character != QLatin1Char('_'))
            {
                normalized[i] = QLatin1Char('_');
            }
        }

        return normalized;
    }

    int SchematicComponentVLNVRegistry::reservedIndexForId(const QString& componentInstanceId, const QString& baseName) const
    {
        const QString prefix = baseName + QLatin1Char('_');

        if (!componentInstanceId.startsWith(prefix))
        {
            return -1;
        }

        bool ok = false;

        const int index = componentInstanceId.mid(prefix.size()).toInt(&ok);

        return ok ? index : -1;
    }
}
