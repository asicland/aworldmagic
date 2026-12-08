#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionRecord.h>
#include <UI/SchematicEditor/SchematicDesignGraphEdge.h>



namespace AL_UI
{
    class SchematicDesignGraphRegistry
    {
    public:
        SchematicDesignGraphRegistry();

        bool createEdgeForConnection(const SchematicConnectionRecord& record, SchematicDesignGraphEdge* edge, QString* failureReason);
        bool containsConnectionEdge(const QString& connectionId) const;
        bool removeEdgeForConnection(const QString& connectionId);
        QList<SchematicDesignGraphEdge> edges() const;
        int edgeCount() const;

    private:
        QList<SchematicDesignGraphEdge> edges_;
        QSet<QString> connectionIds_;
    };
}



