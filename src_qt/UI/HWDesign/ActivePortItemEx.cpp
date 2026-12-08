//-----------------------------------------------------------------------------
// File: ActivePortItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 9.2.2012
//
// Description:
// Diagram graphics item for ad-hoc ports.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/ActivePortItemEx.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/GraphicsItemLabel.h>
#include <UI/Common/IEditProvider.h>
#include <UI/Common/NamelabelWidth.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWMoveCommandsEx.h>

#include <IPXACTModels/common/DirectionTypes.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Component/Port.h>

#include <QBrush>
#include <QFont>
#include <QVector2D>
#include <QGraphicsScene>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::ActivePortItemEx()
    //-----------------------------------------------------------------------------
    ActivePortItemEx::ActivePortItemEx(QSharedPointer<AL_IPXACTModels::Port> port, HWComponentItemEx* parent) :
        AdHocItemEx(port, parent->componentModel(), parent),
        oldPos_(),
        oldPortPositions_()
    {
        setPolygon(getPortShape());

        updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::~ActivePortItemEx()
    //-----------------------------------------------------------------------------
    ActivePortItemEx::~ActivePortItemEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::isHierarchical()
    //-----------------------------------------------------------------------------
    bool ActivePortItemEx::isHierarchical() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool ActivePortItemEx::isConnectionValid(ConnectionEndpointEx const* other) const
    {
        if (!AdHocItemEx::isConnectionValid(other))
        {
            return false;
        }

        QSharedPointer<AL_IPXACTModels::Port> thisPort = getPort();
        QSharedPointer<AL_IPXACTModels::Port> otherPort = other->getPort();

        if (other->isHierarchical())
        {
            return (thisPort->getDirection() == AL_IPXACTModels::DirectionTypes::INOUT ||
                otherPort->getDirection() == AL_IPXACTModels::DirectionTypes::INOUT ||
                thisPort->getDirection() == other->getPort()->getDirection());
        }
        else
        {
            return (thisPort->getDirection() == AL_IPXACTModels::DirectionTypes::INOUT ||
                otherPort->getDirection() == AL_IPXACTModels::DirectionTypes::INOUT ||
                (thisPort->getDirection() == AL_IPXACTModels::DirectionTypes::IN && otherPort->getDirection() == AL_IPXACTModels::DirectionTypes::OUT) ||
                (thisPort->getDirection() == AL_IPXACTModels::DirectionTypes::OUT && otherPort->getDirection() == AL_IPXACTModels::DirectionTypes::IN));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant ActivePortItemEx::itemChange(GraphicsItemChange change, QVariant const& value)
    {
        if (change == ItemPositionChange)
        {
            QPointF pos = value.toPointF();

            if (parentItem())
            {
                QRectF parentRect = encompassingComp()->rect();
                if (pos.x() < 0)
                {
                    pos.setX(parentRect.left());
                }
                else
                {
                    pos.setX(parentRect.right());
                }
            }

            return snapPointToGrid(pos);
        }
        else if (change == ItemPositionHasChanged && parentItem())
        {
            checkDirection();
            setLabelPosition();
            setTieOffLabelPosition();
        }
        else if (change == ItemRotationHasChanged)
        {
            getNameLabel()->setRotation(-rotation());
            if (getTieOffLabel() != 0)
            {
                getTieOffLabel()->setRotation(-rotation());
            }
        }
        else if (change == ItemScenePositionHasChanged)
        {
            // Update the connections.
            foreach(GraphicsConnectionEx * interconnection, getConnections())
            {
                interconnection->updatePosition();
            }
        }

        return QGraphicsItem::itemChange(change, value);
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::isDirectionFixed()
    //-----------------------------------------------------------------------------
    bool ActivePortItemEx::isDirectionFixed() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::moveItemByMouse()
    //-----------------------------------------------------------------------------
    void ActivePortItemEx::moveItemByMouse()
    {
        encompassingComp()->onMovePort(this);
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::saveOldPortPositions()
    //-----------------------------------------------------------------------------
    void ActivePortItemEx::saveOldPortPositions()
    {
        oldPos_ = pos();

        // Save old port positions for all ports in the parent component.
        foreach(QGraphicsItem * item, parentItem()->childItems())
        {
            if (dynamic_cast<ConnectionEndpointEx*>(item) != 0 && item != this)
            {
                ConnectionEndpointEx* port = static_cast<ConnectionEndpointEx*>(item);
                oldPortPositions_.insert(port, port->pos());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void ActivePortItemEx::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        HWConnectionEndPointEx::mouseReleaseEvent(event);

        DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
        if (diagram == 0)
        {
            // Update the default position in case the graphics are located in other scene than the designer.
            getPort()->setDefaultPos(pos());

            if (oldPos_ != pos())
            {
                emit moved(this);
            }

            return;
        }

        // TODO New Design widget Command
        QSharedPointer<QUndoCommand> cmd;

        // Check if the port position was really changed.
        if (oldPos_ != pos())
        {
            cmd = QSharedPointer<QUndoCommand>(new PortMoveCommandEx(this, oldPos_, diagram));
        }
        else
        {
            cmd = QSharedPointer<QUndoCommand>(new QUndoCommand());
        }

        // Determine if the other ports changed their position and create undo commands for them.
        QMap<ConnectionEndpointEx*, QPointF>::iterator cur = oldPortPositions_.begin();
        while (cur != oldPortPositions_.end())
        {
            if (cur.key()->pos() != cur.value())
            {
                new PortMoveCommandEx(static_cast<HWConnectionEndPointEx*>(cur.key()), cur.value(), diagram, cmd.data());
            }

            cur++;
        }

        oldPortPositions_.clear();

        // End the position update for all connections.
        foreach(QGraphicsItem * item, scene()->items())
        {
            GraphicsConnectionEx* conn = dynamic_cast<GraphicsConnectionEx*>(item);
            if (conn != 0)
            {
                conn->endUpdatePosition(cmd.data());
            }
        }

        // Add the undo command to the edit stack only if it has changes.
        if (cmd->childCount() > 0 || oldPos_ != pos())
        {
            diagram->getEditProvider()->addCommand(cmd);
            cmd->redo();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::setLabelPosition()
    //-----------------------------------------------------------------------------
    void ActivePortItemEx::setLabelPosition()
    {
        qreal nameWidth = getNameLabel()->boundingRect().width();
        qreal nameHeight = getNameLabel()->boundingRect().height();

        // Check if the port is directed to the left.
        if (pos().x() < 0)
        {
            getNameLabel()->setPos(nameHeight / 2, GridSize / 2);
        }
        // Otherwise the port is directed to the right.
        else
        {
            getNameLabel()->setPos(-nameHeight / 2, GridSize / 2 + nameWidth);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::checkDirection()
    //-----------------------------------------------------------------------------
    void ActivePortItemEx::checkDirection()
    {
        // Check if the port is directed to the left.
        if (pos().x() < 0)
        {
            setDirection(QVector2D(-1.0f, 0.0f));
        }
        // Otherwise the port is directed to the right.
        else
        {
            setDirection(QVector2D(1.0f, 0.0f));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::getNameLength()
    //-----------------------------------------------------------------------------
    qreal ActivePortItemEx::getNameLength()
    {
        QFont font = getNameLabel()->font();

        return NamelabelWidth::getTextLength(name(), font);
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::shortenNameLabel()
    //-----------------------------------------------------------------------------
    void ActivePortItemEx::shortenNameLabel(qreal width)
    {
        QFont font = getNameLabel()->font();
        QString nameLabelText = NamelabelWidth::setNameLabel(name(), font, width);

        setLabelPosition();
    }

    //-----------------------------------------------------------------------------
    // Function: ActivePortItemEx::tieOffLabelShouldBeDrawnLeft()
    //-----------------------------------------------------------------------------
    bool ActivePortItemEx::labelShouldBeDrawnLeft() const
    {
        return pos().x() < 0;
    }
}