//-----------------------------------------------------------------------------
// File: HierarchicalPortItemEx.h
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/GraphicsItemLabel.h>

#include <UI/Common/graphicsItems/GraphicsItemTypes.h>

#include <UI/HWDesign/AdHocItemEx.h>

#include <QSharedPointer>
#include <QVector2D>
#include <QPolygonF>



class Kactus2Placeholder;
class Port;



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! HierarchicalPortItemEx class.
    //-----------------------------------------------------------------------------
    class HierarchicalPortItemEx : public AdHocItemEx
    {
        Q_OBJECT

    public:
        enum { Type = GFX_TYPE_DIAGRAM_ADHOC_INTERFACE };

        /*!
         *  The constructor.
         *
         *      @param [in] component   The component containing the ad hoc port.
         *      @param [in] port        The selected port.
         *      @param [in] dataGroup   The visibility data group of the item.
         *      @param [in] parent      The owner of this item.
         */
        HierarchicalPortItemEx(QSharedPointer<AL_IPXACTModels::Component> component,
            QSharedPointer<AL_IPXACTModels::Port> port,
            QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> dataGroup,
            QGraphicsItem* parent = 0);

        /*!
         *  The destructor.
         */
        virtual ~HierarchicalPortItemEx();

        /*!
         *  Get the type of this graphics item.
         *
         *      @return AdHoc interface item type.
         */
        int type() const { return Type; }

        /*!
         *  Returns true if the port represents a hierarchical connection.
         */
        virtual bool isHierarchical() const;

        /*!
         *  Set the direction for this ad hoc interface item.
         *
         *      @param [in] dir The new item direction.
         */
        void setDirection(QVector2D const& dir);

        /*!
         *  Returns true if the draw direction is fixed and thus, cannot be changed.
         */
        virtual bool isDirectionFixed() const;

        /*!
         *  Set the position of the name label.
         */
        virtual void setLabelPosition();

        /*!
         *  Get the visibility data group of the item.
         */
        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> getDataGroup() const;

        /*!
         *  Set a new visibility and position data group.
         *
         *      @param [in] newDataGroup The new visibility and position data group.
         */
        void setDataGroup(QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> newDataGroup);

    protected:
        /*!
         *  Notifies item state changes.
         *
         *      @param [in] change The change.
         *      @param [in] value  The new value.
         */
        virtual QVariant itemChange(GraphicsItemChange change, QVariant const& value);

        /*!
         *  Event for mouse button release.
         *
         *      @param [in] event   The release event.
         */
        virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent* event);


    private:
        /*!
         *  Check whether the label should be drawn on the left side of the interface.
         *
         *      @return True, if the label should be drawn to the left side.
         */
        virtual bool labelShouldBeDrawnLeft() const;

        virtual void moveItemByMouse();
        virtual void saveOldPortPositions();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The visibility data group of the item.
        QSharedPointer<AL_IPXACTModels::Kactus2Placeholder> dataGroup_;
    };
}



