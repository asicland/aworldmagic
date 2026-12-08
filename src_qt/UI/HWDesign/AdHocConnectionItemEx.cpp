//-----------------------------------------------------------------------------
// File: AdHocConnectionItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 02.10.2015
//
// Description:
// Graphical item to represent ad-hoc connections in a design.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/AdHocConnectionItemEx.h>

#include <UI/Common/diagramgrid.h>
#include <UI/Common/DiagramUtil.h>

#include <IPXACTModels/generaldeclarations.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/Design/AdHocConnection.h>

#include <UI/HWDesign/HWComponentItem.h>
#include <UI/HWDesign/HWDesignDiagramEx.h>
#include <UI/HWDesign/HWDesignWidgetEx.h>
#include <UI/HWDesign/HWMoveCommands.h>

#include <IPXACTModels/kactusExtensions/ConnectionRoute.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::AdHocConnectionItemEx()
    //-----------------------------------------------------------------------------
    AdHocConnectionItemEx::AdHocConnectionItemEx(ConnectionEndpointEx* endpoint1, ConnectionEndpointEx* endpoint2,
        QSharedPointer<AL_IPXACTModels::AdHocConnection> adhocConnection, QSharedPointer<AL_IPXACTModels::ConnectionRoute> route,
        DesignDiagramEx* parent)
        : GraphicsConnectionEx(endpoint1, endpoint2, true,
            adhocConnection->name(),
            adhocConnection->displayName(),
            adhocConnection->description(), parent),
        adHocConnection_(adhocConnection),
        route_(route)
    {
        GraphicsConnectionEx::setRoute(route_->getRoute());

        setLineWidth(1);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::AdHocConnectionItemEx()
    //-----------------------------------------------------------------------------
    AdHocConnectionItemEx::AdHocConnectionItemEx(QPointF const& p1, QVector2D const& dir1,
        QPointF const& p2, QVector2D const& dir2,
        DesignDiagramEx* parent) :
        GraphicsConnectionEx(p1, dir1, p2, dir2, parent),
        adHocConnection_(),
        route_()
    {
        setLineWidth(1);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::~AdHocConnectionItemEx()
    //-----------------------------------------------------------------------------
    AdHocConnectionItemEx::~AdHocConnectionItemEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::setName()
    //-----------------------------------------------------------------------------
    void AdHocConnectionItemEx::setName(QString const& name)
    {
        GraphicsConnectionEx::setName(name);

        adHocConnection_->setName(name);
        route_->setName(name);

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::name()
    //-----------------------------------------------------------------------------
    QString AdHocConnectionItemEx::name() const
    {
        return adHocConnection_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::setDescription()
    //-----------------------------------------------------------------------------
    void AdHocConnectionItemEx::setDescription(QString const& description)
    {
        adHocConnection_->setDescription(description);
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::description()
    //-----------------------------------------------------------------------------
    QString AdHocConnectionItemEx::description() const
    {
        return adHocConnection_->description();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::getAdHocConnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::AdHocConnection> AdHocConnectionItemEx::getAdHocConnection()
    {
        return adHocConnection_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::getRouteExtension()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ConnectionRoute> AdHocConnectionItemEx::getRouteExtension() const
    {
        return route_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::connectEnds()
    //-----------------------------------------------------------------------------
    bool AdHocConnectionItemEx::connectEnds()
    {
        if (!GraphicsConnectionEx::connectEnds())
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::toggleOffPage()
    //-----------------------------------------------------------------------------
    void AdHocConnectionItemEx::toggleOffPage()
    {
        route_->setOffpage(!route_->isOffpage());
        GraphicsConnectionEx::toggleOffPage();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::setRoute()
    //-----------------------------------------------------------------------------
    void AdHocConnectionItemEx::setRoute(QList<QPointF> path)
    {
        route_->setRoute(path);

        GraphicsConnectionEx::setRoute(path);
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::isBus()
    //-----------------------------------------------------------------------------
    bool AdHocConnectionItemEx::isBus() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocConnectionItemEx::changeConnectionComponentReference()
    //-----------------------------------------------------------------------------
    void AdHocConnectionItemEx::changeConnectionComponentReference(QString const& oldName, QString const& newName)
    {
        foreach(QSharedPointer<AL_IPXACTModels::PortReference> portReference, *adHocConnection_->getInternalPortReferences())
        {
            if (portReference->getComponentRef().compare(oldName) == 0)
            {
                portReference->setComponentRef(newName);
            }
        }
    }
}
