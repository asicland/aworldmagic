#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicAwmWritebackCandidate.h>



namespace AL_UI
{
    struct AwmSchematicReloadVerificationResult
    {
        bool targetExists = false;
        bool targetReadable = false;
        bool xmlParseOk = false;
        bool rootDesignVendorExtensionsFound = false;
        int awmSchematicCount = 0;
        bool schemaVersionFound = false;
        bool schemaVersionReadable = false;
        QString schemaVersionValue;

        int componentLayoutExpectedCount = 0;
        int componentLayoutReloadedCount = 0;
        bool componentLayoutCountMatches = false;
        bool componentIdentityMatches = false;
        bool componentCoordinateMatches = false;
        int componentRuntimeItemCount = 0;
        bool componentRuntimeIdentityMatches = false;
        bool componentRuntimeCoordinateMatches = false;
        bool componentLayoutComparedToRuntime = false;

        int topIoLayoutExpectedCount = 0;
        int topIoLayoutReloadedCount = 0;
        bool topIoLayoutCountMatches = false;
        bool topIoIdentityMatches = false;
        bool topIoCoordinateMatches = false;
        int topIoRuntimeItemCount = 0;
        bool topIoRuntimeIdentityMatches = false;
        bool topIoRuntimeCoordinateMatches = false;
        bool topIoLayoutComparedToRuntime = false;
        QString firstTopIoMismatchIdentity;
        double firstTopIoExpectedX = 0.0;
        double firstTopIoExpectedY = 0.0;
        double firstTopIoRuntimeX = 0.0;
        double firstTopIoRuntimeY = 0.0;
        double firstTopIoDeltaX = 0.0;
        double firstTopIoDeltaY = 0.0;
        int topIoMismatchCount = 0;

        bool routePersistence = false;
        bool routePointPersistence = false;
        bool deletePersistenceOpened = false;
        bool componentDeletionWriteback = false;
        bool interconnectionDeletionWriteback = false;

        bool runtimeReconstructionAttempted = false;
        bool runtimeReconstructionPassed = false;
        bool runtimeReconstructionDeferred = true;
        bool componentLayoutApplied = false;
        bool topIoLayoutApplied = false;
        bool runtimeLayoutMeaningCompared = false;
        bool runtimeLayoutMeaningPassed = false;
        bool coordinateIntentComparisonDeferred = true;

        QString failedStage = QStringLiteral("none");
        QString failureReason = QStringLiteral("none");
    };

    class SchematicAwmReloadRoundTripVerifier
    {
    public:
        static AwmSchematicReloadVerificationResult verifyFile(
            const QString& reloadTargetPath,
            int expectedComponentLayoutCount,
            int expectedTopIoLayoutCount,
            const SchematicAwmWritebackCandidate& runtimeLayoutSnapshot);
    };
}



