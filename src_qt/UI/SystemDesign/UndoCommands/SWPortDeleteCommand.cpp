#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: SWPortDeleteCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.02.2016
//
// Description:
// Undo delete command for SW port item in system design.
//-----------------------------------------------------------------------------

#include "SWPortDeleteCommand.h"



#include <UI/SystemDesign/ApiGraphicsConnection.h>
#include <UI/SystemDesign/ComGraphicsConnection.h>
#include <UI/SystemDesign/SystemComponentItem.h>
#include <UI/SystemDesign/SWPortItem.h>

#include <UI/SystemDesign/UndoCommands/ComConnectionDeleteCommand.h>
#include <UI/SystemDesign/UndoCommands/ApiConnectionDeleteCommand.h>

namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: SWPortDeleteCommand::SWPortDeleteCommand()
//-----------------------------------------------------------------------------
SWPortDeleteCommand::SWPortDeleteCommand(SWPortItem* port, QSharedPointer<AL_IPXACTModels::Design> containingDesign,
                                         QUndoCommand* parent):
QUndoCommand(parent),
port_(port),
parent_(static_cast<SystemComponentItem*>(port->parentItem())),
scene_(port->scene()),
del_(true)
{
    QList<GraphicsConnection*> connections = port_->getConnections();
    connections.append(port_->getOffPageConnector()->getConnections());

    if (!connections.isEmpty())
    {
        if (port_->getApiInterface())
        {
            foreach (GraphicsConnection* connection, connections)
            {
                ApiGraphicsConnection* apiConnection = dynamic_cast<ApiGraphicsConnection*>(connection);
                new ApiConnectionDeleteCommand(apiConnection, containingDesign, this);
            }
        }
        else if (port_->getComInterface())
        {
            foreach (GraphicsConnection* connection, connections)
            {
                ComGraphicsConnection* comConnection = dynamic_cast<ComGraphicsConnection*>(connection);
                new ComConnectionDeleteCommand(comConnection, containingDesign, this);
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Function: SWPortDeleteCommand::~SWPortDeleteCommand()
//-----------------------------------------------------------------------------
SWPortDeleteCommand::~SWPortDeleteCommand()
{
    if (del_)
    {
        delete port_;
    }
}

//-----------------------------------------------------------------------------
// Function: SWPortDeleteCommand::undo()
//-----------------------------------------------------------------------------
void SWPortDeleteCommand::undo()
{
    // Add the endpoint back to the scene.
    scene_->addItem(port_);

    // Add the endpoint to the parent component.
    parent_->addPort(port_);
    del_ = false;

    QSharedPointer<AL_IPXACTModels::ComponentInstance> containingInstance = parent_->getComponentInstance();
    containingInstance->updateApiInterfacePosition(port_->name(), port_->pos());

    // Execute child commands.
    QUndoCommand::undo();
}

//-----------------------------------------------------------------------------
// Function: SWPortDeleteCommand::redo()
//-----------------------------------------------------------------------------
void SWPortDeleteCommand::redo()
{
    // Execute child commands.
    QUndoCommand::redo();

    // Remove the endpoint from the parent component.
    parent_->removePort(port_);

    QSharedPointer<AL_IPXACTModels::ComponentInstance> containingInstance = parent_->getComponentInstance();
    QMap<QString, QPointF> apiPositions = containingInstance->getApiInterfacePositions();
    QMap<QString, QPointF> comPositions = containingInstance->getComInterfacePositions();

    if (apiPositions.contains(port_->name()))
    {
        containingInstance->removeApiInterfacePosition(port_->name());
    }
    if (comPositions.contains(port_->name()))
    {
        containingInstance->removeComInterfacePosition(port_->name());
    }

    // Remove the endpoint from the scene.
    scene_->removeItem(port_);
    del_ = true;
}

}; // end of 'namespace AL_UI'
