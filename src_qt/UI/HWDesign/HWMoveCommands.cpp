#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HWMoveCommands.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 4.8.2011
//
// Description:
// Undo move commands for the design diagram.
//-----------------------------------------------------------------------------

#include "HWMoveCommands.h"

#include "HWConnection.h"
#include "HWComponentItem.h"

#include <UI/Common/DesignDiagram.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/HWDesign/columnview/HWColumn.h>
#include <UI/HWDesign/HWConnectionEndpoint.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ItemMoveCommand()
    //-----------------------------------------------------------------------------
    PortMoveCommand::PortMoveCommand(HWConnectionEndpoint* port, QPointF const& oldPos, DesignDiagram* diagram,
        QUndoCommand* parent):
    QUndoCommand(parent),
    port_(port),
    oldPos_(oldPos),
    newPos_(port->pos()),
    diagram_(diagram)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: PortMoveCommand::PortMoveCommand()
    //-----------------------------------------------------------------------------
    PortMoveCommand::PortMoveCommand(HWConnectionEndpoint* port, QPointF const& oldPos, QPointF const& newPos,
        DesignDiagram* diagram, QUndoCommand* parent):
    QUndoCommand(parent),
    port_(port),
    oldPos_(oldPos),
    newPos_(newPos),
    diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ~PortMoveCommand()
    //-----------------------------------------------------------------------------
    PortMoveCommand::~PortMoveCommand()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    // Changed: 04.11.2026 — Repaint the scene after the port returns so a connection
    // stub left outside the path bounding rect does not remain.
    //-----------------------------------------------------------------------------
    void PortMoveCommand::undo()
    {
        HWComponentItem* comp = static_cast<HWComponentItem*>(port_->parentItem());
        if (comp)
        {
            port_->setPos(oldPos_);
            comp->onMovePort(port_);
        }

        // Execute child commands.
        QUndoCommand::undo();

        // Changed: 04.11.2026 — Child moves are done. Erase wire pixels outside
        // the connection bounding rect.
        if (port_->scene() != nullptr)
        {
            port_->scene()->update();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    // Changed: 04.11.2026 — Repaint the scene after the port is placed again so a
    // connection stub left outside the path bounding rect does not remain.
    //-----------------------------------------------------------------------------
    void PortMoveCommand::redo()
    {
        HWComponentItem* comp = static_cast<HWComponentItem*>(port_->parentItem());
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

        // Changed: 04.11.2026 — Child moves and any scene-rect grow are done.
        // Erase wire pixels outside the connection bounding rect.
        if (port_->scene() != nullptr)
        {
            port_->scene()->update();
        }
    }

}; // end of 'namespace AL_UI'
