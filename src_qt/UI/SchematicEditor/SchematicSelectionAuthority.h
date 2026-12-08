#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionPolicy.h>
#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>
#include <UI/SchematicEditor/SchematicTargetResolver.h>



namespace AL_UI
{
    class SchematicSelectionTargetRef;

    class SchematicSelectionAuthority
    {
    public:
        SchematicSelectionAuthority();

        QList<SchematicSelectionTargetRef> committedSelection() const;
        SchematicSelectionTargetRef primarySelection() const;
        bool hasPrimarySelection() const;
        bool isEmpty() const;
        bool hasPendingCandidate() const;

        bool requestSelectionFromResolution(const SchematicResolvedTarget& resolution, bool multiSelectionRequested);
        bool requestProgrammaticSelection(const SchematicSelectionTargetRef& target, bool multiSelectionRequested = false);
        bool requestClearSelection();

        bool commitSelection();
        void discardPendingCandidate();

    private:
        bool stageDecision(const SchematicSelectionPolicy::Decision& decision);
        void logReject(const QString& reason) const;
        void logCommit(const QString& reason) const;

    private:
        QList<SchematicSelectionTargetRef> selectionAuthorityItems_;
        SchematicSelectionTargetRef primarySelection_;
        QList<SchematicSelectionTargetRef> pendingCandidate_;
        QString pendingReason_;
        bool pendingValid_;
        SchematicSelectionPolicy policy_;
    };
}



