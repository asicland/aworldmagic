#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicReloadInputPolicy
    {
        QString inputKind;

        bool officialSaveInput = false;
        bool previewFileInput = false;
        bool futureOfficialDesignFileInput = false;
        bool reloadProductFeature = false;
        bool undoMutation = false;
        bool redoMutation = false;
        bool libraryMutation = false;
        bool ipxactComponentMutation = false;
        bool portItemCoordinatePersistence = false;

        static SchematicReloadInputPolicy phase6IMinimalPreviewStringPolicy();
        QString toLogString() const;
    };

    struct SchematicMinimalReloadSchemaBoundary
    {
        QString schemaKind;

        bool schemaVersionMarkerAllowed = false;
        bool componentLayoutAllowed = false;
        bool connectionRouteHintAllowed = false;
        bool optionalViewportMetadataAllowed = false;

        bool portItemCoordinatePersistence = false;
        bool portItemManualSideOverridePersistence = false;
        bool portItemManualOrderPersistence = false;
        bool selectionStatePersistence = false;
        bool hoverStatePersistence = false;
        bool previewHighlightPersistence = false;
        bool undoStatePersistence = false;
        bool redoStatePersistence = false;
        bool manualRouteEditorStatePersistence = false;
        bool finalPersistenceSchema = false;

        static SchematicMinimalReloadSchemaBoundary phase6IMinimalBoundary();
        QString toLogString() const;
    };
}



