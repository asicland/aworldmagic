#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicSceneGraphAdapter.h>



namespace AL_UI
{
    SchematicSceneGraphAdapter::SchematicSceneGraphAdapter(QGraphicsScene* scene)
        : scene_(scene)
    {

    }

    void SchematicSceneGraphAdapter::setScene(QGraphicsScene* scene)
    {
        scene_ = scene;
    }

    QGraphicsScene* SchematicSceneGraphAdapter::scene() const
    {
        return scene_;
    }

    bool SchematicSceneGraphAdapter::attachItem(QGraphicsItem* item) const
    {
        if (scene_ == nullptr || item == nullptr)
        {
            return false;
        }

        scene_->addItem(item);

        return true;
    }

    bool SchematicSceneGraphAdapter::detachItem(QGraphicsItem* item) const
    {
        if (scene_ == nullptr || item == nullptr)
        {
            return false;
        }

        scene_->removeItem(item);

        return true;
    }
}
