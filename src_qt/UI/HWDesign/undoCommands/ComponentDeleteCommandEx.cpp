//-----------------------------------------------------------------------------
// File: ComponentDeleteCommandEx.cpp
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/undoCommands/ComponentDeleteCommandEx.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Design/Design.h>

#include <UI/Common/DesignDiagramEx.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWConnectionEx.h>
#include <UI/HWDesign/HWConnectionEndPointEx.h>
#include <UI/HWDesign/AdHocConnectionItemEx.h>

#include <UI/HWDesign/undoCommands/AdHocConnectionDeleteCommandEx.h>
#include <UI/HWDesign/undoCommands/AdHocTieOffConnectionDeleteCommand.h>
#include <UI/HWDesign/undoCommands/ConnectionDeleteCommandEx.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ComponentDeleteCommandEx::ComponentDeleteCommandEx()
    //-----------------------------------------------------------------------------
    ComponentDeleteCommandEx::ComponentDeleteCommandEx(DesignDiagramEx* diagram,
        HWComponentItemEx* component,
        QUndoCommand* parent) :
        QUndoCommand(parent),
        componentItem_(component),
        diagram_(diagram),
        del_(true)
    {
        QList<GraphicsConnectionEx*> connections;

        foreach(ConnectionEndpointEx * endpoint, componentItem_->getEndpoints())
        {
            QList<GraphicsConnectionEx*> portConnections = endpoint->getConnections();
            if (endpoint->getOffPageConnector() != 0)
            {
                portConnections.append(endpoint->getOffPageConnector()->getConnections());
            }

            foreach(GraphicsConnectionEx * connection, portConnections)
            {
                if (!connections.contains(connection))
                {
                    HWConnectionEx* hwConnection = dynamic_cast<HWConnectionEx*>(connection);
                    if (hwConnection)
                    {
                        new ConnectionDeleteCommandEx(diagram_, hwConnection, this);
                    }
                    else
                    {
                        AdHocConnectionItemEx* adHocConnection =
                            dynamic_cast<AdHocConnectionItemEx*>(connection);
                        if (adHocConnection)
                        {
                            new AdHocConnectionDeleteCommandEx(diagram_, adHocConnection, this);
                        }
                    }

                    connections.append(connection);
                }
            }

            if (endpoint->isAdHoc())
            {
                createTieOffDeleteCommand(endpoint);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDeleteCommandEx::createTieOffDeleteCommand()
    //-----------------------------------------------------------------------------
    void ComponentDeleteCommandEx::createTieOffDeleteCommand(ConnectionEndpointEx* endPoint)
    {
        QString portName = endPoint->name();

        foreach(QSharedPointer<AL_IPXACTModels::AdHocConnection> connection, *diagram_->getDesign()->getAdHocConnections())
        {
            if (connection->getInternalPortReferences()->size() == 1 &&
                connection->getExternalPortReferences()->isEmpty())
            {
                QSharedPointer<AL_IPXACTModels::PortReference> referencedPort =
                    connection->getInternalPortReferences()->first();
                if (referencedPort->getPortRef() == portName &&
                    referencedPort->getComponentRef() == componentItem_->name())
                {
                    new AdHocTieOffConnectionDeleteCommand(diagram_->getDesign(), connection, this);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDeleteCommandEx::~ComponentDeleteCommandEx()
    //-----------------------------------------------------------------------------
    ComponentDeleteCommandEx::~ComponentDeleteCommandEx()
    {
        if (del_)
        {
            delete componentItem_;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDeleteCommandEx::undo()
    //-----------------------------------------------------------------------------
    void ComponentDeleteCommandEx::undo()
    {
        diagram_->getDesign()->getComponentInstances()->append(componentItem_->getComponentInstance());
        diagram_->addItem(componentItem_);
        del_ = false;

        emit componentInstantiated(componentItem_);

        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentDeleteCommandEx::redo()
    //-----------------------------------------------------------------------------
    void ComponentDeleteCommandEx::redo()
    {
        QUndoCommand::redo();

        diagram_->removeItem(componentItem_);
        diagram_->getDesign()->getComponentInstances()->removeOne(componentItem_->getComponentInstance());
        del_ = true;

        emit componentInstanceRemoved(componentItem_);
    }
}