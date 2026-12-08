//-----------------------------------------------------------------------------
// File: ActiveBusInterfaceItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: 
// Date: 
//
// Description:
// HWConnection represents graphically an IP-XACT bus interface in a component instance.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>

#include <UI/HWDesign/HWComponentItemEx.h>
#include <UI/HWDesign/HWMoveCommandsEx.h>
#include <UI/HWDesign/HWDesignDiagramEx.h>

#include <UI/Common/diagramgrid.h>
#include <UI/Common/GraphicsItemLabel.h>
#include <UI/Common/IEditProvider.h>
#include <UI/Common/NamelabelWidth.h>

#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <KactusAPI/BusInterfaceUtilities.h>

#include <KactusAPI/LibraryInterface.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Design/ComponentInstance.h>
#include <IPXACTModels/BusDefinition/BusDefinition.h>

#include <QFont>
#include <QVector2D>
#include <QGraphicsScene>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::ActiveBusInterfaceItemEx()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItemEx::ActiveBusInterfaceItemEx(QSharedPointer<AL_IPXACTModels::BusInterface> busIf, AL_KactusAPI::LibraryInterface* library,
        HWComponentItemEx* parent) :
        BusInterfaceEndPointEx(busIf, parent->componentModel(), library, parent)
    {
        Q_ASSERT_X(busIf, "ActiveBusInterfaceItemEx constructor", "Null BusInterface pointer given as parameter");

        updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::~ActiveBusInterfaceItemEx()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItemEx::~ActiveBusInterfaceItemEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::updateName()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::updateName(QString const& previousName, QString const& newName)
    {
        if (previousName.compare(newName) != 0)
        {
            encompassingComp()->getComponentInstance()->removeBusInterfacePosition(previousName);
            encompassingComp()->getComponentInstance()->updateBusInterfacePosition(newName, pos());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::createMoveCommandForClashedItem()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::createMoveCommandForClashedItem(ConnectionEndpointEx* endPoint, QPointF endPointPosition,
        DesignDiagramEx* diagram, QSharedPointer<QUndoCommand> parentCommand)
    {

        // TODO New Design widget Command
        if (endPoint)
        {
            HWConnectionEndPointEx* hwEndPoint = dynamic_cast<HWConnectionEndPointEx*>(endPoint);
            if (hwEndPoint && endPoint->pos() != endPointPosition)
            {
                new PortMoveCommandEx(hwEndPoint, endPointPosition, diagram, parentCommand.data());
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::canConnectToInterface()
    //-----------------------------------------------------------------------------
    bool ActiveBusInterfaceItemEx::canConnectToInterface(ConnectionEndpointEx const* otherEndPoint) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> otherInterface = otherEndPoint->getBusInterface();
        if (otherInterface)
        {
            if (otherEndPoint->isHierarchical())
            {
                return (otherInterface->getInterfaceMode() == getBusInterface()->getInterfaceMode() ||
                    otherInterface->getInterfaceMode() == General::INTERFACE_MODE_COUNT ||
                    !getBusInterface()->getBusType().isValid());
            }

            // If only one port has a bus definition defined at most, then the end points can be connected.
            else if (!(getBusInterface()->getBusType().isValid() && otherInterface->getBusType().isValid()))
            {
                return true;
            }

            // Otherwise make sure that the bus and abstraction definitions are of the same type.
            QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition = getLibraryAccess()->getModelReadOnly(
                getBusInterface()->getBusType()).dynamicCast<const AL_IPXACTModels::BusDefinition>();
            if (busDefinition)
            {
                if (AL_KactusAPI::BusInterfaceUtilities::hasMatchingBusDefinitions(
                    busDefinition, otherInterface->getBusType(), getLibraryAccess()))
                {
                    QList<General::InterfaceMode> compatibleModes = getOpposingModes(getBusInterface());
                    compatibleModes.append(General::SYSTEM);

                    General::InterfaceMode otherMode = otherInterface->getInterfaceMode();

                    return getBusInterface()->getInterfaceMode() !=
                        General::MONITOR && compatibleModes.contains(otherMode);
                }
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: isHierarchical()
    //-----------------------------------------------------------------------------
    bool ActiveBusInterfaceItemEx::isHierarchical() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::setTemporary()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::setTemporary(bool temp)
    {
        setTypeLocked(!temp);
        HWConnectionEndPointEx::setTemporary(temp);
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::isDirectionFixed()
    //-----------------------------------------------------------------------------
    bool ActiveBusInterfaceItemEx::isDirectionFixed() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::setLabelPosition()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::setLabelPosition()
    {
        qreal nameWidth = getNameLabel()->boundingRect().width();
        qreal nameHeight = getNameLabel()->boundingRect().height();

        // Check if the port is directed to the left.
        if (pos().x() < 0)
        {
            getNameLabel()->setPos(nameHeight / 2, GridSize);
        }
        else // The port is directed to the right.
        {
            getNameLabel()->setPos(-nameHeight / 2, GridSize + nameWidth);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::checkDirection()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::checkDirection()
    {
        // Check if the port is directed to the left
        if (pos().x() < 0)
        {
            setDirection(QVector2D(-1.0f, 0.0f));
        }
        else // The port is directed to the right.
        {
            setDirection(QVector2D(1.0f, 0.0f));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::getNameLength()
    //-----------------------------------------------------------------------------
    qreal ActiveBusInterfaceItemEx::getNameLength()
    {
        QFont font = getNameLabel()->font();
        return NamelabelWidth::getTextLength(name(), font);
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::shortenNameLabel()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::shortenNameLabel(qreal width)
    {
        QString nameLabelText = NamelabelWidth::setNameLabel(name(), getNameLabel()->font(), width);
        getNameLabel()->setText(nameLabelText);

        setLabelPosition();
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant ActiveBusInterfaceItemEx::itemChange(GraphicsItemChange change, QVariant const& value)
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
        }
        else if (change == ItemRotationHasChanged)
        {
            getNameLabel()->setRotation(-rotation());
        }
        else if (change == ItemScenePositionHasChanged)
        {
            foreach(GraphicsConnectionEx * interconnection, getConnections())
            {
                interconnection->updatePosition();
            }
        }

        return QGraphicsItem::itemChange(change, value);
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::mousePressEvent()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::mousePressEvent(QGraphicsSceneMouseEvent* event)
    {
        HWConnectionEndPointEx::mousePressEvent(event);

        if (sceneIsLocked())
        {
            return;
        }

        setOldPosition(pos());
        saveOldPortPositions(parentItem()->childItems());

        beginUpdateConnectionPositions();
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::moveItemByMouse()
    //-----------------------------------------------------------------------------
    void ActiveBusInterfaceItemEx::moveItemByMouse()
    {
        encompassingComp()->onMovePort(this);
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::createMouseMoveCommand()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> ActiveBusInterfaceItemEx::createMouseMoveCommand(DesignDiagramEx* diagram)
    {
        QSharedPointer<QUndoCommand> moveUndoCommand;

        // TODO New Design widget Command
        // Check if the port position was really changed.
        if (getOldPosition() != pos())
        {
            moveUndoCommand = QSharedPointer<QUndoCommand>(new PortMoveCommandEx(this, getOldPosition(), diagram));
        }
        else
        {
            moveUndoCommand = QSharedPointer<QUndoCommand>(new QUndoCommand());
        }

        return moveUndoCommand;
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::getOpposingModes()
    //-----------------------------------------------------------------------------
    QList<General::InterfaceMode> ActiveBusInterfaceItemEx::getOpposingModes(QSharedPointer<AL_IPXACTModels::BusInterface> busIf) const
    {
        QList<General::InterfaceMode> possibleModes;

        General::InterfaceMode sourceMode = busIf->getInterfaceMode();

        if (sourceMode == General::INTERFACE_MODE_COUNT)
        {
            return possibleModes;
        }

        possibleModes.append(General::getCompatibleInterfaceMode(sourceMode));

        if (sourceMode == General::MASTER)
        {
            QSharedPointer<AL_IPXACTModels::BusDefinition const> busDef =
                getLibraryAccess()->getModelReadOnly(busIf->getBusType()).dynamicCast<AL_IPXACTModels::BusDefinition const>();
            if (busDef != 0 && busDef->getDirectConnection())
            {
                possibleModes.append(General::SLAVE);
            }
        }
        else if (sourceMode == General::SLAVE)
        {
            QSharedPointer<AL_IPXACTModels::BusDefinition const> busDef =
                getLibraryAccess()->getModelReadOnly(busIf->getBusType()).dynamicCast<AL_IPXACTModels::BusDefinition const>();
            if (busDef != 0 && busDef->getDirectConnection())
            {
                possibleModes.append(General::MASTER);
            }
        }

        return possibleModes;
    }

    //-----------------------------------------------------------------------------
    // Function: ActiveBusInterfaceItemEx::getCurrentPosition()
    //-----------------------------------------------------------------------------
    QPointF ActiveBusInterfaceItemEx::getCurrentPosition() const
    {
        return pos();
    }
}