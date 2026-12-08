#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicSelectionOverlaySync.h>

#include <UI/SchematicEditor/SchematicTargetResolver.h>
#include <UI/SchematicEditor/SchematicWireItem.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase4OverlaySync, "phase4.overlaysync")

    SchematicSelectionOverlaySync::SchematicSelectionOverlaySync()
        : overlays_()
    {

    }

    SchematicSelectionOverlaySync::~SchematicSelectionOverlaySync()
    {

    }

    void SchematicSelectionOverlaySync::syncFromAuthority(
        QGraphicsScene* scene,
        const QList<SchematicSelectionTargetRef>& committedSelection,
        const SchematicTargetResolver* resolver)
    {
        if (scene == nullptr)
        {
            return;
        }

        clear(scene);

        scene->clearSelection();

        for (QGraphicsItem* item : scene->items())
        {
            if (SchematicWireItem* wire = dynamic_cast<SchematicWireItem*>(item))
            {
                wire->setAuthoritySelected(false);
            }
        }

        for (const SchematicSelectionTargetRef& ref : committedSelection)
        {
            QGraphicsItem* item = findItemForRef(scene, ref, resolver);

            if (item == nullptr)
            {
                continue;
            }

            if (SchematicWireItem* wire = dynamic_cast<SchematicWireItem*>(item))
            {
                wire->setAuthoritySelected(true);

                //qInfo() << "PHASE75_SW_FIX7D_AUTHORITY_SYNC_WIRE_SELECTED"
                //    << "connectionId=" << wire->connectionId()
                //    << "source=SchematicSelectionOverlaySync"
                //    << "authoritySelected=true";

                //qInfo(lcPhase4OverlaySync) << "WIRE_AUTHORITY_SYNC"
                //    << "connectionId=" << wire->connectionId()
                //    << "selected=true"
                //    << "source=phase4-authority";

                continue;
            }

            QGraphicsRectItem* overlay = createOverlayForItem(item);

            if (overlay == nullptr)
            {
                continue;
            }

            scene->addItem(overlay);

            overlays_.append(overlay);

            // Group-4 overlay is the authoritative visual selection state.
            item->setSelected(false);
        }

        //qInfo(lcPhase4OverlaySync) << "[PHASE4][OVERLAY_SYNC]"
        //    << "source=authority"
        //    << "count=" << committedSelection.size()
        //    << "overlayCount=" << overlays_.size();
    }

    void SchematicSelectionOverlaySync::clear(QGraphicsScene* scene)
    {
        for (QGraphicsRectItem* overlay : overlays_)
        {
            if (overlay == nullptr)
            {
                continue;
            }

            if (scene != nullptr && overlay->scene() == scene)
            {
                scene->removeItem(overlay);
            }

            delete overlay;
        }

        overlays_.clear();
    }

    QGraphicsItem* SchematicSelectionOverlaySync::findItemForRef(
        QGraphicsScene* scene,
        const SchematicSelectionTargetRef& ref,
        const SchematicTargetResolver* resolver) const
    {
        Q_UNUSED(resolver)

            if (scene == nullptr || !ref.isValid())
            {
                return nullptr;
            }

        const QList<QGraphicsItem*> allItems = scene->items();

        for (QGraphicsItem* item : allItems)
        {
            if (item == nullptr || item->data(4040).toBool())
            {
                continue;
            }

            const QList<QGraphicsItem*> oneItemList = QList<QGraphicsItem*>() << item;

            SchematicTargetResolver localResolver;

            const SchematicResolvedTarget resolved = localResolver.resolveFromHitItems(oneItemList);

            if (resolved.status == SchematicResolvedTarget::ResolvedTarget && resolved.target == ref)
            {
                return item;
            }
        }

        return nullptr;
    }

    QGraphicsRectItem* SchematicSelectionOverlaySync::createOverlayForItem(QGraphicsItem* item) const
    {
        if (item == nullptr)
        {
            return nullptr;
        }

        const QRectF sceneRect = item->mapRectToScene(item->boundingRect()).adjusted(-4.0, -4.0, 4.0, 4.0);

        QGraphicsRectItem* overlay = new QGraphicsRectItem(sceneRect);
        overlay->setPen(QPen(QColor(90, 170, 255), 2.0, Qt::DotLine));
        overlay->setBrush(Qt::NoBrush);
        overlay->setAcceptedMouseButtons(Qt::NoButton);
        overlay->setFlag(QGraphicsItem::ItemIsSelectable, false);
        overlay->setZValue(10000.0);
        overlay->setData(4040, true);

        return overlay;
    }
}
