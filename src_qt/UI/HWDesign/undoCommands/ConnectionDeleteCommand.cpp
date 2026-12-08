#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ConnectionDeleteCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing a connection in design diagram.
//-----------------------------------------------------------------------------

#include "ConnectionDeleteCommand.h"
#include "PhysicalPortDeleteCommand.h"

#include "AdHocVisibilityChangeCommand.h"

#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/Common/DesignDiagram.h>

#include <UI/HWDesign/HWConnection.h>







namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommand::ConnectionDeleteCommand()
    //-----------------------------------------------------------------------------
    ConnectionDeleteCommand::ConnectionDeleteCommand(DesignDiagram* diagram, HWConnection* connection,
         QUndoCommand* parent) : QUndoCommand(parent),
          connection_(connection),
          diagram_(diagram),
          del_(true)
    {
        foreach(Association* association, connection_->getAssociations())
        {
            new AssociationRemoveCommand(association, diagram_, this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommand::~ConnectionDeleteCommand()
    //-----------------------------------------------------------------------------
    ConnectionDeleteCommand::~ConnectionDeleteCommand()
    {
        if (del_)
        {
            delete connection_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommand::undo()
    //-----------------------------------------------------------------------------
    void ConnectionDeleteCommand::undo()
    {
        // Execute child commands.
        QUndoCommand::undo();

        // Add the item back to the scene.
        diagram_->addItem(connection_);
    
        if (connection_->connectEnds())
        {    
            connection_->endpoint1()->updateInterface();
            connection_->endpoint2()->updateInterface();

            diagram_->getDesign()->getInterconnections()->append(connection_->getInterconnection());
            diagram_->getDesign()->addRoute(connection_->getRouteExtension());
        }

        del_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommand::redo()
    //-----------------------------------------------------------------------------
    void ConnectionDeleteCommand::redo()
    {
        // Disconnect the ends.
        connection_->setSelected(false);

        diagram_->removeItem(connection_);

        connection_->disconnectEnds();

        // Remove the item from the scene.
        diagram_->getDesign()->getInterconnections()->removeOne(connection_->getInterconnection());
        diagram_->getDesign()->removeRoute(connection_->getRouteExtension());

        del_ = true;

        // Execute child commands.
        QUndoCommand::redo();
    }

}; // end of 'namespace AL_UI'