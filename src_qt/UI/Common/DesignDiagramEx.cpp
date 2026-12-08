//-----------------------------------------------------------------------------
// File: DesignDiagramEx.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 24.4.2012
//
// Description:
// Base class for all design diagrams.
//-----------------------------------------------------------------------------



#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <UI/Common/DesignDiagramEx.h>

#include <IPXACTModels/Component/Component.h>
#include <IPXACTModels/Design/Design.h>
#include <IPXACTModels/common/GenericVendorExtension.h>
#include <IPXACTModels/kactusExtensions/Kactus2Group.h>
#include <IPXACTModels/kactusExtensions/Kactus2Position.h>

#include <KactusAPI/LibraryInterface.h>

#include <UI/Common/DesignWidgetEx.h>
#include <UI/Common/diagramgrid.h>
#include <UI/Common/IEditProvider.h>

#include <UI/Common/Association/Association.h>
#include <UI/Common/Association/AssociationAddCommand.h>

#include <UI/Common/graphicsItems/ComponentItemEx.h>
#include <UI/Common/graphicsItems/ConnectionEndpointEx.h>
#include <UI/Common/graphicsItems/GraphicsConnectionEx.h>

#include <UI/Common/StickyNote/StickyNote.h>
#include <UI/Common/StickyNote/StickyNoteAddCommand.h>

#include <UI/HWDesign/ActiveBusInterfaceItemEx.h>
#include <UI/HWDesign/ActivePortItemEx.h>
#include <UI/HWDesign/HierarchicalBusInterfaceItemEx.h>
#include <UI/HWDesign/HierarchicalPortItemEx.h>
#include <UI/HWDesign/TopIoItemEx.h>

#include <UI/HWDesign/AdhocEditor/AdHocVisibilityEditor.h>

