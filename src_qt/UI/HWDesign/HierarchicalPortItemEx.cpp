//-----------------------------------------------------------------------------
// File: HierarchicalPortItemEx.cpp
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/HierarchicalPortItemEx.h>

#include <IPXACTModels/kactusExtensions/Kactus2Placeholder.h>

#include <UI/Common/DesignDiagramEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/GraphicsItemLabel.h>
#include <UI/Common/IEditProvider.h>

#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <QBrush>
#include <QVector2D>
#include <QGraphicsScene>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::HierarchicalPortItemEx()
    //-----------------------------------------------------------------------------
    HierarchicalPortItemEx::HierarchicalPortItemEx(QSharedPointer<AL_IPXACTModels::Component> component,
        QSharedPointer<AL_IPXACTModels::Port> port,
        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> dataGroup,
        QGraphicsItem* parent) :
        AdHocItemEx(port, component, parent, QVector2D(1.0f, 0.0f)),
        dataGroup_(dataGroup)
    {
        if (dataGroup_ && dataGroup_->getAttributeValue("portName").isEmpty())
        {
            dataGroup_->setAttribute("portName", getPort()->name());
        }

        //--------------------------------------------------------------------------
        // Free Layout + Top I/O policy:
        // Hierarchical top-level ports are placed by Top I/O layout engine.
        // They are no longer restored from standalone x/y attributes here.
        //--------------------------------------------------------------------------
        setFlag(ItemIsMovable, false);

        getNameLabel()->setRotation(-rotation());

        setPolygon(getPortShape());

        updateInterface();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::~HierarchicalPortItemEx()
    //-----------------------------------------------------------------------------
    HierarchicalPortItemEx::~HierarchicalPortItemEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::isHierarchical()
    //-----------------------------------------------------------------------------
    bool HierarchicalPortItemEx::isHierarchical() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::setDirection()
    //-----------------------------------------------------------------------------
    void HierarchicalPortItemEx::setDirection(QVector2D const& dir)
    {
        HWConnectionEndPointEx::setDirection(dir);
        setLabelPosition();
        setTieOffLabelPosition();
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::isDirectionFixed()
    //-----------------------------------------------------------------------------
    bool HierarchicalPortItemEx::isDirectionFixed() const
    {
        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::setLabelPosition()
    //-----------------------------------------------------------------------------
    void HierarchicalPortItemEx::setLabelPosition()
    {
        qreal nameWidth = getNameLabel()->boundingRect().width();
        qreal nameHeight = getNameLabel()->boundingRect().height();

        if (getDirection().x() < 0)
        {
            getNameLabel()->setPos(-nameHeight / 2 + 4, GridSize * 3.0 / 4.0 - nameWidth / 2.0);
        }
        else
        {
            getNameLabel()->setPos(nameHeight / 2 - 4, GridSize * 3.0 / 4.0 + nameWidth / 2.0);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant HierarchicalPortItemEx::itemChange(GraphicsItemChange change, QVariant const& value)
    {
        if (change == ItemPositionChange)
        {
            // Optional:
            // Keep grid snapping even though position is controlled by parent layout.
            return snapPointToGrid(value.toPointF());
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
            //--------------------------------------------------------------------------
            // Free Layout + Top I/O policy:
            // Do NOT persist standalone x/y here.
            // Position is owned by Top I/O auto layout.
            // Only update attached connections.
            //--------------------------------------------------------------------------
            foreach(GraphicsConnectionEx * interconnection, getConnections())
            {
                interconnection->updatePosition();
            }
        }

        return QGraphicsItem::itemChange(change, value);
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::mouseReleaseEvent()
    //-----------------------------------------------------------------------------
    void HierarchicalPortItemEx::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
    {
        AdHocItemEx::mouseReleaseEvent(event);

        // Free Layout + Top I/O policy:
        // Hierarchical top-level ports are positioned by Top I/O layout,
        // so there is no standalone port position persistence here.
        foreach(GraphicsConnectionEx * interconnection, getConnections())
        {
            interconnection->updatePosition();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::moveItemByMouse()
    //-----------------------------------------------------------------------------
    void HierarchicalPortItemEx::moveItemByMouse()
    {
        // Free Layout + Top I/O policy:
        // Top-level hierarchical ports are not manually moved by mouse.
        // Their position is owned by Top I/O layout engine.
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::saveOldPortPositions()
    //-----------------------------------------------------------------------------
    void HierarchicalPortItemEx::saveOldPortPositions()
    {
        // Free Layout + Top I/O policy:
        // No standalone hierarchical port drag persistence.
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::getDataGroup()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> HierarchicalPortItemEx::getDataGroup() const
    {
        return dataGroup_;
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItemEx::setDataGroup()
    //-----------------------------------------------------------------------------
    void HierarchicalPortItemEx::setDataGroup(QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> newDataGroup)
    {
        dataGroup_ = newDataGroup;

        if (dataGroup_ && dataGroup_->getAttributeValue("portName").isEmpty())
        {
            dataGroup_->setAttribute("portName", getPort()->name());
        }
    }

    //-----------------------------------------------------------------------------
    // Function: HierarchicalPortItem::labelShouldBeDrawnLeft()
    //-----------------------------------------------------------------------------
    bool HierarchicalPortItemEx::labelShouldBeDrawnLeft() const
    {
        return getDirection().x() < 0;
    }
}
