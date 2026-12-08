#pragma once

#include <UI/BuildOptionsH.h>

namespace AL_UI
{
    enum class SchematicSelectableKind
    {
        Invalid = 0,
        ComponentBlock,
        TopIoBlock,
        Port,
        Wire,
        HiddenWirePoint
    };

    class SchematicSelectionTargetRef
    {
    public:
        SchematicSelectionTargetRef();
        SchematicSelectionTargetRef(SchematicSelectableKind kind,
            const QString& canonicalId,
            const QString& domainKey = QString());

        static SchematicSelectionTargetRef fromComponentBlock(const QString& componentInstanceId);
        static SchematicSelectionTargetRef fromTopIoBlock(const QString& topIoIdentity);
        static SchematicSelectionTargetRef fromPort(const QString& componentInstanceId,
            const QString& connectorId,
            const QString& interfacePath);
        static SchematicSelectionTargetRef fromWire(const QString& connectionId);
        static SchematicSelectionTargetRef fromHiddenWirePoint(const QString& connectionId,
            const QString& hiddenEndpointIdentity);

        static SchematicSelectionTargetRef componentBlock(const QString& componentInstanceId);
        static SchematicSelectionTargetRef topIoBlock(const QString& topIoIdentity);
        static SchematicSelectionTargetRef port(const QString& componentInstanceId,
            const QString& connectorId,
            const QString& interfacePath);
        static SchematicSelectionTargetRef wire(const QString& connectionId);
        static SchematicSelectionTargetRef hiddenWirePoint(const QString& connectionId,
            const QString& hiddenEndpointIdentity);
        static SchematicSelectionTargetRef hiddenWirePoint(const QString& hiddenWirePointId);

        bool isValid() const;
        SchematicSelectableKind kind() const;
        QString canonicalId() const;
        QString domainKey() const;
        QString kindName() const;

        QString primaryId() const;
        QString componentInstanceId() const;
        QString connectorId() const;
        QString interfacePath() const;
        QString connectionId() const;
        QString hiddenEndpointIdentity() const;

        bool operator==(const SchematicSelectionTargetRef& other) const;
        bool operator!=(const SchematicSelectionTargetRef& other) const;
        bool operator<(const SchematicSelectionTargetRef& other) const;

    private:
        static QString normalized(const QString& value);
        static QString buildCanonicalId(SchematicSelectableKind kind,
            const QString& primaryId,
            const QString& componentInstanceId,
            const QString& connectorId,
            const QString& interfacePath,
            const QString& connectionId,
            const QString& hiddenEndpointIdentity);
        static QString buildDomainKey(SchematicSelectableKind kind,
            const QString& canonicalId);

    private:
        SchematicSelectableKind kind_;
        QString primaryId_;
        QString componentInstanceId_;
        QString connectorId_;
        QString interfacePath_;
        QString connectionId_;
        QString hiddenEndpointIdentity_;
        QString domainKey_;
    };
    
}

Q_DECLARE_METATYPE(AL_UI::SchematicSelectionTargetRef)


