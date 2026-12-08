#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceEndPoint.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 02.02.2018
//
// Description:
// Parent interface class for HW bus interfaces.
//-----------------------------------------------------------------------------

#include "BusInterfaceEndPoint.h"




#include <UI/Common/IEditProvider.h>
#include <UI/Common/DesignDiagram.h>
#include <UI/Common/diagramgrid.h>

#include <UI/Common/graphicsItems/GraphicsConnection.h>
#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>

#include <UI/HWDesign/InterfaceGraphics.h>
#include <UI/HWDesign/HWMoveCommands.h>
#include <UI/HWDesign/columnview/HWColumn.h>
#include <UI/HWDesign/WarningSymbol.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::BusInterfaceEndPoint()
    //-----------------------------------------------------------------------------
    BusInterfaceEndPoint::BusInterfaceEndPoint(QSharedPointer<AL_IPXACTModels::BusInterface> busIf, QSharedPointer<AL_IPXACTModels::Component> component,
        AL_KactusAPI::LibraryInterface* library, QGraphicsItem *parent, QVector2D const& dir):
    HWConnectionEndpoint(busIf->name(), component, parent, dir),
    busInterface_(busIf),
    oldPos_(),
    portMapWarning_(new WarningSymbol(this)),
    library_(library)
    {
        portMapWarning_->setVisible(false);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::~BusInterfaceEndPoint()
    //-----------------------------------------------------------------------------
    BusInterfaceEndPoint::~BusInterfaceEndPoint()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getBusInterface()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::BusInterface> BusInterfaceEndPoint::getBusInterface() const
    {
        return busInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::updateEndPointGraphics()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::updateEndPointGraphics()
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
    // Function: BusInterfaceEndPoint::getInterfaceShapeWithDirection()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getInterfaceShapeWithDirection(AL_IPXACTModels::DirectionTypes::Direction direction) const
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
    // Function: BusInterfaceEndPoint::getInterfaceShapeWithInitiative()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getInterfaceShapeWithInitiative(AL_IPXACTModels::TransactionalTypes::Initiative initiative) const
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
    // Function: BusInterfaceEndPoint::name()
    //-----------------------------------------------------------------------------
    QString BusInterfaceEndPoint::name() const
    {
        return busInterface_->name();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::setName()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::setName(QString const& name)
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
    // Function: BusInterfaceEndPoint::setBusInterface()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::setBusInterface(QSharedPointer<AL_IPXACTModels::BusInterface> newBus)
    {
        busInterface_ = newBus;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::description()
    //-----------------------------------------------------------------------------
    QString BusInterfaceEndPoint::description() const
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
    // Function: BusInterfaceEndPoint::setDescription()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::setDescription(QString const& description)
    {
        if (busInterface_)
        {
            busInterface_->setDescription(description);
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::isExclusive()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPoint::isExclusive() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::setDirection()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::setDirection(QVector2D const& dir)
    {
        portMapWarning_->moveSymbol(dir);

        HWConnectionEndpoint::setDirection(dir);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::isBus()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPoint::isBus() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getType()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint::EndpointType BusInterfaceEndPoint::getType() const
    {
        return ConnectionEndpoint::ENDPOINT_TYPE_BUS;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::setInterfaceMode()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::setInterfaceMode(General::InterfaceMode mode)
    {
        if (busInterface_)
        {
            busInterface_->setInterfaceMode(mode);
            updateInterface();
            emit contentChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getInterfaceMode()
    //-----------------------------------------------------------------------------
    General::InterfaceMode BusInterfaceEndPoint::getInterfaceMode() const
    {
        return busInterface_->getInterfaceMode();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getOldPosition()
    //-----------------------------------------------------------------------------
    QPointF BusInterfaceEndPoint::getOldPosition() const
    {
        return oldPos_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::setOldPosition()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::setOldPosition(QPointF const& newPosition)
    {
        oldPos_ = newPosition;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::saveOldPortPositions()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::saveOldPortPositions(QList<QGraphicsItem*> items)
    {
        foreach (QGraphicsItem* item, items)
        {
            ConnectionEndpoint* endPointItem = dynamic_cast<ConnectionEndpoint*>(item);
            if (endPointItem && item != this && endPointItem->isHierarchical() == isHierarchical())
            {
                ConnectionEndpoint* port = static_cast<ConnectionEndpoint*>(item);
                oldPortPositions_.insert(port, port->pos());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getOldPortPositions()
    //-----------------------------------------------------------------------------
    QMap<ConnectionEndpoint*, QPointF> BusInterfaceEndPoint::getOldPortPositions() const
    {
        return oldPortPositions_;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::clearOldPortPositions()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::clearOldPortPositions()
    {
        oldPortPositions_.clear();
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::beginUpdateConnectionPositions()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::beginUpdateConnectionPositions()
    {
        foreach (QGraphicsItem *item, scene()->items())
        {
            GraphicsConnection* conn = dynamic_cast<GraphicsConnection*>(item);

            if (conn != 0)
            {
                conn->beginUpdatePosition();
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void BusInterfaceEndPoint::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
    {
        if (sceneIsLocked())
        {
            return;
        }

        HWConnectionEndpoint::mouseReleaseEvent(event);
        setZValue(0.0);

        DesignDiagram* diagram = dynamic_cast<DesignDiagram*>(scene());
        if (diagram)
        {
            QSharedPointer<QUndoCommand> moveCommand = createMouseMoveCommand(diagram);
            if (moveCommand)
            {
                QMap<ConnectionEndpoint*, QPointF> oldPortPositions = getOldPortPositions();
                QMap<ConnectionEndpoint*, QPointF>::iterator cur = oldPortPositions.begin();
                while (cur != oldPortPositions.end())
                {
                    createMoveCommandForClashedItem(cur.key(), cur.value(), diagram, moveCommand);
                    ++cur;
                }

                clearOldPortPositions();

                // End the position update for all connections.
                foreach (QGraphicsItem *item, scene()->items())
                {
                    GraphicsConnection* conn = dynamic_cast<GraphicsConnection*>(item);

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
    // Function: BusInterfaceEndPoint::isConnectionValid()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPoint::isConnectionValid(ConnectionEndpoint const* other) const
    {
        if (!HWConnectionEndpoint::isConnectionValid(other) || !other->isBus() || other->getBusInterface() == 0)
        {
            return false;
        }

        return canConnectToInterface(other);
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::onConnect()
    //-----------------------------------------------------------------------------
    bool BusInterfaceEndPoint::onConnect(ConnectionEndpoint const* other)
    {
        updateInterface();

        return other != 0;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getDirectionOutShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getDirectionOutShape() const
    {
        int squareSize = AL_UI::GridSize;
        QPolygonF shape;
        shape << QPointF(-squareSize/2, squareSize/2)
            << QPointF(-squareSize/2, 0)
            << QPointF(0, -squareSize/2)
            << QPointF(squareSize/2, 0)
            << QPointF(squareSize/2, squareSize/2);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getDirectionInShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getDirectionInShape() const
    {
        QPolygonF shape;

        int squareSize = AL_UI::GridSize;

        shape << QPointF(-squareSize/2, 0)
            << QPointF(-squareSize/2, -squareSize/2)
            << QPointF(squareSize/2, -squareSize/2)
            << QPointF(squareSize/2, 0)
            << QPointF(0, squareSize/2);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getDirectionInOutShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getDirectionInOutShape() const
    {
        int squareSize = AL_UI::GridSize;

        QPolygonF shape;
        shape << QPointF(-squareSize/2, squareSize/2)
            << QPointF(-squareSize/2, 0)
            << QPointF(0, -squareSize/2)
            << QPointF(squareSize/2, 0)
            << QPointF(squareSize/2, squareSize/2)
            << QPointF(0, squareSize);

        return shape;
    }

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceEndPoint::getInitiativeProvidesShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getInitiativeProvidesShape() const
    {
        int squareSize = AL_UI::GridSize;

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
    // Function: BusInterfaceEndPoint::getInitiativeRequiresShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getInitiativeRequiresShape() const
    {
        int squareSize = AL_UI::GridSize;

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
    // Function: BusInterfaceEndPoint::getInitiativeRequiresProvidesShape()
    //-----------------------------------------------------------------------------
    QPolygonF BusInterfaceEndPoint::getInitiativeRequiresProvidesShape() const
    {
        int squareSize = AL_UI::GridSize;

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
    // Function: BusInterfaceEndPoint::getLibraryAccess()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* BusInterfaceEndPoint::getLibraryAccess() const
    {
        return library_;
    }

}; // end of 'namespace AL_UI'