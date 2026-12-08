#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicSelectionTargetRef.h>



namespace AL_UI
{
    class SchematicTargetResolver;

    class SchematicSelectionOverlaySync
    {
    public:
        SchematicSelectionOverlaySync();
        ~SchematicSelectionOverlaySync();

        void syncFromAuthority(QGraphicsScene* scene,
            const QList<SchematicSelectionTargetRef>& committedSelection,
            const SchematicTargetResolver* resolver);
        void clear(QGraphicsScene* scene);

    private:
        QGraphicsItem* findItemForRef(QGraphicsScene* scene,
            const SchematicSelectionTargetRef& ref,
            const SchematicTargetResolver* resolver) const;
        QGraphicsRectItem* createOverlayForItem(QGraphicsItem* item) const;

    private:
        QList<QGraphicsRectItem*> overlays_;
    };
}



