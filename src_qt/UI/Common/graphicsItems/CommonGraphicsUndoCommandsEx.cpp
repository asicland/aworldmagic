//-----------------------------------------------------------------------------
// File: CommonGraphicsUndoCommandsEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 6.7.2012
//
// Description:
// Common graphics item undo commands.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommandsEx.h>

#include <IPXACTModels/Design/ComponentInstance.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>
#include <UI/Common/graphicsItems/IGraphicsItemStack.h>

#include <UI/HWDesign/HWComponentItemEx.h>

#include <UI/SystemDesign/HWMappingItem.h>
#include <UI/SystemDesign/SWComponentItem.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ItemAddCommandEx()
    //-----------------------------------------------------------------------------
    ItemAddCommandEx::ItemAddCommandEx(IGraphicsItemStack* stack, QGraphicsItem* item, DesignDiagramEx* diagram,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        item_(item),
        stack_(stack),
        del_(false),
        diagram_(diagram)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ~ItemAddCommandEx()
    //-----------------------------------------------------------------------------
    ItemAddCommandEx::~ItemAddCommandEx()
    {
        if (del_)
        {
            delete item_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void ItemAddCommandEx::undo()
    {
        // Remove the item from the stack and the scene.
        stack_->removeItem(item_);
        item_->scene()->removeItem(item_);
        del_ = true;

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void ItemAddCommandEx::redo()
    {
        // Add the item to the stack.
        stack_->addItem(item_);
        del_ = false;

        // Child commands need not be executed because the other items change their position
        // in a deterministic way.
        //QUndoCommand::redo();

        if (item_->scenePos().y() + GraphicsColumnConstants::MIN_Y_PLACEMENT > item_->scene()->height())
        {
            diagram_->resetSceneRectangleForItems();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ItemMoveCommandEx()
    //-----------------------------------------------------------------------------
    ItemMoveCommandEx::ItemMoveCommandEx(QGraphicsItem* item, QPointF const& oldPos, IGraphicsItemStack* oldStack,
        DesignDiagramEx* diagram, QUndoCommand* parent) :
        QUndoCommand(parent),
        item_(item),
        oldPos_(oldPos),
        oldStack_(oldStack),
        newPos_(item->scenePos()),
        newStack_(dynamic_cast<IGraphicsItemStack*>(item->parentItem())),
        diagram_(diagram)
    {
        Q_ASSERT(oldStack != 0);
    }

    //-----------------------------------------------------------------------------
    // Function: ItemMoveCommandEx::ItemMoveCommandEx()
    //-----------------------------------------------------------------------------
    ItemMoveCommandEx::ItemMoveCommandEx(QGraphicsItem* item, QPointF const& oldPos, IGraphicsItemStack* oldStack,
        QPointF const& newPos, IGraphicsItemStack* newStack, DesignDiagramEx* diagram, QUndoCommand* parent) :
        QUndoCommand(parent),
        item_(item),
        oldPos_(oldPos),
        oldStack_(oldStack),
        newPos_(newPos),
        newStack_(newStack),
        diagram_(diagram)
    {
        Q_ASSERT(oldStack != 0);
        Q_ASSERT(newStack != 0);
    }

    //-----------------------------------------------------------------------------
    // Function: ~ItemMoveCommandEx()
    //-----------------------------------------------------------------------------
    ItemMoveCommandEx::~ItemMoveCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void ItemMoveCommandEx::undo()
    {
        newStack_->removeItem(item_);

        item_->setPos(oldPos_);
        oldStack_->addItem(item_);

        SystemComponentItem* systemItem = dynamic_cast<SystemComponentItem*>(item_);
        if (systemItem)
        {
            systemItem->getComponentInstance()->setPosition(oldPos_);
            QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance = systemItem->getComponentInstance();
            if (swInstance)
            {
                HWMappingItem* hwMapItem = dynamic_cast<HWMappingItem*>(oldStack_);
                if (hwMapItem && hwMapItem->getComponentInstance())
                {
                    swInstance->setMapping(hwMapItem->getComponentInstance()->getUuid());
                }
                else
                {
                    swInstance->setMapping("");
                }
            }
        }

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void ItemMoveCommandEx::redo()
    {
        oldStack_->removeItem(item_);

        item_->setPos(newPos_);
        newStack_->addItem(item_);

        SystemComponentItem* systemItem = dynamic_cast<SystemComponentItem*>(item_);
        if (systemItem)
        {
            systemItem->getComponentInstance()->setPosition(newPos_);
            QSharedPointer<AL_IPXACTModels::ComponentInstance> swInstance = systemItem->getComponentInstance();
            if (swInstance)
            {
                HWMappingItem* hwMapItem = dynamic_cast<HWMappingItem*>(newStack_);
                if (hwMapItem && hwMapItem->getComponentInstance())
                {
                    swInstance->setMapping(hwMapItem->getComponentInstance()->getUuid());
                }
                else
                {
                    swInstance->setMapping("");
                }
            }
        }

        // Execute child commands.
        QUndoCommand::redo();

        if (item_->scenePos().y() + GraphicsColumnConstants::MIN_Y_PLACEMENT > item_->scene()->height())
        {
            diagram_->resetSceneRectangleForItems();
        }
    }
}
