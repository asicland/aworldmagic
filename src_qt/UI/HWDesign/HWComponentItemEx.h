//-----------------------------------------------------------------------------
// File: HWComponentItemEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author:
// Date:
//
// Description:
// HWComponentItemEx represents graphically an IP-XACT component instance.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/graphicsItems/ComponentItemEx.h>
#include <UI/Common/graphicsItems/GraphicsItemTypes.h>

#include <UI/Common/layouts/IVGraphicsLayout.h>

#include <UI/HWDesign/AdHocEnabledEx.h>

#include <QSharedPointer>



class Component;
class ComponentInstance;
class LibraryInterface;
class VendorExtension;



namespace AL_UI
{
    class ActiveBusInterfaceItemEx;
    class ActivePortItemEx;
    class AdHocItemEx;
    class AdHocVisibilityEditor;
    class HWConnectionEndPointEx;

    //-----------------------------------------------------------------------------
    //! HWComponentItemEx represents graphically an IP-XACT component instance
    //-----------------------------------------------------------------------------
    class HWComponentItemEx : public ComponentItemEx, public AdHocEnabledEx
    {
        Q_OBJECT

    public:
        enum { Type = GFX_TYPE_DIAGRAM_COMPONENT };

        /*!
         *  The constructor.
         *
         *      @param [in] designInterface The design interface in use.
         *      @param [in] libInterface    The library interface in use.
         *      @param [in] instance        The component instance represented by the item.
         *      @param [in] component       The component represented by the instance.
         *      @param [in] parent          The parent object.
         */
        HWComponentItemEx(
            AL_KactusAPI::LibraryInterface* designInterface,
            AL_KactusAPI::LibraryInterface* libInterface,
            QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
            QSharedPointer<AL_IPXACTModels::Component> component,
            QGraphicsItem* parent = 0);

        //! The destructor.
        virtual ~HWComponentItemEx();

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
        virtual HWConnectionEndPointEx* getDiagramAdHocPort(QString const& portName);

        /*!
         *  Adds a new, empty bus interface to the component.
         *
         *      @param [in] pos The position hint for the port.
         *
         *      @return The newly created port.
         */
        ActiveBusInterfaceItemEx* addPort(QPointF const& pos);

        /*!
         *  Adds an already created bus interface to the component.
         *
         *      @param [in] port The interface to add.
         */
        void addPort(HWConnectionEndPointEx* port);

        /*!
         *  Removes the given port from the component.
         *
         *      @param [in] port The port to remove.
         */
        void removePort(HWConnectionEndPointEx* port);

        /*!
         *  Get the bus port item that corresponds to the given bus interface name.
         */
        ActiveBusInterfaceItemEx* getBusPort(QString const& name) const;

        /*!
         *  Returns the ad-hoc port with the given name, or null if not found.
         */
        ActivePortItemEx* getAdHocPort(QString const& portName) const;

        /*!
         *  Called when a port is being moved.
         *
         *      @param [in] port The port that is being moved.
         */
        virtual void onMovePort(ConnectionEndpointEx* port);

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
         *      @param [in] portName The name of the ad hoc port item.
         *
         *      @return The created ad hoc port item.
         */
        virtual AdHocItemEx* createAdhocItem(QString const& portName);

    signals:
        //! Emitted when the ad-hoc visibilities have been changed.
        void adHocVisibilitiesChanged();

        //! Emitted right before this diagram component is destroyed.
        void destroyed(HWComponentItemEx* diaComp);

    protected:
        //! Called when the user presses the mouse button.
        void mousePressEvent(QGraphicsSceneMouseEvent* event);

        //! Called when the user moves the component with the mouse.
        void mouseMoveEvent(QGraphicsSceneMouseEvent* event);

        //! Called when the user releases the mouse.
        void mouseReleaseEvent(QGraphicsSceneMouseEvent* event);

    private:
        //! No copying.
        HWComponentItemEx(const HWComponentItemEx& other);

        //! No assignment.
        HWComponentItemEx& operator=(const HWComponentItemEx& other);

        /*!
         *  Adds an interface item to component side determined by the item position.
         *
         *      @param [in] port The interface item to add.
         */
        void addPortToSideByPosition(HWConnectionEndPointEx* port);

        /*!
         *  Adds an interface item to the component side with fewer ports.
         *
         *      @param [in] port The interface item to add.
         */
        void addPortToSideWithLessPorts(HWConnectionEndPointEx* port);

        /*!
         *  Adds a bus interface on the left side of the component item.
         *
         *      @param [in] port The port to add.
         */
        void addPortToLeft(HWConnectionEndPointEx* port);

        /*!
         *  Adds a bus interface on the right side of the component item.
         *
         *      @param [in] port The port to add.
         */
        void addPortToRight(HWConnectionEndPointEx* port);

        /*!
         *  Check and resize the port labels to better match the component width.
         *
         *      @param [in] port       The port that is compared to the other stack.
         *      @param [in] otherSide  The stack containing the ports of the other side.
         */
        void checkPortLabelSize(ConnectionEndpointEx* port, QList<ConnectionEndpointEx*> otherSide);

        //! Positions the bus interface items for the component.
        void positionBusInterfaceTerminals();

        //! Positions the ad-hoc port items for the component.
        void positionAdHocPortTerminals();

        /*!
         *  Show the selected ad hoc port item.
         *
         *      @param [in] portItem The selected port item.
         */
        virtual void showAdhocPort(AdHocItemEx* portItem);

        /*!
         *  Hide the selected ad hoc port item.
         *
         *      @param [in] portItem The selected port item.
         */
        virtual void hideAdhocPort(AdHocItemEx* portItem);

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

        //! The layout for ports.
        QSharedPointer< IVGraphicsLayout<ConnectionEndpointEx> > portLayout_;

        //! The left and right port stacks.
        QList<ConnectionEndpointEx*> leftPorts_;
        QList<ConnectionEndpointEx*> rightPorts_;

        //! The old position before mouse drag.
        QPointF oldPos_;
    };
}



