#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicPlacementUndoCandidate.h>



namespace AL_UI
{
    class SchematicPlacementUndoController
    {
    public:
        void recordPlacement(const SchematicPlacementUndoCandidate& candidate);

        bool hasUndoCandidate() const;
        SchematicPlacementUndoCandidate latestCandidate() const;
        bool markLatestCandidateUndone(const QString& componentInstanceId);
        bool markLatestCandidateBlocked(const QString& componentInstanceId,
            const QString& blockedReason,
            int dependentConnectionCount);

    private:
        QList<SchematicPlacementUndoCandidate> candidates_;
    };
}



