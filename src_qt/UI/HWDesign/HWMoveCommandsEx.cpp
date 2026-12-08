//-----------------------------------------------------------------------------
// File: HWMoveCommandsEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 4.8.2011
//
// Description:
// Undo move commands for the design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWMoveCommandsEx.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEndPointEx.h>

#include <UI/HWDesign/columnview/HWColumn.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ItemMoveCommand()
    //-----------------------------------------------------------------------------
    PortMoveCommandEx::PortMoveCommandEx(HWConnectionEndPointEx* port, QPointF const& oldPos, DesignDiagramEx* diagram,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        port_(port),
        oldPos_(oldPos),
        newPos_(port->pos()),
        diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: PortMoveCommandEx::PortMoveCommandEx()
    //-----------------------------------------------------------------------------
    PortMoveCommandEx::PortMoveCommandEx(HWConnectionEndPointEx* port, QPointF const& oldPos, QPointF const& newPos,
        DesignDiagramEx* diagram, QUndoCommand* parent) :
        QUndoCommand(parent),
        port_(port),
        oldPos_(oldPos),
        newPos_(newPos),
        diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ~PortMoveCommandEx()
    //-----------------------------------------------------------------------------
    PortMoveCommandEx::~PortMoveCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void PortMoveCommandEx::undo()
    {
        HWComponentItemEx* comp = static_cast<HWComponentItemEx*>(port_->parentItem());
        if (comp)
        {
            port_->setPos(oldPos_);
            comp->onMovePort(port_);
        }

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void PortMoveCommandEx::redo()
    {
        HWComponentItemEx* comp = static_cast<HWComponentItemEx*>(port_->parentItem());
        if (comp)
        {
            port_->setPos(newPos_);
            comp->onMovePort(port_);
        }

        // Execute child commands.
        QUndoCommand::redo();

        if (port_->scenePos().y() + GraphicsColumnConstants::MIN_Y_PLACEMENT > port_->scene()->height())
        {
            diagram_->resetSceneRectangleForItems();
        }
    }
}