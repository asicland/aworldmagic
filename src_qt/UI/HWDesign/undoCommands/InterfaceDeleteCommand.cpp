#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: InterfaceDeleteCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing top interface item in design diagram.
//-----------------------------------------------------------------------------

#include "InterfaceDeleteCommand.h"

#include "AdHocVisibilityChangeCommand.h"
#include "ConnectionDeleteCommand.h"
#include "PhysicalPortDeleteCommand.h"

#include <UI/HWDesign/HierarchicalBusInterfaceItem.h>
#include <UI/HWDesign/HWComponentItem.h>
#include <UI/HWDesign/HWConnection.h>
#include <UI/HWDesign/HWConnectionEndpoint.h>

#include <UI/Common/graphicsItems/GraphicsColumn.h>

#include <UI/Common/DesignDiagram.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>







namespace AL_UI
{


    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommand::InterfaceDeleteCommand()
    //-----------------------------------------------------------------------------
    InterfaceDeleteCommand::InterfaceDeleteCommand(DesignDiagram* diagram, HierarchicalBusInterfaceItem* interface,
        bool removePorts, QUndoCommand* parent):
    QUndoCommand(parent),
    interface_(interface),
    busIf_(interface_->getBusInterface()),
    parent_(static_cast<GraphicsColumn*>(interface->parentItem())),
    diagram_(diagram),
    del_(true)
    {
        if (removePorts)
        {
            // Create copies of the related ports and remove commands for them.
            foreach (QSharedPointer<AL_IPXACTModels::Port> port, 
                interface_->getOwnerComponent()->getPortsMappedInInterface(busIf_->name()))
            {
                DeletePhysicalPortCommand* delCmd =
                    new DeletePhysicalPortCommand(interface_->getOwnerComponent(), port, this);

                // If the port is visible as ad-hoc in the current design, it must be hidden.
                if (diagram->getDiagramAdHocPort(port->name()) != 0)
                {                               
                    new AdHocVisibilityChangeCommand(diagram, port->name(), false, delCmd);
                }
            }
        }

        // Create child commands for removing interconnections.
        foreach (GraphicsConnection* conn, interface_->getConnections())
        {
            new ConnectionDeleteCommand(diagram, static_cast<HWConnection*>(conn), this);
        }

        foreach (GraphicsConnection* conn, interface_->getOffPageConnector()->getConnections())
        {
            new ConnectionDeleteCommand(diagram, static_cast<HWConnection*>(conn), this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommand::~InterfaceDeleteCommand()
    //-----------------------------------------------------------------------------
    InterfaceDeleteCommand::~InterfaceDeleteCommand()
    {
        if (del_)
        {
            delete interface_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommand::undo()
    // Changed: 24.10.2026 — Append the bus interface only when that name is absent.
    //-----------------------------------------------------------------------------
    void InterfaceDeleteCommand::undo()
    {
        // Add the interface back to the scene.
        parent_->addItem(interface_);
        del_ = false;

        // Changed: 24.10.2026 — Match the hasInterface guard so undo does not
        // append a second bus interface with the same name.
        QSharedPointer<AL_IPXACTModels::Component> owner = interface_->getOwnerComponent();
        if (busIf_ != 0 && !owner.isNull() && !owner->getBusInterfaces().isNull()
            && !owner->hasInterface(busIf_->name()))
        {
            owner->getBusInterfaces()->append(busIf_);
            interface_->setBusInterface(busIf_);
            interface_->updateInterface();

            diagram_->getDesign()->getVendorExtensions()->append(interface_->getDataExtension());
        }
        else if (busIf_ != 0 && !owner.isNull() && owner->hasInterface(busIf_->name()))
        {
            diagram_->getDesign()->getVendorExtensions()->append(interface_->getDataExtension());
        }

        // Execute child commands.
        QUndoCommand::undo();

        interface_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommand::redo()
    // Changed: 24.10.2026 — Remove busIf_ from the component so save does not
    // write the deleted interface back.
    //-----------------------------------------------------------------------------
    void InterfaceDeleteCommand::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        // Remove the interface from the scene.
        parent_->removeItem(interface_);
        diagram_->removeItem(interface_);
        diagram_->getDesign()->getVendorExtensions()->removeOne(interface_->getDataExtension());

        // Changed: 24.10.2026 — Drop the bus interface from the owner component.
        QSharedPointer<AL_IPXACTModels::Component> owner = interface_->getOwnerComponent();
        if (busIf_ != 0 && !owner.isNull() && !owner->getBusInterfaces().isNull())
        {
            owner->getBusInterfaces()->removeOne(busIf_);
        }

        emit interfaceDeleted();
        del_ = true;
    }

}; // end of 'namespace AL_UI'