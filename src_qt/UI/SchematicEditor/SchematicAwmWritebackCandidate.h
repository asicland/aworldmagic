#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionIdentityCandidate.h>



namespace AL_UI
{
    struct SchematicAwmComponentLayoutWriteback
    {
        QString componentInstanceId;
        QPointF position;
    };

    struct SchematicAwmTopIoLayoutWriteback
    {
        QString ownerDesignId;
        QString busInterfaceName;
        QPointF position;
    };

    struct SchematicAwmComponentSourceInstanceWriteback
    {
        QString instanceName;
        QString vendor;
        QString library;
        QString name;
        QString version;
    };

    struct SchematicAwmComponentInstanceParameterWriteback
    {
        QString componentInstanceId;
        QString parameterId;
        QString value;
    };

    struct SchematicIpxactInterconnectionDeleteWriteback
    {
        QString connectionId;
        QString classification;
        QString interconnectionName;
        QString matchedInterconnectionIdOrName;
        QString expectedEndpointPairKey;
        QString sourceComponentInstanceId;
        QString sourceEndpointId;
        QString sourceOwnerBlockType;
        QString targetComponentInstanceId;
        QString targetEndpointId;
        QString targetOwnerBlockType;
        int exactMatchCount = 0;
        bool awmConnectionRemovalRequired = false;
        bool ipxactInterconnectionRemovalRequired = false;
    };

    struct SchematicIpxactComponentInstanceDeleteWriteback
    {
        QString componentInstanceId;
        QString componentRefVendor;
        QString componentRefLibrary;
        QString componentRefName;
        QString componentRefVersion;
        int exactMatchCount = 0;
        QStringList dependentConnectionIds;
        int dependentWireDeleteCount = 0;
        bool componentLayoutRemovalRequired = false;
        bool componentInstanceRemovalRequired = false;
        bool allOrNothing = true;
    };

    struct SchematicAwmWritebackCandidate
    {
        QString schemaVersion = QStringLiteral("phase9c3_mvp");
        QVector<SchematicAwmComponentSourceInstanceWriteback> componentSourceInstances;
        QVector<SchematicAwmComponentInstanceParameterWriteback> componentInstanceParameters;
        QVector<SchematicAwmComponentLayoutWriteback> componentLayouts;
        QVector<SchematicAwmTopIoLayoutWriteback> topIoLayouts;
        QVector<SchematicConnectionIdentityCandidate> connectionIdentities;
        QStringList awmConnectionDeleteIds;
        QVector<SchematicIpxactInterconnectionDeleteWriteback> ipxactInterconnectionDeletes;
        QVector<SchematicIpxactComponentInstanceDeleteWriteback> componentInstanceDeletes;
        int connectionCandidateCount = 0;
        int invalidConnectionCandidateCount = 0;
        int deferredConnectionCandidateCount = 0;
        bool connectionIdentityCandidatesValid = true;

        bool isEmpty() const;
        int componentSourceInstanceCount() const;
        int componentLayoutCount() const;
        int topIoLayoutCount() const;
        int connectionIdentityCount() const;
        int validConnectionCandidateCount() const;
        QString candidateXml() const;
        QString candidateHash() const;
        int candidateLength() const;
        void sortDeterministically();
    };
}



