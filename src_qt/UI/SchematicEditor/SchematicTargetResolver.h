#pragma once




#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    struct SchematicResolvedTarget
    {
        enum Status
        {
            EmptyTarget,
            ResolvedTarget,
            AmbiguousTarget,
            InvalidTarget
        };

        SchematicResolvedTarget();

        Status status;
        SchematicSelectionTargetRef target;
        QString reason;
    };

    class SchematicTargetResolver
    {
    public:
        SchematicTargetResolver();

        SchematicResolvedTarget resolveFromHitItems(const QList<QGraphicsItem*>& hitItems) const;

    private:
        SchematicSelectionTargetRef refForItem(QGraphicsItem* item) const;
        SchematicSelectionTargetRef refForItemRole(QGraphicsItem* item) const;
        SchematicSelectionTargetRef refForItemFallback(QGraphicsItem* item) const;
        void logFallbackWarning(const QString& kind, const QString& reason) const;
        bool isAncestorOf(QGraphicsItem* possibleAncestor, QGraphicsItem* item) const;
        QString itemStringData(QGraphicsItem* item, int role) const;
    };
}



