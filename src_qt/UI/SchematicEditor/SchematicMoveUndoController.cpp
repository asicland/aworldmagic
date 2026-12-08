#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicMoveUndoController.h>



namespace AL_UI
{
    void SchematicMoveUndoController::recordMove(const SchematicMoveUndoCandidate& candidate)
    {
        candidates_.append(candidate);
    }

    bool SchematicMoveUndoController::hasUndoCandidate() const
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

    SchematicMoveUndoCandidate SchematicMoveUndoController::latestCandidate() const
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            if (candidates_.at(index).undoableCandidate && !candidates_.at(index).undone)
            {
                return candidates_.at(index);
            }
        }

        return SchematicMoveUndoCandidate();
    }

    bool SchematicMoveUndoController::markLatestCandidateUndone(const QString& componentInstanceId)
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            SchematicMoveUndoCandidate& candidate = candidates_[index];

            if (candidate.componentInstanceId == componentInstanceId &&
                candidate.undoableCandidate &&
                !candidate.undone)
            {
                candidate.undone = true;

                return true;
            }
        }

        return false;
    }

    bool SchematicMoveUndoController::markLatestCandidateBlocked(const QString& componentInstanceId, const QString& blockedReason)
    {
        for (int index = candidates_.size() - 1; index >= 0; --index)
        {
            SchematicMoveUndoCandidate& candidate = candidates_[index];

            if (candidate.componentInstanceId == componentInstanceId &&
                candidate.undoableCandidate &&
                !candidate.undone)
            {
                candidate.blockedReason = blockedReason;

                return true;
            }
        }
        return false;
    }
}
