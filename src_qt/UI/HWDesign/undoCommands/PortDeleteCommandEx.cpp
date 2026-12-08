//-----------------------------------------------------------------------------
// File: PortDeleteCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing an interface item in design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/PortDeleteCommandEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/PortMap.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEndPointEx.h>
#include <UI/HWDesign/HWConnectionEx.h>

#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/PhysicalPortDeleteCommand.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: PortDeleteCommandEx::PortDeleteCommandEx()
    // Changed: 24.10.2026 — Delete mapped physical ports only when removeMappedPorts
    // is true. Bus interface removal stays in redo().
    //-----------------------------------------------------------------------------
    PortDeleteCommandEx::PortDeleteCommandEx(DesignDiagramEx* diagram, HWConnectionEndPointEx* port,
        QUndoCommand* parent, bool removeMappedPorts) :
        QUndoCommand(parent),
        port_(port),
        componentItem_(static_cast<HWComponentItemEx*>(port->parentItem())),
        scene_(port->scene()),
        del_(true)
    {
        // Create child commands for removing interconnections.
        foreach(GraphicsConnectionEx * conn, port_->getConnections())
        {
            new ConnectionDeleteCommandEx(diagram, static_cast<HWConnectionEx*>(conn), this);
        }

        // Changed: 24.10.2026 — Off-page connector is optional on a persistent bus port.
        if (port_->getOffPageConnector() != nullptr)
        {
            foreach(GraphicsConnectionEx * conn, port_->getOffPageConnector()->getConnections())
            {
                new ConnectionDeleteCommandEx(diagram, static_cast<HWConnectionEx*>(conn), this);
            }
        }

        // Changed: 24.10.2026 — Skip physical port deletion when the user did not confirm it.
        if (removeMappedPorts && !port_->getBusInterface().isNull() && port_->getBusInterface()->getAllPortMaps())
        {
            foreach(QSharedPointer<AL_IPXACTModels::PortMap> portMap, *port_->getBusInterface()->getAllPortMaps())
            {
                new DeletePhysicalPortCommand(componentItem_->componentModel(),
                    componentItem_->componentModel()->getPort(portMap->getPhysicalPort()->name_),
                    this);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortDeleteCommandEx::~PortDeleteCommandEx()
    //-----------------------------------------------------------------------------
    PortDeleteCommandEx::~PortDeleteCommandEx()
    {
        if (del_)
        {
            delete port_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortDeleteCommandEx::undo()
    //-----------------------------------------------------------------------------
    void PortDeleteCommandEx::undo()
    {
        // Add the port to the parent component.
        componentItem_->addPort(port_);

        del_ = false;

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: PortDeleteCommandEx::redo()
    //-----------------------------------------------------------------------------
    void PortDeleteCommandEx::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        // Remove the port from the parent component.
        componentItem_->removePort(port_);

        // Remove the port from the scene.
        scene_->removeItem(port_);
        del_ = true;
    }
}