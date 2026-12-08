#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicMoveUndoCandidate.h>



namespace AL_UI
{
    class SchematicMoveUndoController
    {
    public:
        void recordMove(const SchematicMoveUndoCandidate& candidate);

        bool hasUndoCandidate() const;
        SchematicMoveUndoCandidate latestCandidate() const;
        bool markLatestCandidateUndone(const QString& componentInstanceId);
        bool markLatestCandidateBlocked(const QString& componentInstanceId,
            const QString& blockedReason);

    private:
        QList<SchematicMoveUndoCandidate> candidates_;
    };
}



