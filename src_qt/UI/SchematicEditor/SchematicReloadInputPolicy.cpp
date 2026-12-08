#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicReloadInputPolicy.h>



namespace AL_UI
{
    namespace
    {
        QString boolText(bool value)
        {
            return value ? QStringLiteral("true") : QStringLiteral("false");
        }
    }

    SchematicReloadInputPolicy SchematicReloadInputPolicy::phase6IMinimalPreviewStringPolicy()
    {
        SchematicReloadInputPolicy policy;
        policy.inputKind = QStringLiteral("phase6h_xml_preview_string");
        policy.officialSaveInput = false;
        policy.previewFileInput = false;
        policy.futureOfficialDesignFileInput = false;
        policy.reloadProductFeature = false;
        policy.undoMutation = false;
        policy.redoMutation = false;
        policy.libraryMutation = false;
        policy.ipxactComponentMutation = false;
        policy.portItemCoordinatePersistence = false;

        return policy;
    }

    QString SchematicReloadInputPolicy::toLogString() const
    {
        return QStringLiteral("PHASE6I_RELOAD_INPUT_POLICY_LOCKED "
            "inputKind=%1 "
            "officialSaveInput=%2 "
            "previewFileInput=%3 "
            "futureOfficialDesignFileInput=%4 "
            "reloadProductFeature=%5 "
            "undoMutation=%6 "
            "redoMutation=%7 "
            "libraryMutation=%8 "
            "ipxactComponentMutation=%9 "
            "portItemCoordinatePersistence=%10")
            .arg(inputKind,
                boolText(officialSaveInput),
                boolText(previewFileInput),
                boolText(futureOfficialDesignFileInput),
                boolText(reloadProductFeature),
                boolText(undoMutation),
                boolText(redoMutation),
                boolText(libraryMutation),
                boolText(ipxactComponentMutation))
            .arg(boolText(portItemCoordinatePersistence));
    }

    SchematicMinimalReloadSchemaBoundary SchematicMinimalReloadSchemaBoundary::phase6IMinimalBoundary()
    {
        SchematicMinimalReloadSchemaBoundary boundary;
        boundary.schemaKind = QStringLiteral("awm_schematic_phase6i_minimal_reload");
        boundary.schemaVersionMarkerAllowed = true;
        boundary.componentLayoutAllowed = true;
        boundary.connectionRouteHintAllowed = true;
        boundary.optionalViewportMetadataAllowed = false;
        boundary.portItemCoordinatePersistence = false;
        boundary.portItemManualSideOverridePersistence = false;
        boundary.portItemManualOrderPersistence = false;
        boundary.selectionStatePersistence = false;
        boundary.hoverStatePersistence = false;
        boundary.previewHighlightPersistence = false;
        boundary.undoStatePersistence = false;
        boundary.redoStatePersistence = false;
        boundary.manualRouteEditorStatePersistence = false;
        boundary.finalPersistenceSchema = false;

        return boundary;
    }

    QString SchematicMinimalReloadSchemaBoundary::toLogString() const
    {
        return QStringLiteral("PHASE6I_MINIMAL_RELOAD_SCHEMA_BOUNDARY_LOCKED "
            "schemaKind=%1 "
            "schemaVersionMarkerAllowed=%2 "
            "componentLayoutAllowed=%3 "
            "connectionRouteHintAllowed=%4 "
            "optionalViewportMetadataAllowed=%5 "
            "portItemCoordinatePersistence=%6 "
            "portItemManualSideOverridePersistence=%7 "
            "portItemManualOrderPersistence=%8 "
            "selectionStatePersistence=%9 "
            "hoverStatePersistence=%10 "
            "previewHighlightPersistence=%11 "
            "undoStatePersistence=%12 "
            "redoStatePersistence=%13 "
            "manualRouteEditorStatePersistence=%14 "
            "finalPersistenceSchema=%15")
            .arg(schemaKind,
                boolText(schemaVersionMarkerAllowed),
                boolText(componentLayoutAllowed),
                boolText(connectionRouteHintAllowed),
                boolText(optionalViewportMetadataAllowed),
                boolText(portItemCoordinatePersistence),
                boolText(portItemManualSideOverridePersistence),
                boolText(portItemManualOrderPersistence),
                boolText(selectionStatePersistence))
            .arg(boolText(hoverStatePersistence),
                boolText(previewHighlightPersistence),
                boolText(undoStatePersistence),
                boolText(redoStatePersistence),
                boolText(manualRouteEditorStatePersistence))
            .arg(boolText(finalPersistenceSchema));
    }
}