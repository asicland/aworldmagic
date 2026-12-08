//-----------------------------------------------------------------------------
// File: HWComponentItem.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: 
// Date:
//
// Description:
// HWComponentItem represents graphically an IP-XACT component instance.
//-----------------------------------------------------------------------------

#pragma once

#include "AdHocEnabled.h"

#include <UI/Common/graphicsItems/ComponentItem.h>
#include <UI/Common/graphicsItems/GraphicsItemTypes.h>
#include <UI/Common/layouts/IVGraphicsLayout.h>





class VendorExtension;

namespace AL_UI
{
    class AdHocVisibilityEditor;
    class HWColumn;
    class ActivePortItem;
    class ActiveBusInterfaceItem;
    class AdHocItem;
    class HWConnectionEndpoint;

    //-----------------------------------------------------------------------------
    //! HWComponentItem represents graphically an IP-XACT component instance
    //-----------------------------------------------------------------------------
    class HWComponentItem : public ComponentItem, public AdHocEnabled
    {
        Q_OBJECT

    public:
        enum { Type = GFX_TYPE_DIAGRAM_COMPONENT };

        /*!
         *  The constructor.
         *
         *      @param [in] libInterface    The library in use.
         *      @param [in] libInterface    The library in use.
         *      @param [in] instance        The component instance represented by the item.
         *      @param [in] component       The component represented by the instance.
         *      @param [in] parent          The parent object.
         */
        HWComponentItem(
                AL_KactusAPI::LibraryInterface *designInterface,
                AL_KactusAPI::LibraryInterface* libInterface,
                QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
                QSharedPointer<AL_IPXACTModels::Component> component,
                QGraphicsItem* parent = 0);

	    //! The destructor
	    virtual ~HWComponentItem();

        int type() const { return Type; }

        /*!
         *  Updates the diagram component to reflect the current state of the component model.
         */
        virtual void updateComponent();

        /*!
	     *  Returns the height of the component.
	     */
	    virtual qreal getHeight();

        /*!
         *  Called when a port's ad-hoc visibility has been changed.
         *
         *      @param [in] portName  The name of the port.
         *      @param [in] visible   The new ad-hoc visibility.
         */
        virtual void onAdHocVisibilityChanged(QString const& portName, bool visible);

        /*!
         *  Attaches the data source to an ad-hoc editor.
         */
        virtual void attach(AdHocVisibilityEditor* editor);

        /*!
         *  Detaches the data source from the ad-hoc editor.
         */
        virtual void detach(AdHocVisibilityEditor* editor);

        virtual QString adHocIdentifier() const;

        /*!
         *  Returns the ad-hoc port with the given name or null if not found.
         */
        virtual HWConnectionEndpoint* getDiagramAdHocPort(QString const& portName);

        /*!
         *  Adds a new, empty bus interface to the component. This function creates automatically an empty
         *  bus interface to the component.
         *
         *      @param [in] pos The position hint for the port.
         *
         *      @return The newly created port.
         */
        ActiveBusInterfaceItem* addPort(QPointF const& pos);

        /*!
         *  Adds an already created bus interface to the component.
         *
         *      @param [in] port The interface to add. Must not be used in any other component.
         */
        void addPort(HWConnectionEndpoint* port);

        /*!
         *  Removes the given port from the component.
         *
         *      @param [in] port The port to remove.
         */
        void removePort(HWConnectionEndpoint* port);

        /*! Get the BusPortItem that corresponds to the given bus interface name
         *
         */
        ActiveBusInterfaceItem* getBusPort(QString const& name) const;

        /*
         *  Returns the ad-hoc port with the given name, or null if not found.
         */
        ActivePortItem* getAdHocPort(QString const& portName) const;

        /*!
         * Planned positions that stack existing bus and visible ad-hoc pins by interface mode.
         * Added: 04.11.2026
         *
         * Does not move pins and does not write instance coordinates. A bus or ad-hoc
         * name with no graphics item is skipped. The first row is GridSize * 4 and each
         * following row is GridSize * 3 lower. An empty mode group does not consume a row.
         * Left pins use rect().left() and right pins use rect().right().
         *
         * @return Map from an existing endpoint to its target position in component coordinates.
         */
        QMap<HWConnectionEndpoint*, QPointF> BusPinOrderPositions() const;

        /*! Called when a port is being moved.
         *
         *      @param [in] port The port that is being moved.
         */
        virtual void onMovePort(ConnectionEndpoint* port);

