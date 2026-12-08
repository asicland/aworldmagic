//-----------------------------------------------------------------------------
// File: AdHocConnectionDeleteCommandEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 04.02.2016
//
// Description:
// Undo command for removing a AdHocConnection in design diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/AdHocConnectionDeleteCommandEx.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/GenericEditProvider.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>

#include <UI/HWDesign/AdHocConnectionItemEx.h>

//#include <IPXACTModels/Design/AdHocConnection.h>
//#include <IPXACTModels/Design/Design.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionDeleteCommandEx::AdHocConnectionDeleteCommandEx()
    //-----------------------------------------------------------------------------
    AdHocConnectionDeleteCommandEx::AdHocConnectionDeleteCommandEx(DesignDiagramEx* diagram,
        AdHocConnectionItemEx* adHocConnection, QUndoCommand* parent) :
        QUndoCommand(parent),
        adHocConnection_(adHocConnection),
        diagram_(diagram),
        del_(true)
    {
        foreach(Association * association, adHocConnection_->getAssociations())
        {
            new AssociationRemoveCommand(association, diagram_, this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionDeleteCommandEx::~AdHocConnectionDeleteCommandEx()
    //-----------------------------------------------------------------------------
    AdHocConnectionDeleteCommandEx::~AdHocConnectionDeleteCommandEx()
    {
        if (del_)
        {
            delete adHocConnection_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionDeleteCommandEx::undo()
    //-----------------------------------------------------------------------------
    void AdHocConnectionDeleteCommandEx::undo()
    {
        // Execute child commands.
        QUndoCommand::undo();

        // Add the item back to the scene.
        diagram_->addItem(adHocConnection_);
        diagram_->clearSelection();

        diagram_->getDesign()->getAdHocConnections()->append(adHocConnection_->getAdHocConnection());
        diagram_->getDesign()->addRoute(adHocConnection_->getRouteExtension());

        adHocConnection_->connectEnds();
        adHocConnection_->setVisible(true);

        del_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionDeleteCommandEx::redo()
    //-----------------------------------------------------------------------------
    void AdHocConnectionDeleteCommandEx::redo()
    {
        // Disconnect the ends.
        adHocConnection_->setSelected(false);
        adHocConnection_->disconnectEnds();

        diagram_->getDesign()->getAdHocConnections()->removeOne(adHocConnection_->getAdHocConnection());
        diagram_->getDesign()->removeRoute(adHocConnection_->getRouteExtension());

        // Remove the item from the scene.
        diagram_->removeItem(adHocConnection_);
        del_ = true;

        // Execute child commands.
        QUndoCommand::redo();
    }
}