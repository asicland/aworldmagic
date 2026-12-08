#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase4IdentityRef, "phase4.identityref")

    SchematicSelectionTargetRef::SchematicSelectionTargetRef()
        : kind_(SchematicSelectableKind::Invalid)
        , primaryId_()
        , componentInstanceId_()
        , connectorId_()
        , interfacePath_()
        , connectionId_()
        , hiddenEndpointIdentity_()
        , domainKey_()
    {

    }

    SchematicSelectionTargetRef::SchematicSelectionTargetRef(
        SchematicSelectableKind kind,
        const QString& canonicalId,
        const QString& domainKey)
        : kind_(kind)
        , primaryId_(normalized(canonicalId))
        , componentInstanceId_(kind == SchematicSelectableKind::ComponentBlock ? normalized(canonicalId) : QString())
        , connectorId_()
        , interfacePath_()
        , connectionId_(kind == SchematicSelectableKind::Wire ? normalized(canonicalId) : QString())
        , hiddenEndpointIdentity_()
        , domainKey_(domainKey.isEmpty() ? buildDomainKey(kind, normalized(canonicalId)) : normalized(domainKey))
    {
        if (!isValid())
        {
            kind_ = SchematicSelectableKind::Invalid;
            primaryId_.clear();
            componentInstanceId_.clear();
            connectorId_.clear();
            interfacePath_.clear();
            connectionId_.clear();
            hiddenEndpointIdentity_.clear();
            domainKey_.clear();
        }
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::fromComponentBlock(const QString& componentInstanceId)
    {
        SchematicSelectionTargetRef ref;
        ref.kind_ = SchematicSelectableKind::ComponentBlock;
        ref.componentInstanceId_ = normalized(componentInstanceId);
        ref.primaryId_ = ref.componentInstanceId_;
        ref.domainKey_ = buildDomainKey(ref.kind_, ref.canonicalId());

        if (!ref.isValid())
        {
        //    qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REJECT]"
        //        << "reason=invalid-persistable-identity"
        //        << "kind=ComponentBlock";

            return SchematicSelectionTargetRef();
        }

        //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REF_CREATED]"
        //    << "kind=ComponentBlock"
        //    << "id=" << ref.componentInstanceId_;

        return ref;
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::fromTopIoBlock(const QString& topIoIdentity)
    {
        SchematicSelectionTargetRef ref;
        ref.kind_ = SchematicSelectableKind::TopIoBlock;
        ref.primaryId_ = normalized(topIoIdentity);
        ref.domainKey_ = buildDomainKey(ref.kind_, ref.canonicalId());

        if (!ref.isValid())
        {
            //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REJECT]"
            //    << "reason=invalid-persistable-identity"
            //    << "kind=TopIoBlock";

            return SchematicSelectionTargetRef();
        }

        //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REF_CREATED]"
        //    << "kind=TopIoBlock"
        //    << "id=" << ref.primaryId_;

        return ref;
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::fromPort(const QString& componentInstanceId,
        const QString& connectorId,
        const QString& interfacePath)
    {
        SchematicSelectionTargetRef ref;
        ref.kind_ = SchematicSelectableKind::Port;
        ref.componentInstanceId_ = normalized(componentInstanceId);
        ref.connectorId_ = normalized(connectorId);
        ref.interfacePath_ = normalized(interfacePath);
        ref.primaryId_ = buildCanonicalId(ref.kind_, QString(), ref.componentInstanceId_, ref.connectorId_, ref.interfacePath_, QString(), QString());
        ref.domainKey_ = buildDomainKey(ref.kind_, ref.canonicalId());

        if (!ref.isValid())
        {
            //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REJECT]"
            //    << "reason=invalid-persistable-identity"
            //    << "kind=Port";

            return SchematicSelectionTargetRef();
        }

        //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REF_CREATED]"
        //    << "kind=Port"
        //    << "component=" << ref.componentInstanceId_
        //    << "connector=" << ref.connectorId_
        //    << "interfacePath=" << ref.interfacePath_;

        return ref;
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::fromWire(const QString& connectionId)
    {
        SchematicSelectionTargetRef ref;
        ref.kind_ = SchematicSelectableKind::Wire;
        ref.connectionId_ = normalized(connectionId);
        ref.primaryId_ = ref.connectionId_;
        ref.domainKey_ = buildDomainKey(ref.kind_, ref.canonicalId());

        if (!ref.isValid())
        {
            //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REJECT]"
            //    << "reason=invalid-persistable-identity"
            //    << "kind=Wire";

            return SchematicSelectionTargetRef();
        }

        //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REF_CREATED]"
        //    << "kind=Wire"
        //    << "connectionId=" << ref.connectionId_;

        return ref;
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::fromHiddenWirePoint(const QString& connectionId,
        const QString& hiddenEndpointIdentity)
    {
        SchematicSelectionTargetRef ref;
        ref.kind_ = SchematicSelectableKind::HiddenWirePoint;
        ref.connectionId_ = normalized(connectionId);
        ref.hiddenEndpointIdentity_ = normalized(hiddenEndpointIdentity);
        ref.primaryId_ = buildCanonicalId(ref.kind_, QString(), QString(), QString(), QString(), ref.connectionId_, ref.hiddenEndpointIdentity_);
        ref.domainKey_ = buildDomainKey(ref.kind_, ref.canonicalId());

        if (!ref.isValid())
        {
            //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REJECT]"
            //    << "reason=invalid-persistable-identity"
            //    << "kind=HiddenWirePoint";

            return SchematicSelectionTargetRef();
        }

        //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REF_CREATED]"
        //    << "kind=HiddenWirePoint"
        //    << "connectionId=" << ref.connectionId_
        //    << "hiddenEndpoint=" << ref.hiddenEndpointIdentity_;

        return ref;
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::componentBlock(const QString& componentInstanceId)
    {
        return fromComponentBlock(componentInstanceId);
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::topIoBlock(const QString& topIoIdentity)
    {
        return fromTopIoBlock(topIoIdentity);
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::port(const QString& componentInstanceId, const QString& connectorId, const QString& interfacePath)
    {
        return fromPort(componentInstanceId, connectorId, interfacePath);
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::wire(const QString& connectionId)
    {
        return fromWire(connectionId);
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::hiddenWirePoint(const QString& connectionId, const QString& hiddenEndpointIdentity)
    {
        return fromHiddenWirePoint(connectionId, hiddenEndpointIdentity);
    }

    SchematicSelectionTargetRef SchematicSelectionTargetRef::hiddenWirePoint(const QString& hiddenWirePointId)
    {
        Q_UNUSED(hiddenWirePointId)

        //qInfo(lcPhase4IdentityRef) << "[PHASE4][IDENTITY_REJECT]"
        //<< "reason=invalid-persistable-identity"
        //<< "kind=HiddenWirePoint";
        
        return SchematicSelectionTargetRef();
    }

    bool SchematicSelectionTargetRef::isValid() const
    {
        switch (kind_)
        {
        case SchematicSelectableKind::ComponentBlock:
            return !componentInstanceId_.isEmpty();
        case SchematicSelectableKind::TopIoBlock:
            return !primaryId_.isEmpty();
        case SchematicSelectableKind::Port:
            return !componentInstanceId_.isEmpty() && !connectorId_.isEmpty() && !interfacePath_.isEmpty();
        case SchematicSelectableKind::Wire:
            return !connectionId_.isEmpty();
        case SchematicSelectableKind::HiddenWirePoint:
            return !connectionId_.isEmpty() && !hiddenEndpointIdentity_.isEmpty();
        case SchematicSelectableKind::Invalid:
        default:
            return false;
        }
    }

    SchematicSelectableKind SchematicSelectionTargetRef::kind() const
    {
        return kind_;
    }

    QString SchematicSelectionTargetRef::canonicalId() const
    {
        return buildCanonicalId(kind_, primaryId_, componentInstanceId_, connectorId_, interfacePath_, connectionId_, hiddenEndpointIdentity_);
    }

    QString SchematicSelectionTargetRef::domainKey() const
    {
        return domainKey_;
    }

    QString SchematicSelectionTargetRef::kindName() const
    {
        switch (kind_)
        {
        case SchematicSelectableKind::ComponentBlock:
             return QStringLiteral("ComponentBlock");
        case SchematicSelectableKind::TopIoBlock:
             return QStringLiteral("TopIoBlock");
        case SchematicSelectableKind::Port:
             return QStringLiteral("Port");
        case SchematicSelectableKind::Wire:
             return QStringLiteral("Wire");
        case SchematicSelectableKind::HiddenWirePoint:
             return QStringLiteral("HiddenWirePoint");
        case SchematicSelectableKind::Invalid:
        default:
            return QStringLiteral("Invalid");
        }
    }

    QString SchematicSelectionTargetRef::primaryId() const
    {
        return primaryId_;
    }

    QString SchematicSelectionTargetRef::componentInstanceId() const
    {
        return componentInstanceId_;
    }

    QString SchematicSelectionTargetRef::connectorId() const
    {
        return connectorId_;
    }

    QString SchematicSelectionTargetRef::interfacePath() const
    {
        return interfacePath_;
    }

    QString SchematicSelectionTargetRef::connectionId() const
    {
        return connectionId_;
    }

    QString SchematicSelectionTargetRef::hiddenEndpointIdentity() const
    {
        return hiddenEndpointIdentity_;
    }

    bool SchematicSelectionTargetRef::operator==(const SchematicSelectionTargetRef& other) const
    {
        return kind_ == other.kind_ && canonicalId() == other.canonicalId();
    }

    bool SchematicSelectionTargetRef::operator!=(const SchematicSelectionTargetRef& other) const
    {
        return !(*this == other);
    }

    bool SchematicSelectionTargetRef::operator<(const SchematicSelectionTargetRef& other) const
    {
        if (kind_ != other.kind_)
        {
            return static_cast<int>(kind_) < static_cast<int>(other.kind_);
        }

        return canonicalId() < other.canonicalId();
    }

    QString SchematicSelectionTargetRef::normalized(const QString& value)
    {
        return value.trimmed();
    }

    QString SchematicSelectionTargetRef::buildCanonicalId(SchematicSelectableKind kind,
        const QString& primaryId,
        const QString& componentInstanceId,
        const QString& connectorId,
        const QString& interfacePath,
        const QString& connectionId,
        const QString& hiddenEndpointIdentity)
    {
        switch (kind)
        {
        case SchematicSelectableKind::ComponentBlock:
            return componentInstanceId;
        case SchematicSelectableKind::TopIoBlock:
            return primaryId;
        case SchematicSelectableKind::Port:
            return componentInstanceId + QStringLiteral("::") + connectorId + QStringLiteral("::") + interfacePath;
        case SchematicSelectableKind::Wire:
            return connectionId;
        case SchematicSelectableKind::HiddenWirePoint:
            return connectionId + QStringLiteral("::") + hiddenEndpointIdentity;
        case SchematicSelectableKind::Invalid:
        default:
            return QString();
        }
    }

    QString SchematicSelectionTargetRef::buildDomainKey(SchematicSelectableKind kind,
        const QString& canonicalId)
    {
        switch (kind)
        {
        case SchematicSelectableKind::ComponentBlock:
            return QStringLiteral("component:%1").arg(canonicalId);
        case SchematicSelectableKind::TopIoBlock:
            return QStringLiteral("topio:%1").arg(canonicalId);
        case SchematicSelectableKind::Port:
            return QStringLiteral("port:%1").arg(canonicalId);
        case SchematicSelectableKind::Wire:
            return QStringLiteral("wire:%1").arg(canonicalId);
        case SchematicSelectableKind::HiddenWirePoint:
            return QStringLiteral("hidden-wire-point:%1").arg(canonicalId);
        case SchematicSelectableKind::Invalid:
        default:
            return QString();
        }
    }
}
