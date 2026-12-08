#pragma once

//-----------------------------------------------------------------------------
// File: HWConnectionEndpoint.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 18.3.2011
//
// Description:
// Interface class for the diagram connection end points.
//-----------------------------------------------------------------------------

#include <UI/Common/graphicsItems/ConnectionEndpoint.h>

class BusInterface;


namespace AL_UI
{
    class GraphicsItemLabel;
    class OffPageConnectorItem;
    class HWConnection;
    class ComponentItem;
    class HWComponentItem;

    //-----------------------------------------------------------------------------
    //! HWConnectionEndpoint interface.
    //-----------------------------------------------------------------------------
    class HWConnectionEndpoint : public ConnectionEndpoint
    {
        Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] name                    Name of the end point.
         *      @param [in] containingComponent     Component containing the end point item.
         *      @param [in] parent                  The parent graphics item.
         *      @param [in] dir                     The initial direction for the endpoint.
         */
        HWConnectionEndpoint(QString const& name, QSharedPointer<AL_IPXACTModels::Component> containingComponent,
            QGraphicsItem* parent = 0, QVector2D const& dir = QVector2D(0.0f, -1.0f));

        /*!
         *  Destructor.
         */
        virtual ~HWConnectionEndpoint();

        virtual void updateInterface();

	    /*!
	     *  Gives the length of the text in the name label.
	     */
	    virtual qreal getNameLength();

        /*!
         *  Get the component containing this end point item.
         *
         *      @return The component containing this end point item.
         */
        virtual QSharedPointer<AL_IPXACTModels::Component> getOwnerComponent() const;

        /*!
         *  Set the position for the bus interface name label.
         */
        virtual void setLabelPosition() = 0;

        /*!
         *  Set a new name for the connection end point.
         *
         *      @param [in] name    The selected name.
         */
        virtual void setName(QString const& name);

        /*!
         *  Get the off page connector item.
         *
         *      @return the off page connector item.
         */
        virtual ConnectionEndpoint* getOffPageConnector();

        /*!
         *  Check if the scene is locked.
         *
         *      @return True, if the scene is locked, false otherwise.
         */
        bool sceneIsLocked() const;

        /*!
         *  Get the component item containing this end point item.
         *
         *      @return The component item containing this end point item.
         */
        virtual ComponentItem* encompassingComp() const;

    protected:

        /*!
         *  Get the label containing the name of this end point.
         *
         *      @return The name label.
         */
        GraphicsItemLabel* getNameLabel() const;

        // Changed: 22.10.2026 — Hierarchical endpoints also repaint the rotated name label area.
        /*!
         *  Handles the mouse move events.
         *
         *      @param [in] event   The mouse move event.
         */
        virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *event);

        /*!
         * Scene area covered by this endpoint and its visible children.
         * Added: 22.10.2026
         *
         * Hierarchical IO name labels are rotated proxy widgets outside the
         * port polygon. Callers capture this rectangle before a drag step so
         * the previous pixels can be erased.
         *
         * @return United scene rectangle of this item and its visible descendants.
         */
        QRectF DraggedSceneArea() const;

        /*!
         * Repaint the area occupied before and after a hierarchical drag step.
         * Added: 22.10.2026
         *
         * MinimalViewportUpdate only invalidates the polygon bounding rect.
         * This refreshes the label as well, with a 4-pixel margin for the pen.
         *
         * @param [in] oldSceneArea Area captured before the position change.
         */
        void RefreshDraggedSceneArea(QRectF const& oldSceneArea) const;

        /*!
         * Repaint the whole scene after a component port drag step.
         * Added: 04.11.2026
         *
         * MinimalViewportUpdate misses connection strokes and top-edge overlap
         * marks drawn outside the path bounding rect. A full scene update erases
         * those pixels. The view still paints only the visible area.
         */
        void UpdateSceneAfterDrag() const;

        /*!
         * Remember and repaint the rotated name label when a hierarchical endpoint moves.
         * Added: 03.11.2026
         *
         * Column reflow calls setY/setPos on neighboring boundary IO. MinimalViewportUpdate
         * invalidates only the port polygon, so the label drawn outside that polygon stays
         * on screen. ItemPositionChange stores the current scene area. ItemScenePositionHasChanged
         * repaints the stored area and the area after the move.
         *
         * @param [in] change Item change delivered to itemChange().
         */
        void TrackHierarchicalLabelArea(QGraphicsItem::GraphicsItemChange change);

    private:
        // Disable copying.
        HWConnectionEndpoint(HWConnectionEndpoint const& rhs);
        HWConnectionEndpoint& operator=(HWConnectionEndpoint const& rhs);

        /*!
         *  Update the graphics of the end point item.
         */
        virtual void updateEndPointGraphics() = 0;

        /*!
         *  Move the item by dragging with the mouse.
         */
        virtual void moveItemByMouse() = 0;

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Component containing this end point.
        QSharedPointer<AL_IPXACTModels::Component> containingComponent_;

        //! Component item containing this end point item.
        HWComponentItem* parentComponentItem_;

        //! The name label.
        GraphicsItemLabel* nameLabel_;

        //! The off page connector item.
        OffPageConnectorItem* offPageConnector_;

        //! Scene area captured before a position change so the rotated name label can be erased. Added: 03.11.2026
        QRectF _SceneAreaBeforeMove;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'
