#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SystemColumn.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 31.5.2011
//
// Description:
// System column class for managing SW mapping components in a system design.
//-----------------------------------------------------------------------------

#include "SystemColumn.h"

#include <UI/Common/graphicsItems/GraphicsItemTypes.h>

#include <UI/Common/graphicsItems/GraphicsConnection.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: SystemColumn()
    //-----------------------------------------------------------------------------
    SystemColumn::SystemColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc> desc, GraphicsColumnLayout* layout):
    GraphicsColumn(desc, layout)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ~SystemColumn()
    //-----------------------------------------------------------------------------
    SystemColumn::~SystemColumn()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: SystemColumn::isItemAllowed()
    //-----------------------------------------------------------------------------
    bool SystemColumn::isItemAllowed(QGraphicsItem* item, unsigned int allowedItems) const
    {
        if (item->type() == GFX_TYPE_HW_MAPPING_ITEM || item->type() == GFX_TYPE_SW_COMPONENT_ITEM)
        {
            return (allowedItems & AL_IPXACTModels::ColumnTypes::COMPONENT);
        }
        else if (item->type() == GFX_TYPE_SW_INTERFACE_ITEM)
        {
            return (allowedItems & AL_IPXACTModels::ColumnTypes::INTERFACE);
        }
        else
        {
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemColumn::prepareColumnMove()
    //-----------------------------------------------------------------------------
    void SystemColumn::prepareColumnMove()
    {
        // Begin the position update for all connections.
        foreach (QGraphicsItem *item, scene()->items())
        {
            GraphicsConnection* conn = dynamic_cast<GraphicsConnection*>(item);
            if (conn != 0)
            {
                conn->beginUpdatePosition();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: SystemColumn::createMoveUndoCommand()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> SystemColumn::createMoveUndoCommand()
    {
        QSharedPointer<QUndoCommand> cmd = GraphicsColumn::createMoveUndoCommand();

        // End the position update for all connections.
        foreach (QGraphicsItem *item, scene()->items())
        {
            GraphicsConnection* conn = dynamic_cast<GraphicsConnection*>(item);
            if (conn != 0)
            {
                conn->endUpdatePosition(cmd.data());
            }
        }

        return cmd;
    }

}; // end of 'namespace AL_UI'