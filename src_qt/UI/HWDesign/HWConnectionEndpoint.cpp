#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HWConnectionEndpoint.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 18.3.2011
//
// Description:
// Interface class for the diagram connection end points.
//-----------------------------------------------------------------------------

#include "HWConnectionEndpoint.h"





#include <UI/Common/diagramgrid.h>
#include <UI/Common/DesignDiagram.h>
#include <UI/Common/GraphicsItemLabel.h>

#include <UI/HWDesign/HWComponentItem.h>
#include <UI/HWDesign/OffPageConnectorItem.h>





namespace AL_UI
{


    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpont::HWConnectionEndpoint()
    //-----------------------------------------------------------------------------
    HWConnectionEndpoint::HWConnectionEndpoint(QString const& name, QSharedPointer<AL_IPXACTModels::Component> containingComponent,
        QGraphicsItem* parent, QVector2D const& dir):
    ConnectionEndpoint(parent),
    containingComponent_(containingComponent),
    parentComponentItem_(0),
    nameLabel_(new GraphicsItemLabel(name, this)),
    offPageConnector_(),
    _SceneAreaBeforeMove()
    {
        setDirection(dir);

        QFont font = nameLabel_->font();
        font.setPointSize(8);
        nameLabel_->setFont(font);
        nameLabel_->setFlag(ItemStacksBehindParent);

        setFlag(ItemIsMovable);
        setFlag(ItemIsSelectable);
        setFlag(ItemSendsGeometryChanges);
        setFlag(ItemSendsScenePositionChanges);

        offPageConnector_ = new OffPageConnectorItem(this);
        offPageConnector_->setPos(0.0, -GridSize * 3);
        offPageConnector_->setFlag(ItemStacksBehindParent);
        offPageConnector_->setVisible(false);

        if (parent)
        {
            HWComponentItem* parentHW = dynamic_cast<HWComponentItem*>(parent);
            if (parentHW)
            {
                parentComponentItem_ = parentHW;
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpont::~HWConnectionEndpoint()
    //-----------------------------------------------------------------------------
    HWConnectionEndpoint::~HWConnectionEndpoint()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::HWConnectionEndpoint()
    //-----------------------------------------------------------------------------
    ComponentItem* HWConnectionEndpoint::encompassingComp() const
    {
        return parentComponentItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpoint::updateInterface()
    //-----------------------------------------------------------------------------
    void HWConnectionEndpoint::updateInterface()
    {
        ConnectionEndpoint::updateInterface();

        General::InterfaceMode mode = getInterfaceMode();

        if (mode == General::MASTER)
        {
            setBrush(QBrush(KactusColors::MASTER_INTERFACE));
        }
        else if (mode == General::SLAVE)
        {
            setBrush(QBrush(KactusColors::SLAVE_INTERFACE));
        }
        else if (mode == General::MIRROREDMASTER)
        {
            setBrush(QBrush(KactusColors::MIRROREDMASTER_INTERFACE));
        }
        else if (mode == General::MIRROREDSLAVE)
        {
            setBrush(QBrush(KactusColors::MIRROREDSLAVE_INTERFACE));
        }
        else if (mode == General::SYSTEM)
        {
            setBrush(QBrush(KactusColors::SYSTEM_INTERFACE));
        }
        else if (mode == General::MIRROREDSYSTEM)
        {
            setBrush(QBrush(KactusColors::MIRROREDSYSTEM_INTERFACE));
        }
        else if (mode == General::MONITOR)
        {
            setBrush(QBrush(KactusColors::MONITOR_INTERFACE));
        }
        else // if undefined
        {
            setBrush(QBrush(KactusColors::INVALID_INTERFACE));
        }

        updateEndPointGraphics();

        nameLabel_->updateLabelGeometry();

        setLabelPosition();

        offPageConnector_->updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpont::getNameLength()
    //-----------------------------------------------------------------------------
    qreal HWConnectionEndpoint::getNameLength()
    {
	    return name().length();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::getNameLabel()
    //-----------------------------------------------------------------------------
    GraphicsItemLabel* HWConnectionEndpoint::getNameLabel() const
    {
        return nameLabel_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::getOwnerComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> HWConnectionEndpoint::getOwnerComponent() const
    {
        return containingComponent_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::getOffPageConnector()
    //-----------------------------------------------------------------------------
    ConnectionEndpoint* HWConnectionEndpoint::getOffPageConnector()
    {
        return offPageConnector_;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::sceneIsLocked()
    //-----------------------------------------------------------------------------
    bool HWConnectionEndpoint::sceneIsLocked() const
    {
        DesignDiagram* diagram = dynamic_cast<DesignDiagram*>(scene());
        if (diagram != 0 && diagram->isProtected())
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: UnitedVisibleSceneRect()
    // Changed: 22.10.2026 — Take a const item so DraggedSceneArea() can pass this.
    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    // Function: UnitedVisibleSceneRect()
    // Date: 22.10.2026
    // United scene rectangle of an item and its visible descendants.
    // Hierarchical IO name labels are rotated children outside the port polygon.
    //-----------------------------------------------------------------------------
    static QRectF UnitedVisibleSceneRect(QGraphicsItem const* item)
    {
        QRectF area = item->sceneBoundingRect();

        const QList<QGraphicsItem*> children = item->childItems();
        for (QGraphicsItem* child : children)
        {
            if (!child->isVisible())
            {
                continue;
            }

            area |= UnitedVisibleSceneRect(child);
        }

        return area;
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpoint::DraggedSceneArea()
    // Date: 22.10.2026
    // Scene area of this endpoint and its visible children (see header).
    //-----------------------------------------------------------------------------
    QRectF HWConnectionEndpoint::DraggedSceneArea() const
    {
        return UnitedVisibleSceneRect(this);
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpoint::RefreshDraggedSceneArea()
    // Date: 22.10.2026
    // Repaints the pre-move and post-move areas, plus a 4-pixel pen margin.
    //-----------------------------------------------------------------------------
    void HWConnectionEndpoint::RefreshDraggedSceneArea(QRectF const& oldSceneArea) const
    {
        if (scene() == nullptr)
        {
            return;
        }

        const QRectF newSceneArea = DraggedSceneArea();
        scene()->update(oldSceneArea.united(newSceneArea).adjusted(-4.0, -4.0, 4.0, 4.0));
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpoint::UpdateSceneAfterDrag()
    // Date: 04.11.2026
    // Schedules a full scene redraw so connection strokes and overlap marks left
    // outside MinimalViewportUpdate regions are erased after a port drag step.
    //-----------------------------------------------------------------------------
    void HWConnectionEndpoint::UpdateSceneAfterDrag() const
    {
        if (scene() == nullptr)
        {
            return;
        }

        scene()->update();
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndpoint::TrackHierarchicalLabelArea()
    // Date: 03.11.2026
    // Stores the label scene area before a move and repaints it afterwards.
    // Column reflow moves neighboring hierarchical IO with setY/setPos. Those
    // moves do not invalidate the rotated name label, so the previous pixels remain.
    //-----------------------------------------------------------------------------
    void HWConnectionEndpoint::TrackHierarchicalLabelArea(QGraphicsItem::GraphicsItemChange change)
    {
        if (!isHierarchical())
        {
            return;
        }

        if (change == ItemPositionChange)
        {
            // Area before this position change, including the rotated name label. Added: 03.11.2026
            _SceneAreaBeforeMove = DraggedSceneArea();
            return;
        }

        if (change == ItemScenePositionHasChanged)
        {
            RefreshDraggedSceneArea(_SceneAreaBeforeMove);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::mouseMoveEvent()
    // Changed: 22.10.2026 — After a hierarchical IO drag step, repaint the old and
    // new scene areas including the rotated name label so no ghost remains.
    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::mouseMoveEvent()
    //-----------------------------------------------------------------------------
    void HWConnectionEndpoint::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
    {
        if (sceneIsLocked())
        {
            return;
        }

        // Painted area before this drag step, including the rotated name label. Added: 22.10.2026
        QRectF oldSceneArea;
        // Hierarchical IO labels are painted outside the polygon rect. Added: 22.10.2026
        const bool refreshDragArea = isHierarchical();
        if (refreshDragArea)
        {
            oldSceneArea = DraggedSceneArea();
        }

        ConnectionEndpoint::mouseMoveEvent(event);

        moveItemByMouse();

        if (refreshDragArea)
        {
            RefreshDraggedSceneArea(oldSceneArea);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HWConnectionEndPoint::setName()
    //-----------------------------------------------------------------------------
    void HWConnectionEndpoint::setName(QString const& /*name*/)
    {

    }

}; // end of 'namespace AL_UI'