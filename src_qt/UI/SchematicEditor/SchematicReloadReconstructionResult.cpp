#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicReloadReconstructionResult.h>



namespace AL_UI
{
    bool SchematicReloadReconstructionResult::isValid() const
    {
        return created && valid && failureReason.isEmpty();
    }

    QString SchematicReloadReconstructionResult::toLogString() const
    {
        if (isValid())
        {
            return QStringLiteral("PHASE6I_RELOAD_RECONSTRUCTION_PREVIEW_CREATED "
                "componentBlockCount=%1 "
                "projectedPortItemCount=%2 "
                "connectionRecordCount=%3 "
                "designGraphEdgeCount=%4 "
                "wireProjectionCount=%5 "
                "reloadSnapshotCreated=true "
                "reconstructionPreviewCreated=true "
                "roundTripProofCreated=false "
                "reloadSceneMutation=false "
                "officialSave=false "
                "previewFileWritten=false "
                "undoMutation=false "
                "libraryMutation=false "
                "componentDefinitionMutation=false "
                "portItemCoordinatePersistence=false "
                "selectionStatePersistence=false "
                "hoverStatePersistence=false "
                "previewHighlightPersistence=false")
                .arg(componentBlockCount)
                .arg(projectedPortItemCount)
                .arg(connectionRecordCount)
                .arg(designGraphEdgeCount)
                .arg(wireProjectionCount);
        }

        return QStringLiteral("PHASE6I_RELOAD_RECONSTRUCTION_PREVIEW_FAIL_CLOSED "
            "reason=%1 "
            "componentBlockCount=%2 "
            "projectedPortItemCount=%3 "
            "connectionRecordCount=%4 "
            "designGraphEdgeCount=%5 "
            "wireProjectionCount=%6 "
            "reloadSnapshotCreated=true "
            "reconstructionPreviewCreated=false "
            "roundTripProofCreated=false "
            "reloadSceneMutation=false "
            "officialSave=false "
            "previewFileWritten=false "
            "undoMutation=false "
            "libraryMutation=false "
            "componentDefinitionMutation=false "
            "portItemCoordinatePersistence=false")
            .arg(failureReason.isEmpty()
                ? QStringLiteral("reload_snapshot_invalid")
                : failureReason)
            .arg(componentBlockCount)
            .arg(projectedPortItemCount)
            .arg(connectionRecordCount)
            .arg(designGraphEdgeCount)
            .arg(wireProjectionCount);
    }
}
