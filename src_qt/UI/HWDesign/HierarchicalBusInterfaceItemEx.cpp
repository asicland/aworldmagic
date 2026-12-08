//-----------------------------------------------------------------------------
// File: HierarchicalBusInterfaceItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Description:
// Diagram interface graphics item.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>

#include <IPXACTModels/BusDefinition/BusDefinition.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/kactusExtensions/InterfaceGraphicsData.h>

#include <KactusAPI/LibraryInterface.h>
#include <KactusAPI/BusInterfaceUtilities.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/GraphicsItemLabel.h>
#include <UI/Common/IEditProvider.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/HWDesign/HWDesignDiagramEx.h>
#include <UI/HWDesign/HWMoveCommands.h>

#include <QGraphicsScene>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::HierarchicalBusInterfaceItemEx()
    //-----------------------------------------------------------------------------
    HierarchicalBusInterfaceItemEx::HierarchicalBusInterfaceItemEx(
        QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf,
        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup,
        AL_KactusAPI::LibraryInterface* library,
        QGraphicsItem* parent) :
        BusInterfaceEndPointEx(busIf, component, library, parent),
        dataGroup_(dataGroup)
    {
        setTemporary(busIf == 0);
        setTypeLocked(busIf != 0 && busIf->getInterfaceMode() != General::INTERFACE_MODE_COUNT);
        setPolygon(getDirectionOutShape());

        dataGroup_->setName(busIf->name());

        if (dataGroup_->hasPosition())
        {
            setPos(dataGroup_->getPosition());
        }

        if (dataGroup_->hasDirection())
        {
            setDirection(dataGroup_->getDirection());
        }
        else
        {
            dataGroup_->setDirection(getDirection());
        }

        getNameLabel()->setRotation(-rotation());
        updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::~HierarchicalBusInterfaceItemEx()
    //-----------------------------------------------------------------------------
    HierarchicalBusInterfaceItemEx::~HierarchicalBusInterfaceItemEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::updateName()
    //-----------------------------------------------------------------------------
    void HierarchicalBusInterfaceItemEx::updateName(QString const&, QString const& newName)
    {
        dataGroup_->setName(newName);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::createMoveCommandForClashedItem()
    //-----------------------------------------------------------------------------
    void HierarchicalBusInterfaceItemEx::createMoveCommandForClashedItem(
        ConnectionEndpointEx* endPoint,
        QPointF endPointPosition,
        DesignDiagramEx* diagram,
        QSharedPointer<QUndoCommand> parentCommand)
    {
        Q_UNUSED(endPoint);
        Q_UNUSED(endPointPosition);
        Q_UNUSED(diagram);
        Q_UNUSED(parentCommand);

        // Free Layout:
        // No column-based clash resolution command here.
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::canConnectToInterface()
    //-----------------------------------------------------------------------------
    bool HierarchicalBusInterfaceItemEx::canConnectToInterface(ConnectionEndpointEx const* otherEndPoint) const
    {
        QSharedPointer<AL_IPXACTModels::BusInterface> bus = getBusInterface();
        QSharedPointer<const AL_IPXACTModels::BusDefinition> busDefinition;
        QSharedPointer<AL_IPXACTModels::BusInterface> otherInterface = otherEndPoint->getBusInterface();

        if (bus)
        {
            busDefinition = getLibraryAccess()->getModelReadOnly(bus->getBusType()).dynamicCast<const AL_IPXACTModels::BusDefinition>();
        }

        return (otherInterface &&
            (getBusInterface()->getInterfaceMode() == General::INTERFACE_MODE_COUNT ||
                !otherInterface->getBusType().isValid() ||
                (busDefinition && AL_KactusAPI::BusInterfaceUtilities::hasMatchingBusDefinitions(
                    busDefinition, otherInterface->getBusType(), getLibraryAccess()))));
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::isHierarchical()
    //-----------------------------------------------------------------------------
    bool HierarchicalBusInterfaceItemEx::isHierarchical() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::setDirection()
    //-----------------------------------------------------------------------------
    void HierarchicalBusInterfaceItemEx::setDirection(QVector2D const& dir)
    {
        BusInterfaceEndPointEx::setDirection(dir);
        dataGroup_->setDirection(dir);
        setLabelPosition();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::setLabelPosition()
    //-----------------------------------------------------------------------------
    void HierarchicalBusInterfaceItemEx::setLabelPosition()
    {
        qreal nameWidth = getNameLabel()->boundingRect().width();
        qreal nameHeight = getNameLabel()->boundingRect().height();

        if (getDirection().x() < 0)
        {
            getNameLabel()->setPos(-nameHeight / 2 + 2, GridSize * 3.0 / 4.0 - nameWidth / 2.0);
        }
        else
        {
            getNameLabel()->setPos(nameHeight / 2 - 2, GridSize * 3.0 / 4.0 + nameWidth / 2.0);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::getDataExtension()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::VendorExtension> HierarchicalBusInterfaceItemEx::getDataExtension() const
    {
        return dataGroup_;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant HierarchicalBusInterfaceItemEx::itemChange(GraphicsItemChange change, QVariant const& value)
    {
        if (change == ItemPositionChange)
        {
            return snapPointToGrid(value.toPointF());
        }
        else if (change == ItemRotationHasChanged)
        {
            getNameLabel()->setRotation(-rotation());
            dataGroup_->setDirection(getDirection());
        }
        else if (change == ItemScenePositionHasChanged)
        {
            // Keep InterfaceGraphicsData in sync with scene movement.
            dataGroup_->setPosition(scenePos());

            foreach(GraphicsConnectionEx * interconnection, getConnections())
            {
                interconnection->updatePosition();
            }
        }

        return QGraphicsItem::itemChange(change, value);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::mousePressEvent()
    //-----------------------------------------------------------------------------
    void HierarchicalBusInterfaceItemEx::mousePressEvent(QGraphicsSceneMouseEvent* event)
    {
        HWConnectionEndPointEx::mousePressEvent(event);
        setZValue(1001.0);

        setOldPosition(scenePos());
        saveOldPortPositions(scene()->items());
        beginUpdateConnectionPositions();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::moveItemByMouse()
    //-----------------------------------------------------------------------------
    void HierarchicalBusInterfaceItemEx::moveItemByMouse()
    {
        // Free Layout / Top I/O container:
        // keep normal movement behavior. No HWColumn mapping.
        // The actual snapped position is handled in itemChange(ItemPositionChange).
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::createMouseMoveCommand()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> HierarchicalBusInterfaceItemEx::createMouseMoveCommand(DesignDiagramEx* diagram)
    {
        Q_UNUSED(diagram);

        QSharedPointer<QUndoCommand> cmd;

        // Free Layout:
        // keep a neutral undo container for now, matching the current no-op command style.
        if (getOldPosition() != scenePos())
        {
            cmd = QSharedPointer<QUndoCommand>(new QUndoCommand());
        }
        else
        {
            cmd = QSharedPointer<QUndoCommand>(new QUndoCommand());
        }

        return cmd;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalBusInterfaceItemEx::getCurrentPosition()
    //-----------------------------------------------------------------------------
    QPointF HierarchicalBusInterfaceItemEx::getCurrentPosition() const
    {
        return scenePos();
    }
}
