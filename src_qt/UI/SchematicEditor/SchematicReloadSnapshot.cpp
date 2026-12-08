#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicReloadSnapshot.h>



namespace AL_UI
{
    int SchematicReloadSnapshot::componentCount() const
    {
        return components.size();
    }

    int SchematicReloadSnapshot::connectionCount() const
    {
        return connections.size();
    }

    int SchematicReloadSnapshot::reloadableComponentCount() const
    {
        int count = 0;

        for (const SchematicReloadComponentSnapshot& component : components)
        {
            if (component.reloadable)
            {
                ++count;
            }
        }

        return count;
    }

    int SchematicReloadSnapshot::reloadableConnectionCount() const
    {
        int count = 0;

        for (const SchematicReloadConnectionSnapshot& connection : connections)
        {
            if (connection.reloadable)
            {
                ++count;
            }
        }

        return count;
    }

    bool SchematicReloadSnapshot::isValid() const
    {
        return created && valid && failureReason.isEmpty();
    }

    QString SchematicReloadSnapshot::toLogString() const
    {
        if (isValid())
        {
            return QStringLiteral("PHASE6I_RELOAD_SNAPSHOT_CREATED "
                "componentCount=%1 "
                "connectionCount=%2 "
                "routeHintCount=%3 "
                "reloadableComponentCount=%4 "
                "reloadableConnectionCount=%5 "
                "portItemCoordinatePersistence=false "
                "selectionStatePersistence=false "
                "hoverStatePersistence=false "
                "undoStatePersistence=false "
                "reloadSnapshotCreated=true "
                "reconstructionPreviewCreated=false "
                "roundTripProofCreated=false "
                "reloadSceneMutation=false "
                "officialSave=false "
                "previewFileWritten=false "
                "undoMutation=false "
                "libraryMutation=false "
                "componentDefinitionMutation=false")
                .arg(componentCount())
                .arg(connectionCount())
                .arg(routeHintCount)
                .arg(reloadableComponentCount())
                .arg(reloadableConnectionCount());
        }

        return QStringLiteral("PHASE6I_RELOAD_SNAPSHOT_FAIL_CLOSED "
            "reason=%1 "
            "componentCount=%2 "
            "connectionCount=%3 "
            "routeHintCount=%4 "
            "reloadSnapshotCreated=false "
            "reconstructionPreviewCreated=false "
            "roundTripProofCreated=false "
            "reloadSceneMutation=false "
            "officialSave=false "
            "previewFileWritten=false "
            "undoMutation=false "
            "libraryMutation=false "
            "componentDefinitionMutation=false "
            "portItemCoordinatePersistence=false")
            .arg(failureReason.isEmpty() ? QStringLiteral("parsed_input_invalid") : failureReason)
            .arg(componentCount())
            .arg(connectionCount())
            .arg(routeHintCount);
    }
}