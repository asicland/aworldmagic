#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionRecord.h>
#include <UI/SchematicEditor/SchematicDesignExportSnapshot.h>
#include <UI/SchematicEditor/SchematicDesignGraphEdge.h>



namespace AL_UI
{
    class SchematicComponentBlockItem;
    class SchematicWireItem;

    class SchematicDesignExportSnapshotBuilder
    {
    public:
        SchematicDesignExportSnapshot build(
            const QList<SchematicComponentBlockItem*>& componentBlocks,
            const QHash<QString, VLNV>& componentVLNVBindings,
            const QList<SchematicConnectionRecord>& connectionRecords,
            const QList<SchematicDesignGraphEdge>& designGraphEdges,
            const QList<SchematicWireItem*>& wireItems) const;
    };
}



