//-----------------------------------------------------------------------------
// File: ConnectionDeleteCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing a connection in design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/Design/Design.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/HWDesign/HWConnectionEx.h>

#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommand.h>
#include <UI/HWDesign/undoCommands/PhysicalPortDeleteCommand.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommandEx::ConnectionDeleteCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionDeleteCommandEx::ConnectionDeleteCommandEx(DesignDiagramEx* diagram, HWConnectionEx* connection,
        QUndoCommand* parent) : QUndoCommand(parent),
        connection_(connection),
        diagram_(diagram),
        del_(true)
    {
        foreach(Association * association, connection_->getAssociations())
        {
            new AssociationRemoveCommand(association, diagram_, this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommandEx::~ConnectionDeleteCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionDeleteCommandEx::~ConnectionDeleteCommandEx()
    {
        if (del_)
        {
            delete connection_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionDeleteCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ConnectionDeleteCommandEx::undo()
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
    // Function: ConnectionDeleteCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ConnectionDeleteCommandEx::redo()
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
}