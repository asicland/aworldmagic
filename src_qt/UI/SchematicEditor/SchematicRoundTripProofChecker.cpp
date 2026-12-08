#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicRoundTripProofChecker.h>



namespace AL_UI
{
    namespace
    {
        void failClosed(SchematicRoundTripProofResult* result, const QString& reason)
        {
            if (result == nullptr)
            {
                return;
            }

            result->created = false;
            result->valid = false;
            result->failureReason = reason;
        }

        QString componentVlnvKey(
            const QString& instanceId,
            const QString& vendor,
            const QString& library,
            const QString& name,
            const QString& version)
        {
            return QStringLiteral("%1|%2|%3|%4|%5").arg(instanceId, vendor, library, name, version);
        }

        QSet<QString> parsedComponentIds(const SchematicIpxactReloadInput& parsedInput)
        {
            QSet<QString> ids;

            for (const SchematicIpxactReloadComponentInstance& component : parsedInput.componentInstances)
            {
                ids.insert(component.instanceName);
            }

            return ids;
        }

        QSet<QString> snapshotComponentIds(const SchematicReloadSnapshot& snapshot)
        {
            QSet<QString> ids;
            
            for (const SchematicReloadComponentSnapshot& component : snapshot.components)
            {
                ids.insert(component.componentInstanceId);
            }
            return ids;
        }


        QSet<QString> reconstructionComponentIds(const SchematicReloadReconstructionResult& reconstruction)
        {
            QSet<QString> ids;

            for (const SchematicReloadComponentReconstruction& component : reconstruction.components)
            {
                ids.insert(component.componentInstanceId);
            }

            return ids;
        }

        QSet<QString> parsedComponentVlnvs(const SchematicIpxactReloadInput& parsedInput)
        {
            QSet<QString> vlnvs;

            for (const SchematicIpxactReloadComponentInstance& component : parsedInput.componentInstances)
            {
                vlnvs.insert(componentVlnvKey(
                    component.instanceName,
                    component.componentRefVendor,
                    component.componentRefLibrary,
                    component.componentRefName,
                    component.componentRefVersion));
            }

            return vlnvs;
        }

        QSet<QString> snapshotComponentVlnvs(const SchematicReloadSnapshot& snapshot)
        {
            QSet<QString> vlnvs;

            for (const SchematicReloadComponentSnapshot& component : snapshot.components)
            {
                vlnvs.insert(componentVlnvKey(
                    component.componentInstanceId,
                    component.componentRefVendor,
                    component.componentRefLibrary,
                    component.componentRefName,
                    component.componentRefVersion));
            }

            return vlnvs;
        }

        QSet<QString> reconstructionComponentVlnvs(const SchematicReloadReconstructionResult& reconstruction)
        {
            QSet<QString> vlnvs;

            for (const SchematicReloadComponentReconstruction& component : reconstruction.components)
            {
                vlnvs.insert(componentVlnvKey(
                    component.componentInstanceId,
                    component.componentRefVendor,
                    component.componentRefLibrary,
                    component.componentRefName,
                    component.componentRefVersion));
            }

            return vlnvs;
        }

        QSet<QString> parsedConnectionIds(const SchematicIpxactReloadInput& parsedInput)
        {
            QSet<QString> ids;

            for (const SchematicIpxactReloadInterconnection& connection : parsedInput.interconnections)
            {
                ids.insert(connection.connectionId);
            }

            return ids;
        }

        QSet<QString> snapshotConnectionIds(const SchematicReloadSnapshot& snapshot)
        {
            QSet<QString> ids;

            for (const SchematicReloadConnectionSnapshot& connection : snapshot.connections)
            {
                ids.insert(connection.connectionId);
            }

            return ids;
        }

        QSet<QString> reconstructionConnectionIds(const SchematicReloadReconstructionResult& reconstruction)
        {
            QSet<QString> ids;

            for (const SchematicReloadConnectionReconstruction& connection : reconstruction.connections)
            {
                ids.insert(connection.connectionId);
            }
            return ids;
        }

