//-----------------------------------------------------------------------------
// File: ComponentItemEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Joni-Matti Maatta
// Date: 6.11.2011
//
// Description:
// Base class for all graphics items that represent an IP-XACT component.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>

#include <UI/Common/graphicsItems/ComponentItemEx.h>

#include <IPXACTModels/Component/Component.h>

#include <IPXACTModels/Design/ComponentInstance.h>

#include <UI/Common/graphicsItems/ConnectionEndpointEx.h>
#include <UI/Common/graphicsItems/GraphicsConnection.h>
#include <UI/Common/graphicsItems/IGraphicsItemStack.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::ComponentItemEx()
    //-----------------------------------------------------------------------------
    ComponentItemEx::ComponentItemEx(QRectF const& size,
        AL_KactusAPI::LibraryInterface* designInterface,
        AL_KactusAPI::LibraryInterface* libInterface,
        QSharedPointer<AL_IPXACTModels::ComponentInstance> instance,
        QSharedPointer<AL_IPXACTModels::Component> component,
        QGraphicsItem* parent) :
        QGraphicsRectItem(parent),
        Associable(),
        designInterface_(designInterface),
        libInterface_(libInterface),
        component_(component),
        componentInstance_(instance),
        nameLabel_(new QGraphicsTextItem(instance->getInstanceName(), this))
    {
        setFlag(ItemSendsGeometryChanges);
        setFlag(ItemIsSelectable);
        setFlag(ItemSendsScenePositionChanges);

        setRect(size);
        setPen(QPen(Qt::black, 0));

        // Create the name label.
        QFont font = nameLabel_->font();
        font.setWeight(QFont::Bold);

        nameLabel_->setFont(font);
        nameLabel_->setTextWidth(COMPONENTWIDTH - 20);
        nameLabel_->setPos(-nameLabel_->boundingRect().width() / 2, GridSize);

        // Position is resolved by diagram-level schematic loading.
        // Do not bind constructor position directly to instance->getPosition().
        // setPos(instance->getPosition());
    }

    //-----------------------------------------------------------------------------
    // Function: ~ComponentItemEx()
    //-----------------------------------------------------------------------------
    ComponentItemEx::~ComponentItemEx()
    {
        emit destroyed(this);
    }

    //-----------------------------------------------------------------------------
    // Function: updateComponent()
    //-----------------------------------------------------------------------------
    void ComponentItemEx::updateComponent()
    {
        if (!displayName().isEmpty())
        {
            updateNameLabel(displayName());
        }
        else
        {
            updateNameLabel(name());
        }

        VLNV vlnv = component_->getVlnv();

        QString toolTipText = "";

        if (!vlnv.isEmpty())
        {
            toolTipText += "<b>Vendor:</b> " + vlnv.getVendor() + "<br>" +
                "<b>Library:</b> " + vlnv.getLibrary() + "<br>" +
                "<b>Name:</b> " + vlnv.getName() + "<br>" +
                "<b>Version:</b> " + vlnv.getVersion();
        }
        else
        {
            toolTipText += "Unpackaged component. No VLNV assigned!";
        }

        toolTipText += "<br><br><b>Instance name:</b> " + name();

        if (!description().isEmpty())
        {
            toolTipText += "<br><br><b>Description:</b><br>" + description();
        }

#if AWM_PROJECT == 0
        setToolTip(toolTipText);
#endif
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::updateSize()
    //-----------------------------------------------------------------------------
    void ComponentItemEx::updateSize()
    {
        QRectF oldRect = rect();
        oldRect.setHeight(getHeight());

        qreal width = getWidth();

        setRect(-width / 2, oldRect.y(), width, oldRect.height());

        IGraphicsItemStack* stack = dynamic_cast<IGraphicsItemStack*>(parentItem());

        if (stack != 0)
        {
            stack->updateItemPositions();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getWidth()
    //-----------------------------------------------------------------------------
    qreal ComponentItemEx::getWidth()
    {
        return COMPONENTWIDTH;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::setName()
    //-----------------------------------------------------------------------------
    void ComponentItemEx::setName(QString const& newName)
    {
        QString oldName = name();

        componentInstance_->setInstanceName(newName);

        if (displayName().isEmpty())
        {
            updateNameLabel(newName);
        }

        updateComponent();

        emit nameChanged(newName, oldName);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::setDisplayName()
    //-----------------------------------------------------------------------------
    void ComponentItemEx::setDisplayName(QString const& displayName)
    {
        componentInstance_->setDisplayName(displayName);

        if (!displayName.isEmpty())
        {
            updateNameLabel(displayName);
        }
        else
        {
            updateNameLabel(name());
        }

        emit displayNameChanged(displayName);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::setDescription()
    //-----------------------------------------------------------------------------
    void ComponentItemEx::setDescription(QString const& description)
    {
        componentInstance_->setDescription(description);

        updateComponent();

        emit descriptionChanged(description);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::name()
    //-----------------------------------------------------------------------------
    QString ComponentItemEx::name() const
    {
        return componentInstance_->getInstanceName();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::displayName()
    //-----------------------------------------------------------------------------
    QString ComponentItemEx::displayName() const
    {
        return componentInstance_->getDisplayName();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::description()
    //-----------------------------------------------------------------------------
    QString ComponentItemEx::description() const
    {
        return componentInstance_->getDescription();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::componentModel()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> ComponentItemEx::componentModel() const
    {
        return component_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getComponentInstance()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ComponentInstance> ComponentItemEx::getComponentInstance() const
    {
        return componentInstance_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getViews()
    //-----------------------------------------------------------------------------
    QStringList ComponentItemEx::getViews() const
    {
        return component_->getViewNames();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::itemChange()
    //-----------------------------------------------------------------------------
    QVariant ComponentItemEx::itemChange(GraphicsItemChange change, const QVariant& value)
    {
        if (change == ItemPositionChange)
        {
            return snapPointToGrid(value.toPointF());
        }
        else if (change == ItemScenePositionHasChanged)
        {
            //        // Transitional mirror for legacy compatibility.
            //        if (!componentInstance_.isNull())
            //        {
            //            componentInstance_->setPosition(scenePos());
            //        }

                    // AWM authority only:
                    // Runtime geometry must be persisted through awm:schematic only.
                    // Do not mirror scene position back into ComponentInstance::position.
            emit geometryPersistenceRequested(this);
            positionUpdated();
        }
        //    else if (change == ItemScenePositionHasChanged)
        //    {
        //        emit geometryPersistenceRequested(this);
        //        positionUpdated();
        //    }

        return QGraphicsItem::itemChange(change, value);
    }

    //-----------------------------------------------------------------------------
    // Function: updateNameLabel()
    //-----------------------------------------------------------------------------
    void ComponentItemEx::updateNameLabel(QString const& text)
    {
        nameLabel_->setHtml("<center>" + text + "</center>");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getEndpoints()
    //-----------------------------------------------------------------------------
    QList<ConnectionEndpointEx*> ComponentItemEx::getEndpoints() const
    {
        QList<ConnectionEndpointEx*> endpoints;

        foreach(QGraphicsItem * item, QGraphicsRectItem::childItems())
        {
            ConnectionEndpointEx* endpoint = dynamic_cast<ConnectionEndpointEx*>(item);

            if (endpoint != 0)
            {
                endpoints.append(endpoint);
            }
        }

        return endpoints;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getParentStack()
    //-----------------------------------------------------------------------------
    IGraphicsItemStack* ComponentItemEx::getParentStack()
    {
        return dynamic_cast<IGraphicsItemStack*>(parentItem());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getUuid()
    //-----------------------------------------------------------------------------
    QString ComponentItemEx::getUuid() const
    {
        return componentInstance_->getUuid();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::itemSize()
    //-----------------------------------------------------------------------------
    QSizeF ComponentItemEx::itemSize() const
    {
        return rect().size();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::connectionPoint()
    //-----------------------------------------------------------------------------
    QPointF ComponentItemEx::connectionPoint(QPointF const&) const
    {
        return mapToScene(rect().center());
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getHeight()
    //-----------------------------------------------------------------------------
    qreal ComponentItemEx::getHeight()
    {
        return 8 * GridSize;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getDesignInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* ComponentItemEx::getDesignInterface()
    {
        return designInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentItemEx::getLibraryInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* ComponentItemEx::getLibraryInterface()
    {
        return libInterface_;
    }
}