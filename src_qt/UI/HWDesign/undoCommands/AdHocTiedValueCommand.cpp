#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AdHocTiedValueCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.05.2017
//
// Description:
// Parent undo command for ad hoc tied value commands.
//-----------------------------------------------------------------------------

#include "AdHocTiedValueCommand.h"



#include <UI/HWDesign/AdHocItem.h>
#include <UI/HWDesign/HWDesignDiagram.h>
#include <UI/HWDesign/HWComponentItem.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::AdHocTiedValueCommand()
    //-----------------------------------------------------------------------------
    AdHocTiedValueCommand::AdHocTiedValueCommand(AdHocItem* portItem,
        QSharedPointer<AL_IPXACTModels::AdHocConnection> tiedValueConnection, HWDesignDiagram* designDiagram):
    tiedValueConnection_(tiedValueConnection),
    containingDesign_(designDiagram->getDesign()),
    referencedPort_()
    {
        if (!tiedValueConnection_)
        {
            tiedValueConnection_ = createConnectionForTiedValue(portItem);
        }
        else
        {
            setupReferencedPort(portItem->name());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::createConnectionForTiedValue()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AdHocConnection> AdHocTiedValueCommand::createConnectionForTiedValue(AdHocItem* portItem)
    {
        QString connectionName = createNameForTiedValueConnection(portItem);

        QSharedPointer<AL_IPXACTModels::AdHocConnection> connection (new AL_IPXACTModels::AdHocConnection(connectionName));

        QSharedPointer<AL_IPXACTModels::PortReference> portReference (new AL_IPXACTModels::PortReference(portItem->name()));

        ComponentItem* containingComponent = portItem->encompassingComp();
        if (containingComponent)
        {
            portReference->setComponentRef(containingComponent->name());
            connection->getInternalPortReferences()->append(portReference);
        }
        else
        {
            connection->getExternalPortReferences()->append(portReference);
        }

        referencedPort_ = portReference;

        return connection;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::createNameForTiedValueConnection()
    //-----------------------------------------------------------------------------
    QString AdHocTiedValueCommand::createNameForTiedValueConnection(AdHocItem* portItem) const
    {
        ComponentItem* containingComponent = portItem->encompassingComp();

        QString instanceName = "";

        if (containingComponent)
        {
            instanceName = containingComponent->name();
            instanceName.append("_");
        }

        QString portName = portItem->name();

        QString tiedValuePart = "_to_tiedValue";

        return instanceName + portName + tiedValuePart;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::~AdHocTiedValueCommand()
    //-----------------------------------------------------------------------------
    AdHocTiedValueCommand::~AdHocTiedValueCommand()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::getTiedValueConnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AdHocConnection> AdHocTiedValueCommand::getTiedValueConnection() const
    {
        return tiedValueConnection_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::setupReferencedPort()
    //-----------------------------------------------------------------------------
    void AdHocTiedValueCommand::setupReferencedPort(QString const& portName)
    {
        foreach (QSharedPointer<AL_IPXACTModels::PortReference> externalPort, *tiedValueConnection_->getExternalPortReferences())
        {
            if (externalPort->getPortRef().compare(portName) == 0)
            {
                referencedPort_ = externalPort;
                return;
            }
        }

        foreach (QSharedPointer<AL_IPXACTModels::PortReference> internalPort, *tiedValueConnection_->getInternalPortReferences())
        {
            if (internalPort->getPortRef().compare(portName) == 0)
            {
                referencedPort_ = internalPort;
                return;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::getReferencedPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::PortReference> AdHocTiedValueCommand::getReferencedPort() const
    {
        return referencedPort_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocTiedValueCommand::addOrRemoveConnection()
    //-----------------------------------------------------------------------------
    void AdHocTiedValueCommand::addOrRemoveTiedValueConnection()
    {
        QSharedPointer<AL_IPXACTModels::PartSelect> portPartSelect = referencedPort_->getPartSelect();

        if (containingDesign_->getAdHocConnections()->contains(tiedValueConnection_) &&
            tiedValueConnection_->getTiedValue().isEmpty() && (!portPartSelect ||
            (portPartSelect && portPartSelect->getLeftRange().isEmpty() && portPartSelect->getRightRange().isEmpty())))
        {
            containingDesign_->getAdHocConnections()->removeAll(tiedValueConnection_);
        }
        else if (!containingDesign_->getAdHocConnections()->contains(tiedValueConnection_))
        {
            containingDesign_->getAdHocConnections()->append(tiedValueConnection_);
        }
    }

}; // end of 'namespace AL_UI'