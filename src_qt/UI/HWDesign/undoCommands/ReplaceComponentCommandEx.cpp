//-----------------------------------------------------------------------------
// File: ReplaceComponentCommandEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 04.04.2016
//
// Description:
// Undo command for replacing a HW component instance with another one.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/ReplaceComponentCommandEx.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/Association/AssociationChangeEndpointCommand.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommandsEx.h>
#include <UI/Common/graphicsItems/ComponentItemEx.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommandsEx.h>
#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/HWDesign/AdHocConnectionItemEx.h>
#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/HierarchicalPortItemEx.h>
#include <UI/HWDesign/HWChangeCommandsEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>
#include <UI/HWDesign/HWMoveCommandsEx.h>

#include <UI/HWDesign/undoCommands/HWComponentAddCommandEx.h>
#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/ComponentDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/AdHocConnectionDeleteCommandEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ReplaceComponentCommandEx::ReplaceComponentCommandEx()
    //-----------------------------------------------------------------------------
    ReplaceComponentCommandEx::ReplaceComponentCommandEx(HWComponentItemEx* oldComp, HWComponentItemEx* newComp,
        DesignDiagramEx* diagram, QUndoCommand* parent) :
        QUndoCommand(parent),
        position_(oldComp->scenePos()),
        newComp_(newComp),
        diagram_(diagram)
    {
        new ItemMoveCommandEx(newComp_, newComp_->scenePos(), newComp_->getParentStack(), position_,
            oldComp->getParentStack(), diagram, this);

        new ItemMoveCommandEx(oldComp, position_, oldComp->getParentStack(), newComp_->scenePos(),
            newComp_->getParentStack(), diagram, this);

        QStringList connectionNames;
        changeConnections(oldComp, newComp_, connectionNames);
        changeConnections(newComp_, oldComp, connectionNames);

        foreach(Association * association, oldComp->getAssociations())
        {
            new AssociationChangeEndpointCommand(association, oldComp, newComp_, this);
        }

        QSharedPointer<AL_IPXACTModels::Design> design = diagram->getDesign();
        new ComponentChangeNameCommandEx(oldComp, newComp_->name(), design, this);
        new ComponentChangeNameCommandEx(newComp_, oldComp->name(), design, this);
    }

    //-----------------------------------------------------------------------------
    // Function: ReplaceComponentCommandEx::changeConnections()
    //-----------------------------------------------------------------------------
    void ReplaceComponentCommandEx::changeConnections(HWComponentItemEx* oldComponentItem,
        HWComponentItemEx* newComponentItem, QStringList& connectionNames)
    {
        foreach(ConnectionEndpointEx * oldEndpoint, oldComponentItem->getEndpoints())
        {
            if (!oldEndpoint->getConnections().isEmpty() ||
                (oldEndpoint->getOffPageConnector() && !oldEndpoint->getOffPageConnector()->getConnections().isEmpty()))
            {
                HWConnectionEndPointEx* newEndpoint = 0;

                if (oldEndpoint->type() == ActiveBusInterfaceItemEx::Type)
                {
                    newEndpoint = newComponentItem->getBusPort(oldEndpoint->name());
                }
                else if (oldEndpoint->type() == ActivePortItemEx::Type)
                {
                    newEndpoint = newComponentItem->getAdHocPort(oldEndpoint->name());
                }

                if (newEndpoint != 0)
                {
                    createConnectionExchangeCommands(oldEndpoint, newEndpoint, connectionNames);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ReplaceComponentCommandEx::createConnectionExchangeCommands()
    //-----------------------------------------------------------------------------
    void ReplaceComponentCommandEx::createConnectionExchangeCommands(ConnectionEndpointEx* oldEndpoint,
        HWConnectionEndPointEx* newEndpoint, QStringList& connectionNames)
    {
        // Create a move command to move the port to the same place where it is in the old component.
        new PortMoveCommandEx(newEndpoint, newEndpoint->pos(), oldEndpoint->pos(), diagram_, this);

        // Exchange connections between the endpoints.
        foreach(GraphicsConnectionEx * connection, oldEndpoint->getConnections())
        {
            if (!connectionNames.contains(connection->name()))
            {
                new ConnectionExchangeCommandEx(connection, oldEndpoint, newEndpoint, this);
                connectionNames.append(connection->name());
            }
        }

        if (oldEndpoint->getOffPageConnector() &&
            !oldEndpoint->getOffPageConnector()->getConnections().isEmpty())
        {
            foreach(GraphicsConnectionEx * connection, oldEndpoint->getOffPageConnector()->getConnections())
            {
                if (!connectionNames.contains(connection->name()))
                {
                    new ConnectionExchangeCommandEx(connection, oldEndpoint->getOffPageConnector(),
                        newEndpoint->getOffPageConnector(), this);
                    connectionNames.append(connection->name());
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ReplaceComponentCommandEx::~ReplaceComponentCommandEx()
    //-----------------------------------------------------------------------------
    ReplaceComponentCommandEx::~ReplaceComponentCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ReplaceComponentCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ReplaceComponentCommandEx::undo()
    {
        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: ReplaceComponentCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ReplaceComponentCommandEx::redo()
    {
        // Place the new component to the exact same location as the old one.
        newComp_->setParentItem(0);
        newComp_->setPos(position_);

        // Execute child commands.
        QUndoCommand::redo();
    }
}