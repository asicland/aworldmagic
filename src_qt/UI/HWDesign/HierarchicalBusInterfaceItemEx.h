//-----------------------------------------------------------------------------
// File: HierarchicalBusInterfaceItemEx.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Description:
// Diagram interface graphics item.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptions.h>

#include <IPXACTModels/common/DirectionTypes.h>

#include <UI/Common/graphicsItems/GraphicsItemTypes.h>

#include <UI/HWDesign/BusInterfaceEndPointEx.h>

#include <QGraphicsPolygonItem>
#include <QSharedPointer>
#include <QVector2D>



class BusInterface;
class Component;
class InterfaceGraphicsData;
class LibraryInterface;



namespace AL_UI
{
    class DesignDiagramEx;

    //-----------------------------------------------------------------------------
    //! BusInterfaceItem class.
    //-----------------------------------------------------------------------------
    class HierarchicalBusInterfaceItemEx : public BusInterfaceEndPointEx
    {
        Q_OBJECT

    public:
        enum { Type = GFX_TYPE_DIAGRAM_INTERFACE };

        HierarchicalBusInterfaceItemEx(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::BusInterface> busIf,
            QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup,
            AL_KactusAPI::LibraryInterface* library,
            QGraphicsItem* parent = 0);

        virtual ~HierarchicalBusInterfaceItemEx();

        int type() const { return Type; }

        /*!
         *  Returns true if the port represents a hierarchical connection.
         */
        virtual bool isHierarchical() const;

        /*!
         *  Set the direction for the bus interface item.
         *
         *      @param [in] dir The new direction.
         */
        void setDirection(QVector2D const& dir);

        /*!
         *  Set the position of the name label.
         */
        virtual void setLabelPosition();

        /*!
         *  Gets the data extension for the bus interface.
         *
         *      @return The data vendor extension.
         */
        QSharedPointer<AL_IPXACTModels::VendorExtension> getDataExtension() const;

    protected:
        virtual QVariant itemChange(GraphicsItemChange change, QVariant const& value);
        virtual void mousePressEvent(QGraphicsSceneMouseEvent* event);

    private:
        virtual void updateName(QString const& previousName, QString const& newName);

        /*!
         *  Move by dragging with the mouse.
         */
        virtual void moveItemByMouse();

        /*!
         *  Create a move command for this end point item.
         *
         *      @param [in] diagram The containing design diagram.
         *
         *      @return The created move command.
         */
        virtual QSharedPointer<QUndoCommand> createMouseMoveCommand(DesignDiagramEx* diagram);

        /*!
         *  Create move command for an end point that has been moved by the movement of this end point.
         *
         *      @param [in] endPoint            The selected end point.
         *      @param [in] endPointPosition    The new position of the end point.
         *      @param [in] diagram             Design diagram containing the end point.
         *      @param [in] parentCommand       Parent command.
         */
        virtual void createMoveCommandForClashedItem(ConnectionEndpointEx* endPoint,
            QPointF endPointPosition,
            DesignDiagramEx* diagram,
            QSharedPointer<QUndoCommand> parentCommand);

        /*!
         *  Check if a connection can be made to the selected connection end point.
         *
         *      @param [in] otherEndPoint The selected connection end point.
         *
         *      @return True, if the connection can be made, false otherwise.
         */
        virtual bool canConnectToInterface(ConnectionEndpointEx const* otherEndPoint) const;

        /*!
         *  Get the current position of the end point.
         *
         *      @return The current position of the end point.
         */
        virtual QPointF getCurrentPosition() const;

    private:
        //! The data extension for the item.
        QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> dataGroup_;
    };
}



