#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicSelectionPolicy.h>



namespace AL_UI
{
    namespace
    {
        bool isBlockFamilyKind(SchematicSelectableKind kind)
        {
            return kind == SchematicSelectableKind::ComponentBlock || kind == SchematicSelectableKind::TopIoBlock;
        }

        bool areSelectionKindsCompatible(SchematicSelectableKind a, SchematicSelectableKind b)
        {
            if (a == b)
            {
                return true;
            }

            return isBlockFamilyKind(a) && isBlockFamilyKind(b);
        }
    }

    SchematicSelectionPolicy::SchematicSelectionPolicy()
    {

    }

    SchematicSelectionPolicy::Decision SchematicSelectionPolicy::singleSelection(const SchematicSelectionTargetRef& target) const
    {
        Decision decision;
        decision.type = RejectNoOp;
        decision.reason = QStringLiteral("invalid-target");

        if (!target.isValid())
        {
            return decision;
        }

        decision.type = Accept;
        decision.candidate.append(target);
        decision.reason = QStringLiteral("single-selection");

        return decision;
    }

    SchematicSelectionPolicy::Decision SchematicSelectionPolicy::toggleSelection(
        const QList<SchematicSelectionTargetRef>& current,
        const SchematicSelectionTargetRef& target) const
    {
        Decision decision;
        decision.type = RejectNoOp;
        decision.candidate = current;
        decision.reason = QStringLiteral("invalid-target");

        if (!target.isValid())
        {
            return decision;
        }

        if (!current.isEmpty() && !isCompatibleSelection(current, target))
        {
            decision.reason = QStringLiteral("mixed-type-reject");

            return decision;
        }

        decision.type = Accept;
        decision.reason = QStringLiteral("compatible-type-toggle");
        decision.candidate = current;

        for (int i = 0; i < decision.candidate.size(); ++i)
        {
            if (decision.candidate.at(i) == target)
            {
                decision.candidate.removeAt(i);

                return decision;
            }
        }

        decision.candidate.append(target);

        return decision;
    }

    SchematicSelectionPolicy::Decision SchematicSelectionPolicy::clearSelection() const
    {
        Decision decision;
        decision.type = Accept;
        decision.reason = QStringLiteral("clear-selection");

        return decision;
    }

    bool SchematicSelectionPolicy::isInternallyValid(const QList<SchematicSelectionTargetRef>& selection) const
    {
        if (selection.isEmpty())
        {
            return true;
        }

        const SchematicSelectableKind kind = selection.first().kind();

        for (const SchematicSelectionTargetRef& ref : selection)
        {
            if (!ref.isValid() || !areSelectionKindsCompatible(kind, ref.kind()))
            {
                return false;
            }
        }

        return true;
    }

    bool SchematicSelectionPolicy::containsTarget(const QList<SchematicSelectionTargetRef>& selection, const SchematicSelectionTargetRef& target) const
    {
        for (const SchematicSelectionTargetRef& ref : selection)
        {
            if (ref == target)
            {
                return true;
            }
        }

        return false;
    }

    bool SchematicSelectionPolicy::isCompatibleSelection(
        const QList<SchematicSelectionTargetRef>& selection,
        const SchematicSelectionTargetRef& target) const
    {
        if (selection.isEmpty())
        {
            return true;
        }

        const SchematicSelectableKind kind = selection.first().kind();

        if (!areSelectionKindsCompatible(kind, target.kind()))
        {
            return false;
        }

        for (const SchematicSelectionTargetRef& ref : selection)
        {
            if (!ref.isValid() || !areSelectionKindsCompatible(kind, ref.kind()))
            {
                return false;
            }
        }

        return true;
    }
}
