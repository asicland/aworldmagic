//-----------------------------------------------------------------------------
// File: TopIoItemEx.h
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QList>
#include <QString>
#include <QSizeF>
#include <QVariant>



class QGraphicsItem;



namespace AL_UI
{
    class TopIoItemEx : public QGraphicsRectItem
    {
    public:
        enum { Type = UserType + 2001 };

        TopIoItemEx(QRectF const& rect, QGraphicsItem* parent = 0);
        virtual ~TopIoItemEx();

        int type() const override;

        void setItemName(QString const& itemName);
        QString itemName() const;

        void addBusInterface(QGraphicsItem* busInterfaceItem);
        void removeBusInterface(QGraphicsItem* busInterfaceItem);
        QList<QGraphicsItem*> getBusInterfaceItems() const;

        void layoutBusInterfaces();
        void updateTitlePosition();

        void setItemSize(QSizeF const& itemSize);
        QSizeF itemSize() const;

    protected:
        QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;

    private:
        TopIoItemEx(TopIoItemEx const& other);
        TopIoItemEx& operator=(TopIoItemEx const& other);

        /*!
         *  Returns the required height for the current internal layout.
         */
        qreal calculateRequiredHeight() const;

        /*!
         *  Returns the required width for the current internal layout.
         */
        qreal calculateRequiredWidth() const;

        /*!
         *  Returns the snapped width for Top I/O resizing.
         */
        qreal normalizeWidth(qreal rawWidth) const;

        /*!
         *  Returns the snapped height for Top I/O resizing.
         */
        qreal normalizeHeight(qreal rawHeight) const;

        QString itemName_;
        QGraphicsTextItem* titleItem_;
        QList<QGraphicsItem*> busInterfaceItems_;

        enum
        {
            HEADER_HEIGHT = 32,
            PADDING_X = 16,
            PADDING_Y = 12,
            ITEM_SPACING = 10,
            MIN_WIDTH = 260,
            MIN_HEIGHT = 180
        };
    };
}