        /*!
         *  Returns the bus interface positions.
         */
        QMap<QString, QPointF> getBusInterfacePositions() const;

        /*!
         *  Returns the ad-hoc port positions.
         */
        QMap<QString, QPointF> getAdHocPortPositions() const;

        /*!
         *  Marks the component as a packaged component.
         */
        virtual void setPackaged();

        /*!
         *  Marks the component as a draft component.
         */
        virtual void setDraft();

        /*!
         *  Checks if the item is a draft component.
         *
         *      @return True, if the component is a draft component, otherwise false.
         */
        bool isDraft();

        /*!
         *  Create an ad hoc port item with the given name.
         *
         *      @param [in] portName    The name of the ad hoc port item.
         *
         *      @return The created ad hoc port item.
         */
        virtual AdHocItem* createAdhocItem(QString const& portName);

    signals:
        //! Emitted when the ad-hoc visibilities have been changed.
        void adHocVisibilitiesChanged();

        //! Emitted right before this diagram component is destroyed.
	    void destroyed(HWComponentItem* diaComp);

    protected:
        // Called when the user presses the mouse button.
        void mousePressEvent(QGraphicsSceneMouseEvent *event);

        //! Called when the user moves the column with the mouse.
        void mouseMoveEvent(QGraphicsSceneMouseEvent* event);

        //! Called when the user release the mouse.
        void mouseReleaseEvent(QGraphicsSceneMouseEvent* event);

    private:
	
	    //! No copying
	    HWComponentItem(const HWComponentItem& other);    

        //! No assignment
	    HWComponentItem& operator=(const HWComponentItem& other);

        /*!
         *  Adds an interface item to component side determined by the item position.
         *
         *      @param [in] port   The interface item to add.
         */
        void addPortToSideByPosition(HWConnectionEndpoint* port);
       
        /*!
         *  Adds an interface item to the component side with less ports.
         *
         *      @param [in] port   The interface item to add.
         */
        void addPortToSideWithLessPorts(HWConnectionEndpoint* port);

        /*!
         *  Adds a bus interface on the left side of the component item.
         *
         *      @param [in] port   The port to add.
         */
        void addPortToLeft(HWConnectionEndpoint* port);
    
        /*!
         *  Adds a bus interface on the right side of the component item.
         *
         *      @param [in] port   The port to add.
         */
        void addPortToRight(HWConnectionEndpoint* port);

	    /*!
	     *  Check and resize the port labels to better match with the component width.
	     *
	     *      @param [in] port       The port that is compared to the other stack.
	     *      @param [in] otherSide  The stack containing the ports of the other side.
	     */
        void checkPortLabelSize( ConnectionEndpoint* port, QList<ConnectionEndpoint*> otherSide );
   
        //! Positions the bus interface items for the component.        
        void positionBusInterfaceTerminals();

        //! Positions the adhoc port items for the component.
        void positionAdHocPortTerminals();

        /*!
         *  Show the selected ad hoc port item.
         *
         *      @param [in] portItem    The selected port item.
         */
        virtual void showAdhocPort(AdHocItem* portItem);

        /*!
         *  Hide the selected ad hoc port item.
         *
         *      @param [in] portItem    The selected port item.
         */
        virtual void hideAdhocPort(AdHocItem* portItem);

        /*!
         * Schedule a full scene redraw after a component drag step.
         * Added: 26.10.2026
         *
         * The design view uses MinimalViewportUpdate. Port polygons and connection
         * strokes are painted outside the component bounding rect, so a partial
         * update leaves those pixels behind. A full scene update repaints the
         * visible viewport and clears the trail.
         */
        void UpdateSceneAfterDrag();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        enum
        {
            SPACING = GridSize,
            MIN_Y_PLACEMENT = 3 * GridSize,
		    BOTTOM_MARGIN = 2 * GridSize,
        };

	    //! Hierarchy icon for the component.
        QGraphicsPixmapItem* hierIcon_;

        //! The old column from where the mouse drag event began.
        HWColumn* oldColumn_;

        //! The layout for ports.
        QSharedPointer< IVGraphicsLayout<ConnectionEndpoint> > portLayout_;

        //! The left and right port stacks.
        QList<ConnectionEndpoint*> leftPorts_;
        QList<ConnectionEndpoint*> rightPorts_;

        //! The old position.
        QPointF oldPos_;
    };

}; // end of 'namespace AL_UI'
