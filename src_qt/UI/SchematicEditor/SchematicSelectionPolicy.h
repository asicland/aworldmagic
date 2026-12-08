#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    class SchematicSelectionPolicy
    {
    public:
        enum DecisionType
        {
            Accept,
            RejectNoOp
        };

        struct Decision
        {
            DecisionType type;
            QList<SchematicSelectionTargetRef> candidate;
            QString reason;
        };

        SchematicSelectionPolicy();

        Decision singleSelection(const SchematicSelectionTargetRef& target) const;
        Decision toggleSelection(const QList<SchematicSelectionTargetRef>& current, const SchematicSelectionTargetRef& target) const;
        Decision clearSelection() const;
        bool isInternallyValid(const QList<SchematicSelectionTargetRef>& selection) const;

    private:
        bool containsTarget(const QList<SchematicSelectionTargetRef>& selection, const SchematicSelectionTargetRef& target) const;
        bool isCompatibleSelection(const QList<SchematicSelectionTargetRef>& selection, const SchematicSelectionTargetRef& target) const;
    };
}