        QSet<QString> parsedActiveInterfacePairs(const SchematicIpxactReloadInput& parsedInput)
        {
            QSet<QString> pairs;

            for (const SchematicIpxactReloadInterconnection& connection : parsedInput.interconnections)
            {
                for (const SchematicIpxactReloadActiveInterface& activeInterface : connection.activeInterfaces)
                {
                    pairs.insert(QStringLiteral("%1|%2|%3").arg(connection.connectionId, activeInterface.componentRef, activeInterface.busRef));
                }
            }

            return pairs;
        }

        QSet<QString> snapshotActiveInterfacePairs(const SchematicReloadSnapshot& snapshot)
        {
            QSet<QString> pairs;

            for (const SchematicReloadConnectionSnapshot& connection : snapshot.connections)
            {
                pairs.insert(QStringLiteral("%1|%2|%3").arg(connection.connectionId, connection.source.componentRef, connection.source.busRef));
                pairs.insert(QStringLiteral("%1|%2|%3").arg(connection.connectionId, connection.target.componentRef, connection.target.busRef));
            }

            return pairs;
        }
    }

    SchematicRoundTripProofResult SchematicRoundTripProofChecker::check(
        const SchematicIpxactXmlPreviewResult& exportPreview,
        const SchematicIpxactReloadInput& parsedInput,
        const SchematicReloadSnapshot& reloadSnapshot,
        const SchematicReloadReconstructionResult& reconstructionPreview) const
    {
        SchematicRoundTripProofResult proof;
        proof.counts.exportComponentCount = exportPreview.componentInstanceCount;
        proof.counts.parsedComponentCount = parsedInput.componentInstances.size();
        proof.counts.snapshotComponentCount = reloadSnapshot.componentCount();
        proof.counts.reconstructionComponentBlockCount = reconstructionPreview.componentBlockCount;
        proof.counts.exportConnectionCount = exportPreview.interconnectionCount;
        proof.counts.parsedConnectionCount = parsedInput.interconnections.size();
        proof.counts.snapshotConnectionCount = reloadSnapshot.connectionCount();
        proof.counts.reconstructionConnectionRecordCount = reconstructionPreview.connectionRecordCount;
        proof.counts.reconstructionDesignGraphEdgeCount = reconstructionPreview.designGraphEdgeCount;
        proof.counts.reconstructionWireProjectionCount = reconstructionPreview.wireProjectionCount;
        proof.counts.exportActiveInterfaceCount = exportPreview.activeInterfaceCount;
        proof.counts.parsedActiveInterfaceCount = parsedInput.activeInterfaceCount();
        proof.counts.parsedRouteHintCount = parsedInput.awmSchematic.routeHints.size();
        proof.counts.snapshotRouteHintCount = reloadSnapshot.routeHintCount;

        if (!exportPreview.success || !exportPreview.xmlPreviewGenerated)
        {
            failClosed(&proof, QStringLiteral("export_preview_invalid"));

            return proof;
        }

        if (!parsedInput.parseSuccess || !parsedInput.reloadInputValid)
        {
            failClosed(&proof, QStringLiteral("parsed_input_invalid"));

            return proof;
        }

        if (!reloadSnapshot.isValid())
        {
            failClosed(&proof, QStringLiteral("reload_snapshot_invalid"));

            return proof;
        }

        if (!reconstructionPreview.isValid())
        {
            failClosed(&proof, QStringLiteral("reconstruction_preview_invalid"));

            return proof;
        }

        proof.counts.componentCountPreserved =
            proof.counts.exportComponentCount == proof.counts.parsedComponentCount &&
            proof.counts.parsedComponentCount == proof.counts.snapshotComponentCount &&
            proof.counts.snapshotComponentCount == proof.counts.reconstructionComponentBlockCount;

        if (!proof.counts.componentCountPreserved)
        {
            failClosed(&proof, QStringLiteral("component_count_mismatch"));

            return proof;
        }

        proof.counts.connectionCountPreserved =
            proof.counts.exportConnectionCount == proof.counts.parsedConnectionCount &&
            proof.counts.parsedConnectionCount == proof.counts.snapshotConnectionCount &&
            proof.counts.snapshotConnectionCount == proof.counts.reconstructionConnectionRecordCount &&
            proof.counts.reconstructionConnectionRecordCount == proof.counts.reconstructionDesignGraphEdgeCount &&
            proof.counts.reconstructionDesignGraphEdgeCount == proof.counts.reconstructionWireProjectionCount;

        if (!proof.counts.connectionCountPreserved)
        {
            failClosed(&proof, QStringLiteral("connection_count_mismatch"));

            return proof;
        }

        proof.counts.activeInterfaceMappingPreserved =
            proof.counts.exportActiveInterfaceCount == proof.counts.parsedActiveInterfaceCount &&
            parsedActiveInterfacePairs(parsedInput) == snapshotActiveInterfacePairs(reloadSnapshot);

        proof.activeInterfaceMappingPreserved = proof.counts.activeInterfaceMappingPreserved;

        if (!proof.activeInterfaceMappingPreserved)
        {
            failClosed(&proof, QStringLiteral("active_interface_mapping_mismatch"));

            return proof;
        }

        proof.counts.componentLayoutRestored =
            parsedInput.awmSchematic.componentLayouts.size() == proof.counts.snapshotComponentCount &&
            proof.counts.snapshotComponentCount == proof.counts.reconstructionComponentBlockCount;

        proof.componentLayoutRestored = proof.counts.componentLayoutRestored;

        if (!proof.componentLayoutRestored)
        {
            failClosed(&proof, QStringLiteral("component_layout_not_restored"));

            return proof;
        }

        proof.counts.routeHintCountPreserved =
            proof.counts.parsedRouteHintCount == proof.counts.snapshotRouteHintCount &&
            proof.counts.snapshotRouteHintCount == proof.counts.reconstructionWireProjectionCount;

        proof.routeHintPreserved = proof.counts.routeHintCountPreserved;

        if (!proof.routeHintPreserved)
        {
            failClosed(&proof, QStringLiteral("route_hint_count_mismatch"));

            return proof;
        }

        proof.counts.wireProjectionRecreated =
            proof.counts.connectionCountPreserved &&
            proof.counts.reconstructionWireProjectionCount == proof.counts.snapshotConnectionCount;

        proof.wireProjectionRecreated = proof.counts.wireProjectionRecreated;

        if (!proof.wireProjectionRecreated)
        {
            failClosed(&proof, QStringLiteral("wire_projection_not_recreated"));

            return proof;
        }

        proof.componentVlnvMappingPreserved =
            parsedComponentVlnvs(parsedInput) == snapshotComponentVlnvs(reloadSnapshot) &&
            snapshotComponentVlnvs(reloadSnapshot) == reconstructionComponentVlnvs(reconstructionPreview);

        if (!proof.componentVlnvMappingPreserved)
        {
            failClosed(&proof, QStringLiteral("component_vlnv_mapping_mismatch"));

            return proof;
        }

        proof.componentInstanceIdSetPreserved =
            parsedComponentIds(parsedInput) == snapshotComponentIds(reloadSnapshot) &&
            snapshotComponentIds(reloadSnapshot) == reconstructionComponentIds(reconstructionPreview);

        if (!proof.componentInstanceIdSetPreserved)
        {
            failClosed(&proof, QStringLiteral("component_instance_id_set_mismatch"));

            return proof;
        }

        proof.connectionIdSetPreserved =
            parsedConnectionIds(parsedInput) == snapshotConnectionIds(reloadSnapshot) &&
            snapshotConnectionIds(reloadSnapshot) == reconstructionConnectionIds(reconstructionPreview);

        if (!proof.connectionIdSetPreserved)
        {
            failClosed(&proof, QStringLiteral("connection_id_set_mismatch"));

            return proof;
        }

        if (proof.officialSave ||
            proof.previewFileWritten ||
            proof.reloadProductFeature ||
            proof.reloadSceneMutation ||
            proof.undoMutation ||
            proof.redoMutation ||
            proof.libraryMutation ||
            proof.componentDefinitionMutation ||
            proof.portItemCoordinatePersistence)
        {
            failClosed(&proof, QStringLiteral("forbidden_path_opened"));

            return proof;
        }

        proof.created = true;
        proof.valid = true;

        return proof;
    }
}
