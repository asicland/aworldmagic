//-----------------------------------------------------------------------------
// File: PortPasteCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 15.02.2016
//
// Description:
// Paste undo/redo command for interface items in component instances.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/PortPasteCommandEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/HWComponentItemEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: PortPasteCommandEx::PortPasteCommandEx()
    //-----------------------------------------------------------------------------
    PortPasteCommandEx::PortPasteCommandEx(HWComponentItemEx* destComponent, ActiveBusInterfaceItemEx* port,
        DesignDiagramEx* diagram, QUndoCommand* parent) :
        QUndoCommand(parent),
        component_(destComponent),
        port_(port),
        del_(false),
        diagram_(diagram)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: PortPasteCommandEx::~PortPasteCommandEx()
    //-----------------------------------------------------------------------------
    PortPasteCommandEx::~PortPasteCommandEx()
    {
        if (del_)
        {
            delete port_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: PortPasteCommandEx::undo()
    //-----------------------------------------------------------------------------
    void PortPasteCommandEx::undo()
    {
        Q_ASSERT(port_ != 0);

        // Remove the port from the component and from the scene
        component_->removePort(port_);
        diagram_->removeItem(port_);

        del_ = true;

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: PortPasteCommandEx::redo()
    //-----------------------------------------------------------------------------
    void PortPasteCommandEx::redo()
    {
        QUndoCommand::redo();

        Q_ASSERT(port_ != 0);

        // Copy a port to the component.
        component_->addPort(port_);
        port_->updateInterface();

        del_ = false;

        if (port_->scenePos().y() + GraphicsColumnConstants::MIN_Y_PLACEMENT > diagram_->sceneRect().height())
        {
            diagram_->resetSceneRectangleForItems();
        }
    }
}