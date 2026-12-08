#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicSelectionAuthority.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase4SelectionAuthority, "phase4.selectionauthority")

    SchematicSelectionAuthority::SchematicSelectionAuthority()
    : selectionAuthorityItems_()
    , primarySelection_()
    , pendingCandidate_()
    , pendingReason_()
    , pendingValid_(false)
    , policy_()
    {

    }

    QList<SchematicSelectionTargetRef> SchematicSelectionAuthority::committedSelection() const
    {
        return selectionAuthorityItems_;
    }

    SchematicSelectionTargetRef SchematicSelectionAuthority::primarySelection() const
    {
        return primarySelection_;
    }

    bool SchematicSelectionAuthority::hasPrimarySelection() const
    {
        return primarySelection_.isValid();
    }

    bool SchematicSelectionAuthority::isEmpty() const
    {
        return selectionAuthorityItems_.isEmpty();
    }

    bool SchematicSelectionAuthority::hasPendingCandidate() const
    {
        return pendingValid_;
    }

    bool SchematicSelectionAuthority::requestSelectionFromResolution(const SchematicResolvedTarget& resolution, bool multiSelectionRequested)
    {
        if (resolution.status == SchematicResolvedTarget::EmptyTarget)
        {
            return requestClearSelection();
        }

        if (resolution.status != SchematicResolvedTarget::ResolvedTarget || !resolution.target.isValid())
        {
            //logReject(resolution.reason.isEmpty() ? QStringLiteral("unresolved-target") : resolution.reason);

            discardPendingCandidate();

            return false;
        }

        if (multiSelectionRequested)
        {
            return stageDecision(policy_.toggleSelection(selectionAuthorityItems_, resolution.target));
        }

        return stageDecision(policy_.singleSelection(resolution.target));
    }

    bool SchematicSelectionAuthority::requestProgrammaticSelection(const SchematicSelectionTargetRef& target, bool multiSelectionRequested)
    {
        if (multiSelectionRequested)
        {
            return stageDecision(policy_.toggleSelection(selectionAuthorityItems_, target));
        }

        return stageDecision(policy_.singleSelection(target));
    }

    bool SchematicSelectionAuthority::requestClearSelection()
    {
        return stageDecision(policy_.clearSelection());
    }

    bool SchematicSelectionAuthority::commitSelection()
    {
        if (!pendingValid_)
        {
            //qInfo(lcPhase4SelectionAuthority) << "[PHASE4][COMMIT_SKIPPED]"
            //    << "reason=no-pending-candidate"
            //    << "committedSize=" << selectionAuthorityItems_.size();

            return false;
        }

        if (!policy_.isInternallyValid(pendingCandidate_))
        {
            //logReject(QStringLiteral("invalid-candidate-primary-or-kind"));

            discardPendingCandidate();

            return false;
        }

        selectionAuthorityItems_ = pendingCandidate_;

        primarySelection_ =
            selectionAuthorityItems_.isEmpty()
            ? SchematicSelectionTargetRef()
            : selectionAuthorityItems_.first();

        //logCommit(pendingReason_);

        pendingCandidate_.clear();
        pendingReason_.clear();
        pendingValid_ = false;

        return true;
    }

    void SchematicSelectionAuthority::discardPendingCandidate()
    {
        pendingCandidate_.clear();
        pendingReason_.clear();
        pendingValid_ = false;

        //qInfo(lcPhase4SelectionAuthority) << "[PHASE4][CANDIDATE_DISCARDED]";
    }

    bool SchematicSelectionAuthority::stageDecision(const SchematicSelectionPolicy::Decision& decision)
    {
        if (decision.type != SchematicSelectionPolicy::Accept)
        {
            //logReject(decision.reason);

            discardPendingCandidate();

            return false;
        }

        if (!policy_.isInternallyValid(decision.candidate))
        {
            //logReject(QStringLiteral("candidate-invariant-failed"));

            discardPendingCandidate();

            return false;
        }

        pendingCandidate_ = decision.candidate;
        pendingReason_ = decision.reason;
        pendingValid_ = true;

        //qInfo(lcPhase4SelectionAuthority) << "[PHASE4][CANDIDATE_STAGED]"
        //    << "reason=" << pendingReason_
        //    << "candidateSize=" << pendingCandidate_.size()
        //    << "committedSize=" << selectionAuthorityItems_.size();

        return true;
    }

    //void SchematicSelectionAuthority::logReject(const QString& reason) const
    //{
    //    qInfo(lcPhase4SelectionAuthority) << "[PHASE4][SELECTION_REJECT]"
    //        << "reason=" << reason
    //        << "committedSize=" << selectionAuthorityItems_.size()
    //        << "primary=" << primarySelection_.canonicalId();
    //}

    //void SchematicSelectionAuthority::logCommit(const QString& reason) const
    //{
    //    qInfo(lcPhase4SelectionAuthority) << "[PHASE4][SELECTION_COMMIT]"
    //        << "reason=" << reason
    //        << "selectionSize=" << selectionAuthorityItems_.size()
    //        << "primary=" << primarySelection_.canonicalId()
    //        << "primaryKind=" << primarySelection_.kindName();
    //}
}
