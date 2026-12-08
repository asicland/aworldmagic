//-----------------------------------------------------------------------------
// File: HWComponentAddCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 18.04.2016
//
// Description:
// Undo add command for component items in HW design.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/HWComponentAddCommandEx.h>

#include <IPXACTModels/Design/ComponentInstance.h>
#include <IPXACTModels/Design/Design.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/graphicsItems/IGraphicsItemStack.h>

#include <UI/HWDesign/HWComponentItemEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommandEx::HWComponentAddCommandEx()
    //-----------------------------------------------------------------------------
    HWComponentAddCommandEx::HWComponentAddCommandEx(DesignDiagramEx* diagram, IGraphicsItemStack* stack,
        ComponentItemEx* item, QUndoCommand* parent) :
        QUndoCommand(parent),
        containingDesign_(diagram->getDesign()),
        item_(item),
        stack_(stack),
        del_(false),
        diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommandEx::~HWComponentAddCommandEx()
    //-----------------------------------------------------------------------------
    HWComponentAddCommandEx::~HWComponentAddCommandEx()
    {
        if (del_)
        {
            delete item_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentAddCommandEx::undo()
    //-----------------------------------------------------------------------------
    void HWComponentAddCommandEx::undo()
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
    // Function: HWComponentAddCommandEx::redo()
    //-----------------------------------------------------------------------------
    void HWComponentAddCommandEx::redo()
    {
        stack_->addItem(item_);
        del_ = false;

        QSharedPointer<AL_IPXACTModels::ComponentInstance> itemInstance = item_->getComponentInstance();
        containingDesign_->getComponentInstances()->append(itemInstance);

        emit componentInstantiated(item_);

        diagram_->resetSceneRectangleForItems();
    }
}