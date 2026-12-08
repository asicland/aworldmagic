#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HWComponentItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: 
// Date:
//
// Description:
// HWComponentItem represents graphically an IP-XACT component instance.
//-----------------------------------------------------------------------------

#include "HWComponentItem.h"
#include "HWMoveCommands.h"












#include <UI/Common/IEditProvider.h>
#include <UI/Common/layouts/VCollisionLayout.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsConnection.h>

#include <UI/Common/diagramgrid.h>
#include <UI/Common/DesignDiagram.h>

#include <UI/HWDesign/AdHocItem.h>
#include <UI/HWDesign/ActiveBusInterfaceItem.h>
#include <UI/HWDesign/ActivePortItem.h>
#include <UI/HWDesign/AdhocEditor/AdHocVisibilityEditor.h>
#include <UI/HWDesign/undoCommands/ComponentItemMoveCommand.h>

#include <UI/HWDesign/columnview/HWColumn.h>





namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::HWComponentItem()
    //-----------------------------------------------------------------------------
    HWComponentItem::HWComponentItem(
            AL_KactusAPI::LibraryInterface *designInterface,
            AL_KactusAPI::LibraryInterface* libInterface,
            QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QGraphicsItem* parent) :
        ComponentItem(QRectF(), designInterface, libInterface, instance, component, parent),
        hierIcon_(new QGraphicsPixmapItem(QPixmap(":resources/Res/hierarchy.png"), this)),
        oldColumn_(0),
        portLayout_(new VCollisionLayout<ConnectionEndpoint>(SPACING)),
        leftPorts_(),
        rightPorts_(),
        oldPos_()
    {
        setFlag(ItemIsMovable);
        setAdHocData(component, instance->getPortAdHocVisibilities());

        hierIcon_->setToolTip(tr("Hierarchical"));
        hierIcon_->setPos(COMPONENTWIDTH/2 - hierIcon_->pixmap().width() - SPACING, SPACING);

        int portSpacing = 3*GridSize;
        int portCountOnLeft = component->getBusInterfaces()->size() / 2.0 + .5;
        setRect(-COMPONENTWIDTH/ 2, 0, COMPONENTWIDTH, 6 * AL_UI::GridSize + portSpacing * qMax(portCountOnLeft - 1, 0));

        positionBusInterfaceTerminals();

        positionAdHocPortTerminals();

        updateSize();
        updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::~HWComponentItem()
    //-----------------------------------------------------------------------------
    HWComponentItem::~HWComponentItem()
    {
        // Remove all interconnections.
        foreach (QGraphicsItem *item, childItems())
        {
            if (item->type() == ActiveBusInterfaceItem::Type)
            {
                ActiveBusInterfaceItem* diagramPort = qgraphicsitem_cast<ActiveBusInterfaceItem*>(item);
                foreach (GraphicsConnection *interconnection, diagramPort->getConnections())
                {
                    delete interconnection;
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::updateComponent()
    //-----------------------------------------------------------------------------
    void HWComponentItem::updateComponent()
    {
        ComponentItem::updateComponent();

        // Check whether the component is packaged (valid vlnv) or not.
        if (isDraft())
        {
            setBrush(QBrush(KactusColors::DRAFT_COMPONENT));
        }
        else if (getDesignInterface()->contains(componentModel()->getVlnv()))
        {
            if (componentModel()->isBus())
            {
                setBrush(QBrush(KactusColors::HW_BUS_COMPONENT));
            }
            else
            {
                setBrush(QBrush(KactusColors::HW_COMPONENT));
            }
        }
        else if (getLibraryInterface()->contains(componentModel()->getVlnv()))
        {
            if (componentModel()->isBus())
            {
                setBrush(QBrush(KactusColors::HW_BUS_COMPONENT));
            }
            else
            {
                setBrush(QBrush(KactusColors::HW_COMPONENT));
            }
        }
        else
        {
            setBrush(QBrush(KactusColors::MISSING_COMPONENT));
        }

        // Show a hierarchy icon if the component is a hierarchical one.
        hierIcon_->setVisible(componentModel()->isHierarchical());
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::getHeight()
    //-----------------------------------------------------------------------------
    qreal HWComponentItem::getHeight()
    {
        // Update the component's size based on the port that is positioned at the lowest level of them all.
        qreal maxY = 4 * AL_UI::GridSize;

        if (!leftPorts_.empty())
        {
            maxY = leftPorts_.back()->y();
        }

        if (!rightPorts_.empty())
        {
            maxY = qMax(maxY, rightPorts_.back()->y());
        }

        return (maxY + (qreal)BOTTOM_MARGIN);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::setPortAdHocVisible()
    //-----------------------------------------------------------------------------
    void HWComponentItem::onAdHocVisibilityChanged(QString const& portName, bool visible)
    {
        // Create/destroy the ad-hoc port graphics item.
        if (visible)
        {
            QSharedPointer<AL_IPXACTModels::Port> adhocPort = componentModel()->getPort(portName);
            if (!adhocPort)
            {
                adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
            }

            ActivePortItem* port = getAdHocPort(portName);
            if (!port)
            {
                port = new ActivePortItem(adhocPort, this);
                // Changed: 04.11.2026 — A newly shown ad-hoc pin goes to the side that
                // currently has fewer ports, using that side's next coordinate.
                // Changed: 03.11.2026 — New ad-hoc pins join Region 6 (even index left,
                // odd index right) instead of the side that currently has fewer ports.
                addPortToSideWithLessPorts(port);
            }
        
            getComponentInstance()->updateAdHocPortPosition(portName, port->pos());

            // Update the component's size after addition.
            updateSize();
        }
        else
        {
            // Search for the ad-hoc port from both sides.
            HWConnectionEndpoint* found = getAdHocPort(portName);
            Q_ASSERT(found != 0);

            // Remove the port and delete it.
            removePort(found);
            delete found;
            found = 0;

            getComponentInstance()->hideAdHocPort(portName);
        }

        emit adHocVisibilitiesChanged();
    }


    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::attach()
    //-----------------------------------------------------------------------------
    void HWComponentItem::attach(AdHocVisibilityEditor* editor)
    {
        connect(this, SIGNAL(adHocVisibilitiesChanged()), editor, SLOT(onContentChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::detach()
    //-----------------------------------------------------------------------------
    void HWComponentItem::detach(AdHocVisibilityEditor* editor)
    {
        disconnect(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::adHocIdentifier()
    //-----------------------------------------------------------------------------
    QString HWComponentItem::adHocIdentifier() const
    {
        return name();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::getDiagramAdHocPort()
    //-----------------------------------------------------------------------------
    HWConnectionEndpoint* HWComponentItem::getDiagramAdHocPort(QString const& portName)
    {
        return getAdHocPort(portName);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::addPort()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItem* HWComponentItem::addPort(QPointF const& pos)
    {
        // Determine a unique name for the bus interface.
        QString name = "bus";
        unsigned int count = 0;

        QStringList knownNames = componentModel()->getBusInterfaceNames();

        while (knownNames.contains(name))
        {
            count++;
            name = "bus_" + QString::number(count);
        }

        // Create an empty bus interface and add it to the component model.
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
        busIf->setName(name);
        busIf->setInterfaceMode(General::INTERFACE_MODE_COUNT);
        componentModel()->getBusInterfaces()->append(busIf);

        // Create the visualization for the bus interface.
        ActiveBusInterfaceItem* draftPort = new ActiveBusInterfaceItem(busIf, getLibraryInterface(), this);
        draftPort->setTemporary(true);
        draftPort->setPos(mapFromScene(pos));
    
        addPortToSideByPosition(draftPort);

        onMovePort(draftPort);

        return draftPort;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::addPort()
    //-----------------------------------------------------------------------------
    void HWComponentItem::addPort(HWConnectionEndpoint* port)
    {
        port->setParentItem(this);

        if (port->type() == ActiveBusInterfaceItem::Type)
        {
            // Add the bus interface to the component.
            componentModel()->getBusInterfaces()->append(port->getBusInterface());
        }

        addPortToSideByPosition(port);

        onMovePort(port);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::removePort()
    //-----------------------------------------------------------------------------
    void HWComponentItem::removePort(HWConnectionEndpoint* port)
    {
        disconnect(port, SIGNAL(moved(ConnectionEndpoint*)), this, SIGNAL(endpointMoved(ConnectionEndpoint*)));

        leftPorts_.removeAll(port);
        rightPorts_.removeAll(port);
        updateSize();

        if (port->type() == ActiveBusInterfaceItem::Type)
        {
            componentModel()->getBusInterfaces()->removeOne(port->getBusInterface());
            getComponentInstance()->removeBusInterfacePosition(port->name());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::getBusPort()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItem* HWComponentItem::getBusPort(QString const& name) const
    {
        foreach (QGraphicsItem* item, QGraphicsRectItem::childItems())
        {
            if (item->type() == ActiveBusInterfaceItem::Type)
            {
                ActiveBusInterfaceItem* busPort = qgraphicsitem_cast<ActiveBusInterfaceItem*>(item);
                if (busPort->name() == name)
                {
                    return busPort;
                }
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::getAdHocPort()
    //-----------------------------------------------------------------------------
    ActivePortItem* HWComponentItem::getAdHocPort(QString const& portName) const
    {
        QList<ConnectionEndpoint*> allInterfaces;
        allInterfaces.append(leftPorts_);
        allInterfaces.append(rightPorts_);

        foreach (ConnectionEndpoint* endpoint, allInterfaces)
        {
            if (dynamic_cast<ActivePortItem*>(endpoint) != 0 && endpoint->name() == portName)
            {
                return static_cast<ActivePortItem*>(endpoint);
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::onMovePort()
    //-----------------------------------------------------------------------------
    void HWComponentItem::onMovePort(ConnectionEndpoint* port)
    {
        // Remove the port from the stacks (this simplifies code).
        leftPorts_.removeAll(port);
        rightPorts_.removeAll(port);

        // Restrict the position so that the port cannot be placed too high.
        port->setPos(snapPointToGrid(port->x(), qMax((qreal)MIN_Y_PLACEMENT - port->boundingRect().top(), port->y())));

        // Check on which side the port is to determine the stack to which it should be placed.
        if (port->x() < 0)
        {
            portLayout_->updateItemMove(leftPorts_, port, MIN_Y_PLACEMENT);
            checkPortLabelSize(port, rightPorts_);
        }
        else
        {
            portLayout_->updateItemMove(rightPorts_, port, MIN_Y_PLACEMENT);
            checkPortLabelSize(port, leftPorts_);
        }

        if (port->isBus())
        {
            getComponentInstance()->updateBusInterfacePosition(port->name(), port->pos());
        }
        else
        {
            getComponentInstance()->updateAdHocPortPosition(port->name(), port->pos());
        }

        updateSize();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::getBusInterfacePositions()
    //-----------------------------------------------------------------------------
    QMap<QString, QPointF> HWComponentItem::getBusInterfacePositions() const
    {
        return getComponentInstance()->getBusInterfacePositions();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::getAdHocPortPositions()
    //-----------------------------------------------------------------------------
    QMap<QString, QPointF> HWComponentItem::getAdHocPortPositions() const
    {
        return getComponentInstance()->getAdHocPortPositions();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::setPackaged()
    //-----------------------------------------------------------------------------
    void HWComponentItem::setPackaged()
    {
        foreach (QSharedPointer<AL_IPXACTModels::VendorExtension> extension, *getComponentInstance()->getVendorExtensions())
        {
            if (extension->type() == "kactus2:draft")
            {
                getComponentInstance()->getVendorExtensions()->removeAll(extension);
            }
        }

        updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::setDraft()
    //-----------------------------------------------------------------------------
    void HWComponentItem::setDraft()
    {
        if (!isDraft())
        {
            getComponentInstance()->getVendorExtensions()->append(
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(new AL_IPXACTModels::Kactus2Placeholder("kactus2:draft")));
        }

        updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::isDraft()
    //-----------------------------------------------------------------------------
    bool HWComponentItem::isDraft()
    {
        foreach(QSharedPointer<AL_IPXACTModels::VendorExtension> extension, *getComponentInstance()->getVendorExtensions())
        {
            if (extension->type() == "kactus2:draft")
            {
                return true;
            }
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: mousePressEvent()
    //-----------------------------------------------------------------------------
    void HWComponentItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
    {
        ComponentItem::mousePressEvent(event);
        setZValue(1001.0);

        oldPos_ = scenePos();
        oldColumn_ = dynamic_cast<HWColumn*>(parentItem());

        // Begin the position update for all connections.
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
    // Function: HWComponentItem::mouseMoveEvent()
    // Changed: 26.10.2026 — Redraw the whole scene after the move so port polygons
    // and connection strokes outside the component bounding rect do not remain.
    //-----------------------------------------------------------------------------
    void HWComponentItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
    {
        // Discard movement if the diagram is protected.
        DesignDiagram* diagram = dynamic_cast<DesignDiagram*>(scene());
        if (diagram == 0 || diagram->isProtected())
        {
            return;
        }
    
        ComponentItem::mouseMoveEvent(event);

        if (oldColumn_ != 0)
        {
            setPos(parentItem()->mapFromScene(oldColumn_->mapToScene(pos())));

            HWColumn* column = dynamic_cast<HWColumn*>(parentItem());
            Q_ASSERT(column != 0);
            column->onMoveItem(this);
        }

        // Changed: 26.10.2026 — MinimalViewportUpdate misses previous port polygons
        // and connection strokes. Repaint the scene after this drag step.
        UpdateSceneAfterDrag();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::mouseReleaseEvent()
    // Changed: 26.10.2026 — Redraw the whole scene after column snap and connection
    // route finalization so the drag trail is cleared even when the item returns
    // to its previous position.
    //-----------------------------------------------------------------------------
    void HWComponentItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        ComponentItem::mouseReleaseEvent(event);
        setZValue(0.0);

        DesignDiagram* diagram = dynamic_cast<DesignDiagram*>(scene());
        if (diagram && oldColumn_ != 0 && scenePos() != oldPos_)
        {
            HWColumn* column = dynamic_cast<HWColumn*>(parentItem());
            Q_ASSERT(column != 0);
            column->onReleaseItem(this);

            QSharedPointer<QUndoCommand> cmd(new ComponentItemMoveCommand(this, oldPos_, oldColumn_, diagram));

            // End the position update for all connections.
            foreach (QGraphicsItem *item, scene()->items())
            {
                GraphicsConnection* conn = dynamic_cast<GraphicsConnection*>(item);

                if (conn != 0)
                {
                    conn->endUpdatePosition(cmd.data());
                }
            }

            diagram->getEditProvider()->addCommand(cmd);
            cmd->redo();

            oldColumn_ = 0;
        }

        // Changed: 26.10.2026 — Clear port and wire pixels left by MinimalViewportUpdate
        // after the release snap, including a drag that ends at the original position.
        UpdateSceneAfterDrag();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::UpdateSceneAfterDrag()
    // Date: 26.10.2026
    // Schedules a full scene redraw so port polygons and connection strokes left
    // outside MinimalViewportUpdate regions are erased after a drag step.
    //-----------------------------------------------------------------------------
    void HWComponentItem::UpdateSceneAfterDrag()
    {
        if (scene() == nullptr)
        {
            return;
        }

        scene()->update();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::addPortToSideByPosition()
    //-----------------------------------------------------------------------------
    void HWComponentItem::addPortToSideByPosition(HWConnectionEndpoint* port)
    {
        if (port->pos().x() >= 0)
        {
            addPortToRight(port);
        }
        else
        {
            addPortToLeft(port);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::addPortToSideWithLessPorts()
    //-----------------------------------------------------------------------------
    void HWComponentItem::addPortToSideWithLessPorts(HWConnectionEndpoint* port)
    {
        // Place the port at the bottom of the side that contains fewer ports.
        if (leftPorts_.size() < rightPorts_.size())
        {
            if (!leftPorts_.empty())
            {
                port->setPos(QPointF(0, leftPorts_.last()->pos().y() + AL_UI::GridSize * 3) + rect().topLeft());
            }
            else
            {
                port->setPos(QPointF(0, AL_UI::GridSize * 4) + rect().topLeft());
            }

            addPortToLeft(port);
        }
        else
        {
            if (!rightPorts_.empty())
            {
                port->setPos(QPointF(rect().width(), rightPorts_.last()->pos().y() + AL_UI::GridSize * 3) + rect().topLeft());
            }
            else
            {
                port->setPos(QPointF(rect().width(), AL_UI::GridSize * 4) + rect().topLeft());
            }

            addPortToRight(port);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: addPortToLeft()
    //-----------------------------------------------------------------------------
    void HWComponentItem::addPortToLeft(HWConnectionEndpoint* port)
    {
        connect(port, SIGNAL(moved(ConnectionEndpoint*)), this, SIGNAL(endpointMoved(ConnectionEndpoint*)));

        leftPorts_.append(port);
        portLayout_->updateItemMove(leftPorts_, port, MIN_Y_PLACEMENT);		
        portLayout_->setItemPos(leftPorts_, port, rect().left(), MIN_Y_PLACEMENT);
        checkPortLabelSize(port, rightPorts_);
    }

    //-----------------------------------------------------------------------------
    // Function: addPortToRight()
    //-----------------------------------------------------------------------------
    void HWComponentItem::addPortToRight(HWConnectionEndpoint* port)
    {
        connect(port, SIGNAL(moved(ConnectionEndpoint*)), this, SIGNAL(endpointMoved(ConnectionEndpoint*)));

        rightPorts_.append(port);
        portLayout_->updateItemMove(rightPorts_, port, MIN_Y_PLACEMENT);
        portLayout_->setItemPos(rightPorts_, port, rect().right(), MIN_Y_PLACEMENT);
        checkPortLabelSize(port, leftPorts_);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::checkPortLabelSize()
    //-----------------------------------------------------------------------------
    void HWComponentItem::checkPortLabelSize( ConnectionEndpoint* port, QList<ConnectionEndpoint*> otherSide )
    {
        foreach (ConnectionEndpoint* otherSidePort, otherSide)
	    { 
		    if (port->y() == otherSidePort->y())
		    {
			    qreal portLabelWidth = port->getNameLength();
			    qreal otherLabelWidth = otherSidePort->getNameLength();

			    // Check if both of the labels exceed the mid section of the component.
		        if (portLabelWidth + 2*SPACING > (ComponentItem::COMPONENTWIDTH/2) &&
				    otherLabelWidth + 2*SPACING > (ComponentItem::COMPONENTWIDTH)/2)
		        {
				    port->shortenNameLabel( ComponentItem::COMPONENTWIDTH / 2 );
				    otherSidePort->shortenNameLabel( ComponentItem::COMPONENTWIDTH / 2 );
		        }				
			    // Check if the other port is wider than the other.
		        else if (portLabelWidth > otherLabelWidth )
		        {
				    port->shortenNameLabel(ComponentItem::COMPONENTWIDTH - otherLabelWidth - SPACING * 2);
		        }

		        else
		        {
				    otherSidePort->shortenNameLabel(ComponentItem::COMPONENTWIDTH - portLabelWidth - SPACING * 2);
		        }				
			
			    return;
		    } 
	    }

	    // If the port gets here, there is no ports with the same y() value, and so the port name is restored.
	    port->shortenNameLabel(ComponentItem::COMPONENTWIDTH);
    }

    namespace
    {
        // First pin row and the gap between rows for Rearrange Buses. Added: 04.11.2026
        qreal const BusPinOrderFirstY = 4 * GridSize;
        qreal const BusPinOrderStep = 3 * GridSize;

        //-----
        // Function: AppendBusPinColumn()
        // Date: 04.11.2026
        // Writes one side of a region. Index 0 is regionTop. An empty list does nothing.
        //-----
        void AppendBusPinColumn(
            QMap<HWConnectionEndpoint*, QPointF>& positions,
            QList<HWConnectionEndpoint*> const& ports,
            bool onLeft,
            qreal regionTop,
            qreal leftX,
            qreal rightX)
        {
            if (ports.isEmpty())
            {
                return;
            }

            for (int index = 0; index < ports.size(); ++index)
            {
                HWConnectionEndpoint* port = ports.at(index);
                if (port == nullptr)
                {
                    continue;
                }

                // Left edge is negative, so onMovePort keeps this pin on the left. Added: 04.11.2026
                qreal const pinX = onLeft ? leftX : rightX;
                positions.insert(port, QPointF(pinX, regionTop + index * BusPinOrderStep));
            }
        }

        //-----
        // Function: AppendBusPinsAlternating()
        // Date: 04.11.2026
        // Even indexes go left on row index/2. Odd indexes go right on that same row.
        //-----
        void AppendBusPinsAlternating(
            QMap<HWConnectionEndpoint*, QPointF>& positions,
            QList<HWConnectionEndpoint*> const& ports,
            qreal regionTop,
            qreal leftX,
            qreal rightX)
        {
            if (ports.isEmpty())
            {
                return;
            }

            for (int index = 0; index < ports.size(); ++index)
            {
                HWConnectionEndpoint* port = ports.at(index);
                if (port == nullptr)
                {
                    continue;
                }

                // Row shared by one left pin and one right pin. Added: 04.11.2026
                int const row = index / 2;
                qreal const pinX = (index % 2 == 0) ? leftX : rightX;
                positions.insert(port, QPointF(pinX, regionTop + row * BusPinOrderStep));
            }
        }

        //-----
        // Function: NextBusPinRegionTop()
        // Date: 04.11.2026
        // Returns regionTop when both sides are empty. Otherwise one step below the longer side.
        //-----
        qreal NextBusPinRegionTop(qreal regionTop, qsizetype leftCount, qsizetype rightCount)
        {
            qsizetype const rowCount = qMax(leftCount, rightCount);
            if (rowCount <= 0)
            {
                return regionTop;
            }

            return regionTop + rowCount * BusPinOrderStep;
        }
    }

    //-----
    // Function: HWComponentItem::BusPinOrderPositions()
    // Date: 04.11.2026
    // Plans Region 0-6 positions for pins that are already drawn. Does not move them
    // and does not write the instance position maps.
    //-----
    QMap<HWConnectionEndpoint*, QPointF> HWComponentItem::BusPinOrderPositions() const
    {
        QMap<HWConnectionEndpoint*, QPointF> positions;
        if (componentModel().isNull())
        {
            return positions;
        }

        QList<HWConnectionEndpoint*> masters;
        QList<HWConnectionEndpoint*> slaves;
        QList<HWConnectionEndpoint*> systems;
        QList<HWConnectionEndpoint*> mirroredMasters;
        QList<HWConnectionEndpoint*> mirroredSlaves;
        QList<HWConnectionEndpoint*> mirroredSystems;
        QList<HWConnectionEndpoint*> monitors;
        QList<HWConnectionEndpoint*> undefinedInterfaces;

        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, *componentModel()->getBusInterfaces())
        {
            if (busInterface.isNull())
            {
                continue;
            }

            ActiveBusInterfaceItem* port = getBusPort(busInterface->name());
            if (port == nullptr)
            {
                continue;
            }

            switch (busInterface->getInterfaceMode())
            {
            case General::MASTER:
                masters.append(port);
                break;
            case General::SLAVE:
                slaves.append(port);
                break;
            case General::SYSTEM:
                systems.append(port);
                break;
            case General::MIRROREDMASTER:
                mirroredMasters.append(port);
                break;
            case General::MIRROREDSLAVE:
                mirroredSlaves.append(port);
                break;
            case General::MIRROREDSYSTEM:
                mirroredSystems.append(port);
                break;
            case General::MONITOR:
                monitors.append(port);
                break;
            default:
                undefinedInterfaces.append(port);
                break;
            }
        }

        QList<HWConnectionEndpoint*> adhocPorts;
        foreach (QSharedPointer<AL_IPXACTModels::Port> adhocPort, *componentModel()->getPorts())
        {
            if (adhocPort.isNull() || !adhocPort->isAdHocVisible())
            {
                continue;
            }

            ActivePortItem* port = getAdHocPort(adhocPort->name());
            if (port == nullptr)
            {
                continue;
            }

            adhocPorts.append(port);
        }

        // Left x is negative. Right x is the opposite edge. Added: 04.11.2026
        qreal const leftX = rect().left();
        qreal const rightX = rect().right();
        qreal regionTop = BusPinOrderFirstY;

        // Region 0. master left, slave right.
        AppendBusPinColumn(positions, masters, true, regionTop, leftX, rightX);
        AppendBusPinColumn(positions, slaves, false, regionTop, leftX, rightX);
        regionTop = NextBusPinRegionTop(regionTop, masters.size(), slaves.size());

        // Region 1. system, even index left, odd index right.
        AppendBusPinsAlternating(positions, systems, regionTop, leftX, rightX);
        regionTop = NextBusPinRegionTop(regionTop, (systems.size() + 1) / 2, systems.size() / 2);

        // Region 2. mirroredMaster left, mirroredSlave right.
        AppendBusPinColumn(positions, mirroredMasters, true, regionTop, leftX, rightX);
        AppendBusPinColumn(positions, mirroredSlaves, false, regionTop, leftX, rightX);
        regionTop = NextBusPinRegionTop(regionTop, mirroredMasters.size(), mirroredSlaves.size());

        // Region 3. mirroredSystem.
        AppendBusPinsAlternating(positions, mirroredSystems, regionTop, leftX, rightX);
        regionTop = NextBusPinRegionTop(regionTop, (mirroredSystems.size() + 1) / 2, mirroredSystems.size() / 2);

        // Region 4. monitor, independent of the mode being watched.
        AppendBusPinsAlternating(positions, monitors, regionTop, leftX, rightX);
        regionTop = NextBusPinRegionTop(regionTop, (monitors.size() + 1) / 2, monitors.size() / 2);

        // Region 5. undefined, including draft interfaces with no mode.
        AppendBusPinsAlternating(positions, undefinedInterfaces, regionTop, leftX, rightX);
        regionTop = NextBusPinRegionTop(regionTop, (undefinedInterfaces.size() + 1) / 2, undefinedInterfaces.size() / 2);

        // Region 6. visible ad-hoc ports, even index left, odd index right.
        AppendBusPinsAlternating(positions, adhocPorts, regionTop, leftX, rightX);

        return positions;
    }

    //-----
    // Function: HWComponentItem::positionBusInterfaceTerminals()
    // Changed: 04.11.2026 — Place each bus from the instance position map, then
    // BusInterface::getDefaultPos(). Pins with neither go to the side that has
    // fewer ports. Draft-only names use the stored point. Opening the design does
    // not write those positions back.
    //-----
    //-----
    // Function: HWComponentItem::positionBusInterfaceTerminals()
    // Changed: 03.11.2026 — Ignore stored bus coordinates and default positions.
    // Stack interfaces in Regions 0-5: master/slave, system, mirrored master/slave,
    // mirrored system, monitor, then undefined.
    //-----
    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::positionBusInterfaceTerminals()
    //-----------------------------------------------------------------------------
    void HWComponentItem::positionBusInterfaceTerminals()
    {
        // Stored bus coordinates on this component instance. Added: 04.11.2026
        QMap<QString, QPointF> instancePositions = getComponentInstance()->getBusInterfacePositions();

        // Names already owned by the component. Added: 03.11.2026
        QStringList knownNames;

        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, *componentModel()->getBusInterfaces())
        {
            knownNames.append(busInterface->name());

            ActiveBusInterfaceItem* port = new ActiveBusInterfaceItem(busInterface, getLibraryInterface(), this);

            // Changed: 04.11.2026 — Instance map, then the component default position.
            // A pin with neither coordinate joins the side that has fewer ports.
            if (instancePositions.contains(busInterface->name()))
            {
                port->setPos(instancePositions.value(busInterface->name()));
                addPortToSideByPosition(port);
            }
            else if (!busInterface->getDefaultPos().isNull())
            {
                port->setPos(busInterface->getDefaultPos());
                addPortToSideByPosition(port);
            }
            else
            {
                addPortToSideWithLessPorts(port);
            }
        }

        if (isDraft())
        {
            // Changed: 04.11.2026 — Draft-only names use the stored x/y. Names already
            // on the component are not drawn a second time.
            // Draft names that exist only in the position map. Their x/y are not read. Added: 03.11.2026
            foreach (QString const& interfaceName, instancePositions.keys())
            {
                if (knownNames.contains(interfaceName))
                {
                    continue;
                }

                QSharedPointer<AL_IPXACTModels::BusInterface> busInterface(new AL_IPXACTModels::BusInterface());
                busInterface->setName(interfaceName);
                componentModel()->getBusInterfaces()->append(busInterface);

                ActiveBusInterfaceItem* port = new ActiveBusInterfaceItem(busInterface, getLibraryInterface(), this);
                port->setPos(instancePositions.value(interfaceName));
                port->setTemporary(true);
                addPortToSideByPosition(port);
            }
        }
    }

    //-----
    // Function: HWComponentItem::positionAdHocPortTerminals()
    // Changed: 04.11.2026 — Place stored ad-hoc coordinates first. Visible ports
    // that have no stored point go to the side that has fewer ports.
    //-----
    //-----
    // Function: HWComponentItem::positionAdHocPortTerminals()
    // Changed: 03.11.2026 — Ignore stored ad-hoc coordinates. Draw only ports with
    // isAdHocVisible() and stack them in Region 6, even index left, odd index right.
    //-----
    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::positionAdHocPortTerminals()
    //-----------------------------------------------------------------------------
    void HWComponentItem::positionAdHocPortTerminals()
    {
        // Stored ad-hoc coordinates on this component instance. Added: 04.11.2026
        QMap<QString, QPointF> instancePositions = getComponentInstance()->getAdHocPortPositions();

        QMapIterator<QString, QPointF> positionIterator(instancePositions);
        while (positionIterator.hasNext())
        {
            positionIterator.next();

            // Port name and point from the instance position map. Added: 04.11.2026
            QString portName = positionIterator.key();
            QPointF portPosition = positionIterator.value();

            QSharedPointer<AL_IPXACTModels::Port> adhocPort = componentModel()->getPort(portName);
            if (!adhocPort)
            {
                adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
            }

            ActivePortItem* portItem = new ActivePortItem(adhocPort, this);
            portItem->setPos(portPosition);
            addPortToSideByPosition(portItem);
        }

        foreach (QSharedPointer<AL_IPXACTModels::Port> adhocPort, *componentModel()->getPorts())
        {
            if (adhocPort->isAdHocVisible() && !instancePositions.contains(adhocPort->name()))
            {
                ActivePortItem* adhocItem = new ActivePortItem(adhocPort, this);
                addPortToSideWithLessPorts(adhocItem);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::createAdhocItem()
    //-----------------------------------------------------------------------------
    AdHocItem* HWComponentItem::createAdhocItem(QString const& portName)
    {
        QSharedPointer<AL_IPXACTModels::Port> adhocPort = componentModel()->getPort(portName);
        if (!adhocPort)
        {
            adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
        }

        ActivePortItem* portItem = getAdHocPort(portName);
        if (!portItem)
        {
            portItem = new ActivePortItem(adhocPort, this);
            // Changed: 04.11.2026 — A new ad-hoc pin goes to the side that has fewer ports.
            // Changed: 03.11.2026 — New ad-hoc pins join the next Region 6 slot.
            addPortToSideWithLessPorts(portItem);

            updateSize();
        }

        return portItem;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::showAdhocPort()
    //-----------------------------------------------------------------------------
    void HWComponentItem::showAdhocPort(AdHocItem* portItem)
    {
        ActivePortItem* adhocPortItem = dynamic_cast<ActivePortItem*>(portItem);
        if (adhocPortItem)
        {
            getComponentInstance()->updateAdHocPortPosition(adhocPortItem->name(), adhocPortItem->pos());

            updateSize();

            emit adHocVisibilitiesChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItem::hideAdhocPort()
    //-----------------------------------------------------------------------------
    void HWComponentItem::hideAdhocPort(AdHocItem* portItem)
    {
        ActivePortItem* adhocPortItem = dynamic_cast<ActivePortItem*>(portItem);
        if (adhocPortItem)
        {
            removePort(adhocPortItem);

            getComponentInstance()->hideAdHocPort(adhocPortItem->name());

            emit adHocVisibilitiesChanged();
        }
    }


}; // end of 'namespace AL_UI'