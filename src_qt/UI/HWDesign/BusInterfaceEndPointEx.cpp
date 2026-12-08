//-----------------------------------------------------------------------------
// File: BusInterfaceEndPointEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 02.02.2018
//
// Description:
// Parent interface class for HW bus interfaces.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/BusInterfaceEndPointEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/IEditProvider.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommandsEx.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/HWDesign/columnview/HWColumn.h>
#include <UI/HWDesign/HWMoveCommandsEx.h>
#include <UI/HWDesign/InterfaceGraphics.h>
#include <UI/HWDesign/WarningSymbol.h>

#include <QFont>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsScene>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::BusInterfaceEndPointEx()
    //-----------------------------------------------------------------------------
    BusInterfaceEndPointEx::BusInterfaceEndPointEx(QSharedPointer<AL_IPXACTModels::BusInterface> busIf, QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::LibraryInterface* library, QGraphicsItem* parent, QVector2D const& dir) :
        HWConnectionEndPointEx(busIf->name(), component, parent, dir),
        busInterface_(busIf),
        oldPos_(),
        portMapWarning_(new WarningSymbol(this)),
        library_(library)
    {
        portMapWarning_->setVisible(false);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::~BusInterfaceEndPointEx()
    //-----------------------------------------------------------------------------
    BusInterfaceEndPointEx::~BusInterfaceEndPointEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> BusInterfaceEndPointEx::getBusInterface() const
    {
        return busInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::updateEndPointGraphics()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::updateEndPointGraphics()
    {
        QPolygonF shape;

        AL_IPXACTModels::DirectionTypes::Direction direction =
            InterfaceGraphics::getInterfaceDirection(busInterface_, getOwnerComponent());
        AL_IPXACTModels::TransactionalTypes::Initiative initiative =
            InterfaceGraphics::getInterfaceInitiative(busInterface_, getOwnerComponent());

        if (direction == AL_IPXACTModels::DirectionTypes::DIRECTION_INVALID && initiative != AL_IPXACTModels::TransactionalTypes::INITIATIVE_INVALID)
        {
            shape = getInterfaceShapeWithInitiative(initiative);
        }
        else
        {
            shape = getInterfaceShapeWithDirection(direction);
        }

        if (busInterface_->getAllPortMaps()->isEmpty())
        {
            portMapWarning_->setVisible(true);
        }
        else
        {
            portMapWarning_->setVisible(false);
        }

        setPolygon(shape);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getInterfaceShapeWithDirection()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getInterfaceShapeWithDirection(AL_IPXACTModels::DirectionTypes::Direction direction) const
    {
        if (direction == AL_IPXACTModels::DirectionTypes::IN)
        {
            if (isHierarchical())
            {
                return getDirectionOutShape();
            }
            else
            {
                return getDirectionInShape();
            }
        }
        else if (direction == AL_IPXACTModels::DirectionTypes::OUT)
        {
            if (isHierarchical())
            {
                return getDirectionInShape();
            }
            else
            {
                return getDirectionOutShape();
            }
        }
        else
        {
            return getDirectionInOutShape();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getInterfaceShapeWithInitiative()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getInterfaceShapeWithInitiative(AL_IPXACTModels::TransactionalTypes::Initiative initiative) const
    {
        if (initiative == AL_IPXACTModels::TransactionalTypes::PROVIDES)
        {
            return getInitiativeProvidesShape();
        }
        else if (initiative == AL_IPXACTModels::TransactionalTypes::REQUIRES)
        {
            return getInitiativeRequiresShape();
        }
        else
        {
            return getInitiativeRequiresProvidesShape();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::name()
    //-----------------------------------------------------------------------------
    QString BusInterfaceEndPointEx::name() const
    {
        return busInterface_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::setName()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::setName(QString const& name)
    {
        beginUpdateConnectionNames();

        QString previousName = busInterface_->name();

        busInterface_->setName(name);

        updateName(previousName, name);

        updateInterface();
        emit contentChanged();

        endUpdateConnectionNames();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::setBusInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::setBusInterface(QSharedPointer<AL_IPXACTModels::BusInterface> newBus)
    {
        busInterface_ = newBus;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::description()
    //-----------------------------------------------------------------------------
    QString BusInterfaceEndPointEx::description() const
    {
        if (busInterface_)
        {
            return busInterface_->description();
        }
        else
        {
            return QString("");
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::setDescription()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::setDescription(QString const& description)
    {
        if (busInterface_)
        {
            busInterface_->setDescription(description);
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::isExclusive()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPointEx::isExclusive() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::setDirection()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::setDirection(QVector2D const& dir)
    {
        portMapWarning_->moveSymbol(dir);

        HWConnectionEndPointEx::setDirection(dir);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::isBus()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPointEx::isBus() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getType()
    //-----------------------------------------------------------------------------
    ConnectionEndpointEx::EndpointType BusInterfaceEndPointEx::getType() const
    {
        return ConnectionEndpointEx::ENDPOINT_TYPE_BUS;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::setInterfaceMode()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::setInterfaceMode(General::InterfaceMode mode)
    {
        if (busInterface_)
        {
            busInterface_->setInterfaceMode(mode);
            updateInterface();
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getInterfaceMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode BusInterfaceEndPointEx::getInterfaceMode() const
    {
        return busInterface_->getInterfaceMode();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getOldPosition()
    //-----------------------------------------------------------------------------
    QPointF BusInterfaceEndPointEx::getOldPosition() const
    {
        return oldPos_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::setOldPosition()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::setOldPosition(QPointF const& newPosition)
    {
        oldPos_ = newPosition;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::saveOldPortPositions()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::saveOldPortPositions(QList<QGraphicsItem*> items)
    {
        foreach(QGraphicsItem * item, items)
        {
            ConnectionEndpointEx* endPointItem = dynamic_cast<ConnectionEndpointEx*>(item);
            if (endPointItem && item != this && endPointItem->isHierarchical() == isHierarchical())
            {
                ConnectionEndpointEx* port = static_cast<ConnectionEndpointEx*>(item);
                oldPortPositions_.insert(port, port->pos());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getOldPortPositions()
    //-----------------------------------------------------------------------------
    QMap<ConnectionEndpointEx*, QPointF> BusInterfaceEndPointEx::getOldPortPositions() const
    {
        return oldPortPositions_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::clearOldPortPositions()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::clearOldPortPositions()
    {
        oldPortPositions_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::beginUpdateConnectionPositions()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::beginUpdateConnectionPositions()
    {
        foreach(QGraphicsItem * item, scene()->items())
        {
            GraphicsConnectionEx* conn = dynamic_cast<GraphicsConnectionEx*>(item);

            if (conn != 0)
            {
                conn->beginUpdatePosition();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPointEx::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        if (sceneIsLocked())
        {
            return;
        }

        HWConnectionEndPointEx::mouseReleaseEvent(event);
        setZValue(0.0);

        DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
        if (diagram)
        {
            QSharedPointer<QUndoCommand> moveCommand = createMouseMoveCommand(diagram);
            if (moveCommand)
            {
                QMap<ConnectionEndpointEx*, QPointF> oldPortPositions = getOldPortPositions();
                QMap<ConnectionEndpointEx*, QPointF>::iterator cur = oldPortPositions.begin();
                while (cur != oldPortPositions.end())
                {
                    createMoveCommandForClashedItem(cur.key(), cur.value(), diagram, moveCommand);
                    ++cur;
                }

                clearOldPortPositions();

                // End the position update for all connections.
                foreach(QGraphicsItem * item, scene()->items())
                {
                    GraphicsConnectionEx* conn = dynamic_cast<GraphicsConnectionEx*>(item);

                    if (conn != 0)
                    {
                        conn->endUpdatePosition(moveCommand.data());
                    }
                }

                // Add the undo command to the edit stack only if it has changes.
                if (moveCommand->childCount() > 0 || getOldPosition() != getCurrentPosition())
                {
                    diagram->getEditProvider()->addCommand(moveCommand);
                    moveCommand->redo();
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPointEx::isConnectionValid(ConnectionEndpointEx const* other) const
    {
        if (!HWConnectionEndPointEx::isConnectionValid(other) || !other->isBus() || other->getBusInterface() == 0)
        {
            return false;
        }

        return canConnectToInterface(other);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::onConnect()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPointEx::onConnect(ConnectionEndpointEx const* other)
    {
        updateInterface();

        return other != 0;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getDirectionOutShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getDirectionOutShape() const
    {
        int squareSize = GridSize;
        QPolygonF shape;
        shape << QPointF(-squareSize / 2, squareSize / 2)
            << QPointF(-squareSize / 2, 0)
            << QPointF(0, -squareSize / 2)
            << QPointF(squareSize / 2, 0)
            << QPointF(squareSize / 2, squareSize / 2);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getDirectionInShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getDirectionInShape() const
    {
        QPolygonF shape;

        int squareSize = GridSize;

        shape << QPointF(-squareSize / 2, 0)
            << QPointF(-squareSize / 2, -squareSize / 2)
            << QPointF(squareSize / 2, -squareSize / 2)
            << QPointF(squareSize / 2, 0)
            << QPointF(0, squareSize / 2);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getDirectionInOutShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getDirectionInOutShape() const
    {
        int squareSize = GridSize;

        QPolygonF shape;
        shape << QPointF(-squareSize / 2, squareSize / 2)
            << QPointF(-squareSize / 2, 0)
            << QPointF(0, -squareSize / 2)
            << QPointF(squareSize / 2, 0)
            << QPointF(squareSize / 2, squareSize / 2)
            << QPointF(0, squareSize);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getInitiativeProvidesShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getInitiativeProvidesShape() const
    {
        int squareSize = GridSize;

        QPolygonF shape;

        shape << QPointF(-squareSize / 2, squareSize * 3 / 4)
            << QPointF(-squareSize / 2, -squareSize / 4)
            << QPointF(-squareSize / 4, -squareSize / 4)
            << QPointF(-squareSize / 4, -squareSize / 2)
            << QPointF(squareSize / 4, -squareSize / 2)
            << QPointF(squareSize / 4, -squareSize / 4)
            << QPointF(squareSize / 2, -squareSize / 4)
            << QPointF(squareSize / 2, squareSize * 3 / 4);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getInitiativeRequiresShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getInitiativeRequiresShape() const
    {
        int squareSize = GridSize;

        QPolygonF shape;

        shape << QPointF(-squareSize / 2, squareSize * 3 / 4)
            << QPointF(-squareSize / 2, -squareSize / 2)
            << QPointF(-squareSize / 4, -squareSize / 2)
            << QPointF(-squareSize / 4, -squareSize / 4)
            << QPointF(squareSize / 4, -squareSize / 4)
            << QPointF(squareSize / 4, -squareSize / 2)
            << QPointF(squareSize / 2, -squareSize / 2)
            << QPointF(squareSize / 2, squareSize * 3 / 4);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getInitiativeRequiresProvidesShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPointEx::getInitiativeRequiresProvidesShape() const
    {
        int squareSize = GridSize;

        QPolygonF shape;

        shape << QPointF(-squareSize / 2, squareSize * 3 / 4)
            << QPointF(-squareSize / 2, -squareSize / 4)
            << QPointF(-squareSize / 4, -squareSize / 4)
            << QPointF(-squareSize / 4, -squareSize / 2)
            << QPointF(squareSize / 4, -squareSize / 2)
            << QPointF(squareSize / 4, -squareSize / 4)
            << QPointF(squareSize / 2, -squareSize / 4)
            << QPointF(squareSize / 2, squareSize * 3 / 4)
            << QPointF(squareSize / 4, squareSize * 3 / 4)
            << QPointF(squareSize / 4, squareSize / 2)
            << QPointF(-squareSize / 4, squareSize / 2)
            << QPointF(-squareSize / 4, squareSize * 3 / 4);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPointEx::getLibraryAccess()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* BusInterfaceEndPointEx::getLibraryAccess() const
    {
        return library_;
    }
}