//#include <QApplication>
//#include <QGraphicsItem>
//#include <QMenu>
//#include <QPainter>
//#include <QSharedPointer>
//#include <QWidget>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::DesignDiagramEx()
    //-----------------------------------------------------------------------------
    DesignDiagramEx::DesignDiagramEx(AL_KactusAPI::LibraryInterface* designInterface,
        AL_KactusAPI::LibraryInterface* libraryInterface,
        QSharedPointer<IEditProvider> editProvider,
        DesignWidgetEx* parent) :
        QGraphicsScene(parent),
        parent_(parent),
        designInterface_(designInterface),
        libraryInterface_(libraryInterface),
        editProvider_(editProvider),
        topView_(""),
        component_(),
        design_(),
        designConf_(),
        mode_(MODE_SELECT),
        loading_(false),
        interactionMode_(NORMAL),
        associationLine_(0),
        selectionAuthorityItems_(),
        primarySelectionItem_(0),
        selectionAuthoritySyncInProgress_(false),
        lastSelectionWasSelectAll_(false)
    {
        setSceneRect(0, 0, 100000, 100000);

        connect(this, SIGNAL(componentInstantiated(ComponentItemEx*)), this, SLOT(onComponentInstanceAdded(ComponentItemEx*)), Qt::UniqueConnection);
        connect(this, SIGNAL(componentInstanceRemoved(ComponentItemEx*)), this, SLOT(onComponentInstanceRemoved(ComponentItemEx*)), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::~DesignDiagramEx()
    //-----------------------------------------------------------------------------
    DesignDiagramEx::~DesignDiagramEx()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::clearScene()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::clearScene()
    {
        selectionAuthorityItems_.clear();
        primarySelectionItem_ = 0;
        selectionAuthoritySyncInProgress_ = false;

        clear();
    }

    //-----
    // Function: DesignDiagramEx::InstanceComponentsWithChangedBusInterfaces()
    // Date: 24.10.2026
    // Diagrams without component instances have nothing extra to write.
    //-----
    QList<QSharedPointer<AL_IPXACTModels::Component>> DesignDiagramEx::InstanceComponentsWithChangedBusInterfaces() const
    {
        return QList<QSharedPointer<AL_IPXACTModels::Component>>();
    }

    //-----
    // Function: DesignDiagramEx::SetInstanceBusInterfaceSnapshot()
    // Date: 24.10.2026
    // Base diagrams do not track instance bus interface edits.
    //-----
    void DesignDiagramEx::SetInstanceBusInterfaceSnapshot(QSharedPointer<AL_IPXACTModels::Component> const& component)
    {
        Q_UNUSED(component);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::setDesign()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::setDesign(QSharedPointer<AL_IPXACTModels::Component> component, QString const& selectedView,
        QSharedPointer<AL_IPXACTModels::Design> design, QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf)
    {
        // Deselect items.
        emit clearItemSelection();
        clearSelection();

        // Clear the edit provider.
        editProvider_->clear();

        for (auto instanceItem : getInstances())
        {
            instanceItem->disconnect();
        }

        // Clear the scene.
        clearScene();
        getParent()->clearRelatedVLNVs();
        getParent()->addRelatedVLNV(component->getVlnv());

        // Set the new component and open the design.
        topView_ = selectedView;
        component_ = component;
        design_ = design;
        designConf_ = designConf;

        loading_ = true;
        loadDesign(design);

        resetSceneRectangleForItems();

        loading_ = false;

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::resetSceneRectangleForItems()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::resetSceneRectangleForItems()
    {
        QRectF requiredRectangle = itemsBoundingRect();

        qreal requiredWidth = requiredRectangle.width() + GridSize * 3;
        qreal requiredHeight = requiredRectangle.height() + GridSize * 3;

        setSceneRect(0, 0, requiredWidth, requiredHeight + GridSize * 3);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getTopView()
    //-----------------------------------------------------------------------------
    QString DesignDiagramEx::getTopView() const
    {
        return topView_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::attach()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::attach(AdHocVisibilityEditor* editor)
    {
        connect(this, SIGNAL(contentChanged()), editor, SLOT(onContentChanged()), Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::detach()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::detach(AdHocVisibilityEditor* editor)
    {
        disconnect(editor);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::setMode()
    // Changed: 14.09.2026 — Sync exclusive draw-mode toolbar icons from mode_.
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::setMode(DrawMode mode)
    {
        if (mode_ != mode)
        {
            mode_ = mode;

            if (mode_ != MODE_SELECT)
            {
                emit clearItemSelection();
            }

            emit modeChanged(mode);
            // Changed: 14.09.2026 — Toolbar draw-mode icons follow mode_ (one checked).
            if (!views().isEmpty() && views().first() != nullptr && views().first()->window() != nullptr)
            {
                quintptr const hostId = reinterpret_cast<quintptr>(views().first()->window());
                AwmSignal::GetInst()->RequestDrawModeToolButtons(static_cast<EDrawMode>(mode_), hostId, true);
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getMode()
    //-----------------------------------------------------------------------------
    DrawMode DesignDiagramEx::getMode() const
    {
        return mode_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignDiagramEx::getInterface(const VLNV& vlnv) const
    {
        AL_KactusAPI::LibraryInterface* libraryInterface = getDesignInterface();

        if (!libraryInterface->contains(vlnv))
        {
            libraryInterface = getLibraryInterface();
        }

        return libraryInterface;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getDesignInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignDiagramEx::getDesignInterface() const
    {
        return designInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getLibraryInterface()
    //-----------------------------------------------------------------------------
    AL_KactusAPI::LibraryInterface* DesignDiagramEx::getLibraryInterface() const
    {
        return libraryInterface_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getEditProvider()
    //-----------------------------------------------------------------------------
    QSharedPointer<IEditProvider> DesignDiagramEx::getEditProvider() const
    {
        return editProvider_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getEditedComponent()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Component> DesignDiagramEx::getEditedComponent() const
    {
        return component_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getDesign()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::Design> DesignDiagramEx::getDesign() const
    {
        return design_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getDesignConfiguration()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::DesignConfiguration> DesignDiagramEx::getDesignConfiguration() const
    {
        return designConf_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onComponentInstanceAdded()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onComponentInstanceAdded(ComponentItemEx* item)
    {
        getParent()->addRelatedVLNV(item->componentModel()->getVlnv());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onComponentInstanceRemoved()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onComponentInstanceRemoved(ComponentItemEx* item)
    {
        getParent()->removeRelatedVLNV(item->componentModel()->getVlnv());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onVendorExtensionAdded()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onVendorExtensionAdded(QSharedPointer<AL_IPXACTModels::VendorExtension> extension)
    {
        if (design_ && !design_->getVendorExtensions()->contains(extension))
        {
            design_->getVendorExtensions()->append(extension);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onVendorExtensionRemoved()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onVendorExtensionRemoved(QSharedPointer<AL_IPXACTModels::VendorExtension> extension)
    {
        if (design_)
        {
            design_->getVendorExtensions()->removeAll(extension);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onBeginAssociation()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onBeginAssociation(Associable* startingPoint)
    {
        setInteractionMode(ASSOCIATE);
        QApplication::setOverrideCursor(Qt::ArrowCursor);

        QPointF start = startingPoint->connectionPoint();
        associationLine_ = new QGraphicsLineItem(QLineF(start, start));
        addItem(associationLine_);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onItemModified()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onItemModified(QUndoCommand* undoCommand)
    {
        getEditProvider()->addCommand(QSharedPointer<QUndoCommand>(undoCommand));
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getUsedInstanceNames()
    //-----------------------------------------------------------------------------
    QStringList DesignDiagramEx::getUsedInstanceNames() const
    {
        QStringList usedNames;
        for (QSharedPointer<AL_IPXACTModels::ComponentInstance> instance : *getDesign()->getComponentInstances())
        {
            usedNames.append(instance->getInstanceName());
        }

        return usedNames;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::drawBackground()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::drawBackground(QPainter* painter, QRectF const& rect)
    {
        const int gridSize = 40;

        QPen gridPen(QColor("#606060"));
        gridPen.setStyle(Qt::DotLine);
        gridPen.setWidth(1); // 선 두께

        painter->setWorldMatrixEnabled(true);

        painter->fillRect(-50000, -50000, 100000, 100000, QColor("#202020"));

        painter->setPen(gridPen);

        qreal left = int(rect.left()) - (int(rect.left()) % gridSize);
        qreal top = int(rect.top()) - (int(rect.top()) % gridSize);

        for (qreal x = left; x < rect.right(); x += gridSize)
        {
            painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
        }

        for (qreal y = top; y < rect.bottom(); y += gridSize)
        {
            painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getTopmostComponent()
    //-----------------------------------------------------------------------------
    ComponentItemEx* DesignDiagramEx::getTopmostComponent(QPointF const& pos)
    {
        QList<QGraphicsItem*> itemList = items(pos);

        for (QGraphicsItem* item : itemList)
        {
            ComponentItemEx* compItem = dynamic_cast<ComponentItemEx*>(item);

            if (compItem != 0)
            {
                return compItem;
            }
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getBaseItemOf()
    //-----------------------------------------------------------------------------
    QGraphicsItem* DesignDiagramEx::getBaseItemOf(QGraphicsItem* item) const
    {
        QGraphicsItem* current = item;
        QGraphicsItem* lastMeaningful = 0;

        while (current != 0)
        {
            if (current->type() != QGraphicsTextItem::Type &&
                current->type() != QGraphicsPixmapItem::Type)
            {
                lastMeaningful = current;
            }

            // Stop only on real selectable scene roots.
            if (dynamic_cast<ComponentItemEx*>(current) != 0 ||
                dynamic_cast<HierarchicalBusInterfaceItemEx*>(current) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(current) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(current) != 0 ||
                dynamic_cast<ActivePortItemEx*>(current) != 0 ||
                dynamic_cast<GraphicsConnectionEx*>(current) != 0 ||
                dynamic_cast<TopIoItemEx*>(current) != 0)
            {
                return current;
            }

            current = current->parentItem();
        }

        return lastMeaningful;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::componentPlacementBounds()
    //-----------------------------------------------------------------------------
    QRectF DesignDiagramEx::componentPlacementBounds(QSizeF const& itemSize) const
    {
        QRectF bounds = sceneRect();

        if (!bounds.isValid() || bounds.isNull())
        {
            return QRectF(0.0, 0.0, 100000.0, 100000.0);
        }

        qreal minX = bounds.left();
        qreal minY = bounds.top();
        qreal maxX = bounds.right() - itemSize.width();
        qreal maxY = bounds.bottom() - itemSize.height();

        if (maxX < minX)
        {
            maxX = minX;
        }

        if (maxY < minY)
        {
            maxY = minY;
        }

        return QRectF(QPointF(minX, minY), QPointF(maxX, maxY));
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::nextComponentZValue()
    //-----------------------------------------------------------------------------
    qreal DesignDiagramEx::nextComponentZValue() const
    {
        qreal maxZ = 0.0;

        foreach (QGraphicsItem* sceneItem, items())
        {
            if (sceneItem != 0 && sceneItem->type() == ComponentItemEx::Type)
            {
                maxZ = qMax(maxZ, sceneItem->zValue());
            }
        }

        return maxZ + 1.0;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::bringComponentToFront()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::bringComponentToFront(QGraphicsItem* item)
    {
        if (item == 0)
        {
            return;
        }

        item->setZValue(nextComponentZValue());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::constrainItemScenePosition()
    //-----------------------------------------------------------------------------
    QPointF DesignDiagramEx::constrainItemScenePosition(
        QGraphicsItem* item,
        QPointF const& sceneTopLeft,
        QSizeF const& itemSize) const
    {
        Q_UNUSED(item);

        QPointF constrainedPos = snapPointToGrid(sceneTopLeft);
        QRectF placementBounds = componentPlacementBounds(itemSize);

        constrainedPos.setX(qBound(placementBounds.left(), constrainedPos.x(), placementBounds.right()));
        constrainedPos.setY(qBound(placementBounds.top(), constrainedPos.y(), placementBounds.bottom()));

        return snapPointToGrid(constrainedPos);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::createNote()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::createNoteAt(QPointF const& position)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::createContextMenu()
    //-----------------------------------------------------------------------------
    QMenu* DesignDiagramEx::createContextMenu(QPointF const&)
    {
        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::contextMenuEvent()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::contextMenuEvent(QGraphicsSceneContextMenuEvent* event)
    {
        QMenu* menu = createContextMenu(event->scenePos());
        if (menu != 0)
        {
            menu->exec(event->screenPos());
            delete menu;
        }
        event->accept();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::onShow()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onShow()
    {
        syncSelectionAuthorityFromScene();
        onSelected(primarySelectionItem_);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::selectAll()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::selectAll()
    {
        if (selectionAuthoritySyncInProgress_)
        {
            return;
        }

        selectionAuthoritySyncInProgress_ = true;

        clearSelection();

        QList<QGraphicsItem*> roots = collectBulkSelectionRoots();
        roots = enforceSingleSelectionType(roots);

        foreach (QGraphicsItem* item, roots)
        {
            if (item != 0 && item->flags().testFlag(QGraphicsItem::ItemIsSelectable))
            {
                item->setSelected(true);
            }
        }

        selectionAuthorityItems_ = roots;
        primarySelectionItem_ = selectionAuthorityItems_.isEmpty() ? 0 : selectionAuthorityItems_.first();

        selectionAuthoritySyncInProgress_ = false;
        setLastSelectionWasSelectAll(true);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::selectionItemsByAuthority()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> DesignDiagramEx::selectionItemsByAuthority() const
    {
        return selectionAuthorityItems_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::primarySelectionItemByAuthority()
    //-----------------------------------------------------------------------------
    QGraphicsItem* DesignDiagramEx::primarySelectionItemByAuthority() const
    {
        return primarySelectionItem_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::hasSelectionByAuthority()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::hasSelectionByAuthority() const
    {
        return !selectionAuthorityItems_.isEmpty();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::singleSelectionByAuthority()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::singleSelectionByAuthority() const
    {
        return selectionAuthorityItems_.count() == 1;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::commonSelectionTypeByAuthority()
    //-----------------------------------------------------------------------------
    int DesignDiagramEx::commonSelectionTypeByAuthority() const
    {
        return getCommonItemType(selectionAuthorityItems_);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::setSelectionByAuthority()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::setSelectionByAuthority(QGraphicsItem* item)
    {
        QList<QGraphicsItem*> items;

        if (item != 0)
        {
            items.append(item);
        }

        setSelectionByAuthority(items);
    }

    ///-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::setSelectionByAuthority()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::setSelectionByAuthority(QList<QGraphicsItem*> const& items)
    {
        if (selectionAuthoritySyncInProgress_)
        {
            return;
        }

        selectionAuthoritySyncInProgress_ = true;

        clearSelection();

        QList<QGraphicsItem*> normalizedSelection;
        foreach (QGraphicsItem* item, items)
        {
            QGraphicsItem* normalizedItem = normalizeSelectionAuthorityItem(item);

            if (normalizedItem != 0 && !normalizedSelection.contains(normalizedItem))
            {
                normalizedSelection.append(normalizedItem);
            }
        }

        normalizedSelection = enforceSingleSelectionType(normalizedSelection);

        foreach (QGraphicsItem* authorityItem, normalizedSelection)
        {
            if (authorityItem != 0 &&
                authorityItem->flags().testFlag(QGraphicsItem::ItemIsSelectable))
            {
                authorityItem->setSelected(true);
            }
        }

        selectionAuthorityItems_ = normalizedSelection;
        primarySelectionItem_ = selectionAuthorityItems_.isEmpty() ? 0 : selectionAuthorityItems_.first();

        selectionAuthoritySyncInProgress_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::clearSelectionByAuthority()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::clearSelectionByAuthority()
    {
        if (selectionAuthoritySyncInProgress_)
        {
            return;
        }

        selectionAuthoritySyncInProgress_ = true;

        clearSelection();
        selectionAuthorityItems_.clear();
        primarySelectionItem_ = 0;

        selectionAuthoritySyncInProgress_ = false;
        setLastSelectionWasSelectAll(false);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::selectionAuthoritySyncInProgress()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::selectionAuthoritySyncInProgress() const
    {
        return selectionAuthoritySyncInProgress_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::isSelectedByAuthority()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::isSelectedByAuthority(QGraphicsItem* item) const
    {
        QGraphicsItem* normalizedItem = normalizeSelectionAuthorityItem(item);
        return normalizedItem != 0 && selectionAuthorityItems_.contains(normalizedItem);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::normalizeSelectionAuthorityItem()
    //-----------------------------------------------------------------------------
    QGraphicsItem* DesignDiagramEx::normalizeSelectionAuthorityItem(QGraphicsItem* item) const
    {
        if (item == 0)
        {
            return 0;
        }

        // Preserve the original meaningful clicked item first.
        // Only strip purely decorative wrappers such as text / pixmap.
        QGraphicsItem* originalMeaningful = item;
        while (originalMeaningful != 0 &&
               (originalMeaningful->type() == QGraphicsTextItem::Type ||
                originalMeaningful->type() == QGraphicsPixmapItem::Type))
        {
            originalMeaningful = originalMeaningful->parentItem();
        }

        if (originalMeaningful == 0)
        {
            return 0;
        }

        QGraphicsItem* current = originalMeaningful;

        while (current != 0)
        {
            if (current->scene() != this)
            {
                current = current->parentItem();
                continue;
            }

            if (dynamic_cast<ComponentItemEx*>(current) != 0)
            {
                return current;
            }

            if (dynamic_cast<GraphicsConnectionEx*>(current) != 0)
            {
                return current;
            }

            if (dynamic_cast<TopIoItemEx*>(current) != 0)
            {
                return current;
            }

            bool currentIsInterfaceRoot =
                dynamic_cast<HierarchicalBusInterfaceItemEx*>(current) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(current) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(current) != 0 ||
                dynamic_cast<ActivePortItemEx*>(current) != 0;

            if (currentIsInterfaceRoot)
            {
                // IMPORTANT:
                // Direct click on the interface root must stay as the root.
                if (current == originalMeaningful)
                {
                    return current;
                }

                // Click on a child/helper under the interface root should still map
                // to the selectable endpoint/helper under that root.
                QList<QGraphicsItem*> childItems = current->childItems();

                foreach (QGraphicsItem* child, childItems)
                {
                    if (child == 0)
                    {
                        continue;
                    }

                    if (!child->flags().testFlag(QGraphicsItem::ItemIsSelectable))
                    {
                        continue;
                    }

                    if (dynamic_cast<ConnectionEndpointEx*>(child) != 0)
                    {
                        return child;
                    }
                }

                foreach (QGraphicsItem* child, childItems)
                {
                    if (child == 0)
                    {
                        continue;
                    }

                    if (!child->flags().testFlag(QGraphicsItem::ItemIsSelectable))
                    {
                        continue;
                    }

                    return child;
                }

                // No selectable child found: keep the root.
                return current;
            }

            if (dynamic_cast<ConnectionEndpointEx*>(current) != 0 &&
                current->flags().testFlag(QGraphicsItem::ItemIsSelectable))
            {
                return current;
            }

            current = current->parentItem();
        }

        return 0;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::syncSelectionAuthorityFromScene()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::syncSelectionAuthorityFromScene()
    {
        if (selectionAuthoritySyncInProgress_)
        {
            return;
        }

        selectionAuthoritySyncInProgress_ = true;

        QList<QGraphicsItem*> normalizedSelection;
        QList<QGraphicsItem*> sceneSelectedItems = QGraphicsScene::selectedItems();

        foreach (QGraphicsItem* sceneSelectedItem, sceneSelectedItems)
        {
            QGraphicsItem* normalizedItem = normalizeSelectionAuthorityItem(sceneSelectedItem);

            if (normalizedItem != 0 && !normalizedSelection.contains(normalizedItem))
            {
                normalizedSelection.append(normalizedItem);
            }
        }

        normalizedSelection = enforceSingleSelectionType(normalizedSelection);

        selectionAuthorityItems_ = normalizedSelection;
        primarySelectionItem_ = selectionAuthorityItems_.isEmpty() ? 0 : selectionAuthorityItems_.first();

        foreach (QGraphicsItem* sceneSelectedItem, sceneSelectedItems)
        {
            QGraphicsItem* normalizedItem = normalizeSelectionAuthorityItem(sceneSelectedItem);

            if (normalizedItem == 0 || !selectionAuthorityItems_.contains(normalizedItem))
            {
                sceneSelectedItem->setSelected(false);
            }
        }

        foreach (QGraphicsItem* authorityItem, selectionAuthorityItems_)
        {
            if (authorityItem != 0 &&
                authorityItem->flags().testFlag(QGraphicsItem::ItemIsSelectable) &&
                !authorityItem->isSelected())
            {
                authorityItem->setSelected(true);
            }
        }

        selectionAuthoritySyncInProgress_ = false;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::collectBulkSelectionRoots()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> DesignDiagramEx::collectBulkSelectionRoots() const
    {
        return normalizeBulkSelectionItems(items());
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::normalizeBulkSelectionItems()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> DesignDiagramEx::normalizeBulkSelectionItems(QList<QGraphicsItem*> const& items) const
    {
        QList<QGraphicsItem*> normalizedSelection;

        foreach (QGraphicsItem* item, items)
        {
            QGraphicsItem* normalizedItem = normalizeSelectionAuthorityItem(item);

            if (normalizedItem == 0 || !isBulkRootAllowed(normalizedItem))
            {
                continue;
            }

            if (!normalizedSelection.contains(normalizedItem))
            {
                normalizedSelection.append(normalizedItem);
            }
        }

        return enforceSingleSelectionType(normalizedSelection);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::isBulkRootAllowed()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::isBulkRootAllowed(QGraphicsItem* item) const
    {
        if (item == 0)
        {
            return false;
        }

        if (dynamic_cast<ComponentItemEx*>(item) != 0)
        {
            return true;
        }

        if (dynamic_cast<HierarchicalBusInterfaceItemEx*>(item) != 0)
        {
            return true;
        }

        if (dynamic_cast<ActiveBusInterfaceItemEx*>(item) != 0)
        {
            return true;
        }

        if (dynamic_cast<HierarchicalPortItemEx*>(item) != 0)
        {
            return true;
        }

        if (dynamic_cast<ActivePortItemEx*>(item) != 0)
        {
            return true;
        }

        // IMPORTANT:
        // Interface child authority (endpoint/helper) must be allowed for
        // controlled additive multi-selection.
        if (dynamic_cast<ConnectionEndpointEx*>(item) != 0)
        {
            return true;
        }

        if (dynamic_cast<GraphicsConnectionEx*>(item) != 0)
        {
            return true;
        }

        if (dynamic_cast<TopIoItemEx*>(item) != 0)
        {
            return true;
        }

        return false;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::enforceSingleSelectionType()
    //-----------------------------------------------------------------------------
    QList<QGraphicsItem*> DesignDiagramEx::enforceSingleSelectionType(QList<QGraphicsItem*> const& items) const
    {
        if (items.size() <= 1)
        {
            return items;
        }

        enum SelectionBucket
        {
            BucketNone = 0,
            BucketComponent,
            BucketInterface,
            BucketConnection,
            BucketTopIo
        };

        auto bucketOf = [](QGraphicsItem* item) -> SelectionBucket
        {
            if (item == 0)
            {
                return BucketNone;
            }

            if (dynamic_cast<ComponentItemEx*>(item) != 0)
            {
                return BucketComponent;
            }

            if (dynamic_cast<HierarchicalBusInterfaceItemEx*>(item) != 0 ||
                dynamic_cast<ActiveBusInterfaceItemEx*>(item) != 0 ||
                dynamic_cast<HierarchicalPortItemEx*>(item) != 0 ||
                dynamic_cast<ActivePortItemEx*>(item) != 0 ||
                dynamic_cast<ConnectionEndpointEx*>(item) != 0)
            {
                return BucketInterface;
            }

            if (dynamic_cast<GraphicsConnectionEx*>(item) != 0)
            {
                return BucketConnection;
            }

            if (dynamic_cast<TopIoItemEx*>(item) != 0)
            {
                return BucketTopIo;
            }

            return BucketNone;
        };

        SelectionBucket chosenBucket = BucketNone;

        foreach (QGraphicsItem* item, items)
        {
            SelectionBucket bucket = bucketOf(item);

            if (bucket == BucketComponent)
            {
                chosenBucket = BucketComponent;
                break;
            }
            else if (bucket == BucketInterface && chosenBucket == BucketNone)
            {
                chosenBucket = BucketInterface;
            }
            else if (bucket == BucketConnection && chosenBucket == BucketNone)
            {
                chosenBucket = BucketConnection;
            }
            else if (bucket == BucketTopIo && chosenBucket == BucketNone)
            {
                chosenBucket = BucketTopIo;
            }
        }

        if (chosenBucket == BucketNone)
        {
            return QList<QGraphicsItem*>();
        }

        QList<QGraphicsItem*> filtered;
        foreach (QGraphicsItem* item, items)
        {
            if (bucketOf(item) == chosenBucket && !filtered.contains(item))
            {
                filtered.append(item);
            }
        }

        return filtered;
    }

    //-----------------------------------------------------------------------------
    // Function: onVerticalScroll()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::onVerticalScroll(qreal y)
    {
        Q_UNUSED(y);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::setVisibilityControlState()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::setVisibilityControlState(QString const& name, bool state)
    {
        if (name == QLatin1String("Sticky Notes"))
        {
            for (QGraphicsItem* item: items())
            {
                if (item->type() == StickyNote::Type || item->type() == Association::Type)
                {
                    item->setVisible(state);
                }
            }
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getInstances()
    //-----------------------------------------------------------------------------
    QList<ComponentItemEx*> DesignDiagramEx::getInstances() const
    {
        // the list to store the diagram components to
        QList<ComponentItemEx*> instances;

        // ask for all graphics items.
        QList<QGraphicsItem*> graphItems = items();
        for (QGraphicsItem* graphItem : graphItems)
        {
            // make dynamic type conversion
            ComponentItemEx* diagComp = dynamic_cast<ComponentItemEx*>(graphItem);
            // if the item was a diagram component then add it to the list.
            if (diagComp)
            {
                instances.append(diagComp);
            }
        }
        return instances;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::isLoading()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::isLoading() const
    {
        return loading_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getParent()
    //-----------------------------------------------------------------------------
    DesignWidgetEx* DesignDiagramEx::getParent() const
    {
        return parent_;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::ensureOneTypeSelected()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::ensureOneTypeSelected(QList<QGraphicsItem*> const& items)
    {
        Q_UNUSED(items);

        QList<QGraphicsItem*> normalizedSelection = enforceSingleSelectionType(selectionItemsByAuthority());

        if (normalizedSelection != selectionAuthorityItems_)
        {
            setSelectionByAuthority(normalizedSelection);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::getCommonType()
    //-----------------------------------------------------------------------------
    int DesignDiagramEx::getCommonItemType(QList<QGraphicsItem*> const& items)
    {
        if (items.empty())
        {
            return -1;
        }

        int type = items.first()->type();

        for (int i = 1; i < items.size(); i++)
        {
            if (type != items.at(i)->type())
            {
                return -1;
            }
        }

        return type;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::sortByX()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::sortByX(QGraphicsItem* lhs, QGraphicsItem* rhs)
    {
        return lhs->x() < rhs->x();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::createInstanceName()
    // Forms a unique identifier for a component instance
    //-----------------------------------------------------------------------------
    QString DesignDiagramEx::createInstanceName(QString const& baseName)
    {
        QSettings settings; // this reads the application settings automatically
        QString format = settings.value("Policies/InstanceNames", "").toString();
        if (format.isEmpty())
        {
            format = "$ComponentName$_$InstanceNumber$";
        }

        // Determine a unique name by using a running number.
        int runningNumber = 0;

        QStringList instanceNames = getUsedInstanceNames();

        QString name = format;
        name.replace("$ComponentName$", baseName);
        name.replace("$InstanceNumber$", QString::number(runningNumber));

        while (instanceNames.contains(name))
        {
            runningNumber++;

            name = format;
            name.replace("$ComponentName$", baseName);
            name.replace("$InstanceNumber$", QString::number(runningNumber));
        }

        return name;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::adHocIdentifier()
    //-----------------------------------------------------------------------------
    QString DesignDiagramEx::adHocIdentifier() const
    {
        return tr("top-level");
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::updateAssociationCursor()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::updateAssociationCursor(QPointF const& cursorPosition)
    {
        bool possibleEndpoint = dynamic_cast<Associable*>(getBaseItemOf(itemAt(cursorPosition, QTransform())));
        if (possibleEndpoint)
        {
            QApplication::changeOverrideCursor(Qt::CrossCursor);
        }
        else
        {
            QApplication::changeOverrideCursor(Qt::ArrowCursor);
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::updateAssociationLine()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::updateAssociationLineDraw(QPointF const& cursorPosition)
    {
        QLineF line = associationLine_->line();
        line.setP2(cursorPosition);
        associationLine_->setLine(line);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::endAssociation()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::endAssociation(QPointF const& endpoint)
    {
        QPointF startingPoint = associationLine_->line().p1();

        endAssociationLineDraw();

        QGraphicsItem* item = getBaseItemOf(itemAt(startingPoint, QTransform()));
        Associable* startItem = dynamic_cast<Associable*>(item);

        QSharedPointer<AL_IPXACTModels::Kactus2Position> endPointExtension(new AL_IPXACTModels::Kactus2Position(endpoint));

        QSharedPointer<QUndoCommand> addCommand = createAssociationAddCommand(startItem, endPointExtension);
        addCommand->redo();
        getEditProvider()->addCommand(addCommand);

        QApplication::restoreOverrideCursor();
        setInteractionMode(NORMAL);
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::createAssociation()
    //-----------------------------------------------------------------------------
    QSharedPointer<QUndoCommand> DesignDiagramEx::createAssociationAddCommand(Associable* startItem,
        QSharedPointer<AL_IPXACTModels::Kactus2Position> endPointExtension)
    {
        QGraphicsItem* item = getBaseItemOf(itemAt(endPointExtension->position(), QTransform()));
        Associable* endItem = dynamic_cast<Associable*>(item);

        if (!endItem && item && item->parentItem())
        {
            QGraphicsItem* associableParentItem = item->parentItem();
            endItem = dynamic_cast<Associable*>(associableParentItem);
        }

        QSharedPointer<QUndoCommand> addCommand(new QUndoCommand());

        if (canAssociateItems(startItem, endItem))
        {
            Association* association = new Association(startItem, endItem, endPointExtension);
            addCommand = QSharedPointer<AssociationAddCommand>(new AssociationAddCommand(association, this));
        }

        return addCommand;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::canAssociateItems()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::canAssociateItems(Associable* startItem, Associable* endItem)
    {
        return startItem && endItem && startItem != endItem;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::inAssociationMode()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::inAssociationMode() const
    {
        return interactionMode_ == ASSOCIATE;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::associationEnds()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::canEndAssociation() const
    {
        return inAssociationMode() && associationLine_->line().p1() != associationLine_->line().p2();
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::contextMenuEnabled()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::contextMenuEnabled() const
    {
        return getMode() == MODE_SELECT && interactionMode_ == CONTEXT_MENU;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::inReplaceMode()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::inReplaceMode() const
    {
        return interactionMode_ == REPLACE;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::setInteractionMode()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::setInteractionMode(interactionMode mode)
    {
        interactionMode_ = mode;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::wheelEvent()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::wheelEvent(QGraphicsSceneWheelEvent* event)
    {
        if (event->modifiers() == Qt::CTRL)
        {
            // Set the zoom level and center the view.
            getParent()->setZoomLevel(getParent()->getZoomLevel() + event->delta() / 12);

            event->accept();
        }
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::endInteraction()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::endInteraction()
    {
        if (inAssociationMode())
        {
            endAssociationLineDraw();
        }

        setInteractionMode(NORMAL);
    }

    bool DesignDiagramEx::lastSelectionWasSelectAll() const
    {
        return lastSelectionWasSelectAll_;
    }

    void DesignDiagramEx::setLastSelectionWasSelectAll(bool enabled)
    {
        lastSelectionWasSelectAll_ = enabled;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::endAssociationLineDraw()
    //-----------------------------------------------------------------------------
    void DesignDiagramEx::endAssociationLineDraw()
    {
        removeItem(associationLine_);
        delete associationLine_;
        associationLine_ = 0;
    }

    //-----------------------------------------------------------------------------
    // Function: DesignDiagramEx::inOffPageMode()
    //-----------------------------------------------------------------------------
    bool DesignDiagramEx::inOffPageMode() const
    {
        return interactionMode_ == OFFPAGE;
    }
}
