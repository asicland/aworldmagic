//-----------------------------------------------------------------------------
// File: ConnectionEndpointEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 4.6.2012
//
// Description:
// Base class for connection endpoints (both SW and HW).
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/graphicsItems/ConnectionEndpointEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/kactusExtensions/ApiInterface.h>
#include <IPXACTModels/kactusExtensions/ComInterface.h>

#include <KactusAPI/KactusColors.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

//#include <QPen>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::ConnectionEndpointEx()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx::ConnectionEndpointEx(QGraphicsItem* parent /*= 0*/) :
        QGraphicsPolygonItem(parent),
        dir_(),
        connections_(),
        temporary_(false),
        typeLocked_(true),
        connUpdateList_()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::~ConnectionEndpointEx()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx::~ConnectionEndpointEx()
    {
        emit destroyed(this);
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::setHighlight()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::setHighlight(HighlightMode mode)
    {
        if (mode == HIGHLIGHT_OFF)
        {
            if (isInvalid())
            {
                setPen(QPen(Qt::red, 0));
            }
            else
            {
                setPen(QPen(Qt::black, 0));
            }
        }
        else if (mode == HIGHLIGHT_ALLOWED)
        {
            setPen(QPen(KactusColors::DIAGRAM_ALLOWED_INTERFACE, 2));
        }
        else if (mode == HIGHLIGHT_HOVER)
        {
            setPen(QPen(KactusColors::DIAGRAM_SELECTION, 2));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::setSelectionHighlight()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::setSelectionHighlight(bool on)
    {
        if (on)
        {
            setHighlight(HIGHLIGHT_HOVER);
        }
        else
        {
            setHighlight(HIGHLIGHT_OFF);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::addConnection()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::addConnection(GraphicsConnectionEx* connection)
    {
        connections_.append(connection);
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::removeConnection()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::removeConnection(GraphicsConnectionEx* connection)
    {
        connections_.removeAll(connection);
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getConnections()
    //-----------------------------------------------------------------------------
    QList<GraphicsConnectionEx*> const& ConnectionEndpointEx::getConnections() const
    {
        return connections_;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isConnected()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isConnected() const
    {
        return (!connections_.empty());
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::onDisconnect()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::onDisconnect()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::canConnect()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::canConnect(ConnectionEndpointEx const* other) const
    {
        if (isConnected() && isExclusive())
        {
            return false;
        }

        return isConnectionValid(other);
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::setDirection()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::setDirection(QVector2D const& dir)
    {
        // Determine the rotation based on the new direction.
        if (qFuzzyCompare(dir, QVector2D(0.0f, -1.0f)))
        {
            setRotation(0.0);
        }
        else if (qFuzzyCompare(dir, QVector2D(0.0f, 1.0f)))
        {
            setRotation(180.0);
        }
        else if (qFuzzyCompare(dir, QVector2D(1.0f, 0.0f)))
        {
            setRotation(90.0);
        }
        else if (qFuzzyCompare(dir, QVector2D(-1.0f, 0.0f)))
        {
            setRotation(-90.0);
        }

        dir_ = dir;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getDirection()
    //-----------------------------------------------------------------------------
    QVector2D ConnectionEndpointEx::getDirection() const
    {
        return dir_;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::updateInterface()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::updateInterface()
    {
        if (isInvalid())
        {
            setPen(QPen(Qt::red, 0));
        }
        else
        {
            setPen(QPen(Qt::black, 0));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isDirectionFixed()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isDirectionFixed() const
    {
        // The endpoint direction is not fixed by default.
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> ConnectionEndpointEx::getBusInterface() const
    {
        return QSharedPointer<AL_IPXACTModels::BusInterface>();
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getComInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ComInterface> ConnectionEndpointEx::getComInterface() const
    {
        return QSharedPointer<AL_IPXACTModels::ComInterface>();
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getApiInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ApiInterface> ConnectionEndpointEx::getApiInterface() const
    {
        return QSharedPointer<AL_IPXACTModels::ApiInterface>();
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> ConnectionEndpointEx::getPort() const
    {
        return QSharedPointer<AL_IPXACTModels::Port>();
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isBus()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isBus() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isAdHoc()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isAdHoc() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isCom()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isCom() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isApi()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isApi() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getType()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx::EndpointType ConnectionEndpointEx::getType() const
    {
        return ConnectionEndpointEx::ENDPOINT_TYPE_UNDEFINED;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getOffPageConnector()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx* ConnectionEndpointEx::getOffPageConnector()
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::setTemporary()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::setTemporary(bool temp)
    {
        temporary_ = temp;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isTemporary()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isTemporary() const
    {
        return temporary_;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isInvalid()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isInvalid() const
    {
        return (temporary_ && getOwnerComponent()->getVlnv().isValid());
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::setTypeLocked()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::setTypeLocked(bool locked)
    {
        typeLocked_ = locked;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isTypeLocked()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isTypeLocked() const
    {
        return typeLocked_;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool ConnectionEndpointEx::isConnectionValid(ConnectionEndpointEx const* other) const
    {
        // Invalid endpoints cannot be connected to.
        // Two hierarchical endpoints cannot be connected.
        if (isInvalid() || (!isAdHoc() && isHierarchical() && other->isHierarchical()))
        {
            return false;
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::revalidateConnections()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::revalidateConnections()
    {
        foreach(GraphicsConnectionEx * conn, getConnections())
        {
            conn->validate();
        }

        if (getOffPageConnector() != 0)
        {
            foreach(GraphicsConnectionEx * conn, getOffPageConnector()->getConnections())
            {
                conn->validate();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::beginUpdateConnectionNames()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::beginUpdateConnectionNames()
    {
        Q_ASSERT(connUpdateList_.isEmpty());

        foreach(GraphicsConnectionEx * conn, getConnections())
        {
            if (conn->hasDefaultName())
            {
                connUpdateList_.append(conn);
            }
        }

        if (getOffPageConnector() != 0)
        {
            foreach(GraphicsConnectionEx * conn, getOffPageConnector()->getConnections())
            {
                connUpdateList_.append(conn);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::endUpdateConnectionNames()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::endUpdateConnectionNames()
    {
        foreach(GraphicsConnectionEx * conn, connUpdateList_)
        {
            conn->setName(conn->createDefaultName());
        }

        connUpdateList_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getInterfaceMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode ConnectionEndpointEx::getInterfaceMode() const
    {
        return General::INTERFACE_MODE_COUNT;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::getNameLength()
    //-----------------------------------------------------------------------------
    qreal ConnectionEndpointEx::getNameLength()
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: ConnectionEndpointEx::shortenNameLabel()
    //-----------------------------------------------------------------------------
    void ConnectionEndpointEx::shortenNameLabel(qreal /*width */)
    {

    }
}
