//-----------------------------------------------------------------------------
// File: AdHocConnectionAddCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 02.10.2015
//
// Description:
// <Short description of the class/file contents>
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

//#include <IPXACTModels/Design/Design.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/HWDesign/AdHocConnectionItemEx.h>

#include <UI/HWDesign/undoCommands/AdHocConnectionAddCommandEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: AhHocConnectionAddCommand::AhHocConnectionAddCommand()
    //-----------------------------------------------------------------------------
    AdHocConnectionAddCommandEx::AdHocConnectionAddCommandEx(DesignDiagramEx* scene,
        AdHocConnectionItemEx* connection,
        QSharedPointer<AL_IPXACTModels::Design> design,
        QUndoCommand* parent) : QUndoCommand(parent),
        connection_(connection),
        scene_(scene),
        design_(design),
        del_(false)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AhHocConnectionAddCommand::~AhHocConnectionAddCommand()
    //-----------------------------------------------------------------------------
    AdHocConnectionAddCommandEx::~AdHocConnectionAddCommandEx()
    {
        if (del_)
        {
            delete connection_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AhHocConnectionAddCommand::undo()
    //-----------------------------------------------------------------------------
    void AdHocConnectionAddCommandEx::undo()
    {
        // Disconnect the ends.
        connection_->disconnectEnds();
        connection_->setSelected(false);

        // Remove the interconnection from the scene.
        scene_->removeItem(connection_);
        del_ = true;

        design_->getAdHocConnections()->removeAll(connection_->getAdHocConnection());
        design_->removeRoute(connection_->getRouteExtension());

        // Execute child commands.
        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: AhHocConnectionAddCommand::redo()
    //-----------------------------------------------------------------------------
    void AdHocConnectionAddCommandEx::redo()
    {
        // Execute child commands.
        QUndoCommand::redo();

        if (!scene_->items().contains(connection_))
        {
            scene_->addItem(connection_);
        }

        design_->getAdHocConnections()->append(connection_->getAdHocConnection());
        design_->addRoute(connection_->getRouteExtension());

        connection_->connectEnds();

        scene_->clearSelection();
        connection_->setVisible(true);
        del_ = false;
    }
}