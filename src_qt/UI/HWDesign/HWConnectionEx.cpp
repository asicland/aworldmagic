//-----------------------------------------------------------------------------
// File: HWConnectionEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: 
// Date: 
//
// Description:
// HWConnectionEx represents graphically an IP-XACT interconnection.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWConnectionEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/PortMap.h>

#include <IPXACTModels/Design/Interconnection.h>

#include <IPXACTModels/generaldeclarations.h>

#include <IPXACTModels/kactusExtensions/ConnectionRoute.h>

#include <UI/Common/diagramgrid.h>
#include <UI/Common/DiagramUtil.h>

#include <UI/HWDesign/HWComponentItem.h>
#include <UI/HWDesign/HWDesignDiagramEx.h>
#include <UI/HWDesign/HWDesignWidgetEx.h>
#include <UI/HWDesign/HWMoveCommands.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::HWConnectionEx()
    //-----------------------------------------------------------------------------
    HWConnectionEx::HWConnectionEx(ConnectionEndpointEx* endpoint1, ConnectionEndpointEx* endpoint2,
        QSharedPointer<AL_IPXACTModels::Interconnection> interconnection, QSharedPointer<AL_IPXACTModels::ConnectionRoute> route, DesignDiagramEx* parent) :
        GraphicsConnectionEx(endpoint1, endpoint2, false, interconnection->name(), interconnection->displayName(),
            interconnection->description(), parent),
        interconnection_(interconnection),
        route_(route)
    {
        GraphicsConnectionEx::setRoute(route_->getRoute());
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::HWConnectionEx()
    //-----------------------------------------------------------------------------
    HWConnectionEx::HWConnectionEx(QPointF const& p1, QVector2D const& dir1, QPointF const& p2, QVector2D const& dir2,
        DesignDiagramEx* parent) :
        GraphicsConnectionEx(p1, dir1, p2, dir2, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::~HWConnectionEx()
    //-----------------------------------------------------------------------------
    HWConnectionEx::~HWConnectionEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::setName()
    //-----------------------------------------------------------------------------
    void HWConnectionEx::setName(QString const& name)
    {
        GraphicsConnectionEx::setName(name);

        interconnection_->setName(name);
        route_->setName(name);

        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::name()
    //-----------------------------------------------------------------------------
    QString HWConnectionEx::name() const
    {
        return interconnection_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::setDescription()
    //-----------------------------------------------------------------------------
    void HWConnectionEx::setDescription(QString const& description)
    {
        interconnection_->setDescription(description);
        emit contentChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::description()
    //-----------------------------------------------------------------------------
    QString HWConnectionEx::description() const
    {
        return interconnection_->description();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::getInterconnection()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Interconnection> HWConnectionEx::getInterconnection()
    {
        return interconnection_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::getRouteExtension()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ConnectionRoute> HWConnectionEx::getRouteExtension() const
    {
        return route_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::toggleOffPage()
    //-----------------------------------------------------------------------------
    void HWConnectionEx::toggleOffPage()
    {
        route_->setOffpage(!route_->isOffpage());
        GraphicsConnectionEx::toggleOffPage();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::setRoute()
    //-----------------------------------------------------------------------------
    void HWConnectionEx::setRoute(QList<QPointF> path)
    {
        route_->setRoute(path);

        GraphicsConnectionEx::setRoute(path);
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::isBus()
    //-----------------------------------------------------------------------------
    bool HWConnectionEx::isBus() const
    {
        return endpoint1()->isBus();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEx::changeConnectionComponentReference()
    //-----------------------------------------------------------------------------
    void HWConnectionEx::changeConnectionComponentReference(QString const& oldName, QString const& newName)
    {
        interconnection_->changeInterfaceComponentReferences(oldName, newName);
    }
}
