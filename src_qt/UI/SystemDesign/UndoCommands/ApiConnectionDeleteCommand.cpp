#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ApiConnectionDeleteCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 16.02.2016
//
// Description:
// Undo delete commands for API connections in system design.
//-----------------------------------------------------------------------------

#include "ApiConnectionDeleteCommand.h"

#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationRemoveCommand.h>
#include <UI/SystemDesign/ApiGraphicsConnection.h>



namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: ApiConnectionDeleteCommand::ApiConnectionDeleteCommand()
//-----------------------------------------------------------------------------
ApiConnectionDeleteCommand::ApiConnectionDeleteCommand(ApiGraphicsConnection* connection,
                                                       QSharedPointer<AL_IPXACTModels::Design> containingDesign,
                                                       QUndoCommand* parent /* = 0 */):
QUndoCommand(parent),
connection_(connection),
scene_(connection_->scene()),
containingDesign_(containingDesign),
deleteConnection_(true)
{
    foreach (Association* association, connection_->getAssociations())
    {
        new AssociationRemoveCommand(association, scene_, this);
    }
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionDeleteCommand::~ApiConnectionDeleteCommand()
//-----------------------------------------------------------------------------
ApiConnectionDeleteCommand::~ApiConnectionDeleteCommand()
{
    if (deleteConnection_)
    {
        delete connection_;
    }
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionDeleteCommand::undo()
//-----------------------------------------------------------------------------
void ApiConnectionDeleteCommand::undo()
{
    QUndoCommand::undo();

    scene_->addItem(connection_);

    if (connection_->connectEnds())
    {
        QSharedPointer<AL_IPXACTModels::ApiInterconnection> apiConnection = connection_->getApiInterconnection();
        QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > containedApis = containingDesign_->getApiConnections();
        containedApis.append(apiConnection);

        containingDesign_->setApiConnections(containedApis);
        containingDesign_->addRoute(connection_->getRouteExtension());
    }

    scene_->clearSelection();
    deleteConnection_ = false;
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionDeleteCommand::redo()
//-----------------------------------------------------------------------------
void ApiConnectionDeleteCommand::redo()
{
    connection_->setSelected(false);
    scene_->removeItem(connection_);

    connection_->disconnectEnds();

    QSharedPointer<AL_IPXACTModels::ApiInterconnection> removedConnection = connection_->getApiInterconnection();
    QList<QSharedPointer<AL_IPXACTModels::ApiInterconnection> > containedApis = containingDesign_->getApiConnections();
    containedApis.removeAll(removedConnection);
    containingDesign_->setApiConnections(containedApis);

    containingDesign_->removeRoute(connection_->getRouteExtension());

    deleteConnection_ = true;

    QUndoCommand::redo();
}

}; // end of 'namespace AL_UI'
