#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ApiConnectionExchangeCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.03.2016
//
// Description:
// Undo command for exchanging API connections.
//-----------------------------------------------------------------------------

#include "ApiConnectionExchangeCommand.h"

#include <UI/Common/graphicsItems/ConnectionEndpoint.h>
#include <UI/Common/graphicsItems/ComponentItem.h>

#include <UI/SystemDesign/ApiGraphicsConnection.h>
#include <UI/SystemDesign/SWPortItem.h>
#include <UI/SystemDesign/SWInterfaceItem.h>






namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: ApiConnectionExchangeCommand::ApiConnectionExchangeCommand()
//-----------------------------------------------------------------------------
ApiConnectionExchangeCommand::ApiConnectionExchangeCommand(ApiGraphicsConnection* connection,
                                                           ConnectionEndpoint* oldEndpoint,
                                                           ConnectionEndpoint* newEndpoint, QUndoCommand* parent):
QUndoCommand(parent),
connection_(connection),
oldEndpoint_(oldEndpoint),
newEndpoint_(newEndpoint),
oldInterface_(),
newInterface_()
{
    createExchangedInterfaces();
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionExchangeCommand::createExchangedInterfaces()
//-----------------------------------------------------------------------------
void ApiConnectionExchangeCommand::createExchangedInterfaces()
{
    if (connection_->isOffPage())
    {
        ConnectionEndpoint* oldParentPoint = dynamic_cast<ConnectionEndpoint*>(oldEndpoint_->parentItem());
        if (oldParentPoint)
        {
            oldInterface_ = createConnectionInterface(oldParentPoint);
        }

        ConnectionEndpoint* newParentPoint = dynamic_cast<ConnectionEndpoint*>(newEndpoint_->parentItem());
        if (newParentPoint)
        {
            newInterface_ = createConnectionInterface(newParentPoint);
        }
    }
    else
    {
        oldInterface_ = createConnectionInterface(oldEndpoint_);
        newInterface_ = createConnectionInterface(newEndpoint_);
    }
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionExchangeCommand::~ApiConnectionExchangeCommand()
//-----------------------------------------------------------------------------
ApiConnectionExchangeCommand::~ApiConnectionExchangeCommand()
{

}

//-----------------------------------------------------------------------------
// Function: ApiConnectionExchangeCommand::undo()
//-----------------------------------------------------------------------------
void ApiConnectionExchangeCommand::undo()
{
    QUndoCommand::undo();

    QSharedPointer<AL_IPXACTModels::ApiInterconnection> interconnection = connection_->getApiInterconnection();

    if (interconnection && oldInterface_)
    {
        if (connection_->endpoint1() == newEndpoint_)
        {
            connection_->setEndpoint1(oldEndpoint_);

            QSharedPointer<AL_IPXACTModels::ActiveInterface> oldActiveInterface = oldInterface_.dynamicCast<AL_IPXACTModels::ActiveInterface>();
            if (oldActiveInterface)
            {
                interconnection->setStartInterface(oldActiveInterface);
            }
        }
        else
        {
            connection_->setEndpoint2(oldEndpoint_);

            interconnection->setInterface(oldInterface_);
        }
    }
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionExchangeCommand::redo()
//-----------------------------------------------------------------------------
void ApiConnectionExchangeCommand::redo()
{
    QSharedPointer<AL_IPXACTModels::ApiInterconnection> interconnection = connection_->getApiInterconnection();

    if (interconnection && newInterface_)
    {
        if (connection_->endpoint1() == oldEndpoint_)
        {
            connection_->setEndpoint1(newEndpoint_);

            QSharedPointer<AL_IPXACTModels::ActiveInterface> newActiveInterface = newInterface_.dynamicCast<AL_IPXACTModels::ActiveInterface>();
            if (newActiveInterface)
            {
                interconnection->setStartInterface(newActiveInterface);
            }
        }
        else
        {
            connection_->setEndpoint2(newEndpoint_);

            interconnection->setInterface(newInterface_);
        }
    }

    QUndoCommand::redo();
}

//-----------------------------------------------------------------------------
// Function: ApiConnectionExchangeCommand::createConnectionInterface()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::HierInterface> ApiConnectionExchangeCommand::createConnectionInterface(ConnectionEndpoint* endPoint)
{
    SWPortItem* portEndPoint = dynamic_cast<SWPortItem*>(endPoint);
    SWInterfaceItem* interfaceEndPoint = dynamic_cast<SWInterfaceItem*>(endPoint);
    if (portEndPoint)
    {
        QString instanceName = portEndPoint->encompassingComp()->getComponentInstance()->getInstanceName();
        return QSharedPointer<AL_IPXACTModels::ActiveInterface> (new AL_IPXACTModels::ActiveInterface(instanceName, endPoint->name()));
    }
    else if (interfaceEndPoint)
    {
        return QSharedPointer<AL_IPXACTModels::HierInterface> (new AL_IPXACTModels::HierInterface(endPoint->name()));
    }

    return QSharedPointer<AL_IPXACTModels::HierInterface> ();
}

}; // end of 'namespace AL_UI'
