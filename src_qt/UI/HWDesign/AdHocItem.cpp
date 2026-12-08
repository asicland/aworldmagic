#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: AdHocItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.05.2016
//
// Description:
// Parent graphics item for ad-hoc ports.
//-----------------------------------------------------------------------------

#include "AdHocItem.h"

#include <UI/Common/graphicsItems/GraphicsConnection.h>

#include <UI/Common/diagramgrid.h>
#include <UI/Common/DesignDiagram.h>
#include <UI/Common/GraphicsItemLabel.h>





const int TIEOFFITEM_DISTANCE = 20;

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::AdHocItem()
    //-----------------------------------------------------------------------------
    AdHocItem::AdHocItem(QSharedPointer<AL_IPXACTModels::Port> port, QSharedPointer<AL_IPXACTModels::Component> containingComponent,
        QGraphicsItem* parent, QVector2D const& dir):
    HWConnectionEndpoint(port->name(), containingComponent, parent, dir),
    port_(port),
    tieOffLabel_(0),
    tieOffPath_(0)
    {
        Q_ASSERT_X(port, "AdHocPortItem constructor", "Null Port pointer given as parameter");
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getPortShape()
    //-----------------------------------------------------------------------------
    QPolygonF AdHocItem::getPortShape()
    {
        int squareSize = AL_UI::GridSize - 4;

        QPolygonF shape;
        if (port_->getDirection() == AL_IPXACTModels::DirectionTypes::IN)
        {
            if (isHierarchical())
            {
                shape = getInPortShape(squareSize);
            }
            else
            {
                shape = getOutPortShape(squareSize);
            }
        }
        else if (port_->getDirection() == AL_IPXACTModels::DirectionTypes::OUT)
        {
            if (isHierarchical())
            {
                shape = getOutPortShape(squareSize);
            }
            else
            {
                shape = getInPortShape(squareSize);
            }
        }
        else
        {
            shape << QPointF(-squareSize / 2, squareSize / 2)
                << QPointF(-squareSize / 2, -squareSize / 2)
                << QPointF(0, -squareSize)
                << QPointF(squareSize / 2, -squareSize / 2)
                << QPointF(squareSize / 2, squareSize / 2)
                << QPointF(0, squareSize);
        }

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getInPortShape()
    //-----------------------------------------------------------------------------
    QPolygonF AdHocItem::getInPortShape(const int squareSize) const
    {
        QPolygonF shape;

        int halfSquare = squareSize / 2;

        shape << QPointF(-halfSquare, halfSquare)
            << QPointF(-halfSquare, -halfSquare)
            << QPointF(0, -squareSize)
            << QPointF(halfSquare, -halfSquare)
            << QPointF(halfSquare, halfSquare);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getOutPortShape()
    //-----------------------------------------------------------------------------
    QPolygonF AdHocItem::getOutPortShape(const int squareSize) const
    {
        QPolygonF shape;

        int halfSquare = squareSize / 2;

        shape << QPointF(-halfSquare, halfSquare)
            << QPointF(-halfSquare, -halfSquare)
            << QPointF(halfSquare, -halfSquare)
            << QPointF(halfSquare, halfSquare)
            << QPointF(0, squareSize);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::~AdHocItem()
    //-----------------------------------------------------------------------------
    AdHocItem::~AdHocItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::updateEndPointGraphics()
    //-----------------------------------------------------------------------------
    void AdHocItem::updateEndPointGraphics()
    {
        if (adhocPortIsValid())
        {
            setBrush(QBrush(Qt::black));
        }
        else
        {
            setBrush(QBrush(Qt::red));
        }

        setTieOffLabelPosition();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::adhocPortIsValid()
    //-----------------------------------------------------------------------------
    bool AdHocItem::adhocPortIsValid() const
    {
        bool portExists = (getOwnerComponent()->getPort(getPort()->name()).isNull() == false);
        return portExists;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::name()
    //-----------------------------------------------------------------------------
    QString AdHocItem::name() const
    {
        return port_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::description()
    //-----------------------------------------------------------------------------
    QString AdHocItem::description() const
    {
        Q_ASSERT(port_);
        if (port_)
        {
            return port_->description();
        }
        else
        {
            return QString("");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::setDescription()
    //-----------------------------------------------------------------------------
    void AdHocItem::setDescription(const QString& description)
    {
        Q_ASSERT(port_);
        if (port_)
        {
            port_->setDescription(description);
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::onConnect()
    //-----------------------------------------------------------------------------
    bool AdHocItem::onConnect(ConnectionEndpoint const* )
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::isExclusive()
    //-----------------------------------------------------------------------------
    bool AdHocItem::isExclusive() const
    {
        // Ad-hoc ports are always non-exclusive.
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> AdHocItem::getBusInterface() const
    {
        return QSharedPointer<AL_IPXACTModels::BusInterface>();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::isAdHoc()
    //-----------------------------------------------------------------------------
    bool AdHocItem::isAdHoc() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getType()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint::EndpointType AdHocItem::getType() const
    {
        return ConnectionEndpoint::ENDPOINT_TYPE_ADHOC;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> AdHocItem::getPort() const
    {
        return port_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::changeTieOffLabel()
    //-----------------------------------------------------------------------------
    void AdHocItem::changeTieOffLabel(QString const& tieOffExpression, QString const& tieOffValue,
        bool tieOffIsSupported)
    {
        if (tieOffLabel_ == 0)
        {
            createTieOffLabel();
        }

        QString textColour = "#000000";
        QString tieOffText = tieOffValue;
        if (!tieOffIsSupported && tieOffExpression.compare("open", Qt::CaseInsensitive) != 0)
        {
            tieOffText = "n/a";
            textColour = "#FF0000";
        }

        if (tieOffText.size() > 4)
        {
            tieOffText = tieOffValue.left(4) + "...";
        }

        tieOffLabel_->setText(tieOffText);
        tieOffLabel_->setToolTip(tieOffExpression);

        setTieOffLabelPosition();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::createTieOffLabel()
    //-----------------------------------------------------------------------------
    void AdHocItem::createTieOffLabel()
    {
        tieOffLabel_ = new GraphicsItemLabel("", this);

        QFont font = tieOffLabel_->font();
        font.setPointSize(8);
        tieOffLabel_->setFont(font);
        tieOffLabel_->setRotation(-rotation());

        createTieOffPath();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::createTieOffPath()
    //-----------------------------------------------------------------------------
    void AdHocItem::createTieOffPath()
    {
        if (tieOffPath_ == 0)
        {
            QPainterPath pathToTieOff;
            pathToTieOff.addRect(0, -TIEOFFITEM_DISTANCE, 1, TIEOFFITEM_DISTANCE);
            tieOffPath_ = new QGraphicsPathItem(pathToTieOff, this);
            tieOffPath_->setFlag(ItemStacksBehindParent);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::setTieOffLabelPosition()
    //-----------------------------------------------------------------------------
    void AdHocItem::setTieOffLabelPosition()
    {
        if (tieOffLabel_ != 0)
        {
            qreal labelHeight = tieOffLabel_->boundingRect().height();
            qreal labelWidth = tieOffLabel_->boundingRect().width();

            if (labelShouldBeDrawnLeft())
            {
                tieOffLabel_->setPos(labelHeight / 2, -(TIEOFFITEM_DISTANCE-5) - labelWidth);
            }
            else
            {
                tieOffLabel_->setPos( -labelHeight / 2, -(TIEOFFITEM_DISTANCE-5));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::removeTieOffItem()
    //-----------------------------------------------------------------------------
    void AdHocItem::removeTieOffItem()
    {
        if (tieOffPath_ != 0)
        {
            delete tieOffPath_;
            tieOffPath_ = 0;
        }

        if (tieOffLabel_ != 0)
        {
            delete tieOffLabel_;
            tieOffLabel_ = 0;
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::getTieOffLabel()
    //-----------------------------------------------------------------------------
    GraphicsItemLabel* AdHocItem::getTieOffLabel()
    {
        return tieOffLabel_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool AdHocItem::isConnectionValid(ConnectionEndpoint const* other) const
    {
        return HWConnectionEndpoint::isConnectionValid(other) && !other->isBus();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItem::mousePressEvent()
    //-----------------------------------------------------------------------------
    void AdHocItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
    {
        HWConnectionEndpoint::mousePressEvent(event);

        saveOldPortPositions();

        foreach (QGraphicsItem *item, scene()->items())
        {
            GraphicsConnection* conn = dynamic_cast<GraphicsConnection*>(item);
            if (conn != 0)
            {
                conn->beginUpdatePosition();
            }
        }
    }

}; // end of 'namespace AL_UI'