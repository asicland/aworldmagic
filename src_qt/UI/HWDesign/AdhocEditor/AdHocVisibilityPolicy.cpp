#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AdHocVisibilityPolicy.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 09.05.2016
//
// Description:
// Policy handler for ad hoc port visibilities.
//-----------------------------------------------------------------------------

#include "AdHocVisibilityPolicy.h"

#include <UI/HWDesign/AdHocEnabled.h>
#include <UI/HWDesign/HWConnectionEndpoint.h>




namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::AdHocVisibilityPolicy()
    //-----------------------------------------------------------------------------
    AdHocVisibilityPolicy::AdHocVisibilityPolicy():
    dataSource_(0),
    adhocConnections_(new QList<QSharedPointer<AL_IPXACTModels::AdHocConnection> > ())
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::~AdHocVisibilityPolicy()
    //-----------------------------------------------------------------------------
    AdHocVisibilityPolicy::~AdHocVisibilityPolicy()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::setDataSource()
    //-----------------------------------------------------------------------------
    void AdHocVisibilityPolicy::setDataSource(AdHocEnabled* dataSource,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection> > > connections)
    {
        dataSource_ = dataSource;
        adhocConnections_ = connections;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::canChangeVisibility()
    //-----------------------------------------------------------------------------
    bool AdHocVisibilityPolicy::canChangeVisibility(QSharedPointer<AL_IPXACTModels::Port> port) const
    {
        if (portHasConnections(port) || portHasTieOffConnection(port) || port->isAdHocVisible())
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::portHasConnections()
    //-----------------------------------------------------------------------------
    bool AdHocVisibilityPolicy::portHasConnections(QSharedPointer<AL_IPXACTModels::Port> port) const
    {
        if (dataSource_)
        {
            HWConnectionEndpoint* endpoint = dataSource_->getDiagramAdHocPort(port->name());
            if (endpoint)
            {
                if (!endpoint->getConnections().isEmpty() ||
                    (endpoint->getOffPageConnector() && !endpoint->getOffPageConnector()->getConnections().isEmpty()))
                {
                    return true;
                }
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::portHasTieOffConnection()
    //-----------------------------------------------------------------------------
    bool AdHocVisibilityPolicy::portHasTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const
    {
        if (adhocConnections_ && !adhocConnections_->isEmpty())
        {
            QSharedPointer<AL_IPXACTModels::AdHocConnection> connection = getTieOffConnection(port);

            if (connection)
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::getTieOffConnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AdHocConnection> AdHocVisibilityPolicy::getTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const
    {
        QString adHocId = dataSource_->adHocIdentifier();

        if (adHocId == QObject::tr("top-level"))
        {
            return getTopComponentTieOffConnection(port);
        }
        else
        {
            return getInstanceTieOffConnection(port);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::getTopComponentTieOff()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AdHocConnection> AdHocVisibilityPolicy::getTopComponentTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port)
        const
    {
        foreach (QSharedPointer<AL_IPXACTModels::AdHocConnection> connection, *adhocConnections_)
        {
            foreach (QSharedPointer<AL_IPXACTModels::PortReference> externalReference, *connection->getExternalPortReferences())
            {
                if (externalReference->getPortRef() == port->name() && !connection->getTiedValue().isEmpty())
                {
                    return connection;
                }
            }
        }

        return QSharedPointer<AL_IPXACTModels::AdHocConnection>();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::getInstanceTieOff()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AdHocConnection> AdHocVisibilityPolicy::getInstanceTieOffConnection(QSharedPointer<AL_IPXACTModels::Port> port) const
    {
        foreach (QSharedPointer<AL_IPXACTModels::AdHocConnection> connection, *adhocConnections_)
        {
            foreach (QSharedPointer<AL_IPXACTModels::PortReference> internalReference, *connection->getInternalPortReferences())
            {
                if (dataSource_->adHocIdentifier() == internalReference->getComponentRef() &&
                    internalReference->getPortRef() == port->name() && !connection->getTiedValue().isEmpty())
                {
                    return connection;
                }
            }
        }

        return QSharedPointer<AL_IPXACTModels::AdHocConnection>();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::isPortAdhocVisible()
    //-----------------------------------------------------------------------------
    bool AdHocVisibilityPolicy::isPortAdhocVisible(QString const& portName) const
    {
        if (dataSource_)
        {
            return dataSource_->isPortAdHocVisible(portName);
        }
        else
        {
            return false;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocVisibilityPolicy::getDataSource()
    //-----------------------------------------------------------------------------
    AdHocEnabled* AdHocVisibilityPolicy::getDataSource()
    {
        return dataSource_;
    }

}; // end of 'namespace AL_UI'