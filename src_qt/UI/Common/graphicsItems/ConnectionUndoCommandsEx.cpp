//-----------------------------------------------------------------------------
// File: ConnectionUndoCommandsEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 5.6.2012
//
// Description:
// Undo commands for graphical connections.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/graphicsItems/ConnectionUndoCommandsEx.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <QGraphicsScene>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ConnectionMoveCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionMoveCommandEx::ConnectionMoveCommandEx(GraphicsConnectionEx* conn,
        QList<QPointF> const& oldRoute,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        conn_(conn), oldRoute_(oldRoute),
        newRoute_(conn->route())
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ~ConnectionMoveCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionMoveCommandEx::~ConnectionMoveCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void ConnectionMoveCommandEx::undo()
    {
        conn_->setRoute(oldRoute_);
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void ConnectionMoveCommandEx::redo()
    {
        conn_->setRoute(newRoute_);
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionChangeCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionChangeCommandEx::ConnectionChangeCommandEx(GraphicsConnectionEx* connection,
        QString const& newName,
        QString const& newDescription,
        QUndoCommand* parent /*= 0*/)
        : QUndoCommand(parent),
        connection_(connection),
        newName_(newName),
        newDescription_(newDescription),
        oldName_(connection->name()),
        oldDescription_(connection->description())
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ~ConnectionChangeCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionChangeCommandEx::~ConnectionChangeCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void ConnectionChangeCommandEx::undo()
    {
        connection_->setName(oldName_);
        connection_->setDescription(oldDescription_);
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void ConnectionChangeCommandEx::redo()
    {
        connection_->setName(newName_);
        connection_->setDescription(newDescription_);
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionExchangeCommandEx::ConnectionExchangeCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionExchangeCommandEx::ConnectionExchangeCommandEx(GraphicsConnectionEx* connection,
        ConnectionEndpointEx* oldEndpoint, ConnectionEndpointEx* newEndpoint, QUndoCommand* parent) :
        QUndoCommand(parent),
        connectionItem_(connection),
        oldEndpoint_(oldEndpoint),
        newEndpoint_(newEndpoint)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionExchangeCommandEx::~ConnectionExchangeCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionExchangeCommandEx::~ConnectionExchangeCommandEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionExchangeCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ConnectionExchangeCommandEx::undo()
    {
        if (connectionItem_->endpoint1() == newEndpoint_)
        {
            connectionItem_->setEndpoint1(oldEndpoint_);
        }
        else
        {
            connectionItem_->setEndpoint2(oldEndpoint_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionExchangeCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ConnectionExchangeCommandEx::redo()
    {
        if (connectionItem_->endpoint1() == oldEndpoint_)
        {
            connectionItem_->setEndpoint1(newEndpoint_);
        }
        else
        {
            connectionItem_->setEndpoint2(newEndpoint_);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommand()
    //-----------------------------------------------------------------------------
    ConnectionToggleOffPageCommandEx::ConnectionToggleOffPageCommandEx(GraphicsConnectionEx* conn, QUndoCommand* parent)
        : QUndoCommand(parent),
        conn_(conn)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ~ConnectionToggleOffPageCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionToggleOffPageCommandEx::~ConnectionToggleOffPageCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void ConnectionToggleOffPageCommandEx::undo()
    {
        QUndoCommand::undo();

        conn_->scene()->clearSelection();
        conn_->toggleOffPage();
        conn_->setSelected(true);
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void ConnectionToggleOffPageCommandEx::redo()
    {
        conn_->scene()->clearSelection();
        conn_->toggleOffPage();
        conn_->setSelected(true);

        QUndoCommand::redo();
    }
}
