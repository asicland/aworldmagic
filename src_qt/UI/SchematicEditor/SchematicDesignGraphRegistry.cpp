#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicDesignGraphRegistry.h>



namespace AL_UI
{
    SchematicDesignGraphRegistry::SchematicDesignGraphRegistry()
        : edges_()
        , connectionIds_()
    {

    }

    bool SchematicDesignGraphRegistry::createEdgeForConnection(
        const SchematicConnectionRecord& record,
        SchematicDesignGraphEdge* edge,
        QString* failureReason)
    {
        if (edge == nullptr)
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("edge-output-missing");
            }

            return false;
        }

        if (!record.created || record.connectionId.trimmed().isEmpty())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("invalid-connection-record");
            }

            return false;
        }

        if (!record.sourceEndpoint.isComplete() || !record.targetEndpoint.isComplete())
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("invalid-endpoint");
            }

            return false;
        }

        if (record.sourceEndpoint.isSameEndpointAs(record.targetEndpoint))
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("same-endpoint");
            }

            return false;
        }

        if (containsConnectionEdge(record.connectionId))
        {
            if (failureReason != nullptr)
            {
                *failureReason = QStringLiteral("duplicate-graph-edge");
            }

            return false;
        }

        SchematicDesignGraphEdge createdEdge;
        createdEdge.connectionId = record.connectionId;
        createdEdge.edgeId = QStringLiteral("edge_%1").arg(record.connectionId);
        createdEdge.sourceEndpoint = record.sourceEndpoint;
        createdEdge.targetEndpoint = record.targetEndpoint;

        edges_.append(createdEdge);

        connectionIds_.insert(record.connectionId);

        *edge = createdEdge;

        return true;
    }

    bool SchematicDesignGraphRegistry::containsConnectionEdge(const QString& connectionId) const
    {
        return connectionIds_.contains(connectionId);
    }

    bool SchematicDesignGraphRegistry::removeEdgeForConnection(const QString& connectionId)
    {
        for (int index = 0; index < edges_.size(); ++index)
        {
            if (edges_.at(index).connectionId == connectionId)
            {
                edges_.removeAt(index);

                connectionIds_.remove(connectionId);

                return true;
            }
        }

        return false;
    }

    QList<SchematicDesignGraphEdge> SchematicDesignGraphRegistry::edges() const
    {
        return edges_;
    }

    int SchematicDesignGraphRegistry::edgeCount() const
    {
        return edges_.size();
    }
}
