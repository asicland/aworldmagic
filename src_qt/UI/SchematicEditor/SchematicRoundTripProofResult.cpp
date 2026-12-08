#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicRoundTripProofResult.h>



namespace AL_UI
{
    namespace
    {
        QString boolText(bool value)
        {
            return value ? QStringLiteral("true") : QStringLiteral("false");
        }
    }

    bool SchematicRoundTripProofResult::isValid() const
    {
        return created && valid && failureReason.isEmpty();
    }

    QString SchematicRoundTripProofResult::failureSummary() const
    {
        return failureReason.isEmpty() ? QStringLiteral("round_trip_proof_invalid") : failureReason;
    }

    QString SchematicRoundTripProofResult::toLogString() const
    {
        if (isValid())
        {
            return QStringLiteral("PHASE6I_ROUND_TRIP_PROOF "
                "componentCountPreserved=%1 "
                "connectionCountPreserved=%2 "
                "activeInterfaceMappingPreserved=%3 "
                "componentVlnvMappingPreserved=%4 "
                "componentInstanceIdSetPreserved=%5 "
                "connectionIdSetPreserved=%6 "
                "componentLayoutRestored=%7 "
                "routeHintPreserved=%8 "
                "wireProjectionRecreated=%9 "
                "exportComponentCount=%10 "
                "parsedComponentCount=%11 "
                "snapshotComponentCount=%12 "
                "reconstructionComponentBlockCount=%13 "
                "exportConnectionCount=%14 "
                "parsedConnectionCount=%15 "
                "snapshotConnectionCount=%16 "
                "reconstructionConnectionRecordCount=%17 "
                "reconstructionDesignGraphEdgeCount=%18 "
                "reconstructionWireProjectionCount=%19 "
                "exportActiveInterfaceCount=%20 "
                "parsedActiveInterfaceCount=%21 "
                "parsedRouteHintCount=%22 "
                "snapshotRouteHintCount=%23 "
                "roundTripProofCreated=true "
                "reloadSnapshotCreated=true "
                "reconstructionPreviewCreated=true "
                "reloadSceneMutation=false "
                "officialSave=false "
                "previewFileWritten=false "
                "undoMutation=false "
                "libraryMutation=false "
                "componentDefinitionMutation=false "
                "portItemCoordinatePersistence=false")
                .arg(boolText(counts.componentCountPreserved),
                    boolText(counts.connectionCountPreserved),
                    boolText(activeInterfaceMappingPreserved),
                    boolText(componentVlnvMappingPreserved),
                    boolText(componentInstanceIdSetPreserved),
                    boolText(connectionIdSetPreserved),
                    boolText(componentLayoutRestored),
                    boolText(routeHintPreserved),
                    boolText(wireProjectionRecreated))
                .arg(counts.exportComponentCount)
                .arg(counts.parsedComponentCount)
                .arg(counts.snapshotComponentCount)
                .arg(counts.reconstructionComponentBlockCount)
                .arg(counts.exportConnectionCount)
                .arg(counts.parsedConnectionCount)
                .arg(counts.snapshotConnectionCount)
                .arg(counts.reconstructionConnectionRecordCount)
                .arg(counts.reconstructionDesignGraphEdgeCount)
                .arg(counts.reconstructionWireProjectionCount)
                .arg(counts.exportActiveInterfaceCount)
                .arg(counts.parsedActiveInterfaceCount)
                .arg(counts.parsedRouteHintCount)
                .arg(counts.snapshotRouteHintCount);
        }

        return QStringLiteral("PHASE6I_ROUND_TRIP_PROOF_FAIL_CLOSED "
            "reason=%1 "
            "componentCountPreserved=false "
            "connectionCountPreserved=false "
            "activeInterfaceMappingPreserved=false "
            "componentLayoutRestored=false "
            "wireProjectionRecreated=false "
            "roundTripProofCreated=false "
            "reloadSceneMutation=false "
            "officialSave=false "
            "previewFileWritten=false "
            "undoMutation=false "
            "libraryMutation=false "
            "componentDefinitionMutation=false "
            "portItemCoordinatePersistence=false")
            .arg(failureSummary());
    }
}