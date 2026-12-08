//-----------------------------------------------------------------------------
// File: InterfaceDeleteCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 30.09.2015
//
// Description:
// Undo command for removing top interface item in design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/InterfaceDeleteCommandEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Port.h>
#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/Design/Design.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/Common/graphicsItems/GraphicsColumn.h>

#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/TopIoItemEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>
#include <UI/HWDesign/HWConnectionEndPointEx.h>

#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommandEx.h>
#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/PhysicalPortDeleteCommand.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommandEx::InterfaceDeleteCommandEx()
    //-----------------------------------------------------------------------------
    InterfaceDeleteCommandEx::InterfaceDeleteCommandEx(DesignDiagramEx* diagram, HierarchicalBusInterfaceItemEx* interface,
        bool removePorts, QUndoCommand* parent) :
        QUndoCommand(parent),
        interface_(interface),
        busIf_(interface_->getBusInterface()),
        _TopIoParent(dynamic_cast<TopIoItemEx*>(interface->parentItem())),
        _ColumnParent(dynamic_cast<GraphicsColumn*>(interface->parentItem())),
        diagram_(diagram),
        del_(true)
    {
        if (removePorts)
        {
            // Create copies of the related ports and remove commands for them.
            foreach(QSharedPointer<AL_IPXACTModels::Port> port,
                interface_->getOwnerComponent()->getPortsMappedInInterface(busIf_->name()))
            {
                DeletePhysicalPortCommand* delCmd =
                    new DeletePhysicalPortCommand(interface_->getOwnerComponent(), port, this);

                // If the port is visible as ad-hoc in the current design, it must be hidden.
                if (diagram->getDiagramAdHocPort(port->name()) != 0)
                {
                    new AdHocVisibilityChangeCommandEx(diagram, port->name(), false, delCmd);
                }
            }
        }

        // Create child commands for removing interconnections.
        foreach(GraphicsConnectionEx * conn, interface_->getConnections())
        {
            new ConnectionDeleteCommandEx(diagram, static_cast<HWConnectionEx*>(conn), this);
        }

        foreach(GraphicsConnectionEx * conn, interface_->getOffPageConnector()->getConnections())
        {
            new ConnectionDeleteCommandEx(diagram, static_cast<HWConnectionEx*>(conn), this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommandEx::~InterfaceDeleteCommandEx()
    //-----------------------------------------------------------------------------
    InterfaceDeleteCommandEx::~InterfaceDeleteCommandEx()
    {
        if (del_)
        {
            delete interface_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommandEx::undo()
    // Changed: 24.10.2026 — Restore Top I/O or a column, and append the bus
    // interface only when that name is not already on the component.
    //-----------------------------------------------------------------------------
    void InterfaceDeleteCommandEx::undo()
    {
        // Changed: 24.10.2026 — Top I/O is not a GraphicsColumn. Reattach to the
        // parent that actually owned the item and lay the interfaces out again.
        if (_TopIoParent != nullptr)
        {
            _TopIoParent->addBusInterface(interface_);
            _TopIoParent->layoutBusInterfaces();
        }
        else if (_ColumnParent != nullptr)
        {
            _ColumnParent->addItem(interface_);
        }

        del_ = false;

        QSharedPointer<AL_IPXACTModels::Component> owner = interface_->getOwnerComponent();
        if (!busIf_.isNull() && !owner.isNull() && !owner->getBusInterfaces().isNull()
            && !owner->hasInterface(busIf_->name()))
        {
            owner->getBusInterfaces()->append(busIf_);
            interface_->setBusInterface(busIf_);
            interface_->updateInterface();

            diagram_->getDesign()->getVendorExtensions()->append(interface_->getDataExtension());
        }
        else if (!busIf_.isNull() && !owner.isNull() && owner->hasInterface(busIf_->name()))
        {
            diagram_->getDesign()->getVendorExtensions()->append(interface_->getDataExtension());
        }

        // Execute child commands.
        QUndoCommand::undo();

        interface_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: InterfaceDeleteCommandEx::redo()
    // Changed: 24.10.2026 — Detach from Top I/O and remove busIf_ from the
    // component so save does not write the deleted interface back.
    //-----------------------------------------------------------------------------
    void InterfaceDeleteCommandEx::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        // Changed: 24.10.2026 — Remove the graphics item from Top I/O or from a
        // column, then drop busIf_ from the component bus interface list.
        if (_TopIoParent != nullptr)
        {
            _TopIoParent->removeBusInterface(interface_);
            _TopIoParent->layoutBusInterfaces();
        }
        else if (_ColumnParent != nullptr)
        {
            _ColumnParent->removeItem(interface_);
        }

        diagram_->removeItem(interface_);
        diagram_->getDesign()->getVendorExtensions()->removeOne(interface_->getDataExtension());

        QSharedPointer<AL_IPXACTModels::Component> owner = interface_->getOwnerComponent();
        if (!busIf_.isNull() && !owner.isNull() && !owner->getBusInterfaces().isNull())
        {
            owner->getBusInterfaces()->removeOne(busIf_);
        }

        emit interfaceDeleted();
        del_ = true;
    }
}