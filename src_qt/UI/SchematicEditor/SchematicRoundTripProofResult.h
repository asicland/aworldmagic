#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicRoundTripCountComparison
    {
        int exportComponentCount = 0;
        int parsedComponentCount = 0;
        int snapshotComponentCount = 0;
        int reconstructionComponentBlockCount = 0;

        int exportConnectionCount = 0;
        int parsedConnectionCount = 0;
        int snapshotConnectionCount = 0;
        int reconstructionConnectionRecordCount = 0;
        int reconstructionDesignGraphEdgeCount = 0;
        int reconstructionWireProjectionCount = 0;

        int exportActiveInterfaceCount = 0;
        int parsedActiveInterfaceCount = 0;

        int parsedRouteHintCount = 0;
        int snapshotRouteHintCount = 0;

        bool componentCountPreserved = false;
        bool connectionCountPreserved = false;
        bool activeInterfaceMappingPreserved = false;
        bool routeHintCountPreserved = false;
        bool componentLayoutRestored = false;
        bool wireProjectionRecreated = false;
    };

    struct SchematicRoundTripProofResult
    {
        SchematicRoundTripCountComparison counts;

        bool componentVlnvMappingPreserved = false;
        bool componentInstanceIdSetPreserved = false;
        bool connectionIdSetPreserved = false;
        bool activeInterfaceMappingPreserved = false;
        bool componentLayoutRestored = false;
        bool routeHintPreserved = false;
        bool wireProjectionRecreated = false;

        bool officialSave = false;
        bool previewFileWritten = false;
        bool reloadProductFeature = false;
        bool reloadSceneMutation = false;
        bool undoMutation = false;
        bool redoMutation = false;
        bool libraryMutation = false;
        bool componentDefinitionMutation = false;
        bool portItemCoordinatePersistence = false;

        QStringList warnings;
        QString failureReason;

        bool created = false;
        bool valid = false;

        bool isValid() const;
        QString failureSummary() const;
        QString toLogString() const;
    };
}



