//-----------------------------------------------------------------------------
// File: HWConnectionEndPointEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 18.3.2011
//
// Description:
// Interface class for the diagram connection end points.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/common/DirectionTypes.h>
#include <IPXACTModels/common/TransactionalTypes.h>

#include <UI/Common/graphicsItems/ConnectionEndpointEx.h>

#include <QList>
#include <QPointF>
#include <QVector2D>
#include <QSharedPointer>
#include <QGraphicsPolygonItem>



class BusInterface;
class VLNV;



namespace AL_UI
{
    class ComponentItemEx;
    class GraphicsItemLabel;
    class HWComponentItemEx;
    class HWConnectionEx;
    class OffPageConnectorItemEx;

    //-----------------------------------------------------------------------------
    //! HWConnectionEndPointEx interface.
    //-----------------------------------------------------------------------------
    class HWConnectionEndPointEx : public ConnectionEndpointEx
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
        HWConnectionEndPointEx(QString const& name, QSharedPointer<AL_IPXACTModels::Component> containingComponent,
            QGraphicsItem* parent = 0, QVector2D const& dir = QVector2D(0.0f, -1.0f));

        /*!
         *  Destructor.
         */
        virtual ~HWConnectionEndPointEx();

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
        virtual ConnectionEndpointEx* getOffPageConnector();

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
        virtual ComponentItemEx* encompassingComp() const;

    protected:

        /*!
         *  Get the label containing the name of this end point.
         *
         *      @return The name label.
         */
        GraphicsItemLabel* getNameLabel() const;

        /*!
         *  Handles the mouse move events.
         *
         *      @param [in] event   The mouse move event.
         */
        virtual void mouseMoveEvent(QGraphicsSceneMouseEvent* event);


    private:
        // Disable copying.
        HWConnectionEndPointEx(HWConnectionEndPointEx const& rhs);
        HWConnectionEndPointEx& operator=(HWConnectionEndPointEx const& rhs);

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
        HWComponentItemEx* parentComponentItem_;

        //! The name label.
        GraphicsItemLabel* nameLabel_;

        //! The off page connector item.
        OffPageConnectorItemEx* offPageConnector_;
    };
}



