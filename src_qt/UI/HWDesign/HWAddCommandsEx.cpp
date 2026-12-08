//-----------------------------------------------------------------------------
// File: HWAddCommandsEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 4.8.2011
//
// Description:
// Undo add commands for the design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWAddCommandsEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/Design/Design.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: PortAddCommandEx()
    //-----------------------------------------------------------------------------
    PortAddCommandEx::PortAddCommandEx(HWComponentItemEx* component, QPointF const& pos, DesignDiagramEx* diagram,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        component_(component),
        pos_(pos),
        port_(0),
        scene_(component->scene()),
        del_(false),
        diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ~PortAddCommandEx()
    //-----------------------------------------------------------------------------
    PortAddCommandEx::~PortAddCommandEx()
    {
        if (del_)
        {
            delete port_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void PortAddCommandEx::undo()
    {
        Q_ASSERT(port_ != 0);

        // Remove the port from the component and from the scene
        component_->removePort(port_);
        scene_->removeItem(port_);
        del_ = true;

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void PortAddCommandEx::redo()
    {
        // Add a port to the component.
        if (port_ == 0)
        {
            port_ = component_->addPort(pos_);
        }
        else
        {
            component_->addPort(port_);
        }

        del_ = false;

        // Child commands need not be executed because the other ports change their position in a deterministic way.
        if (port_->scenePos().y() + GraphicsColumnConstants::MIN_Y_PLACEMENT > diagram_->sceneRect().height())
        {
            diagram_->resetSceneRectangleForItems();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionAddCommandEx::ConnectionAddCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionAddCommandEx::ConnectionAddCommandEx(QGraphicsScene* scene, HWConnectionEx* connectionItem,
        QSharedPointer<AL_IPXACTModels::Design> design, QUndoCommand* parent) :
        QUndoCommand(parent),
        connection_(connectionItem),
        design_(design),
        scene_(scene),
        del_(false)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionAddCommandEx::~ConnectionAddCommandEx()
    //-----------------------------------------------------------------------------
    ConnectionAddCommandEx::~ConnectionAddCommandEx()
    {
        if (del_)
        {
            delete connection_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionAddCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ConnectionAddCommandEx::undo()
    {
        // Remove the interconnection from the scene.
        if (connection_->scene() != 0)
        {
            scene_->removeItem(connection_);
        }

        // Disconnect the ends.
        connection_->setSelected(false);
        connection_->disconnectEnds();

        del_ = true;

        design_->getInterconnections()->removeAll(connection_->getInterconnection());
        design_->removeRoute(connection_->getRouteExtension());

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionAddCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ConnectionAddCommandEx::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        // Add the back to the scene.
        if (connection_->scene() != scene_)
        {
            scene_->addItem(connection_);
        }

        // Connect the ends and set the interface modes and port map for the hierarchical end point.
        if (connection_->connectEnds())
        {
            design_->getInterconnections()->append(connection_->getInterconnection());
            design_->addRoute(connection_->getRouteExtension());
        }

        del_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePasteCommandEx()
    //-----------------------------------------------------------------------------
    BusInterfacePasteCommandEx::BusInterfacePasteCommandEx(
        QSharedPointer<AL_IPXACTModels::Component> destComponent, HierarchicalBusInterfaceItemEx* interfaceItem, GraphicsColumn* column,
        DesignDiagramEx* diagram, QUndoCommand* parent) :
        QUndoCommand(parent),
        destComponent_(destComponent),
        busInterface_(interfaceItem->getBusInterface()),
        interfaceItem_(interfaceItem),
        column_(column),
        diagram_(diagram),
        del_(false)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePasteCommandEx::~BusInterfacePasteCommandEx()
    //-----------------------------------------------------------------------------
    BusInterfacePasteCommandEx::~BusInterfacePasteCommandEx()
    {
        if (del_)
        {
            delete interfaceItem_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePasteCommandEx::undo()
    //-----------------------------------------------------------------------------
    void BusInterfacePasteCommandEx::undo()
    {
        // Execute child commands.
        QUndoCommand::undo();

        Q_ASSERT(interfaceItem_ != 0);

        // Remove the port from the component and from the scene
        destComponent_->getBusInterfaces()->removeOne(busInterface_);

        column_->removeItem(interfaceItem_);
        diagram_->removeItem(interfaceItem_);
        diagram_->getDesign()->getVendorExtensions()->removeOne(interfaceItem_->getDataExtension());

        del_ = true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfacePasteCommandEx::redo()
    //-----------------------------------------------------------------------------
    void BusInterfacePasteCommandEx::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        Q_ASSERT(interfaceItem_ != 0);

        // Copy a port to the component.
        destComponent_->getBusInterfaces()->append(busInterface_);
        column_->addItem(interfaceItem_);
        diagram_->getDesign()->getVendorExtensions()->append(interfaceItem_->getDataExtension());

        del_ = false;

        interfaceItem_->updateInterface();

        if (interfaceItem_->scenePos().y() + GraphicsColumnConstants::MIN_Y_PLACEMENT > diagram_->sceneRect().height())
        {
            diagram_->resetSceneRectangleForItems();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AddPhysicalPortCommandEx()
    //-----------------------------------------------------------------------------
    AddPhysicalPortCommandEx::AddPhysicalPortCommandEx(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::Port> port,
        QUndoCommand* parent)
        : QUndoCommand(parent),
        component_(component),
        port_(port)
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ~AddPhysicalPortCommandEx()
    //-----------------------------------------------------------------------------
    AddPhysicalPortCommandEx::~AddPhysicalPortCommandEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: undo()
    //-----------------------------------------------------------------------------
    void AddPhysicalPortCommandEx::undo()
    {
        Q_ASSERT(component_ != 0 && port_ != 0);
        component_->getPorts()->removeOne(port_);

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: redo()
    //-----------------------------------------------------------------------------
    void AddPhysicalPortCommandEx::redo()
    {
        Q_ASSERT(component_ != 0 && port_ != 0);

        if (!component_->getPorts()->contains(port_))
        {
            component_->getPorts()->append(port_);
        }

        // Execute child commands.
        QUndoCommand::redo();
    }
}