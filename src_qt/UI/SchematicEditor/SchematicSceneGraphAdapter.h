#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicSceneGraphAdapter
    {
    public:
        explicit SchematicSceneGraphAdapter(QGraphicsScene* scene = nullptr);

        void setScene(QGraphicsScene* scene);
        QGraphicsScene* scene() const;

        bool attachItem(QGraphicsItem* item) const;
        bool detachItem(QGraphicsItem* item) const;

    private:
        QGraphicsScene* scene_;
    };
}



