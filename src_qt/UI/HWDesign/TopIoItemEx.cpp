//-----------------------------------------------------------------------------
// File: TopIoItemEx.cpp
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/HWDesign/TopIoItemEx.h>

#include <UI/Common/diagramgrid.h>

#include <UI/HWDesign/HWDesignDiagramEx.h>

#include <QBrush>
#include <QFont>
#include <QGraphicsItem>
#include <QPen>
#include <QtMath>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::TopIoItemEx()
    //-----------------------------------------------------------------------------
    TopIoItemEx::TopIoItemEx(QRectF const& rect, QGraphicsItem* parent) :
        QGraphicsRectItem(rect, parent),
        itemName_(QStringLiteral("Top I/O")),
        titleItem_(new QGraphicsTextItem(this)),
        busInterfaceItems_()
    {
        setFlag(ItemIsMovable);
        setFlag(ItemIsSelectable);
        setFlag(ItemSendsGeometryChanges);
        setFlag(ItemSendsScenePositionChanges);

        setPen(QPen(Qt::black, 0));
        setBrush(QBrush(QColor(235, 242, 250)));

        QFont titleFont = titleItem_->font();
        titleFont.setBold(true);
        titleFont.setPointSize(titleFont.pointSize() + 1);
        titleItem_->setFont(titleFont);
        titleItem_->setPlainText(itemName_);

        QRectF initialRect = rect;
        if (initialRect.width() < MIN_WIDTH)
        {
            initialRect.setWidth(MIN_WIDTH);
        }
        if (initialRect.height() < MIN_HEIGHT)
        {
            initialRect.setHeight(MIN_HEIGHT);
        }
        setRect(initialRect);

        updateTitlePosition();
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::~TopIoItemEx()
    //-----------------------------------------------------------------------------
    TopIoItemEx::~TopIoItemEx()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::type()
    //-----------------------------------------------------------------------------
    int TopIoItemEx::type() const
    {
        return Type;
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::setItemName()
    //-----------------------------------------------------------------------------
    void TopIoItemEx::setItemName(QString const& itemName)
    {
        itemName_ = itemName;
        titleItem_->setPlainText(itemName_);
        updateTitlePosition();
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::itemName()
    //-----------------------------------------------------------------------------
    QString TopIoItemEx::itemName() const
    {
        return itemName_;
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::addBusInterface()
    //-----------------------------------------------------------------------------
    void TopIoItemEx::addBusInterface(QGraphicsItem* busInterfaceItem)
    {
        if (busInterfaceItem == 0)
        {
            return;
        }

        if (!busInterfaceItems_.contains(busInterfaceItem))
        {
            busInterfaceItems_.append(busInterfaceItem);
        }

        if (busInterfaceItem->parentItem() != this)
        {
            busInterfaceItem->setParentItem(this);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::removeBusInterface()
    //-----------------------------------------------------------------------------
    void TopIoItemEx::removeBusInterface(QGraphicsItem* busInterfaceItem)
    {
        if (busInterfaceItem == 0)
        {
            return;
        }

        busInterfaceItems_.removeAll(busInterfaceItem);

        if (busInterfaceItem->parentItem() == this)
        {
            busInterfaceItem->setParentItem(0);
        }

        layoutBusInterfaces();
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::getBusInterfaceItems()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> TopIoItemEx::getBusInterfaceItems() const
    {
        return busInterfaceItems_;
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::calculateRequiredHeight()
    //-----------------------------------------------------------------------------
    qreal TopIoItemEx::calculateRequiredHeight() const
    {
        qreal currentY = rect().top() + HEADER_HEIGHT + PADDING_Y;

        foreach(QGraphicsItem * busInterfaceItem, busInterfaceItems_)
        {
            if (busInterfaceItem == 0)
            {
                continue;
            }

            QRectF itemRect = busInterfaceItem->boundingRect();
            currentY += itemRect.height() + ITEM_SPACING;
        }

        if (!busInterfaceItems_.isEmpty())
        {
            currentY -= ITEM_SPACING;
        }

        currentY += PADDING_Y;

        return qMax<qreal>(MIN_HEIGHT, currentY - rect().top());
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::calculateRequiredWidth()
    //-----------------------------------------------------------------------------
    qreal TopIoItemEx::calculateRequiredWidth() const
    {
        qreal requiredWidth = MIN_WIDTH;

        // Title width also matters.
        if (titleItem_ != 0)
        {
            requiredWidth = qMax(requiredWidth, titleItem_->boundingRect().width() + PADDING_X * 2.0);
        }

        foreach(QGraphicsItem * busInterfaceItem, busInterfaceItems_)
        {
            if (busInterfaceItem == 0)
            {
                continue;
            }

            QRectF itemRect = busInterfaceItem->boundingRect();

            // Internal layout places items at x = rect.left + PADDING_X.
            // We reserve symmetric left/right padding.
            qreal itemRequiredWidth = itemRect.width() + PADDING_X * 2.0;

            requiredWidth = qMax(requiredWidth, itemRequiredWidth);
        }

        return requiredWidth;
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::normalizeWidth()
    //-----------------------------------------------------------------------------
    qreal TopIoItemEx::normalizeWidth(qreal rawWidth) const
    {
        qreal normalized = qMax<qreal>(MIN_WIDTH, rawWidth);
        normalized = qCeil(normalized / qreal(GridSize)) * GridSize;
        return normalized;
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::normalizeHeight()
    //-----------------------------------------------------------------------------
    qreal TopIoItemEx::normalizeHeight(qreal rawHeight) const
    {
        qreal normalized = qMax<qreal>(MIN_HEIGHT, rawHeight);
        normalized = qCeil(normalized / qreal(GridSize)) * GridSize;
        return normalized;
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::layoutBusInterfaces()
    //-----------------------------------------------------------------------------
    void TopIoItemEx::layoutBusInterfaces()
    {
        //--------------------------------------------------------------------------
        // 1) First compute required width and grow container if needed.
        //--------------------------------------------------------------------------
        qreal requiredWidth = normalizeWidth(calculateRequiredWidth());

        if (requiredWidth > rect().width())
        {
            prepareGeometryChange();
            setRect(0, 0, requiredWidth, rect().height());
        }

        //--------------------------------------------------------------------------
        // 2) Layout contained items vertically using updated width.
        //--------------------------------------------------------------------------
        qreal currentX = rect().left() + PADDING_X;
        qreal currentY = rect().top() + HEADER_HEIGHT + PADDING_Y;

        foreach(QGraphicsItem * busInterfaceItem, busInterfaceItems_)
        {
            if (busInterfaceItem == 0)
            {
                continue;
            }

            if (busInterfaceItem->parentItem() != this)
            {
                busInterfaceItem->setParentItem(this);
            }

            busInterfaceItem->setPos(currentX, currentY);

            QRectF itemRect = busInterfaceItem->boundingRect();
            currentY += itemRect.height() + ITEM_SPACING;
        }

        //--------------------------------------------------------------------------
        // 3) Grow height if needed.
        //--------------------------------------------------------------------------
        qreal requiredHeight = normalizeHeight(calculateRequiredHeight());

        if (requiredHeight > rect().height())
        {
            prepareGeometryChange();
            setRect(0, 0, rect().width(), requiredHeight);
        }

        updateTitlePosition();

        HWDesignDiagramEx* diagram = dynamic_cast<HWDesignDiagramEx*>(scene());
        if (diagram != 0)
        {
            diagram->persistTopIoSchematic();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::updateTitlePosition()
    //-----------------------------------------------------------------------------
    void TopIoItemEx::updateTitlePosition()
    {
        if (titleItem_ == 0)
        {
            return;
        }

        QRectF titleRect = titleItem_->boundingRect();

        qreal x = rect().left() + (rect().width() - titleRect.width()) / 2.0;
        qreal y = rect().top() + 6.0;

        titleItem_->setPos(x, y);
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::setItemSize()
    //-----------------------------------------------------------------------------
    void TopIoItemEx::setItemSize(QSizeF const& itemSize)
    {
        qreal newWidth = normalizeWidth(itemSize.width());
        qreal newHeight = normalizeHeight(itemSize.height());

        prepareGeometryChange();
        setRect(0, 0, newWidth, newHeight);

        updateTitlePosition();
        layoutBusInterfaces();

        HWDesignDiagramEx* diagram = dynamic_cast<HWDesignDiagramEx*>(scene());
        if (diagram != 0)
        {
            diagram->persistTopIoSchematic();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::itemSize()
    //-----------------------------------------------------------------------------
    QSizeF TopIoItemEx::itemSize() const
    {
        return rect().size();
    }

    //-----------------------------------------------------------------------------
    // Function: TopIoItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant TopIoItemEx::itemChange(GraphicsItemChange change, const QVariant& value)
    {
        QVariant result = QGraphicsRectItem::itemChange(change, value);

        if (change == ItemPositionChange)
        {
            return snapPointToGrid(value.toPointF());
        }
        else if (change == ItemScenePositionHasChanged)
        {
            HWDesignDiagramEx* diagram = dynamic_cast<HWDesignDiagramEx*>(scene());
            if (diagram != 0)
            {
                diagram->persistTopIoSchematic();
            }
        }

        return result;
    }
}