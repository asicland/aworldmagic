#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicTargetResolver.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>
#include <UI/SchematicEditor/SchematicIdentityRole.h>
#include <UI/SchematicEditor/SchematicPortItem.h>
#include <UI/SchematicEditor/SchematicTopIoBlockItem.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase4TargetResolver, "phase4.targetresolver")

        namespace
    {
        const char* kindNameForRole(int kind)
        {
            switch (kind)
            {
            case SchematicIdentityRole::ComponentBlock:
                return "ComponentBlock";
            case SchematicIdentityRole::TopIoBlock:
                return "TopIoBlock";
            case SchematicIdentityRole::Port:
                return "Port";
            case SchematicIdentityRole::InvalidKind:
            default:
                return "Invalid";
            }
        }
    }

    SchematicResolvedTarget::SchematicResolvedTarget()
        : status(EmptyTarget)
        , target()
        , reason(QStringLiteral("empty"))
    {
    }

    SchematicTargetResolver::SchematicTargetResolver()
    {
    }

    SchematicResolvedTarget SchematicTargetResolver::resolveFromHitItems(const QList<QGraphicsItem*>& hitItems) const
    {
        SchematicResolvedTarget result;

        QGraphicsItem* firstItem = nullptr;

        SchematicSelectionTargetRef firstRef;

        for (QGraphicsItem* item : hitItems)
        {
            const SchematicSelectionTargetRef ref = refForItem(item);

            if (!ref.isValid())
            {
                continue;
            }

            if (firstItem == nullptr)
            {
                firstItem = item;
                firstRef = ref;

                continue;
            }

            if (isAncestorOf(firstItem, item) || isAncestorOf(item, firstItem))
            {
                continue;
            }

            if (qFuzzyCompare(firstItem->zValue(), item->zValue()) && ref != firstRef)
            {
                result.status = SchematicResolvedTarget::AmbiguousTarget;
                result.reason = QStringLiteral("ambiguous-target");

                //qInfo(lcPhase4TargetResolver) << "[PHASE4][TARGET_RESOLVE]"
                //    << "status=AMBIGUOUS";

                return result;
            }
        }

        if (!firstRef.isValid())
        {
            result.status = SchematicResolvedTarget::EmptyTarget;
            result.reason = QStringLiteral("empty-target");

            //qInfo(lcPhase4TargetResolver) << "[PHASE4][TARGET_RESOLVE]"
            //    << "status=EMPTY";

            return result;
        }

        result.status = SchematicResolvedTarget::ResolvedTarget;
        result.target = firstRef;
        result.reason = QStringLiteral("resolved");

        //qInfo(lcPhase4TargetResolver) << "[PHASE4][TARGET_RESOLVE]"
        //    << "status=RESOLVED"
        //    << "kind=" << result.target.kindName()
        //    << "id=" << result.target.canonicalId();

        return result;
    }

    SchematicSelectionTargetRef SchematicTargetResolver::refForItem(QGraphicsItem* item) const
    {
        if (item == nullptr)
        {
            return SchematicSelectionTargetRef();
        }

        const SchematicSelectionTargetRef roleRef = refForItemRole(item);

        if (roleRef.isValid())
        {
            return roleRef;
        }

        return refForItemFallback(item);
    }

    SchematicSelectionTargetRef SchematicTargetResolver::refForItemRole(QGraphicsItem* item) const
    {
        if (item == nullptr)
        {
            return SchematicSelectionTargetRef();
        }

        const QString connectionId = itemStringData(item, SchematicIdentityRole::ConnectionIdRole);
        const QString hiddenEndpointIdentity = itemStringData(item, SchematicIdentityRole::HiddenEndpointIdRole);

        if (!connectionId.isEmpty() && !hiddenEndpointIdentity.isEmpty())
        {
            const SchematicSelectionTargetRef ref = SchematicSelectionTargetRef::fromHiddenWirePoint(connectionId, hiddenEndpointIdentity);

            //if (ref.isValid())
            //{
            //    qInfo(lcPhase4TargetResolver) << "[PHASE5_1][TARGET_RESOLVE_BY_ROLE]"
            //        << "kind=HiddenWirePoint"
            //        << "id=" << ref.canonicalId();
            //}

            return ref;
        }

        if (!connectionId.isEmpty())
        {
            const SchematicSelectionTargetRef ref = SchematicSelectionTargetRef::fromWire(connectionId);

            //if (ref.isValid())
            //{
            //    qInfo(lcPhase4TargetResolver) << "[PHASE5_1][TARGET_RESOLVE_BY_ROLE]"
            //        << "kind=Wire"
            //        << "id=" << ref.canonicalId();
            //}

            return ref;
        }

        const QVariant kindValue = item->data(SchematicIdentityRole::KindRole);

        if (!kindValue.isValid())
        {
            return SchematicSelectionTargetRef();
        }

        const int kind = kindValue.toInt();

        if (kind == SchematicIdentityRole::Port)
        {
            const QString componentInstanceId = itemStringData(item, SchematicIdentityRole::ComponentInstanceIdRole);
            const QString connectorId = itemStringData(item, SchematicIdentityRole::ConnectorIdRole);
            const QString interfacePath = itemStringData(item, SchematicIdentityRole::InterfacePathRole);
            const SchematicSelectionTargetRef ref = SchematicSelectionTargetRef::fromPort(componentInstanceId, connectorId, interfacePath);

            if (ref.isValid())
            {
                //qInfo(lcPhase4TargetResolver) << "[PHASE5_1][TARGET_RESOLVE_BY_ROLE]"
                //    << "kind=Port"
                //    << "id=" << ref.canonicalId();
            }
            else
            {
                logFallbackWarning(QStringLiteral("Port"), QStringLiteral("invalid-or-incomplete-role-identity"));
            }

            return ref;
        }

        if (kind == SchematicIdentityRole::TopIoBlock)
        {
            const QString topIoIdentity = itemStringData(item, SchematicIdentityRole::TopIoIdentityRole);

            const SchematicSelectionTargetRef ref = SchematicSelectionTargetRef::fromTopIoBlock(topIoIdentity);

            if (ref.isValid())
            {
                //qInfo(lcPhase4TargetResolver) << "[PHASE5_1][TARGET_RESOLVE_BY_ROLE]"
                //    << "kind=TopIoBlock"
                //    << "id=" << ref.canonicalId();
            }
            else
            {
                logFallbackWarning(QStringLiteral("TopIoBlock"), QStringLiteral("invalid-or-incomplete-role-identity"));
            }
            return ref;
        }

        if (kind == SchematicIdentityRole::ComponentBlock)
        {
            const QString componentInstanceId = itemStringData(item, SchematicIdentityRole::ComponentInstanceIdRole);

            const SchematicSelectionTargetRef ref = SchematicSelectionTargetRef::fromComponentBlock(componentInstanceId);

            if (ref.isValid())
            {
                //qInfo(lcPhase4TargetResolver) << "[PHASE5_1][TARGET_RESOLVE_BY_ROLE]"
                //    << "kind=ComponentBlock"
                //    << "id=" << ref.canonicalId();
            }
            else
            {
                logFallbackWarning(QStringLiteral("ComponentBlock"), QStringLiteral("invalid-or-incomplete-role-identity"));
            }

            return ref;
        }

        logFallbackWarning(QString::fromLatin1(kindNameForRole(kind)), QStringLiteral("unknown-role-kind"));

        return SchematicSelectionTargetRef();
    }

    SchematicSelectionTargetRef SchematicTargetResolver::refForItemFallback(QGraphicsItem* item) const
    {
        if (item == nullptr)
        {
            return SchematicSelectionTargetRef();
        }

        if (SchematicPortItem* port = dynamic_cast<SchematicPortItem*>(item))
        {
            QString componentInstanceId = itemStringData(item, SchematicIdentityRole::ComponentInstanceIdRole);

            if (componentInstanceId.isEmpty())
            {
                if (SchematicComponentBlockItem* owner = dynamic_cast<SchematicComponentBlockItem*>(port->parentItem()))
                {
                    componentInstanceId = itemStringData(owner, SchematicIdentityRole::ComponentInstanceIdRole);

                    if (componentInstanceId.isEmpty())
                    {
                        componentInstanceId = owner->title();
                    }
                }
            }

            QString connectorId = itemStringData(item, SchematicIdentityRole::ConnectorIdRole);

            if (connectorId.isEmpty())
            {
                connectorId = port->fullLabel();
            }

            QString interfacePath = itemStringData(item, SchematicIdentityRole::InterfacePathRole);

            if (interfacePath.isEmpty())
            {
                interfacePath = port->fullLabel();
            }

            logFallbackWarning(QStringLiteral("Port"), QStringLiteral("skeleton-only-label-fallback"));

            return SchematicSelectionTargetRef::fromPort(componentInstanceId, connectorId, interfacePath);
        }

        if (SchematicTopIoBlockItem* topIo = dynamic_cast<SchematicTopIoBlockItem*>(item))
        {
            QString topIoIdentity = itemStringData(topIo, SchematicIdentityRole::TopIoIdentityRole);

            if (topIoIdentity.isEmpty())
            {
                topIoIdentity = QStringLiteral("fixed-top-io");
            }

            logFallbackWarning(QStringLiteral("TopIoBlock"), QStringLiteral("skeleton-only-fixed-top-io-fallback"));

            return SchematicSelectionTargetRef::fromTopIoBlock(topIoIdentity);
        }

        if (SchematicComponentBlockItem* block = dynamic_cast<SchematicComponentBlockItem*>(item))
        {
            QString componentInstanceId = itemStringData(block, SchematicIdentityRole::ComponentInstanceIdRole);

            if (componentInstanceId.isEmpty())
            {
                componentInstanceId = block->title();
            }

            logFallbackWarning(QStringLiteral("ComponentBlock"), QStringLiteral("skeleton-only-title-fallback"));

            return SchematicSelectionTargetRef::fromComponentBlock(componentInstanceId);
        }

        //qInfo(lcPhase4TargetResolver) << "[PHASE4][POINTER_IDENTITY_BLOCKED]";

        return SchematicSelectionTargetRef();
    }

    void SchematicTargetResolver::logFallbackWarning(const QString& kind, const QString& reason) const
    {
        qWarning(lcPhase4TargetResolver) << "[PHASE5_1][TARGET_RESOLVE_FALLBACK_WARNING]"
            << "kind=" << kind
            << "reason=" << reason;
    }

    bool SchematicTargetResolver::isAncestorOf(QGraphicsItem* possibleAncestor, QGraphicsItem* item) const
    {
        if (possibleAncestor == nullptr || item == nullptr)
        {
            return false;
        }

        QGraphicsItem* parent = item->parentItem();

        while (parent != nullptr)
        {
            if (parent == possibleAncestor)
            {
                return true;
            }

            parent = parent->parentItem();
        }

        return false;
    }

    QString SchematicTargetResolver::itemStringData(QGraphicsItem* item, int role) const
    {
        if (item == nullptr)
        {
            return QString();
        }

        const QVariant value = item->data(role);

        if (!value.isValid())
        {
            return QString();
        }

        return value.toString().trimmed();
    }
}