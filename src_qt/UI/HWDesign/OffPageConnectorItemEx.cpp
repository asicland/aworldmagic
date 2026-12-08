//-----------------------------------------------------------------------------
// File: OffPageConnectorItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 9.1.2012
//
// Description:
// Off-page connector for the block diagram.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/OffPageConnectorItemEx.h>

#include <IPXACTModels/Component/BusInterface.h>

#include <UI/Common/diagramgrid.h>

#include <UI/Common/graphicsItems/ComponentItemEx.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <QBrush>
#include <QPen>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::OffPageConnectorItemEx()
    //-----------------------------------------------------------------------------
    OffPageConnectorItemEx::OffPageConnectorItemEx(ConnectionEndpointEx* parent) :
        ConnectionEndpointEx(parent),
        parent_(parent)
    {
        Q_ASSERT(parent != 0);

        int squareSize = GridSize;
        QPolygonF shape;
        shape << QPointF(-squareSize / 2, squareSize / 2)
            << QPointF(-squareSize / 2, -squareSize / 2)
            << QPointF(squareSize / 2, -squareSize / 2)
            << QPointF(squareSize / 2, squareSize / 2);
        setPolygon(shape);

        // Add a line as a child graphics item.
        QGraphicsLineItem* line = new QGraphicsLineItem(0.0, 0.0, 0.0, 3 * GridSize, this);
        line->setFlag(ItemStacksBehindParent);

        QPen newPen = line->pen();
        newPen.setWidth(3);
        line->setPen(newPen);

        setFlag(ItemIsSelectable);
        setFlag(ItemSendsGeometryChanges);
        setFlag(ItemSendsScenePositionChanges);

        updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::OffPageConnectorItemEx()
    //-----------------------------------------------------------------------------
    OffPageConnectorItemEx::~OffPageConnectorItemEx()
    {
    }


    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::updateInterface()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::updateInterface()
    {
        // Retrieve the correct brush from the parent diagram port.
        setBrush(parent_->brush());
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::name()
    //-----------------------------------------------------------------------------
    QString OffPageConnectorItemEx::name() const
    {
        return parent_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::setName()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::setName(QString const& name)
    {
        parent_->setName(name);
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::description()
    //-----------------------------------------------------------------------------
    QString OffPageConnectorItemEx::description() const
    {
        return parent_->description();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::setDescription()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::setDescription(QString const& description)
    {
        parent_->setDescription(description);
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::addConnection()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::addConnection(GraphicsConnectionEx* connection)
    {
        ConnectionEndpointEx::addConnection(connection);
        connection->setRoutingMode(GraphicsConnectionEx::ROUTING_MODE_OFFPAGE);

        setVisible(true);
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::removeConnection()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::removeConnection(GraphicsConnectionEx* connection)
    {
        ConnectionEndpointEx::removeConnection(connection);
        connection->setRoutingMode(GraphicsConnectionEx::ROUTING_MODE_NORMAL);

        if (getConnections().size() == 0)
        {
            setVisible(false);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::onConnect()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::onConnect(ConnectionEndpointEx const* other)
    {
        return parent_->onConnect(other);
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::onDisonnect()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::onDisconnect()
    {
        parent_->onDisconnect();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isConnectionValid(ConnectionEndpointEx const* other) const
    {
        return parent_->isConnectionValid(other);
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isExclusive()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isExclusive() const
    {
        return parent_->isExclusive();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::setDirection()
    //-----------------------------------------------------------------------------
    void OffPageConnectorItemEx::setDirection(QVector2D const& dir)
    {
        // Translate the direction to a valid one.
        if (dir.x() < 0.0)
        {
            parent_->setDirection(QVector2D(-1.0f, 0.0f));
        }
        else
        {
            parent_->setDirection(QVector2D(1.0f, 0.0f));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getDirection()
    //-----------------------------------------------------------------------------
    QVector2D OffPageConnectorItemEx::getDirection() const
    {
        return parent_->getDirection();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isDirectionFixed()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isDirectionFixed() const
    {
        if (getConnections().size() > 0)
        {
            return true;
        }
        else
        {
            return parent_->isDirectionFixed();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::encompassingComp()
    //-----------------------------------------------------------------------------
    ComponentItemEx* OffPageConnectorItemEx::encompassingComp() const
    {
        return parent_->encompassingComp();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getOwnerComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> OffPageConnectorItemEx::getOwnerComponent() const
    {
        return parent_->getOwnerComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> OffPageConnectorItemEx::getBusInterface() const
    {
        return parent_->getBusInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> OffPageConnectorItemEx::getPort() const
    {
        return parent_->getPort();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getComInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ComInterface> OffPageConnectorItemEx::getComInterface() const
    {
        return parent_->getComInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getApiInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ApiInterface> OffPageConnectorItemEx::getApiInterface() const
    {
        return parent_->getApiInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isHierarchical()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isHierarchical() const
    {
        return parent_->isHierarchical();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getInterfaceMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode OffPageConnectorItemEx::getInterfaceMode() const
    {
        return parent_->getInterfaceMode();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant OffPageConnectorItemEx::itemChange(GraphicsItemChange change, QVariant const& value)
    {
        if (change == ItemScenePositionHasChanged)
        {
            foreach(GraphicsConnectionEx * interconnection, getConnections())
            {
                interconnection->updatePosition();
            }
        }

        return QGraphicsItem::itemChange(change, value);
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::getType()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx::EndpointType OffPageConnectorItemEx::getType() const
    {
        return parent_->getType();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isBus()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isBus() const
    {
        return parent_->isBus();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isAdHoc()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isAdHoc() const
    {
        return parent_->isAdHoc();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isCom()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isCom() const
    {
        return parent_->isCom();
    }

    //-----------------------------------------------------------------------------
    // Function: OffPageConnectorItemEx::isApi()
    //-----------------------------------------------------------------------------
    bool OffPageConnectorItemEx::isApi() const
    {
        return parent_->isApi();
    }
}