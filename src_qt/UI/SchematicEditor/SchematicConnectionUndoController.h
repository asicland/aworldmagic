#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionUndoCandidate.h>



namespace AL_UI
{
    class SchematicConnectionUndoController
    {
    public:
        void recordConnectionCreate(const SchematicConnectionUndoCandidate& candidate);

        bool hasUndoCandidate() const;
        SchematicConnectionUndoCandidate latestCandidate() const;
        bool markLatestCandidateUndone(const QString& connectionId);
        bool markLatestCandidateBlocked(const QString& connectionId,
            const QString& blockedReason);

    private:
        QList<SchematicConnectionUndoCandidate> candidates_;
    };
}



