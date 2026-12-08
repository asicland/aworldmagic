#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicConnectionUndoController.h>



namespace AL_UI
{
    void SchematicConnectionUndoController::recordConnectionCreate(const SchematicConnectionUndoCandidate& candidate)
    {
        candidates_.append(candidate);
    }

    bool SchematicConnectionUndoController::hasUndoCandidate() const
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

    SchematicConnectionUndoCandidate SchematicConnectionUndoController::latestCandidate() const
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            if (candidates_.at(index).undoableCandidate && !candidates_.at(index).undone)
            {
                return candidates_.at(index);
            }
        }

        return SchematicConnectionUndoCandidate();
    }

    bool SchematicConnectionUndoController::markLatestCandidateUndone(const QString& connectionId)
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            SchematicConnectionUndoCandidate& candidate = candidates_[index];

            if (candidate.connectionId == connectionId && candidate.undoableCandidate && !candidate.undone)
            {
                candidate.undone = true;

                return true;
            }
        }

        return false;
    }

    bool SchematicConnectionUndoController::markLatestCandidateBlocked(const QString& connectionId, const QString& blockedReason)
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            SchematicConnectionUndoCandidate& candidate = candidates_[index];

            if (candidate.connectionId == connectionId && candidate.undoableCandidate && !candidate.undone)
            {
                candidate.blockedReason = blockedReason;

                return true;
            }
        }

        return false;
    }
}