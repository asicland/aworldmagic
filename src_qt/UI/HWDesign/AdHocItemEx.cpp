//-----------------------------------------------------------------------------
// File: AdHocItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 03.05.2016
//
// Description:
// Parent graphics item for ad-hoc ports.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/AdHocItemEx.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/GraphicsItemLabel.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <QPen>
#include <QFont>
#include <QGraphicsDropShadowEffect>



namespace AL_UI
{
    const int TIEOFFITEM_DISTANCE = 20;

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::AdHocItemEx()
    //-----------------------------------------------------------------------------
    AdHocItemEx::AdHocItemEx(QSharedPointer<AL_IPXACTModels::Port> port, QSharedPointer<AL_IPXACTModels::Component> containingComponent,
        QGraphicsItem* parent, QVector2D const& dir) :
        HWConnectionEndPointEx(port->name(), containingComponent, parent, dir),
        port_(port),
        tieOffLabel_(0),
        tieOffPath_(0)
    {
        Q_ASSERT_X(port, "AdHocPortItem constructor", "Null Port pointer given as parameter");
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::getPortShape()
    //-----------------------------------------------------------------------------
    QPolygonF AdHocItemEx::getPortShape()
    {
        int squareSize = GridSize - 4;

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
    // Function: AdHocItemEx::getInPortShape()
    //-----------------------------------------------------------------------------
    QPolygonF AdHocItemEx::getInPortShape(const int squareSize) const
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
    // Function: AdHocItemEx::getOutPortShape()
    //-----------------------------------------------------------------------------
    QPolygonF AdHocItemEx::getOutPortShape(const int squareSize) const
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
    // Function: AdHocItemEx::~AdHocItemEx()
    //-----------------------------------------------------------------------------
    AdHocItemEx::~AdHocItemEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::updateEndPointGraphics()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::updateEndPointGraphics()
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
    // Function: AdHocItemEx::adhocPortIsValid()
    //-----------------------------------------------------------------------------
    bool AdHocItemEx::adhocPortIsValid() const
    {
        bool portExists = (getOwnerComponent()->getPort(getPort()->name()).isNull() == false);
        return portExists;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::name()
    //-----------------------------------------------------------------------------
    QString AdHocItemEx::name() const
    {
        return port_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::description()
    //-----------------------------------------------------------------------------
    QString AdHocItemEx::description() const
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
    // Function: AdHocItemEx::setDescription()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::setDescription(const QString& description)
    {
        Q_ASSERT(port_);
        if (port_)
        {
            port_->setDescription(description);
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::onConnect()
    //-----------------------------------------------------------------------------
    bool AdHocItemEx::onConnect(ConnectionEndpointEx const*)
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::isExclusive()
    //-----------------------------------------------------------------------------
    bool AdHocItemEx::isExclusive() const
    {
        // Ad-hoc ports are always non-exclusive.
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> AdHocItemEx::getBusInterface() const
    {
        return QSharedPointer<AL_IPXACTModels::BusInterface>();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::isAdHoc()
    //-----------------------------------------------------------------------------
    bool AdHocItemEx::isAdHoc() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::getType()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx::EndpointType AdHocItemEx::getType() const
    {
        return ConnectionEndpointEx::ENDPOINT_TYPE_ADHOC;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::getPort()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Port> AdHocItemEx::getPort() const
    {
        return port_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::changeTieOffLabel()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::changeTieOffLabel(QString const& tieOffExpression, QString const& tieOffValue,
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
    // Function: AdHocItemEx::createTieOffLabel()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::createTieOffLabel()
    {
        tieOffLabel_ = new GraphicsItemLabel("", this);

        QFont font = tieOffLabel_->font();
        font.setPointSize(8);
        tieOffLabel_->setFont(font);
        tieOffLabel_->setRotation(-rotation());

        createTieOffPath();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::createTieOffPath()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::createTieOffPath()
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
    // Function: AdHocItemEx::setTieOffLabelPosition()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::setTieOffLabelPosition()
    {
        if (tieOffLabel_ != 0)
        {
            qreal labelHeight = tieOffLabel_->boundingRect().height();
            qreal labelWidth = tieOffLabel_->boundingRect().width();

            if (labelShouldBeDrawnLeft())
            {
                tieOffLabel_->setPos(labelHeight / 2, -(TIEOFFITEM_DISTANCE - 5) - labelWidth);
            }
            else
            {
                tieOffLabel_->setPos(-labelHeight / 2, -(TIEOFFITEM_DISTANCE - 5));
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::removeTieOffItem()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::removeTieOffItem()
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
    // Function: AdHocItemEx::getTieOffLabel()
    //-----------------------------------------------------------------------------
    GraphicsItemLabel* AdHocItemEx::getTieOffLabel()
    {
        return tieOffLabel_;
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool AdHocItemEx::isConnectionValid(ConnectionEndpointEx const* other) const
    {
        return HWConnectionEndPointEx::isConnectionValid(other) && !other->isBus();
    }

    //-----------------------------------------------------------------------------
    // Function: AdHocItemEx::mousePressEvent()
    //-----------------------------------------------------------------------------
    void AdHocItemEx::mousePressEvent(QGraphicsSceneMouseEvent* event)
    {
        HWConnectionEndPointEx::mousePressEvent(event);

        saveOldPortPositions();

        foreach(QGraphicsItem * item, scene()->items())
        {
            GraphicsConnectionEx* conn = dynamic_cast<GraphicsConnectionEx*>(item);
            if (conn != 0)
            {
                conn->beginUpdatePosition();
            }
        }
    }
}