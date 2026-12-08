//-----------------------------------------------------------------------------
// File: HWComponentItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:
// Date:
//
// Description:
// HWComponentItemEx represents graphically an IP-XACT component instance.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HWComponentItemEx.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/common/VendorExtension.h>

#include <IPXACTModels/Design/ComponentInstance.h>

#include <IPXACTModels/kactusExtensions/Kactus2Placeholder.h>

#include <KactusAPI/KactusColors.h>
#include <KactusAPI/LibraryInterface.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/IEditProvider.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/Common/layouts/VCollisionLayout.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/AdHocItemEx.h>
#include <UI/HWDesign/HWMoveCommands.h>

#include <UI/HWDesign/AdhocEditor/AdHocVisibilityEditor.h>

#include <UI/HWDesign/undoCommands/ComponentItemMoveCommand.h>

#include <QGraphicsDropShadowEffect>
#include <QFont>
#include <QTextDocument>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::HWComponentItemEx()
    //-----------------------------------------------------------------------------
    HWComponentItemEx::HWComponentItemEx(
        AL_KactusAPI::LibraryInterface* designInterface,
        AL_KactusAPI::LibraryInterface* libInterface,
        QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
        QSharedPointer<AL_IPXACTModels::Component> component,
        QGraphicsItem* parent) :
        ComponentItemEx(QRectF(), designInterface, libInterface, instance, component, parent),
        hierIcon_(new QGraphicsPixmapItem(QPixmap(":resources/Res/hierarchy.png"), this)),
        portLayout_(new VCollisionLayout<ConnectionEndpointEx>(SPACING)),
        leftPorts_(),
        rightPorts_(),
        oldPos_()
    {
        setFlag(ItemIsMovable);
        setAdHocData(component, instance->getPortAdHocVisibilities());

        hierIcon_->setToolTip(tr("Hierarchical"));
        hierIcon_->setPos(COMPONENTWIDTH / 2 - hierIcon_->pixmap().width() - SPACING, SPACING);

        int portSpacing = 3 * GridSize;
        int portCountOnLeft = component->getBusInterfaces()->size() / 2.0 + .5;
        setRect(-COMPONENTWIDTH / 2, 0, COMPONENTWIDTH, 6 * GridSize + portSpacing * qMax(portCountOnLeft - 1, 0));

        positionBusInterfaceTerminals();
        positionAdHocPortTerminals();

        updateSize();
        updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::~HWComponentItemEx()
    //-----------------------------------------------------------------------------
    HWComponentItemEx::~HWComponentItemEx()
    {
        foreach(QGraphicsItem * item, childItems())
        {
            if (item->type() == ActiveBusInterfaceItemEx::Type)
            {
                ActiveBusInterfaceItemEx* diagramPort = qgraphicsitem_cast<ActiveBusInterfaceItemEx*>(item);
                foreach(GraphicsConnectionEx * interconnection, diagramPort->getConnections())
                {
                    delete interconnection;
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::updateComponent()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::updateComponent()
    {
        ComponentItemEx::updateComponent();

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

        hierIcon_->setVisible(componentModel()->isHierarchical());
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::getHeight()
    //-----------------------------------------------------------------------------
    qreal HWComponentItemEx::getHeight()
    {
        qreal maxY = 4 * GridSize;

        if (!leftPorts_.empty())
        {
            maxY = leftPorts_.back()->y();
        }

        if (!rightPorts_.empty())
        {
            maxY = qMax(maxY, rightPorts_.back()->y());
        }

        return (maxY + BOTTOM_MARGIN);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::onAdHocVisibilityChanged()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::onAdHocVisibilityChanged(QString const& portName, bool visible)
    {
        if (visible)
        {
            QSharedPointer<AL_IPXACTModels::Port> adhocPort = componentModel()->getPort(portName);
            if (!adhocPort)
            {
                adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
            }

            ActivePortItemEx* port = getAdHocPort(portName);
            if (!port)
            {
                port = new ActivePortItemEx(adhocPort, this);
                addPortToSideWithLessPorts(port);
            }

            getComponentInstance()->updateAdHocPortPosition(portName, port->pos());
            updateSize();
        }
        else
        {
            HWConnectionEndPointEx* found = getAdHocPort(portName);
            Q_ASSERT(found != 0);

            removePort(found);
            delete found;
            found = 0;

            getComponentInstance()->hideAdHocPort(portName);
        }

        emit adHocVisibilitiesChanged();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::attach()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::attach(AdHocVisibilityEditor* editor)
    {
        connect(this, SIGNAL(adHocVisibilitiesChanged()), editor, SLOT(onContentChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::detach()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::detach(AdHocVisibilityEditor* editor)
    {
        disconnect(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::adHocIdentifier()
    //-----------------------------------------------------------------------------
    QString HWComponentItemEx::adHocIdentifier() const
    {
        return name();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::getDiagramAdHocPort()
    //-----------------------------------------------------------------------------
    HWConnectionEndPointEx* HWComponentItemEx::getDiagramAdHocPort(QString const& portName)
    {
        return getAdHocPort(portName);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::addPort()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItemEx* HWComponentItemEx::addPort(QPointF const& pos)
    {
        QString name = "bus";
        unsigned int count = 0;

        QStringList knownNames = componentModel()->getBusInterfaceNames();

        while (knownNames.contains(name))
        {
            count++;
            name = "bus_" + QString::number(count);
        }

        QSharedPointer<AL_IPXACTModels::BusInterface> busIf(new AL_IPXACTModels::BusInterface());
        busIf->setName(name);
        busIf->setInterfaceMode(General::INTERFACE_MODE_COUNT);
        componentModel()->getBusInterfaces()->append(busIf);

        ActiveBusInterfaceItemEx* draftPort = new ActiveBusInterfaceItemEx(busIf, getLibraryInterface(), this);
        draftPort->setTemporary(true);
        draftPort->setPos(mapFromScene(pos));

        addPortToSideByPosition(draftPort);
        onMovePort(draftPort);

        return draftPort;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::addPort()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::addPort(HWConnectionEndPointEx* port)
    {
        port->setParentItem(this);

        if (port->type() == ActiveBusInterfaceItemEx::Type)
        {
            componentModel()->getBusInterfaces()->append(port->getBusInterface());
        }

        addPortToSideByPosition(port);
        onMovePort(port);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::removePort()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::removePort(HWConnectionEndPointEx* port)
    {
        disconnect(port, SIGNAL(moved(ConnectionEndpointEx*)), this, SIGNAL(endpointMoved(ConnectionEndpointEx*)));

        leftPorts_.removeAll(port);
        rightPorts_.removeAll(port);
        updateSize();

        if (port->type() == ActiveBusInterfaceItemEx::Type)
        {
            componentModel()->getBusInterfaces()->removeOne(port->getBusInterface());
            getComponentInstance()->removeBusInterfacePosition(port->name());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::getBusPort()
    //-----------------------------------------------------------------------------
    ActiveBusInterfaceItemEx* HWComponentItemEx::getBusPort(QString const& name) const
    {
        foreach(QGraphicsItem * item, QGraphicsRectItem::childItems())
        {
            if (item->type() == ActiveBusInterfaceItemEx::Type)
            {
                ActiveBusInterfaceItemEx* busPort = qgraphicsitem_cast<ActiveBusInterfaceItemEx*>(item);
                if (busPort->name() == name)
                {
                    return busPort;
                }
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::getAdHocPort()
    //-----------------------------------------------------------------------------
    ActivePortItemEx* HWComponentItemEx::getAdHocPort(QString const& portName) const
    {
        QList<ConnectionEndpointEx*> allInterfaces;
        allInterfaces.append(leftPorts_);
        allInterfaces.append(rightPorts_);

        foreach(ConnectionEndpointEx * endpoint, allInterfaces)
        {
            if (dynamic_cast<ActivePortItemEx*>(endpoint) != 0 && endpoint->name() == portName)
            {
                return static_cast<ActivePortItemEx*>(endpoint);
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::onMovePort()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::onMovePort(ConnectionEndpointEx* port)
    {
        leftPorts_.removeAll(port);
        rightPorts_.removeAll(port);

        port->setPos(snapPointToGrid(port->x(), qMax(MIN_Y_PLACEMENT - port->boundingRect().top(), port->y())));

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
    // Function: HWComponentItemEx::getBusInterfacePositions()
    //-----------------------------------------------------------------------------
    QMap<QString, QPointF> HWComponentItemEx::getBusInterfacePositions() const
    {
        return getComponentInstance()->getBusInterfacePositions();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::getAdHocPortPositions()
    //-----------------------------------------------------------------------------
    QMap<QString, QPointF> HWComponentItemEx::getAdHocPortPositions() const
    {
        return getComponentInstance()->getAdHocPortPositions();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::setPackaged()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::setPackaged()
    {
        foreach(QSharedPointer<AL_IPXACTModels::VendorExtension> extension, *getComponentInstance()->getVendorExtensions())
        {
            if (extension->type() == "kactus2:draft")
            {
                getComponentInstance()->getVendorExtensions()->removeAll(extension);
            }
        }

        updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::setDraft()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::setDraft()
    {
        if (!isDraft())
        {
            getComponentInstance()->getVendorExtensions()->append(
                QSharedPointer<AL_IPXACTModels::Kactus2Placeholder>(new AL_IPXACTModels::Kactus2Placeholder("kactus2:draft")));
        }

        updateComponent();
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::isDraft()
    //-----------------------------------------------------------------------------
    bool HWComponentItemEx::isDraft()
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
    // Function: HWComponentItemEx::mousePressEvent()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::mousePressEvent(QGraphicsSceneMouseEvent* event)
    {
        ComponentItemEx::mousePressEvent(event);

        //    setZValue(1001.0);
        DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
        if (diagram != 0)
        {
            diagram->bringComponentToFront(this);
        }
        else
        {
            setZValue(1001.0);
        }

        oldPos_ = scenePos();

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
    // Function: HWComponentItemEx::mouseMoveEvent()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
    {
        // Discard movement if the diagram is protected.
        DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
        if (diagram == 0)
        {
            return;
        }

        // During drag, component must move freely like TopIO.
        // Final scene bounds / TopIO overlap / grid snap are resolved on release.
        ComponentItemEx::mouseMoveEvent(event);
    }
    // void HWComponentItemEx::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
    // {
    //     DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
    //     if (diagram == 0)
    //     {
    //         return;
    //     }

    //     ComponentItemEx::mouseMoveEvent(event);

    //     QPointF constrainedPos =
    //         diagram->constrainItemScenePosition(this, scenePos(), itemSize());

    //     if (constrainedPos != scenePos())
    //     {
    //         setPos(constrainedPos);
    //     }
    // }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        ComponentItemEx::mouseReleaseEvent(event);

        DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
        if (diagram != 0)
        {
            diagram->bringComponentToFront(this);
        }

        foreach(QGraphicsItem * item, scene()->items())
        {
            GraphicsConnectionEx* conn = dynamic_cast<GraphicsConnectionEx*>(item);
            if (conn != 0)
            {
                conn->endUpdatePosition(0);
            }
        }
    }

    // void HWComponentItemEx::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    // {
    //     ComponentItemEx::mouseReleaseEvent(event);

    //     DesignDiagramEx* diagram = dynamic_cast<DesignDiagramEx*>(scene());
    //     if (diagram != 0)
    //     {
    //         QPointF constrainedPos =
    //             diagram->constrainItemScenePosition(this, scenePos(), itemSize());

    //         if (constrainedPos != scenePos())
    //         {
    //             setPos(constrainedPos);
    //         }

    //         diagram->bringComponentToFront(this);
    //     }

    //     foreach (QGraphicsItem *item, scene()->items())
    //     {
    //         GraphicsConnectionEx* conn = dynamic_cast<GraphicsConnectionEx*>(item);
    //         if (conn != 0)
    //         {
    //             conn->endUpdatePosition(0);
    //         }
    //     }
    // }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::addPortToSideByPosition()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::addPortToSideByPosition(HWConnectionEndPointEx* port)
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
    // Function: HWComponentItemEx::addPortToSideWithLessPorts()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::addPortToSideWithLessPorts(HWConnectionEndPointEx* port)
    {
        if (leftPorts_.size() < rightPorts_.size())
        {
            if (!leftPorts_.empty())
            {
                port->setPos(QPointF(0, leftPorts_.last()->pos().y() + GridSize * 3) + rect().topLeft());
            }
            else
            {
                port->setPos(QPointF(0, GridSize * 4) + rect().topLeft());
            }

            addPortToLeft(port);
        }
        else
        {
            if (!rightPorts_.empty())
            {
                port->setPos(QPointF(rect().width(), rightPorts_.last()->pos().y() + GridSize * 3) + rect().topLeft());
            }
            else
            {
                port->setPos(QPointF(rect().width(), GridSize * 4) + rect().topLeft());
            }

            addPortToRight(port);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::addPortToLeft()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::addPortToLeft(HWConnectionEndPointEx* port)
    {
        connect(port, SIGNAL(moved(ConnectionEndpointEx*)), this, SIGNAL(endpointMoved(ConnectionEndpointEx*)));

        leftPorts_.append(port);
        portLayout_->updateItemMove(leftPorts_, port, MIN_Y_PLACEMENT);
        portLayout_->setItemPos(leftPorts_, port, rect().left(), MIN_Y_PLACEMENT);
        checkPortLabelSize(port, rightPorts_);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::addPortToRight()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::addPortToRight(HWConnectionEndPointEx* port)
    {
        connect(port, SIGNAL(moved(ConnectionEndpointEx*)), this, SIGNAL(endpointMoved(ConnectionEndpointEx*)));

        rightPorts_.append(port);
        portLayout_->updateItemMove(rightPorts_, port, MIN_Y_PLACEMENT);
        portLayout_->setItemPos(rightPorts_, port, rect().right(), MIN_Y_PLACEMENT);
        checkPortLabelSize(port, leftPorts_);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::checkPortLabelSize()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::checkPortLabelSize(ConnectionEndpointEx* port, QList<ConnectionEndpointEx*> otherSide)
    {
        foreach(ConnectionEndpointEx * otherSidePort, otherSide)
        {
            if (port->y() == otherSidePort->y())
            {
                qreal portLabelWidth = port->getNameLength();
                qreal otherLabelWidth = otherSidePort->getNameLength();

                if (portLabelWidth + 2 * SPACING > (ComponentItemEx::COMPONENTWIDTH / 2) &&
                    otherLabelWidth + 2 * SPACING > (ComponentItemEx::COMPONENTWIDTH / 2))
                {
                    port->shortenNameLabel(ComponentItemEx::COMPONENTWIDTH / 2);
                    otherSidePort->shortenNameLabel(ComponentItemEx::COMPONENTWIDTH / 2);
                }
                else if (portLabelWidth > otherLabelWidth)
                {
                    port->shortenNameLabel(ComponentItemEx::COMPONENTWIDTH - otherLabelWidth - SPACING * 2);
                }
                else
                {
                    otherSidePort->shortenNameLabel(ComponentItemEx::COMPONENTWIDTH - portLabelWidth - SPACING * 2);
                }

                return;
            }
        }

        port->shortenNameLabel(ComponentItemEx::COMPONENTWIDTH);
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::positionBusInterfaceTerminals()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::positionBusInterfaceTerminals()
    {
        QMap<QString, QPointF> instancePositions = getComponentInstance()->getBusInterfacePositions();

        foreach(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface, *componentModel()->getBusInterfaces())
        {
            ActiveBusInterfaceItemEx* port = new ActiveBusInterfaceItemEx(busInterface, getLibraryInterface(), this);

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
            foreach(QString const& interfaceName, instancePositions.keys())
            {
                QSharedPointer<AL_IPXACTModels::BusInterface> busInterface(new AL_IPXACTModels::BusInterface());
                busInterface->setName(interfaceName);
                componentModel()->getBusInterfaces()->append(busInterface);

                ActiveBusInterfaceItemEx* port = new ActiveBusInterfaceItemEx(busInterface, getLibraryInterface(), this);

                port->setPos(instancePositions.value(interfaceName));
                port->setTemporary(true);
                addPortToSideByPosition(port);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::positionAdHocPortTerminals()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::positionAdHocPortTerminals()
    {
        QMap<QString, QPointF> instancePositions = getComponentInstance()->getAdHocPortPositions();

        QMapIterator<QString, QPointF> positionIterator(instancePositions);
        while (positionIterator.hasNext())
        {
            positionIterator.next();

            QString portName = positionIterator.key();
            QPointF portPosition = positionIterator.value();

            QSharedPointer<AL_IPXACTModels::Port> adhocPort = componentModel()->getPort(portName);
            if (!adhocPort)
            {
                adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
            }

            ActivePortItemEx* portItem = new ActivePortItemEx(adhocPort, this);
            portItem->setPos(portPosition);

            addPortToSideByPosition(portItem);
        }

        foreach(QSharedPointer<AL_IPXACTModels::Port> adhocPort, *componentModel()->getPorts())
        {
            if (adhocPort->isAdHocVisible() && !instancePositions.contains(adhocPort->name()))
            {
                ActivePortItemEx* adhocItem(new ActivePortItemEx(adhocPort, this));
                addPortToSideWithLessPorts(adhocItem);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::createAdhocItem()
    //-----------------------------------------------------------------------------
    AdHocItemEx* HWComponentItemEx::createAdhocItem(QString const& portName)
    {
        QSharedPointer<AL_IPXACTModels::Port> adhocPort = componentModel()->getPort(portName);
        if (!adhocPort)
        {
            adhocPort = QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(portName));
        }

        ActivePortItemEx* portItem = getAdHocPort(portName);
        if (!portItem)
        {
            portItem = new ActivePortItemEx(adhocPort, this);
            addPortToSideWithLessPorts(portItem);

            updateSize();
        }

        return portItem;
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::showAdhocPort()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::showAdhocPort(AdHocItemEx* portItem)
    {
        ActivePortItemEx* adhocPortItem = dynamic_cast<ActivePortItemEx*>(portItem);
        if (adhocPortItem)
        {
            getComponentInstance()->updateAdHocPortPosition(adhocPortItem->name(), adhocPortItem->pos());

            updateSize();

            emit adHocVisibilitiesChanged();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWComponentItemEx::hideAdhocPort()
    //-----------------------------------------------------------------------------
    void HWComponentItemEx::hideAdhocPort(AdHocItemEx* portItem)
    {
        ActivePortItemEx* adhocPortItem = dynamic_cast<ActivePortItemEx*>(portItem);
        if (adhocPortItem)
        {
            removePort(adhocPortItem);

            getComponentInstance()->hideAdHocPort(adhocPortItem->name());

            emit adHocVisibilitiesChanged();
        }
    }
}