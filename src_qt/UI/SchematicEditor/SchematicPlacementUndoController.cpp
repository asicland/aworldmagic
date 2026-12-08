#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicPlacementUndoController.h>



namespace AL_UI
{
    void SchematicPlacementUndoController::recordPlacement(const SchematicPlacementUndoCandidate& candidate)
    {
        candidates_.append(candidate);
    }

    bool SchematicPlacementUndoController::hasUndoCandidate() const
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            if (candidates_.at(index).undoableCandidate && !candidates_.at(index).undone)
            {
                return true;
            }
        }

        return false;
    }

    SchematicPlacementUndoCandidate SchematicPlacementUndoController::latestCandidate() const
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            if (candidates_.at(index).undoableCandidate && !candidates_.at(index).undone)
            {
                return candidates_.at(index);
            }
        }

        return SchematicPlacementUndoCandidate();
    }

    bool SchematicPlacementUndoController::markLatestCandidateUndone(const QString& componentInstanceId)
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            SchematicPlacementUndoCandidate& candidate = candidates_[index];

            if (candidate.componentInstanceId == componentInstanceId && candidate.undoableCandidate && !candidate.undone)
            {
                candidate.undone = true;

                return true;
            }
        }

        return false;
    }

    bool SchematicPlacementUndoController::markLatestCandidateBlocked(
        const QString& componentInstanceId,
        const QString& blockedReason,
        int dependentConnectionCount)
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            SchematicPlacementUndoCandidate& candidate = candidates_[index];

            if (candidate.componentInstanceId == componentInstanceId && candidate.undoableCandidate && !candidate.undone)
            {
                candidate.blockedReason = blockedReason;
                candidate.hasDependentConnections = dependentConnectionCount > 0;
                candidate.dependentConnectionCount = dependentConnectionCount;

                return true;
            }
        }

        return false;
    }
}
