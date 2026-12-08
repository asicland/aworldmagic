#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HWComponentAddCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 18.04.2016
//
// Description:
// Undo add command for component items in HW design.
//-----------------------------------------------------------------------------

#include "HWComponentAddCommand.h"

#include <UI/Common/graphicsItems/IGraphicsItemStack.h>

#include <UI/Common/DesignDiagram.h>
#include <UI/HWDesign/HWComponentItem.h>




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommand::HWComponentAddCommand()
    //-----------------------------------------------------------------------------
    HWComponentAddCommand::HWComponentAddCommand(DesignDiagram* diagram, IGraphicsItemStack* stack,
        ComponentItem* item, QUndoCommand* parent):
    QUndoCommand(parent),
    containingDesign_(diagram->getDesign()),
    item_(item),
    stack_(stack),
    del_(false),
    diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommand::~HWComponentAddCommand()
    //-----------------------------------------------------------------------------
    HWComponentAddCommand::~HWComponentAddCommand()
    {
        if (del_)
        {
            delete item_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommand::undo()
    //-----------------------------------------------------------------------------
    void HWComponentAddCommand::undo()
    {
        stack_->removeItem(item_);
        item_->scene()->removeItem(item_);
        del_ = true;

        QSharedPointer<AL_IPXACTModels::ComponentInstance> itemInstance = item_->getComponentInstance();
        containingDesign_->getComponentInstances()->removeAll(itemInstance);

        emit componentInstanceRemoved(item_);

        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommand::redo()
    //-----------------------------------------------------------------------------
    void HWComponentAddCommand::redo()
    {
        stack_->addItem(item_);
        del_ = false;

        QSharedPointer<AL_IPXACTModels::ComponentInstance> itemInstance = item_->getComponentInstance();
        containingDesign_->getComponentInstances()->append(itemInstance);

        emit componentInstantiated(item_);

        diagram_->resetSceneRectangleForItems();
    }

}; // end of 'namespace AL_UI'